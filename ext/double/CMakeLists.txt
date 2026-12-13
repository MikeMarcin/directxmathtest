# Copyright (c) Microsoft Corporation.
# Licensed under the MIT License.

set(DOUBLE_TESTS)

function(add_double_test target source test_name)
    add_executable(${target} ${source})
    if(source STREQUAL "double_tests.cpp")
        target_sources(${target} PRIVATE xmdvec.cpp xmdvec234.cpp xmdmat.cpp xmdmisc.cpp xmdconvert.cpp)
        # Keep the CPU check in a separate translation unit without AVX codegen.
        # Disabling IPO also prevents the test body from being inlined into main.
        add_library(${target}_entry OBJECT double_main.cpp)
        target_compile_definitions(${target}_entry PRIVATE $<TARGET_PROPERTY:${target},COMPILE_DEFINITIONS>)
        set_target_properties(${target} ${target}_entry PROPERTIES INTERPROCEDURAL_OPTIMIZATION OFF)
        foreach(config IN LISTS CMAKE_CONFIGURATION_TYPES CMAKE_BUILD_TYPE)
            string(TOUPPER "${config}" config_upper)
            set_property(TARGET ${target} ${target}_entry PROPERTY INTERPROCEDURAL_OPTIMIZATION_${config_upper} OFF)
        endforeach()
        if(NOT (DXMATH_ARCHITECTURE MATCHES "^(arm|wasm)"))
            if(CMAKE_CXX_COMPILER_ID MATCHES "^(MSVC|Intel)$")
                target_compile_options(${target}_entry PRIVATE ${ARCH_SSE2})
            else()
                target_compile_options(${target}_entry PRIVATE -mno-avx -mno-avx2 -mno-fma)
            endif()
        endif()
        target_link_libraries(${target} PRIVATE ${target}_entry)
    endif()
    target_include_directories(${target} PRIVATE "${DIRECTXMATH_PATH}/Extensions")
    # These tests check IEEE special values, exact loads, and binary64 rounding.
    # Override the float suite's /fp:fast for these targets only.
    if(MSVC)
        target_compile_options(${target} PRIVATE /fp:precise)
    else()
        target_compile_options(${target} PRIVATE -fno-fast-math -ffp-contract=off)
    endif()
    add_test(NAME ${test_name} COMMAND ${target})
    set_tests_properties(${test_name} PROPERTIES LABELS "Extensions;Double" SKIP_RETURN_CODE 77)
    list(APPEND DOUBLE_TESTS ${target})
    set(DOUBLE_TESTS ${DOUBLE_TESTS} PARENT_SCOPE)
endfunction()

add_double_test(double_cxx11_surface double_surface.cpp double_cxx11_surface)
set_target_properties(double_cxx11_surface PROPERTIES
    CXX_STANDARD 11
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF)

add_double_test(
    double_cxx11_surface_no_vector_overloads
    double_surface.cpp
    double_cxx11_surface_no_vector_overloads)
set_target_properties(double_cxx11_surface_no_vector_overloads PROPERTIES
    CXX_STANDARD 11
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF)
target_compile_definitions(double_cxx11_surface_no_vector_overloads PRIVATE _XM_DOUBLE_NO_XMDVECTOR_OVERLOADS_=1)

if("cxx_std_20" IN_LIST CMAKE_CXX_COMPILE_FEATURES)
    add_double_test(double_cxx20_storage double_storage.cpp double_cxx20_storage)
    set_target_properties(double_cxx20_storage PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
endif()

add_double_test(doubletest double_tests.cpp double)
if(BUILD_NO_INTRINSICS OR (DXMATH_ARCHITECTURE STREQUAL "arm"))
    target_compile_definitions(doubletest PRIVATE DOUBLE_TEST_EXPECT_NO_INTRINSICS=1)
elseif(DXMATH_ARCHITECTURE MATCHES "^arm64")
    target_compile_definitions(doubletest PRIVATE DOUBLE_TEST_EXPECT_NEON=1)
endif()

add_double_test(doubletest_no_intrinsics double_tests.cpp double_no_intrinsics)
target_compile_definitions(doubletest_no_intrinsics PRIVATE
    _XM_NO_INTRINSICS_=1
    DOUBLE_TEST_EXPECT_NO_INTRINSICS=1)

# Exercise the built-in kernels even when a platform math provider is available.
add_double_test(doubletest_builtin double_tests.cpp double_builtin)
target_compile_definitions(doubletest_builtin PRIVATE
    _XM_DISABLE_INTEL_SVML_=1
    DOUBLE_TEST_EXPECT_BUILTIN=1)

# Scalar doubles must also work with the float SIMD backend left enabled.
add_double_test(doubletest_scalar_double double_tests.cpp double_scalar_double)
target_compile_definitions(doubletest_scalar_double PRIVATE
    _XM_DOUBLE_NO_INTRINSICS_=1 DOUBLE_TEST_EXPECT_NO_INTRINSICS=1)

if(NOT (BUILD_NO_INTRINSICS OR (DXMATH_ARCHITECTURE MATCHES "^(arm|wasm)")))
    target_compile_options(doubletest_scalar_double PRIVATE ${ARCH_AVX})
    target_compile_definitions(doubletest_scalar_double PRIVATE DOUBLE_TEST_EXPECT_FLOAT_AVX=1)

    add_double_test(doubletest_sse_no_intrinsics double_tests.cpp double_sse_no_intrinsics)
    target_compile_options(doubletest_sse_no_intrinsics PRIVATE ${ARCH_SSE2})
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU|IntelLLVM")
        target_compile_options(doubletest_sse_no_intrinsics PRIVATE -mno-avx -mno-avx2 -mno-fma)
    endif()
    target_compile_definitions(doubletest_sse_no_intrinsics PRIVATE DOUBLE_TEST_EXPECT_NO_INTRINSICS=1)

    add_double_test(doubletest_avx double_tests.cpp double_avx)
    target_compile_options(doubletest_avx PRIVATE ${ARCH_AVX})
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU|IntelLLVM")
        target_compile_options(doubletest_avx PRIVATE -mno-avx2 -mno-fma)
    endif()
    target_compile_definitions(doubletest_avx PRIVATE DOUBLE_TEST_EXPECT_AVX=1 _XM_DISABLE_INTEL_SVML_=1)

    add_double_test(doubletest_fma3 double_tests.cpp double_fma3)
    target_compile_definitions(doubletest_fma3 PRIVATE _XM_DISABLE_INTEL_SVML_=1)
    if(CMAKE_CXX_COMPILER_ID MATCHES "^(MSVC|Intel)$")
        target_compile_options(doubletest_fma3 PRIVATE ${ARCH_FMA})
        target_compile_definitions(doubletest_fma3 PRIVATE
            _XM_FMA3_INTRINSICS_=1
            DOUBLE_TEST_EXPECT_FMA3_CAPABLE=1)
    else()
        target_compile_options(doubletest_fma3 PRIVATE ${ARCH_AVX} ${ARCH_FMA})
        if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU|IntelLLVM")
            target_compile_options(doubletest_fma3 PRIVATE -mno-avx2)
        endif()
        target_compile_definitions(doubletest_fma3 PRIVATE
            _XM_FMA3_INTRINSICS_=1
            DOUBLE_TEST_EXPECT_FMA3=1)
    endif()

    add_double_test(doubletest_avx2 double_tests.cpp double_avx2)
    target_compile_options(doubletest_avx2 PRIVATE ${ARCH_AVX2})
    target_compile_definitions(doubletest_avx2 PRIVATE DOUBLE_TEST_EXPECT_AVX2=1 _XM_DISABLE_INTEL_SVML_=1)

    if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC" AND NOT BUILD_DISABLE_SVML)
        add_double_test(doubletest_avx2_svml double_tests.cpp double_avx2_svml)
        target_compile_options(doubletest_avx2_svml PRIVATE ${ARCH_AVX2})
        target_compile_definitions(doubletest_avx2_svml PRIVATE DOUBLE_TEST_EXPECT_AVX2=1 DOUBLE_TEST_EXPECT_SVML=1)
    endif()

    # Compile ABI assertions with the same flags as the runtime variants.
    foreach(variant avx fma3 avx2)
        add_library(double_surface_${variant} OBJECT double_surface.cpp)
        target_include_directories(double_surface_${variant} PRIVATE "${DIRECTXMATH_PATH}/Extensions")
        target_compile_options(double_surface_${variant} PRIVATE $<TARGET_PROPERTY:doubletest_${variant},COMPILE_OPTIONS>)
        target_compile_definitions(double_surface_${variant} PRIVATE $<TARGET_PROPERTY:doubletest_${variant},COMPILE_DEFINITIONS>)
        set_target_properties(double_surface_${variant} PROPERTIES CXX_STANDARD 11 CXX_STANDARD_REQUIRED ON)
        list(APPEND DOUBLE_TESTS double_surface_${variant})
    endforeach()
endif()

set(DOUBLE_TESTS ${DOUBLE_TESTS} PARENT_SCOPE)
