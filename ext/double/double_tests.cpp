//-------------------------------------------------------------------------------------
// double_tests.cpp - DirectXMath Extensions Test Suite
//
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.
//
// https://go.microsoft.com/fwlink/?LinkID=615560
//-------------------------------------------------------------------------------------

#include <DirectXMath.h>
#include <DirectXMathDouble.h>
#include "doubletest.h"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>

#if defined(TEST_WASM_AVX) && !defined(_XM_NO_INTRINSICS_)
#if !defined(_XM_AVX_INTRINSICS_) || (!defined(DOUBLE_TEST_EXPECT_NO_INTRINSICS) && !defined(_XM_DOUBLE_AVX_INTRINSICS_))
#error Expected Emscripten AVX compatibility.
#endif
#elif defined(TEST_WASM_SIMD) && !defined(_XM_NO_INTRINSICS_)
#if !defined(_XM_WASM_SIMD_INTRINSICS_) || (!defined(DOUBLE_TEST_EXPECT_NO_INTRINSICS) && !defined(_XM_DOUBLE_WASM_SIMD_INTRINSICS_))
#error Expected native WebAssembly SIMD.
#endif
#endif

#if defined(DOUBLE_TEST_EXPECT_NO_INTRINSICS) &&                                                                       \
    (!defined(_XM_DOUBLE_NO_INTRINSICS_) || defined(_XM_DOUBLE_ARM_NEON_INTRINSICS_) ||                                \
     defined(_XM_DOUBLE_AVX_INTRINSICS_) || defined(_XM_DOUBLE_WASM_SIMD_INTRINSICS_))
#error The DirectXMathDouble no-intrinsics test did not select the scalar backend.
#endif

#if defined(DOUBLE_TEST_EXPECT_FLOAT_AVX) && !defined(_XM_AVX_INTRINSICS_)
#error The scalar-double test must retain the float AVX backend.
#endif

#if defined(DOUBLE_TEST_EXPECT_NEON) && (!defined(_XM_DOUBLE_ARM_NEON_INTRINSICS_) ||                                  \
                                         defined(_XM_DOUBLE_NO_INTRINSICS_) || defined(_XM_DOUBLE_AVX_INTRINSICS_))
#error The DirectXMathDouble NEON test did not select the AArch64 NEON backend.
#endif

#if defined(DOUBLE_TEST_EXPECT_AVX) && (!defined(_XM_DOUBLE_AVX_INTRINSICS_) ||                                        \
                                        defined(_XM_DOUBLE_FMA3_INTRINSICS_) || defined(_XM_DOUBLE_AVX2_INTRINSICS_))
#error The DirectXMathDouble AVX test did not select the AVX-only backend.
#endif

#if defined(DOUBLE_TEST_EXPECT_FMA3) &&                                                                                \
    (!defined(_XM_DOUBLE_AVX_INTRINSICS_) || !defined(_XM_DOUBLE_FMA3_INTRINSICS_) ||                                  \
     defined(_XM_DOUBLE_AVX2_INTRINSICS_))
#error The DirectXMathDouble FMA3 test did not select the AVX plus FMA3 backend.
#endif

#if defined(DOUBLE_TEST_EXPECT_FMA3_CAPABLE) &&                                                                        \
    (!defined(_XM_DOUBLE_AVX_INTRINSICS_) || !defined(_XM_DOUBLE_FMA3_INTRINSICS_))
#error The DirectXMathDouble FMA3 test did not select an FMA-capable AVX backend.
#endif

#if defined(DOUBLE_TEST_EXPECT_AVX2) &&                                                                                \
    (!defined(_XM_DOUBLE_AVX_INTRINSICS_) || !defined(_XM_DOUBLE_FMA3_INTRINSICS_) ||                                  \
     !defined(_XM_DOUBLE_AVX2_INTRINSICS_))
#error The DirectXMathDouble AVX2 test did not select the AVX2 plus FMA3 backend.
#endif

#if defined(_XM_DOUBLE_AVX_INTRINSICS_) && (!defined(XM256_FMADD_PD) || !defined(XM256_FNMADD_PD))
#error The DirectXMathDouble AVX backend is missing its 256-bit multiply-add helpers.
#endif

#if !defined(_XM_DOUBLE_AVX_INTRINSICS_) && (defined(XM256_FMADD_PD) || defined(XM256_FNMADD_PD))
#error The DirectXMathDouble 256-bit multiply-add helpers require the AVX backend.
#endif

#if defined(DOUBLE_TEST_EXPECT_SVML) && !defined(_XM_DOUBLE_SVML_INTRINSICS_)
#error The SVML test did not select SVML.
#endif
#if defined(DOUBLE_TEST_EXPECT_BUILTIN) && defined(_XM_DOUBLE_SVML_INTRINSICS_)
#error The built-in test unexpectedly selected SVML.
#endif

void DoubleTest::ReferenceSinCos(double angle, double& sine, double& cosine)
{
    const double magnitude = std::fabs(angle);
    if (!std::isfinite(angle))
    {
        sine = cosine = std::numeric_limits<double>::quiet_NaN();
        return;
    }
    if (magnitude <= DirectX::XMD_PIDIV4)
    {
        sine = std::sin(angle);
        cosine = std::cos(angle);
        return;
    }
    if (magnitude <= 524288.0)
    {
        // remquo reduces against the rounded binary64 pi/2. Subtract the two
        // remaining terms before calling the CRT on a small argument.
        int quotient;
        double r = std::remquo(magnitude, DirectX::XMD_PIDIV2, &quotient);
        const double n = std::round((magnitude - r) / DirectX::XMD_PIDIV2);
        r = std::fma(-n, 6.123233995736766e-17, r);
        r = std::fma(-n, -1.4973849048591698e-33, r);
        const double s = std::sin(r), c = std::cos(r);
        sine = (quotient & 1) ? c : s;
        cosine = (quotient & 1) ? s : c;
        if (quotient & 2) sine = -sine;
        if ((quotient + 1) & 2) cosine = -cosine;
        if (std::signbit(angle)) sine = -sine;
        return;
    }

    // MPFR at 256-bit precision, rounded to binary64. Include the neighbors of
    // each large argument used by the sweeps. Win32 CRT trig loses phase here.
    static const struct { double angle, sine, cosine; } rows[] = {
        { 524288.00000000012, 0.16761802733542258, 0.98585201572659042 },
        { 999999.99999999988, -0.34999350228034526, 0.93675212749240022 },
        { 1000000, -0.34999350217129294, 0.93675212753314474 },
        { 1000000.0000000001, -0.34999350206224067, 0.93675212757388937 },
        { 999999999999.99988, -0.61133530991996055, 0.79137168185692985 },
        { 1000000000000, -0.61123870237688949, 0.79144630185289022 },
        { 1000000000000.0001, -0.6111420857256521, 0.79152091005538172 },
        { 4503599627370495, 0.88090512775499352, 0.47329288595430907 },
        { 4503599627370495.5, 0.99997567556377553, -0.00697483195287147 },
        { 4503599627370496, 0.87421730262363506, -0.4855348677422206 },
        { 4503599627370497, 0.063778121119757183, -0.99796410319531714 },
        { 9.9999999999999984e+19, 0.96238917121687539, -0.27167459050212206 },
        { 1e+20, -0.64525128526578079, 0.76397040444172826 },
        { 1.0000000000000002e+20, 0.10683633905709169, -0.99427661978791304 },
        { 9.9999999999999982e+99, 0.68014366381078328, -0.73307884744960705 },
        { 1e+100, -0.38063773100502868, 0.92472423875193377 },
        { 1.0000000000000002e+100, 0.033007100024592097, -0.99945511722536429 },
        { 9.999999999999999e+299, -0.88737540560664263, -0.46104760006364465 },
        { 1.0000000000000001e+300, -0.81788191211590855, -0.57538611195754907 },
        { 1.0000000000000002e+300, -0.73374617242152151, -0.67942369288741089 },
        { 1.7976931348623155e+308, 0.92702792543373502, 0.37499230054232496 },
        { 1.7976931348623157e+308, 0.004961954789184062, -0.99998768942655991 },
    };
    for (const auto& row : rows)
    {
        if (magnitude == row.angle)
        {
            sine = std::signbit(angle) ? -row.sine : row.sine;
            cosine = row.cosine;
            return;
        }
    }
    // An unlisted large test input needs its own independent reference.
    std::fprintf(stderr, "Missing large-angle reference for %.17g\n", angle);
    std::exit(1);
}

namespace
{
    const double c_mathTolerance = 64.0 * std::numeric_limits<double>::epsilon();

    // Every double Est entry point uses the full-precision operation.
    const double c_rawEstimateTolerance = 4.0 * std::numeric_limits<double>::epsilon();
    const double c_sqrtEstimateTolerance = 4.0 * std::numeric_limits<double>::epsilon();

    const char* backend_name() noexcept
    {
#if defined(_XM_DOUBLE_NO_INTRINSICS_)
        return "scalar";
#elif defined(_XM_DOUBLE_WASM_SIMD_INTRINSICS_)
        return "wasm-simd128";
#elif defined(_XM_DOUBLE_ARM_NEON_INTRINSICS_)
        return "neon";
#elif defined(_XM_DOUBLE_AVX2_INTRINSICS_)
        return "avx2";
#elif defined(_XM_DOUBLE_FMA3_INTRINSICS_)
        return "fma3";
#elif defined(_XM_DOUBLE_AVX_INTRINSICS_)
        return "avx";
#else
        return "unknown";
#endif
    }

    bool near_equal(double actual, double expected, double relativeTolerance) noexcept
    {
        if (actual == expected)
            return true;
        if (relativeTolerance == 0.0 || !std::isfinite(actual) || !std::isfinite(expected))
            return false;
        return std::fabs(actual - expected) <= relativeTolerance * (std::fabs(expected) + 1.0);
    }

    bool vectors_near(DirectX::FXMDVECTOR actual, DirectX::FXMDVECTOR expected, double relativeTolerance,
                      std::size_t* failedLane) noexcept
    {
        for (std::size_t lane = 0; lane < 4; ++lane)
        {
            if (!near_equal(DirectX::XMDVectorGetByIndex(actual, lane), DirectX::XMDVectorGetByIndex(expected, lane),
                            relativeTolerance))
            {
                *failedLane = lane;
                return false;
            }
        }

        return true;
    }

    bool check_vector(const char* name, DirectX::FXMDVECTOR actual, DirectX::FXMDVECTOR expected,
                      double relativeTolerance)
    {
        std::size_t failedLane = 0;
        const bool passed = vectors_near(actual, expected, relativeTolerance, &failedLane);
        if (!passed)
        {
            std::printf("%s: FAIL (lane %zu, expected %.17g, actual %.17g)\n", name, failedLane,
                        DirectX::XMDVectorGetByIndex(expected, failedLane),
                        DirectX::XMDVectorGetByIndex(actual, failedLane));
        }
        return passed;
    }

    bool check_vector_bits(const char* name, DirectX::FXMDVECTOR actual, const uint64_t (&expected)[4])
    {
        for (std::size_t lane = 0; lane < 4; ++lane)
        {
            const uint64_t actualBits = DirectX::XMDVectorGetIntByIndex(actual, lane);
            if (actualBits != expected[lane])
            {
                std::printf("%s: FAIL (lane %zu, expected 0x%016llX, actual 0x%016llX)\n", name, lane,
                            static_cast<unsigned long long>(expected[lane]),
                            static_cast<unsigned long long>(actualBits));
                return false;
            }
        }

        return true;
    }

    bool check_vector_pair(const char* name, DirectX::FXMDVECTOR actual1, DirectX::FXMDVECTOR expected1,
                           DirectX::FXMDVECTOR actual2, DirectX::FXMDVECTOR expected2, double relativeTolerance)
    {
        std::size_t failedLane = 0;
        const bool passed = vectors_near(actual1, expected1, relativeTolerance, &failedLane) &&
                            vectors_near(actual2, expected2, relativeTolerance, &failedLane);
        if (!passed) std::printf("%s: FAIL\n", name);
        return passed;
    }

    bool check_scalar(const char* name, double actual, double expected, double relativeTolerance)
    {
        const bool passed = near_equal(actual, expected, relativeTolerance);
        if (!passed)
        {
            std::printf("%s: FAIL (expected %.17g, actual %.17g)\n", name, expected, actual);
        }
        return passed;
    }

    bool check_scalar_pair(const char* name, double actual1, double expected1, double actual2, double expected2,
                           double relativeTolerance)
    {
        const bool passed =
            near_equal(actual1, expected1, relativeTolerance) && near_equal(actual2, expected2, relativeTolerance);
        if (!passed) std::printf("%s: FAIL\n", name);
        return passed;
    }

    bool check_condition(const char* name, bool passed)
    {
        if (!passed) std::printf("%s: FAIL\n", name);
        return passed;
    }

    bool check_array(const char* name, const double* actual, const double* expected, std::size_t count)
    {
        for (std::size_t index = 0; index < count; ++index)
        {
            if (actual[index] != expected[index])
            {
                std::printf("%s: FAIL (element %zu, expected %.17g, actual %.17g)\n", name, index,
                            expected[index], actual[index]);
                return false;
            }
        }

        return true;
    }

    bool check_matrix(const char* name, const DirectX::XMDMATRIX& actual, const DirectX::XMDMATRIX& expected)
    {
        for (std::size_t row = 0; row < 4; ++row)
        {
            for (std::size_t column = 0; column < 4; ++column)
            {
                const double actualValue = DirectX::XMDVectorGetByIndex(actual.r[row], column);
                const double expectedValue = DirectX::XMDVectorGetByIndex(expected.r[row], column);
                if (actualValue != expectedValue)
                {
                    std::printf("%s: FAIL (row %zu, column %zu, expected %.17g, actual %.17g)\n", name, row,
                                column, expectedValue, actualValue);
                    return false;
                }
            }
        }

        return true;
    }

    template <typename MatrixType>
    bool check_matrix_storage(const char* name, const MatrixType& actual, const double* expected, std::size_t rows,
                              std::size_t columns)
    {
        for (std::size_t row = 0; row < rows; ++row)
        {
            for (std::size_t column = 0; column < columns; ++column)
            {
                const double actualValue = actual(row, column);
                const double expectedValue = expected[row * columns + column];
                if (actualValue != expectedValue)
                {
                    std::printf("%s: FAIL (row %zu, column %zu, expected %.17g, actual %.17g)\n", name, row,
                                column, expectedValue, actualValue);
                    return false;
                }
            }
        }

        return true;
    }

    bool all_nan(DirectX::FXMDVECTOR value) noexcept
    {
        for (std::size_t lane = 0; lane < 4; ++lane)
        {
            if (!std::isnan(DirectX::XMDVectorGetByIndex(value, lane)))
            {
                return false;
            }
        }
        return true;
    }

    bool is_signed_zero(double value, bool negative) noexcept
    {
        return value == 0.0 && std::signbit(value) == negative;
    }

    template <uint32_t Pattern>
    bool check_swizzle_template(DirectX::FXMDVECTOR value, const uint64_t (&lanes)[4]) noexcept
    {
        constexpr uint32_t x = (Pattern >> 6U) & 3U;
        constexpr uint32_t y = (Pattern >> 4U) & 3U;
        constexpr uint32_t z = (Pattern >> 2U) & 3U;
        constexpr uint32_t w = Pattern & 3U;
        const DirectX::XMDVECTOR result = DirectX::XMDVectorSwizzle<x, y, z, w>(value);
        return DirectX::XMDVectorGetIntX(result) == lanes[x] && DirectX::XMDVectorGetIntY(result) == lanes[y] &&
               DirectX::XMDVectorGetIntZ(result) == lanes[z] && DirectX::XMDVectorGetIntW(result) == lanes[w];
    }

    template <uint32_t Pattern>
    struct swizzle_template_tests
    {
        static bool run(DirectX::FXMDVECTOR value, const uint64_t (&lanes)[4]) noexcept
        {
            const bool passed = check_swizzle_template<Pattern>(value, lanes);
            const bool remainingPassed = swizzle_template_tests<Pattern - 1U>::run(value, lanes);
            return passed && remainingPassed;
        }
    };

    template <>
    struct swizzle_template_tests<0>
    {
        static bool run(DirectX::FXMDVECTOR value, const uint64_t (&lanes)[4]) noexcept
        {
            return check_swizzle_template<0>(value, lanes);
        }
    };

    bool all_zero(DirectX::FXMDVECTOR value) noexcept
    {
        for (std::size_t lane = 0; lane < 4; ++lane)
        {
            if (DirectX::XMDVectorGetByIndex(value, lane) != 0.0)
            {
                return false;
            }
        }
        return true;
    }

    bool all_positive_infinity(DirectX::FXMDVECTOR value) noexcept
    {
        for (std::size_t lane = 0; lane < 4; ++lane)
        {
            const double element = DirectX::XMDVectorGetByIndex(value, lane);
            if (!std::isinf(element) || element <= 0.0)
            {
                return false;
            }
        }
        return true;
    }

    bool has_infinite_normalization_shape(DirectX::FXMDVECTOR value) noexcept
    {
        return std::isnan(DirectX::XMDVectorGetX(value)) && DirectX::XMDVectorGetY(value) == 0.0 &&
               DirectX::XMDVectorGetZ(value) == 0.0 && DirectX::XMDVectorGetW(value) == 0.0;
    }

    int run_select_constant_tests()
    {
        const DirectX::XMDVECTOR left = DirectX::XMDVectorSetInt(
            0x0123456789ABCDEFULL, 0x1111111122222222ULL, 0x3333333344444444ULL, 0x5555555566666666ULL);
        const DirectX::XMDVECTOR right = DirectX::XMDVectorSetInt(
            0xFEDCBA9876543210ULL, 0xAAAAAAAABBBBBBBBULL, 0xCCCCCCCCDDDDDDDDULL, 0xEEEEEEEEFFFFFFFFULL);
        const DirectX::XMDVECTOR control = DirectX::XMDVectorSetInt(
            DirectX::XMD_SELECT_0, DirectX::XMD_SELECT_1, DirectX::XMD_SELECT_0, DirectX::XMD_SELECT_1);
        const DirectX::XMDVECTOR selected = DirectX::XMDVectorSelect(left, right, control);
        const std::uint32_t comparison = DirectX::XMDVector4EqualR(left, left);

        const bool passed = DirectX::XMDVectorGetIntX(control) == DirectX::XMD_SELECT_0 &&
                            DirectX::XMDVectorGetIntY(control) == DirectX::XMD_SELECT_1 &&
                            DirectX::XMDVectorGetIntZ(control) == DirectX::XMD_SELECT_0 &&
                            DirectX::XMDVectorGetIntW(control) == DirectX::XMD_SELECT_1 &&
                            DirectX::XMDVectorGetIntX(selected) == 0x0123456789ABCDEFULL &&
                            DirectX::XMDVectorGetIntY(selected) == 0xAAAAAAAABBBBBBBBULL &&
                            DirectX::XMDVectorGetIntZ(selected) == 0x3333333344444444ULL &&
                            DirectX::XMDVectorGetIntW(selected) == 0xEEEEEEEEFFFFFFFFULL &&
                            DirectX::XMComparisonAllTrue(comparison);
        return check_condition("XMD_SELECT 64-bit masks", passed) ? 0 : 1;
    }

    int run_conversion_tests()
    {
        int failures = 0;

        const float floatMax = std::numeric_limits<float>::max();
        const float floatMin = std::numeric_limits<float>::min();
        const DirectX::XMVECTOR floatValues = DirectX::XMVectorSet(1.5f, -2.25f, floatMax, floatMin);
        const DirectX::XMDVECTOR widened = DirectX::XMDConvertVectorFloatToDouble(floatValues);
        failures += !check_vector(
            "XMDConvertVectorFloatToDouble", widened,
            DirectX::XMDVectorSet(1.5, -2.25, static_cast<double>(floatMax), static_cast<double>(floatMin)), 0.0);

        const DirectX::XMVECTOR roundTrip = DirectX::XMConvertVectorDoubleToFloat(widened);
        failures +=
            !check_condition("float-double vector round trip", DirectX::XMVector4Equal(roundTrip, floatValues));

        const DirectX::XMDVECTOR doubleValues = DirectX::XMDVectorSet(-16.5, 0.125, 65536.0, -32768.0);
        const DirectX::XMVECTOR narrowed = DirectX::XMConvertVectorDoubleToFloat(doubleValues);
        failures += !check_condition(
            "XMConvertVectorDoubleToFloat",
            DirectX::XMVector4Equal(narrowed, DirectX::XMVectorSet(-16.5f, 0.125f, 65536.0f, -32768.0f)));

        const float nextFloat = std::nextafter(1.0f, 2.0f);
        const double midpoint = (1.0 + static_cast<double>(nextFloat)) * 0.5;
        const double aboveMidpoint = std::nextafter(midpoint, static_cast<double>(nextFloat));
        const double negativeMidpoint = -midpoint;
        const double belowNegativeMidpoint =
            std::nextafter(negativeMidpoint, -static_cast<double>(nextFloat));
        const DirectX::XMDVECTOR roundingValues =
            DirectX::XMDVectorSet(midpoint, aboveMidpoint, negativeMidpoint, belowNegativeMidpoint);
        const DirectX::XMVECTOR roundedValues = DirectX::XMConvertVectorDoubleToFloat(roundingValues);
        failures += !check_condition(
            "XMConvertVectorDoubleToFloat rounding",
            DirectX::XMVector4Equal(
                roundedValues,
                DirectX::XMVectorSet(static_cast<float>(midpoint), static_cast<float>(aboveMidpoint),
                                     static_cast<float>(negativeMidpoint), static_cast<float>(belowNegativeMidpoint))));

        const float floatInfinity = std::numeric_limits<float>::infinity();
        const float floatNaN = std::numeric_limits<float>::quiet_NaN();
        const DirectX::XMDVECTOR widenedSpecial = DirectX::XMDConvertVectorFloatToDouble(
            DirectX::XMVectorSet(0.0f, -0.0f, floatInfinity, floatNaN));
        failures += !check_condition(
            "float-double vector special values",
            DirectX::XMDVectorGetX(widenedSpecial) == 0.0 && !std::signbit(DirectX::XMDVectorGetX(widenedSpecial)) &&
                DirectX::XMDVectorGetY(widenedSpecial) == 0.0 &&
                std::signbit(DirectX::XMDVectorGetY(widenedSpecial)) &&
                std::isinf(DirectX::XMDVectorGetZ(widenedSpecial)) && DirectX::XMDVectorGetZ(widenedSpecial) > 0.0 &&
                std::isnan(DirectX::XMDVectorGetW(widenedSpecial)));

        const double doubleInfinity = std::numeric_limits<double>::infinity();
        const double doubleNaN = std::numeric_limits<double>::quiet_NaN();
        const DirectX::XMVECTOR narrowedSpecial = DirectX::XMConvertVectorDoubleToFloat(
            DirectX::XMDVectorSet(0.0, -0.0, -doubleInfinity, doubleNaN));
        failures += !check_condition(
            "double-float vector special values",
            DirectX::XMVectorGetX(narrowedSpecial) == 0.0f && !std::signbit(DirectX::XMVectorGetX(narrowedSpecial)) &&
                DirectX::XMVectorGetY(narrowedSpecial) == 0.0f &&
                std::signbit(DirectX::XMVectorGetY(narrowedSpecial)) &&
                std::isinf(DirectX::XMVectorGetZ(narrowedSpecial)) && DirectX::XMVectorGetZ(narrowedSpecial) < 0.0f &&
                std::isnan(DirectX::XMVectorGetW(narrowedSpecial)));

        const DirectX::XMMATRIX floatMatrix = DirectX::XMMatrixSet(
            1.0f, -2.0f, 3.5f, -4.5f, 5.25f, -6.25f, 7.75f, -8.75f, 9.0f, -10.0f, 11.5f, -12.5f, 13.25f,
            -14.25f, 15.75f, -16.75f);
        const DirectX::XMDMATRIX expectedDoubleMatrix = DirectX::XMDMatrixSet(
            1.0, -2.0, 3.5, -4.5, 5.25, -6.25, 7.75, -8.75, 9.0, -10.0, 11.5, -12.5, 13.25, -14.25, 15.75,
            -16.75);
        const DirectX::XMDMATRIX doubleMatrix = DirectX::XMDConvertMatrixFloatToDouble(floatMatrix);
        failures += !check_condition(
            "XMDConvertMatrixFloatToDouble",
            DirectX::XMDVector4Equal(doubleMatrix.r[0], expectedDoubleMatrix.r[0]) &&
                DirectX::XMDVector4Equal(doubleMatrix.r[1], expectedDoubleMatrix.r[1]) &&
                DirectX::XMDVector4Equal(doubleMatrix.r[2], expectedDoubleMatrix.r[2]) &&
                DirectX::XMDVector4Equal(doubleMatrix.r[3], expectedDoubleMatrix.r[3]));

        const DirectX::XMDVECTOR intBits = DirectX::XMDVectorSetInt(
            static_cast<uint64_t>(INT64_C(-24)), 48U, static_cast<uint64_t>(INT64_C(-6000000000)), 25U);
        failures += !check_vector("XMDConvertVectorIntToDouble", DirectX::XMDConvertVectorIntToDouble(intBits, 3U),
                                  DirectX::XMDVectorSet(-3.0, 6.0, -750000000.0, 3.125), 0.0);

        const DirectX::XMDVECTOR uintBits = DirectX::XMDVectorSetInt(
            48U, 0x8000000000000000ULL, 12345678901234567ULL, 0U);
        failures += !check_vector("XMDConvertVectorUIntToDouble",
                                  DirectX::XMDConvertVectorUIntToDouble(uintBits, 4U),
                                  DirectX::XMDVectorSet(3.0, 9223372036854775808.0 / 16.0,
                                                        static_cast<double>(12345678901234567ULL) / 16.0, 0.0),
                                  0.0);

        const uint64_t expectedInt[4] = {10U, static_cast<uint64_t>(INT64_C(-15)),
                                         400000000000000000ULL, static_cast<uint64_t>(INT64_C(-4))};
        failures += !check_vector_bits(
            "XMDConvertVectorDoubleToInt",
            DirectX::XMDConvertVectorDoubleToInt(DirectX::XMDVectorSet(2.5, -3.75, 1.0e17, -1.0), 2U), expectedInt);
        const uint64_t expectedIntClamped[4] = {static_cast<uint64_t>(INT64_MAX), static_cast<uint64_t>(INT64_MIN),
                                                0U, 3U};
        failures += !check_vector_bits(
            "XMDConvertVectorDoubleToInt clamps overflow",
            DirectX::XMDConvertVectorDoubleToInt(DirectX::XMDVectorSet(1.0e19, -1.0e19, 0.25, 3.5), 0U),
            expectedIntClamped);

        const uint64_t expectedUInt[4] = {20U, 8000000000000000000ULL, 0U, 6U};
        failures += !check_vector_bits(
            "XMDConvertVectorDoubleToUInt",
            DirectX::XMDConvertVectorDoubleToUInt(DirectX::XMDVectorSet(2.5, 1.0e18, 0.115, 0.75), 3U),
            expectedUInt);
        const uint64_t expectedUIntClamped[4] = {0U, UINT64_MAX, 18000000000000000000ULL, 0U};
        failures += !check_vector_bits(
            "XMDConvertVectorDoubleToUInt clamps range",
            DirectX::XMDConvertVectorDoubleToUInt(DirectX::XMDVectorSet(-2.0, 2.0e19, 1.8e19, 0.5), 0U),
            expectedUIntClamped);

        const DirectX::XMMATRIX convertedFloatMatrix = DirectX::XMConvertMatrixDoubleToFloat(doubleMatrix);
        failures += !check_condition(
            "XMConvertMatrixDoubleToFloat",
            DirectX::XMVector4Equal(convertedFloatMatrix.r[0], floatMatrix.r[0]) &&
                DirectX::XMVector4Equal(convertedFloatMatrix.r[1], floatMatrix.r[1]) &&
                DirectX::XMVector4Equal(convertedFloatMatrix.r[2], floatMatrix.r[2]) &&
                DirectX::XMVector4Equal(convertedFloatMatrix.r[3], floatMatrix.r[3]));

        return failures;
    }

    int run_vector_load_store_tests()
    {
        int failures = 0;

        alignas(32) const uint64_t longStorage[5] = {
            0xDEADBEEFDEADBEEFULL, 0x8000000000000000ULL, 0x7FF8000000001234ULL,
            0x0123456789ABCDEFULL, 0xFFFFFFFFFFFFFFFFULL
        };
        const uint64_t* longValues = longStorage + 1;
        alignas(32) const uint64_t alignedLongValues[4] = {
            0x8000000000000000ULL, 0x7FF8000000001234ULL, 0x0123456789ABCDEFULL, 0xFFFFFFFFFFFFFFFFULL
        };
        const uint64_t expectedLong1[4] = {longValues[0], 0, 0, 0};
        const uint64_t expectedLong2[4] = {longValues[0], longValues[1], 0, 0};
        const uint64_t expectedLong3[4] = {longValues[0], longValues[1], longValues[2], 0};
        const uint64_t expectedLong4[4] = {longValues[0], longValues[1], longValues[2], longValues[3]};
        failures += !check_vector_bits("XMDLoadLongLong", DirectX::XMDLoadLongLong(longValues), expectedLong1);
        failures += !check_vector_bits("XMDLoadLongLong2", DirectX::XMDLoadLongLong2(longValues), expectedLong2);
        failures += !check_vector_bits("XMDLoadLongLong3", DirectX::XMDLoadLongLong3(longValues), expectedLong3);
        failures += !check_vector_bits("XMDLoadLongLong4", DirectX::XMDLoadLongLong4(longValues), expectedLong4);
        failures += !check_vector_bits("XMDLoadLongLong2A", DirectX::XMDLoadLongLong2A(alignedLongValues), expectedLong2);
        failures += !check_vector_bits("XMDLoadLongLong3A", DirectX::XMDLoadLongLong3A(alignedLongValues), expectedLong3);
        failures += !check_vector_bits("XMDLoadLongLong4A", DirectX::XMDLoadLongLong4A(alignedLongValues), expectedLong4);

        const DirectX::XMDVECTOR longBits = DirectX::XMDLoadLongLong4(longValues);
        uint64_t longDestination[5] = {90U, 91U, 92U, 93U, 94U};
        DirectX::XMDStoreLongLong(longDestination, longBits);
        failures += !check_condition("XMDStoreLongLong ignores yzw",
                                     longDestination[0] == longValues[0] && longDestination[1] == 91U &&
                                         longDestination[2] == 92U && longDestination[3] == 93U &&
                                         longDestination[4] == 94U);
        DirectX::XMDStoreLongLong2(longDestination, longBits);
        failures += !check_condition("XMDStoreLongLong2 ignores zw",
                                     longDestination[0] == longValues[0] && longDestination[1] == longValues[1] &&
                                         longDestination[2] == 92U && longDestination[3] == 93U);
        DirectX::XMDStoreLongLong3(longDestination, longBits);
        failures += !check_condition("XMDStoreLongLong3 ignores w",
                                     longDestination[0] == longValues[0] && longDestination[1] == longValues[1] &&
                                         longDestination[2] == longValues[2] && longDestination[3] == 93U);
        DirectX::XMDStoreLongLong4(longDestination, longBits);
        failures += !check_condition("XMDStoreLongLong4",
                                     longDestination[0] == longValues[0] && longDestination[1] == longValues[1] &&
                                         longDestination[2] == longValues[2] && longDestination[3] == longValues[3]);
        alignas(32) uint64_t alignedLongDestination[4] = {80U, 81U, 82U, 83U};
        DirectX::XMDStoreLongLong2A(alignedLongDestination, longBits);
        failures += !check_condition("XMDStoreLongLong2A aligned equivalence",
                                     alignedLongDestination[0] == longValues[0] &&
                                         alignedLongDestination[1] == longValues[1] &&
                                         alignedLongDestination[2] == 82U && alignedLongDestination[3] == 83U);
        DirectX::XMDStoreLongLong3A(alignedLongDestination, longBits);
        failures += !check_condition("XMDStoreLongLong3A aligned equivalence",
                                     alignedLongDestination[2] == longValues[2] &&
                                         alignedLongDestination[3] == 83U);
        DirectX::XMDStoreLongLong4A(alignedLongDestination, longBits);
        failures += !check_condition("XMDStoreLongLong4A aligned equivalence",
                                     alignedLongDestination[3] == longValues[3]);

        const DirectX::XMLONGLONG4 signedSource(-5, 6000000000LL, -7000000000LL, 9007199254740993LL);
        const DirectX::XMLONGLONG2 signedSource2(signedSource.x, signedSource.y);
        const DirectX::XMLONGLONG3 signedSource3(signedSource.x, signedSource.y, signedSource.z);
        failures += !check_vector("XMDLoadSLongLong2", DirectX::XMDLoadSLongLong2(&signedSource2),
                                  DirectX::XMDVectorSet(-5.0, 6000000000.0, 0.0, 0.0), 0.0);
        failures += !check_vector("XMDLoadSLongLong3", DirectX::XMDLoadSLongLong3(&signedSource3),
                                  DirectX::XMDVectorSet(-5.0, 6000000000.0, -7000000000.0, 0.0), 0.0);
        failures += !check_vector("XMDLoadSLongLong4", DirectX::XMDLoadSLongLong4(&signedSource),
                                  DirectX::XMDVectorSet(-5.0, 6000000000.0, -7000000000.0,
                                                        static_cast<double>(9007199254740993LL)),
                                  0.0);

        const DirectX::XMULONGLONG4 unsignedSource(5ULL, 0x8000000000000000ULL, 12345678901234567ULL,
                                               0xFFFFFFFFFFFFFFFFULL);
        const DirectX::XMULONGLONG2 unsignedSource2(unsignedSource.x, unsignedSource.y);
        const DirectX::XMULONGLONG3 unsignedSource3(unsignedSource.x, unsignedSource.y, unsignedSource.z);
        failures += !check_vector("XMDLoadULongLong2", DirectX::XMDLoadULongLong2(&unsignedSource2),
                                  DirectX::XMDVectorSet(5.0, 9223372036854775808.0, 0.0, 0.0), 0.0);
        failures += !check_vector("XMDLoadULongLong3", DirectX::XMDLoadULongLong3(&unsignedSource3),
                                  DirectX::XMDVectorSet(5.0, 9223372036854775808.0,
                                                        static_cast<double>(12345678901234567ULL), 0.0),
                                  0.0);
        failures += !check_vector("XMDLoadULongLong4", DirectX::XMDLoadULongLong4(&unsignedSource),
                                  DirectX::XMDVectorSet(5.0, 9223372036854775808.0,
                                                        static_cast<double>(12345678901234567ULL),
                                                        static_cast<double>(0xFFFFFFFFFFFFFFFFULL)),
                                  0.0);

        const DirectX::XMDVECTOR signedValues =
            DirectX::XMDVectorSet(1.75, -2.75, 1.0e18, -1.0e18);
        DirectX::XMLONGLONG2 signedDestination2{};
        DirectX::XMLONGLONG3 signedDestination3{};
        DirectX::XMLONGLONG4 signedDestination4{};
        DirectX::XMDStoreSLongLong2(&signedDestination2, signedValues);
        DirectX::XMDStoreSLongLong3(&signedDestination3, signedValues);
        DirectX::XMDStoreSLongLong4(&signedDestination4, signedValues);
        failures += !check_condition("XMDStoreSLongLong2 truncates",
                                     signedDestination2.x == 1 && signedDestination2.y == -2);
        failures += !check_condition("XMDStoreSLongLong3 truncates",
                                     signedDestination3.x == 1 && signedDestination3.y == -2 &&
                                         signedDestination3.z == 1000000000000000000LL);
        failures += !check_condition("XMDStoreSLongLong4 truncates",
                                     signedDestination4.x == 1 && signedDestination4.y == -2 &&
                                         signedDestination4.z == 1000000000000000000LL &&
                                         signedDestination4.w == -1000000000000000000LL);
        DirectX::XMDStoreSLongLong4(&signedDestination4,
                                DirectX::XMDVectorSet(1.0e19, -1.0e19, 0.5, -0.5));
        failures += !check_condition("XMDStoreSLongLong4 clamps overflow",
                                     signedDestination4.x == INT64_MAX && signedDestination4.y == INT64_MIN &&
                                         signedDestination4.z == 0 && signedDestination4.w == 0);

        const DirectX::XMDVECTOR unsignedValues =
            DirectX::XMDVectorSet(3.5, 1.8e19, 0.75, 9.0e18);
        DirectX::XMULONGLONG2 unsignedDestination2{};
        DirectX::XMULONGLONG3 unsignedDestination3{};
        DirectX::XMULONGLONG4 unsignedDestination4{};
        DirectX::XMDStoreULongLong2(&unsignedDestination2, unsignedValues);
        DirectX::XMDStoreULongLong3(&unsignedDestination3, unsignedValues);
        DirectX::XMDStoreULongLong4(&unsignedDestination4, unsignedValues);
        failures += !check_condition("XMDStoreULongLong2 truncates",
                                     unsignedDestination2.x == 3U && unsignedDestination2.y == 18000000000000000000ULL);
        failures += !check_condition("XMDStoreULongLong3 truncates",
                                     unsignedDestination3.x == 3U && unsignedDestination3.y == 18000000000000000000ULL &&
                                         unsignedDestination3.z == 0U);
        failures += !check_condition("XMDStoreULongLong4 truncates",
                                     unsignedDestination4.x == 3U && unsignedDestination4.y == 18000000000000000000ULL &&
                                         unsignedDestination4.z == 0U && unsignedDestination4.w == 9000000000000000000ULL);
        DirectX::XMDStoreULongLong4(&unsignedDestination4,
                                DirectX::XMDVectorSet(-2.0, 2.0e19, 0.0, 1.0));
        failures += !check_condition("XMDStoreULongLong4 clamps range",
                                     unsignedDestination4.x == 0U && unsignedDestination4.y == UINT64_MAX &&
                                         unsignedDestination4.z == 0U && unsignedDestination4.w == 1U);

        const double sourceValues[4] = {11.0, -22.0, 33.0, -44.0};
        const DirectX::XMDOUBLE2 source2(sourceValues);
        const DirectX::XMDOUBLE3 source3(sourceValues);
        const DirectX::XMDOUBLE4 source4(sourceValues);
        const DirectX::XMDOUBLE2A source2A(sourceValues);
        const DirectX::XMDOUBLE3A source3A(sourceValues);
        const DirectX::XMDOUBLE4A source4A(sourceValues);

        failures += !check_vector("XMDLoadDouble", DirectX::XMDLoadDouble(sourceValues),
                                  DirectX::XMDVectorSet(11.0, 0.0, 0.0, 0.0), 0.0);
        const DirectX::XMDVECTOR loaded2 = DirectX::XMDLoadDouble2(&source2);
        const DirectX::XMDVECTOR loaded3 = DirectX::XMDLoadDouble3(&source3);
        const DirectX::XMDVECTOR loaded4 = DirectX::XMDLoadDouble4(&source4);
        failures += !check_vector("XMDLoadDouble2", loaded2, DirectX::XMDVectorSet(11.0, -22.0, 0.0, 0.0), 0.0);
        failures +=
            !check_vector("XMDLoadDouble3", loaded3, DirectX::XMDVectorSet(11.0, -22.0, 33.0, 0.0), 0.0);
        failures +=
            !check_vector("XMDLoadDouble4", loaded4, DirectX::XMDVectorSet(11.0, -22.0, 33.0, -44.0), 0.0);
        failures += !check_vector("XMDLoadDouble2A aligned equivalence", DirectX::XMDLoadDouble2A(&source2A),
                                  loaded2, 0.0);
        failures += !check_vector("XMDLoadDouble3A aligned equivalence", DirectX::XMDLoadDouble3A(&source3A),
                                  loaded3, 0.0);
        failures += !check_vector("XMDLoadDouble4A aligned equivalence", DirectX::XMDLoadDouble4A(&source4A),
                                  loaded4, 0.0);

        const DirectX::XMDVECTOR storedValue = DirectX::XMDVectorSet(1.25, -2.5, 3.75, -4.5);
        double destination[4] = {0.0, 91.0, 92.0, 93.0};
        DirectX::XMDOUBLE2 destination2{};
        DirectX::XMDOUBLE3 destination3{};
        DirectX::XMDOUBLE4 destination4{};
        DirectX::XMDOUBLE2A destination2A{};
        DirectX::XMDOUBLE3A destination3A{};
        DirectX::XMDOUBLE4A destination4A{};
        DirectX::XMDStoreDouble(destination, storedValue);
        DirectX::XMDStoreDouble2(&destination2, storedValue);
        DirectX::XMDStoreDouble3(&destination3, storedValue);
        DirectX::XMDStoreDouble4(&destination4, storedValue);
        DirectX::XMDStoreDouble2A(&destination2A, storedValue);
        DirectX::XMDStoreDouble3A(&destination3A, storedValue);
        DirectX::XMDStoreDouble4A(&destination4A, storedValue);

        const double expected1[4] = {1.25, 91.0, 92.0, 93.0};
        const double expected2[2] = {1.25, -2.5};
        const double expected3[3] = {1.25, -2.5, 3.75};
        const double expected4[4] = {1.25, -2.5, 3.75, -4.5};
        failures += !check_array("XMDStoreDouble ignores yzw", destination, expected1, 4);
        failures += !check_condition("XMDStoreDouble2 ignores zw",
                                     destination2.x == expected2[0] && destination2.y == expected2[1]);
        failures += !check_condition(
            "XMDStoreDouble3 ignores w",
            destination3.x == expected3[0] && destination3.y == expected3[1] && destination3.z == expected3[2]);
        failures += !check_condition(
            "XMDStoreDouble4", destination4.x == expected4[0] && destination4.y == expected4[1] &&
                                   destination4.z == expected4[2] && destination4.w == expected4[3]);
        failures += !check_condition("XMDStoreDouble2A aligned equivalence",
                                     destination2A.x == destination2.x && destination2A.y == destination2.y);
        failures += !check_condition("XMDStoreDouble3A aligned equivalence",
                                     destination3A.x == destination3.x && destination3A.y == destination3.y &&
                                         destination3A.z == destination3.z);
        failures += !check_condition("XMDStoreDouble4A aligned equivalence",
                                     destination4A.x == destination4.x && destination4A.y == destination4.y &&
                                         destination4A.z == destination4.z && destination4A.w == destination4.w);

        return failures;
    }

    int run_integer_range_tests()
    {
        using namespace DirectX;
        const double infinity = std::numeric_limits<double>::infinity();
        const double signedLimit = 9223372036854775808.0;
        const double unsignedLimit = 18446744073709551616.0;
#if defined(_XM_DOUBLE_ARM_NEON_INTRINSICS_)
        const int64_t nanSigned = 0; // NEON converts NaN to zero.
#else
        const int64_t nanSigned = INT64_MIN; // x86 indefinite integer.
#endif
        const struct { double value; int64_t signedValue; uint64_t unsignedValue; } cases[] = {
            { -infinity, INT64_MIN, 0 }, { infinity, INT64_MAX, UINT64_MAX },
            { std::numeric_limits<double>::quiet_NaN(), nanSigned, 0 },
            { -0.0, 0, 0 }, { -0.75, 0, 0 }, { 1.75, 1, 1 },
            { -signedLimit, INT64_MIN, 0 },
            { std::nextafter(-signedLimit, -infinity), INT64_MIN, 0 },
            { std::nextafter(signedLimit, 0.0), INT64_MAX - 1023, 0x7FFFFFFFFFFFFC00ULL },
            { signedLimit, INT64_MAX, 0x8000000000000000ULL },
            { std::nextafter(unsignedLimit, 0.0), INT64_MAX, UINT64_MAX - 2047 },
            { unsignedLimit, INT64_MAX, UINT64_MAX }, { 1.0e300, INT64_MAX, UINT64_MAX }, { -1.0e300, INT64_MIN, 0 }
        };
        int failures = 0;
        for (const auto& test : cases)
        {
            const XMDVECTOR value = XMDVectorReplicate(test.value);
            XMLONGLONG2 s2; XMLONGLONG3 s3; XMLONGLONG4 s4;
            XMULONGLONG2 u2; XMULONGLONG3 u3; XMULONGLONG4 u4;
            XMDStoreSLongLong2(&s2, value);
            XMDStoreSLongLong3(&s3, value);
            XMDStoreSLongLong4(&s4, value);
            XMDStoreULongLong2(&u2, value);
            XMDStoreULongLong3(&u3, value);
            XMDStoreULongLong4(&u4, value);
            failures += !check_condition("XMDStoreSLongLong2/3/4 boundaries and non-finite values",
                s2.x == test.signedValue && s2.y == test.signedValue &&
                s3.x == test.signedValue && s3.y == test.signedValue && s3.z == test.signedValue &&
                s4.x == test.signedValue && s4.y == test.signedValue && s4.z == test.signedValue && s4.w == test.signedValue);
            failures += !check_condition("XMDStoreULongLong2/3/4 boundaries and non-finite values",
                u2.x == test.unsignedValue && u2.y == test.unsignedValue &&
                u3.x == test.unsignedValue && u3.y == test.unsignedValue && u3.z == test.unsignedValue &&
                u4.x == test.unsignedValue && u4.y == test.unsignedValue && u4.z == test.unsignedValue && u4.w == test.unsignedValue);
            const XMDVECTOR signedConversion = XMDConvertVectorDoubleToInt(value, 0);
            const XMDVECTOR unsignedConversion = XMDConvertVectorDoubleToUInt(value, 0);
            bool passed = true;
            for (size_t lane = 0; lane < 4; ++lane)
                passed = passed && XMDVectorGetIntByIndex(signedConversion, lane) == static_cast<uint64_t>(test.signedValue) &&
                    XMDVectorGetIntByIndex(unsignedConversion, lane) == test.unsignedValue;
            failures += !check_condition("XMDConvertVectorDoubleToInt/UInt boundaries and non-finite values", passed);
        }
        return failures;
    }

    int run_matrix_load_store_tests()
    {
        int failures = 0;

        const double source3x3Values[9] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
        const double source4x3Values[12] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0,
                                            7.0, 8.0, 9.0, 10.0, 11.0, 12.0};
        const double source3x4Values[12] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0,
                                            7.0, 8.0, 9.0, 10.0, 11.0, 12.0};
        const double source4x4Values[16] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0,
                                            9.0, 10.0, 11.0, 12.0, 13.0, 14.0, 15.0, 16.0};
        const DirectX::XMDOUBLE3X3 source3x3(source3x3Values);
        const DirectX::XMDOUBLE4X3 source4x3(source4x3Values);
        const DirectX::XMDOUBLE3X4 source3x4(source3x4Values);
        const DirectX::XMDOUBLE4X4 source4x4(source4x4Values);
        DirectX::XMDOUBLE4X3A source4x3A{};
        DirectX::XMDOUBLE3X4A source3x4A{};
        DirectX::XMDOUBLE4X4A source4x4A{};
        for (std::size_t index = 0; index < 12; ++index)
        {
            source4x3A.f[index] = source4x3Values[index];
            source3x4A.f[index] = source3x4Values[index];
        }
        for (std::size_t index = 0; index < 16; ++index)
        {
            source4x4A.m[index / 4][index % 4] = source4x4Values[index];
        }

        const DirectX::XMDMATRIX expected3x3 =
            DirectX::XMDMatrixSet(1.0, 2.0, 3.0, 0.0, 4.0, 5.0, 6.0, 0.0, 7.0, 8.0, 9.0, 0.0, 0.0, 0.0, 0.0,
                                  1.0);
        const DirectX::XMDMATRIX expected4x3 =
            DirectX::XMDMatrixSet(1.0, 2.0, 3.0, 0.0, 4.0, 5.0, 6.0, 0.0, 7.0, 8.0, 9.0, 0.0, 10.0, 11.0,
                                  12.0, 1.0);
        const DirectX::XMDMATRIX expected3x4 =
            DirectX::XMDMatrixSet(1.0, 5.0, 9.0, 0.0, 2.0, 6.0, 10.0, 0.0, 3.0, 7.0, 11.0, 0.0, 4.0, 8.0,
                                  12.0, 1.0);
        const DirectX::XMDMATRIX expected4x4 = DirectX::XMDMatrixSet(
            1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0, 11.0, 12.0, 13.0, 14.0, 15.0, 16.0);
        const DirectX::XMDMATRIX loaded4x3 = DirectX::XMDLoadDouble4x3(&source4x3);
        const DirectX::XMDMATRIX loaded3x4 = DirectX::XMDLoadDouble3x4(&source3x4);
        const DirectX::XMDMATRIX loaded4x4 = DirectX::XMDLoadDouble4x4(&source4x4);
        failures += !check_matrix("XMDLoadDouble3x3 homogeneous mapping", DirectX::XMDLoadDouble3x3(&source3x3),
                                  expected3x3);
        failures += !check_matrix("XMDLoadDouble4x3 homogeneous mapping", loaded4x3, expected4x3);
        failures += !check_matrix("XMDLoadDouble3x4 column-major mapping", loaded3x4, expected3x4);
        failures += !check_matrix("XMDLoadDouble4x4", loaded4x4, expected4x4);
        failures += !check_matrix("XMDLoadDouble4x3A aligned equivalence", DirectX::XMDLoadDouble4x3A(&source4x3A),
                                  loaded4x3);
        failures += !check_matrix("XMDLoadDouble3x4A aligned equivalence", DirectX::XMDLoadDouble3x4A(&source3x4A),
                                  loaded3x4);
        failures += !check_matrix("XMDLoadDouble4x4A aligned equivalence", DirectX::XMDLoadDouble4x4A(&source4x4A),
                                  loaded4x4);

        const DirectX::XMDMATRIX matrixToStore = DirectX::XMDMatrixSet(
            101.0, 102.0, 103.0, 104.0, 201.0, 202.0, 203.0, 204.0, 301.0, 302.0, 303.0, 304.0, 401.0,
            402.0, 403.0, 404.0);
        DirectX::XMDOUBLE3X3 destination3x3{};
        DirectX::XMDOUBLE4X3 destination4x3{};
        DirectX::XMDOUBLE3X4 destination3x4{};
        DirectX::XMDOUBLE4X4 destination4x4{};
        DirectX::XMDOUBLE4X3A destination4x3A{};
        DirectX::XMDOUBLE3X4A destination3x4A{};
        DirectX::XMDOUBLE4X4A destination4x4A{};
        DirectX::XMDStoreDouble3x3(&destination3x3, matrixToStore);
        DirectX::XMDStoreDouble4x3(&destination4x3, matrixToStore);
        DirectX::XMDStoreDouble3x4(&destination3x4, matrixToStore);
        DirectX::XMDStoreDouble4x4(&destination4x4, matrixToStore);
        DirectX::XMDStoreDouble4x3A(&destination4x3A, matrixToStore);
        DirectX::XMDStoreDouble3x4A(&destination3x4A, matrixToStore);
        DirectX::XMDStoreDouble4x4A(&destination4x4A, matrixToStore);

        const double expectedStored3x3[9] = {101.0, 102.0, 103.0, 201.0, 202.0, 203.0, 301.0, 302.0, 303.0};
        const double expectedStored4x3[12] = {101.0, 102.0, 103.0, 201.0, 202.0, 203.0,
                                              301.0, 302.0, 303.0, 401.0, 402.0, 403.0};
        const double expectedStored3x4[12] = {101.0, 201.0, 301.0, 401.0, 102.0, 202.0,
                                              302.0, 402.0, 103.0, 203.0, 303.0, 403.0};
        const double expectedStored4x4[16] = {101.0, 102.0, 103.0, 104.0, 201.0, 202.0, 203.0, 204.0,
                                              301.0, 302.0, 303.0, 304.0, 401.0, 402.0, 403.0, 404.0};
        failures += !check_matrix_storage("XMDStoreDouble3x3 ignores row w and row 4", destination3x3,
                                          expectedStored3x3, 3, 3);
        failures += !check_matrix_storage("XMDStoreDouble4x3 ignores row w", destination4x3, expectedStored4x3, 4,
                                          3);
        failures += !check_matrix_storage("XMDStoreDouble3x4 ignores column w", destination3x4, expectedStored3x4,
                                          3, 4);
        failures += !check_matrix_storage("XMDStoreDouble4x4", destination4x4, expectedStored4x4, 4, 4);
        failures += !check_matrix_storage("XMDStoreDouble4x3A aligned equivalence", destination4x3A,
                                          destination4x3.f, 4, 3);
        failures += !check_matrix_storage("XMDStoreDouble3x4A aligned equivalence", destination3x4A,
                                          destination3x4.f, 3, 4);
        failures += !check_matrix_storage("XMDStoreDouble4x4A aligned equivalence", destination4x4A,
                                          expectedStored4x4, 4, 4);

        return failures;
    }

    int run_multiply_add_tests()
    {
        int failures = 0;

        const DirectX::XMDVECTOR value1 = DirectX::XMDVectorSet(2.0, -3.0, 0.5, -4.0);
        const DirectX::XMDVECTOR value2 = DirectX::XMDVectorSet(4.0, 5.0, -8.0, -0.25);
        const DirectX::XMDVECTOR value3 = DirectX::XMDVectorSet(1.0, 2.0, 3.0, 4.0);
        failures += !check_vector("XMDVectorMultiplyAdd", DirectX::XMDVectorMultiplyAdd(value1, value2, value3),
                                  DirectX::XMDVectorSet(9.0, -13.0, -1.0, 5.0), 0.0);
        failures += !check_vector("XMDVectorNegativeMultiplySubtract",
                                  DirectX::XMDVectorNegativeMultiplySubtract(value1, value2, value3),
                                  DirectX::XMDVectorSet(-7.0, 17.0, 7.0, 3.0), 0.0);
        failures += !check_vector("XMDVector3Cross",
                                  DirectX::XMDVector3Cross(DirectX::XMDVectorSet(1.0, 2.0, 3.0, 4.0),
                                                           DirectX::XMDVectorSet(5.0, 6.0, 7.0, 8.0)),
                                  DirectX::XMDVectorSet(-4.0, 8.0, -4.0, 0.0), 0.0);

#if defined(_XM_DOUBLE_AVX_INTRINSICS_)
        const volatile double roundingOffset = std::ldexp(1.0, -27);
        const DirectX::XMDVECTOR roundingLeft = DirectX::XMDVectorReplicate(1.0 + roundingOffset);
        const DirectX::XMDVECTOR roundingRight = DirectX::XMDVectorReplicate(1.0 - roundingOffset);
        const DirectX::XMDVECTOR multiplyAdd =
            DirectX::XMDVectorMultiplyAdd(roundingLeft, roundingRight, DirectX::XMDVectorReplicate(-1.0));
        const DirectX::XMDVECTOR negativeMultiplySubtract =
            DirectX::XMDVectorNegativeMultiplySubtract(roundingLeft, roundingRight, DirectX::XMDVectorSplatOne());
#if defined(_XM_DOUBLE_FMA3_INTRINSICS_)
        const double expectedMultiplyAdd = -std::ldexp(1.0, -54);
        const double expectedNegativeMultiplySubtract = std::ldexp(1.0, -54);
#else
        const double expectedMultiplyAdd = 0.0;
        const double expectedNegativeMultiplySubtract = 0.0;
#endif
        failures +=
            !check_condition("XMDVectorMultiplyAdd AVX rounding",
                             DirectX::XMDVector4Equal(multiplyAdd, DirectX::XMDVectorReplicate(expectedMultiplyAdd)));
        failures +=
            !check_condition("XMDVectorNegativeMultiplySubtract AVX rounding",
                             DirectX::XMDVector4Equal(negativeMultiplySubtract,
                                                      DirectX::XMDVectorReplicate(expectedNegativeMultiplySubtract)));
#endif

        return failures;
    }

    int run_swizzle_tests()
    {
        int failures = 0;

        const uint64_t lanes[4] = {
            UINT64_C(0x0000000000000001),
            UINT64_C(0x8000000000000000),
            UINT64_C(0x7FF8000000001234),
            UINT64_C(0xFFF0000000000000),
        };
        const DirectX::XMDVECTOR value = DirectX::XMDVectorSetInt(lanes[0], lanes[1], lanes[2], lanes[3]);

        failures += !check_condition("XMDVectorSwizzle template patterns",
                                     swizzle_template_tests<255>::run(value, lanes));

        bool runtimePassed = true;
        for (uint32_t pattern = 0; pattern < 256U; ++pattern)
        {
            const uint32_t x = (pattern >> 6U) & 3U;
            const uint32_t y = (pattern >> 4U) & 3U;
            const uint32_t z = (pattern >> 2U) & 3U;
            const uint32_t w = pattern & 3U;
            const DirectX::XMDVECTOR result = DirectX::XMDVectorSwizzle(value, x, y, z, w);
            runtimePassed = runtimePassed && DirectX::XMDVectorGetIntX(result) == lanes[x] &&
                            DirectX::XMDVectorGetIntY(result) == lanes[y] &&
                            DirectX::XMDVectorGetIntZ(result) == lanes[z] &&
                            DirectX::XMDVectorGetIntW(result) == lanes[w];
        }
        failures += !check_condition("XMDVectorSwizzle runtime patterns", runtimePassed);

        return failures;
    }

    int run_vector_parity_tests()
    {
        int failures = 0;

        const double infinity = std::numeric_limits<double>::infinity();
        const double quietNaN = std::numeric_limits<double>::quiet_NaN();
        const double belowPi = std::nextafter(DirectX::XMD_PI, -infinity);
        const double belowNegativePi = std::nextafter(-DirectX::XMD_PI, -infinity);
        const double wrappedBelowNegativePi = belowNegativePi + DirectX::XMD_2PI;

        const DirectX::XMDVECTOR angleBoundaries =
            DirectX::XMDVectorSet(DirectX::XMD_PI, -DirectX::XMD_PI, belowPi, belowNegativePi);
        const DirectX::XMDVECTOR expectedAngles =
            DirectX::XMDVectorSet(-DirectX::XMD_PI, -DirectX::XMD_PI, belowPi, wrappedBelowNegativePi);
        failures += !check_vector("XMDVectorAddAngles boundaries",
                                  DirectX::XMDVectorAddAngles(DirectX::XMDVectorZero(), angleBoundaries),
                                  expectedAngles, 0.0);
        failures += !check_vector("XMDVectorSubtractAngles boundaries",
                                  DirectX::XMDVectorSubtractAngles(angleBoundaries, DirectX::XMDVectorZero()),
                                  expectedAngles, 0.0);

        const DirectX::XMDVECTOR specialAngles = DirectX::XMDVectorSet(infinity, -infinity, quietNaN, 0.0);
        const DirectX::XMDVECTOR addedSpecialAngles =
            DirectX::XMDVectorAddAngles(specialAngles, DirectX::XMDVectorZero());
        const DirectX::XMDVECTOR subtractedSpecialAngles =
            DirectX::XMDVectorSubtractAngles(specialAngles, DirectX::XMDVectorZero());
        failures += !check_condition(
            "XMDVector angle special values",
            std::isinf(DirectX::XMDVectorGetX(addedSpecialAngles)) &&
                DirectX::XMDVectorGetX(addedSpecialAngles) > 0.0 &&
                std::isinf(DirectX::XMDVectorGetY(addedSpecialAngles)) &&
                DirectX::XMDVectorGetY(addedSpecialAngles) < 0.0 &&
                std::isnan(DirectX::XMDVectorGetZ(addedSpecialAngles)) &&
                std::isinf(DirectX::XMDVectorGetX(subtractedSpecialAngles)) &&
                DirectX::XMDVectorGetX(subtractedSpecialAngles) > 0.0 &&
                std::isinf(DirectX::XMDVectorGetY(subtractedSpecialAngles)) &&
                DirectX::XMDVectorGetY(subtractedSpecialAngles) < 0.0 &&
                std::isnan(DirectX::XMDVectorGetZ(subtractedSpecialAngles)));

        failures += !check_vector(
            "XMDVectorMod ordinary signed cases",
            DirectX::XMDVectorMod(DirectX::XMDVectorSet(5.5, -5.5, 5.5, -5.5),
                                  DirectX::XMDVectorSet(2.0, 2.0, -2.0, -2.0)),
            DirectX::XMDVectorSet(1.5, -1.5, 1.5, -1.5), 0.0);

        failures += !check_condition(
            "XMDVectorMod finite modulo infinity",
            all_nan(DirectX::XMDVectorMod(DirectX::XMDVectorSet(5.5, -5.5, 0.0, -0.0),
                                          DirectX::XMDVectorSet(infinity, -infinity, -infinity, infinity))));

        const double denormalMinimum = std::numeric_limits<double>::denorm_min();
        const DirectX::XMDVECTOR overflowQuotientRemainders = DirectX::XMDVectorMod(
            DirectX::XMDVectorSet(1.0, -1.0, 1.0, -1.0),
            DirectX::XMDVectorSet(denormalMinimum, denormalMinimum, -denormalMinimum, -denormalMinimum));
        failures += !check_condition(
            "XMDVectorMod quotient overflow",
            std::isinf(DirectX::XMDVectorGetX(overflowQuotientRemainders)) &&
                DirectX::XMDVectorGetX(overflowQuotientRemainders) < 0.0 &&
                std::isinf(DirectX::XMDVectorGetY(overflowQuotientRemainders)) &&
                DirectX::XMDVectorGetY(overflowQuotientRemainders) > 0.0 &&
                std::isinf(DirectX::XMDVectorGetZ(overflowQuotientRemainders)) &&
                DirectX::XMDVectorGetZ(overflowQuotientRemainders) < 0.0 &&
                std::isinf(DirectX::XMDVectorGetW(overflowQuotientRemainders)) &&
                DirectX::XMDVectorGetW(overflowQuotientRemainders) > 0.0);

        const DirectX::XMDVECTOR exactRemainders = DirectX::XMDVectorMod(
            DirectX::XMDVectorSet(6.0, -6.0, 0.0, -6.0), DirectX::XMDVectorSet(3.0, -3.0, -3.0, 3.0));
        failures += !check_condition(
            "XMDVectorMod exact multiples",
            is_signed_zero(DirectX::XMDVectorGetX(exactRemainders), false) &&
                is_signed_zero(DirectX::XMDVectorGetY(exactRemainders), false) &&
                is_signed_zero(DirectX::XMDVectorGetZ(exactRemainders), false) &&
                is_signed_zero(DirectX::XMDVectorGetW(exactRemainders), false));

        failures += !check_condition(
            "XMDVectorMod invalid domains",
            all_nan(DirectX::XMDVectorMod(DirectX::XMDVectorSet(infinity, 1.0, quietNaN, 1.0),
                                          DirectX::XMDVectorSet(2.0, 0.0, 2.0, quietNaN))));

        const DirectX::XMDVECTOR orthogonalInput = DirectX::XMDVectorSet(1.0, 2.0, 3.0, 4.0);
        const DirectX::XMDVECTOR orthogonal3 = DirectX::XMDVector3Orthogonal(orthogonalInput);
        const DirectX::XMDVECTOR orthogonal4 = DirectX::XMDVector4Orthogonal(orthogonalInput);
        failures += !check_vector("XMDVector3Orthogonal", orthogonal3,
                                  DirectX::XMDVectorSet(5.0, -1.0, -1.0, -1.0), 0.0);
        failures += !check_vector("XMDVector4Orthogonal", orthogonal4,
                                  DirectX::XMDVectorSet(3.0, 4.0, -1.0, -2.0), 0.0);
        failures += !check_condition(
            "XMDVector orthogonal dot products",
            DirectX::XMDVector4Equal(DirectX::XMDVector3Dot(orthogonalInput, orthogonal3),
                                     DirectX::XMDVectorZero()) &&
                DirectX::XMDVector4Equal(DirectX::XMDVector4Dot(orthogonalInput, orthogonal4),
                                         DirectX::XMDVectorZero()));

        const DirectX::XMDVECTOR rotation = DirectX::XMDQuaternionRotationNormal(
            DirectX::XMDVectorSet(0.0, 0.0, 1.0, 0.0), DirectX::XMD_PIDIV2);
        const DirectX::XMDVECTOR rotated =
            DirectX::XMDVector3Rotate(DirectX::XMDVectorSet(1.0, 0.0, 0.0, 4.0), rotation);
        const DirectX::XMDVECTOR inverseRotated =
            DirectX::XMDVector3InverseRotate(DirectX::XMDVectorSet(0.0, 1.0, 0.0, 4.0), rotation);
        failures += !check_vector("XMDVector3Rotate", rotated, DirectX::XMDVectorSet(0.0, 1.0, 0.0, 0.0),
                                  c_mathTolerance);
        failures += !check_vector("XMDVector3InverseRotate", inverseRotated,
                                  DirectX::XMDVectorSet(1.0, 0.0, 0.0, 0.0), c_mathTolerance);

        const DirectX::XMDVECTOR roundedZeroes =
            DirectX::XMDVectorRound(DirectX::XMDVectorSet(-0.5, -0.25, 0.25, 0.5));
#if defined(_XM_DOUBLE_NO_INTRINSICS_)
        // The scalar path mirrors the float library's scalar round-to-nearest,
        // which returns +0 for negative values that round to zero.
        failures += !check_condition(
            "XMDVectorRound signed zero",
            is_signed_zero(DirectX::XMDVectorGetX(roundedZeroes), false) &&
                is_signed_zero(DirectX::XMDVectorGetY(roundedZeroes), false) &&
                is_signed_zero(DirectX::XMDVectorGetZ(roundedZeroes), false) &&
                is_signed_zero(DirectX::XMDVectorGetW(roundedZeroes), false));
#else
        failures += !check_condition(
            "XMDVectorRound signed zero",
            is_signed_zero(DirectX::XMDVectorGetX(roundedZeroes), true) &&
                is_signed_zero(DirectX::XMDVectorGetY(roundedZeroes), true) &&
                is_signed_zero(DirectX::XMDVectorGetZ(roundedZeroes), false) &&
                is_signed_zero(DirectX::XMDVectorGetW(roundedZeroes), false));
#endif

        return failures;
    }

    int run_comparison_tests()
    {
        using namespace DirectX;
        bool passed = true;
        const XMDVECTOR zero = XMDVectorZero();
        const XMDVECTOR one = XMDVectorReplicate(1.0);
        for (uint32_t pattern = 0; pattern < 16; ++pattern)
        {
            const XMDVECTOR value = XMDVectorSet((pattern & 1) ? 1.0 : 0.0, (pattern & 2) ? 1.0 : 0.0,
                (pattern & 4) ? 1.0 : 0.0, (pattern & 8) ? 1.0 : 0.0);
            const bool equal[] = {
                XMDVector2Equal(value, one),
                XMDVector3Equal(value, one),
                XMDVector4Equal(value, one)
            };
            const bool equalInt[] = {
                XMDVector2EqualInt(value, one),
                XMDVector3EqualInt(value, one),
                XMDVector4EqualInt(value, one)
            };
            const bool notEqual[] = {
                XMDVector2NotEqual(value, zero),
                XMDVector3NotEqual(value, zero),
                XMDVector4NotEqual(value, zero)
            };
            const bool notEqualInt[] = {
                XMDVector2NotEqualInt(value, zero),
                XMDVector3NotEqualInt(value, zero),
                XMDVector4NotEqualInt(value, zero)
            };
            const bool greater[] = {
                XMDVector2Greater(value, zero),
                XMDVector3Greater(value, zero),
                XMDVector4Greater(value, zero)
            };
            const bool greaterEqual[] = {
                XMDVector2GreaterOrEqual(value, one),
                XMDVector3GreaterOrEqual(value, one),
                XMDVector4GreaterOrEqual(value, one)
            };
            const bool less[] = {
                XMDVector2Less(zero, value),
                XMDVector3Less(zero, value),
                XMDVector4Less(zero, value)
            };
            const bool lessEqual[] = {
                XMDVector2LessOrEqual(one, value),
                XMDVector3LessOrEqual(one, value),
                XMDVector4LessOrEqual(one, value)
            };
            const bool near[] = {
                XMDVector2NearEqual(value, one, zero),
                XMDVector3NearEqual(value, one, zero),
                XMDVector4NearEqual(value, one, zero)
            };
            const uint32_t equalR[] = {
                XMDVector2EqualR(value, one),
                XMDVector3EqualR(value, one),
                XMDVector4EqualR(value, one)
            };
            const uint32_t equalIntR[] = {
                XMDVector2EqualIntR(value, one),
                XMDVector3EqualIntR(value, one),
                XMDVector4EqualIntR(value, one)
            };
            const uint32_t greaterR[] = {
                XMDVector2GreaterR(value, zero),
                XMDVector3GreaterR(value, zero),
                XMDVector4GreaterR(value, zero)
            };
            const uint32_t greaterEqualR[] = {
                XMDVector2GreaterOrEqualR(value, one),
                XMDVector3GreaterOrEqualR(value, one),
                XMDVector4GreaterOrEqualR(value, one)
            };
            for (uint32_t dimension = 2; dimension <= 4; ++dimension)
            {
                const uint32_t selected = (1U << dimension) - 1U;
                const bool all = (pattern & selected) == selected;
                const bool any = (pattern & selected) != 0;
                const uint32_t record = all ? XM_CRMASK_CR6TRUE : any ? 0 : XM_CRMASK_CR6FALSE;
                const uint32_t i = dimension - 2;
                passed = passed && equal[i] == all && equalInt[i] == all && notEqual[i] == any &&
                    notEqualInt[i] == any && greater[i] == all && greaterEqual[i] == all && less[i] == all &&
                    lessEqual[i] == all && near[i] == all && equalR[i] == record && equalIntR[i] == record &&
                    greaterR[i] == record && greaterEqualR[i] == record;
            }
            uint32_t record;
            const XMDVECTOR mask = XMDVectorEqualR(&record, value, one);
            passed = passed && record == equalR[2];
            for (uint32_t lane = 0; lane < 4; ++lane)
                passed = passed && XMDVectorGetIntByIndex(mask, lane) == ((pattern & (1U << lane)) ? XMD_SELECT_1 : XMD_SELECT_0);
        }
        int failures = !check_condition("XMDVector2/3/4 comparisons and CR masks (all lane patterns)", passed);
        const double nan = std::numeric_limits<double>::quiet_NaN();
        const XMDVECTOR special = XMDVectorSet(-0.0, 0.0, nan, std::numeric_limits<double>::infinity());
        failures += !check_condition("XMDVector comparisons ignore unused lanes and handle NaN",
            XMDVector2Equal(special, zero) && !XMDVector2EqualInt(special, zero) &&
            !XMDVector2IsNaN(special) && XMDVector3IsNaN(special) && !XMDVector3IsInfinite(special) &&
            XMDVector4IsInfinite(special) && XMDVector3NotEqual(special, zero) && !XMDVector3Equal(special, special));
        return failures;
    }

    int run_matrix_operation_tests()
    {
        using namespace DirectX;
        bool multiplyPassed = true, transposePassed = true, determinantPassed = true, inversePassed = true;
        uint32_t state = 0x12345678;
        for (unsigned iteration = 0; iteration < 64; ++iteration)
        {
            XMDOUBLE4X4 a, b;
            double augmented[4][8] = {};
            for (size_t row = 0; row < 4; ++row)
            {
                for (size_t column = 0; column < 4; ++column)
                {
                    state = state * 1664525U + 1013904223U;
                    a.m[row][column] = static_cast<double>((state >> 8) & 65535U) / 65535.0 - 0.5;
                    state = state * 1664525U + 1013904223U;
                    b.m[row][column] = static_cast<double>((state >> 8) & 65535U) / 32767.0 - 1.0;
                    if (row == column)
                        a.m[row][column] += 4.0;
                    augmented[row][column] = a.m[row][column];
                }
                augmented[row][row + 4] = 1.0;
            }
            // Independent Gaussian elimination reference. These matrices are
            // strictly diagonally dominant, so no zero pivot is possible.
            double determinant = 1.0;
            for (size_t pivot = 0; pivot < 4; ++pivot)
            {
                const double diagonal = augmented[pivot][pivot];
                determinant *= diagonal;
                for (size_t column = 0; column < 8; ++column)
                    augmented[pivot][column] /= diagonal;
                for (size_t row = 0; row < 4; ++row)
                {
                    if (row == pivot)
                        continue;
                    const double factor = augmented[row][pivot];
                    for (size_t column = 0; column < 8; ++column)
                        augmented[row][column] -= factor * augmented[pivot][column];
                }
            }
            const XMDMATRIX ma = XMDLoadDouble4x4(&a), mb = XMDLoadDouble4x4(&b);
            XMDOUBLE4X4 product, transposed, inverse;
            XMDStoreDouble4x4(&product, XMDMatrixMultiply(ma, mb));
            XMDStoreDouble4x4(&transposed, XMDMatrixMultiplyTranspose(ma, mb));
            XMDVECTOR inverseDeterminant;
            XMDStoreDouble4x4(&inverse, XMDMatrixInverse(&inverseDeterminant, ma));
            determinantPassed = determinantPassed && near_equal(XMDVectorGetX(XMDMatrixDeterminant(ma)), determinant, 1.0e-14);
            for (size_t row = 0; row < 4; ++row)
            {
                determinantPassed = determinantPassed && near_equal(XMDVectorGetByIndex(inverseDeterminant, row), determinant, 1.0e-14);
                for (size_t column = 0; column < 4; ++column)
                {
                    double expected = 0.0;
                    for (size_t k = 0; k < 4; ++k)
                        expected += a.m[row][k] * b.m[k][column];
                    multiplyPassed = multiplyPassed && near_equal(product.m[row][column], expected, 1.0e-14);
                    transposePassed = transposePassed && near_equal(transposed.m[column][row], expected, 1.0e-14);
                    inversePassed = inversePassed && near_equal(inverse.m[row][column], augmented[row][column + 4], 1.0e-14);
                }
            }
        }
        int failures = !check_condition("XMDMatrixMultiply scalar reference", multiplyPassed);
        failures += !check_condition("XMDMatrixMultiplyTranspose scalar reference", transposePassed);
        failures += !check_condition("XMDMatrixDeterminant elimination reference", determinantPassed);
        failures += !check_condition("XMDMatrixInverse elimination reference", inversePassed);
        XMDVECTOR determinant;
        const XMDMATRIX singularInverse = XMDMatrixInverse(&determinant, XMDMatrixScaling(1.0, 0.0, 2.0));
        failures += !check_condition("XMDMatrixInverse singular matrix",
            XMDVectorGetX(determinant) == 0.0 && (XMDMatrixIsNaN(singularInverse) || XMDMatrixIsInfinite(singularInverse)));

        const double scaleCases[][3] = { {0.0, 0.0, 0.0}, {0.0, 2.0, 3.0}, {0.0, 0.0, 3.0},
            {-2.0, 3.0, 4.0}, {1.0e-250, 2.0, 1.0e250} };
        const XMDMATRIX rotation = XMDMatrixRotationRollPitchYaw(0.25, -0.5, 0.75);
        for (const auto& scale : scaleCases)
        {
            const XMDMATRIX matrix = XMDMatrixMultiply(XMDMatrixScaling(scale[0], scale[1], scale[2]), rotation);
            XMDVECTOR s, q, t;
            bool passed = XMDMatrixDecompose(&s, &q, &t, matrix);
            if (passed)
            {
                const XMDMATRIX rebuilt = XMDMatrixMultiply(XMDMatrixScalingFromVector(s), XMDMatrixRotationQuaternion(q));
                for (size_t row = 0; row < 3; ++row)
                    for (size_t column = 0; column < 3; ++column)
                        passed = passed && std::fabs(XMDVectorGetByIndex(rebuilt.r[row], column) -
                            XMDVectorGetByIndex(matrix.r[row], column)) <= std::fabs(scale[row]) * 1.0e-14;
            }
            failures += !check_condition("XMDMatrixDecompose zero, reflected, and nonuniform scales", passed);
        }
        const double invalid[] = { std::numeric_limits<double>::infinity(), std::numeric_limits<double>::quiet_NaN() };
        for (double value : invalid)
        {
            XMDVECTOR s, q, t;
            failures += !check_condition("XMDMatrixDecompose rejects non-finite basis",
                !XMDMatrixDecompose(&s, &q, &t, XMDMatrixScaling(value, 1.0, 1.0)));
        }
        return failures;
    }

    int run_projection_tests()
    {
        using namespace DirectX;
        bool passed = true;
        for (unsigned reverse = 0; reverse < 2; ++reverse)
        {
            const double nearZ = reverse ? 1000.0 : 0.25;
            const double farZ = reverse ? 0.25 : 1000.0;
            const XMDMATRIX projections[] = {
                XMDMatrixPerspectiveLH(4.0, 2.0, nearZ, farZ), XMDMatrixPerspectiveRH(4.0, 2.0, nearZ, farZ),
                XMDMatrixPerspectiveFovLH(XMD_PIDIV2, 2.0, nearZ, farZ), XMDMatrixPerspectiveFovRH(XMD_PIDIV2, 2.0, nearZ, farZ),
                XMDMatrixPerspectiveOffCenterLH(-1.0, 3.0, -2.0, 1.0, nearZ, farZ),
                XMDMatrixPerspectiveOffCenterRH(-1.0, 3.0, -2.0, 1.0, nearZ, farZ),
                XMDMatrixOrthographicLH(4.0, 2.0, nearZ, farZ), XMDMatrixOrthographicRH(4.0, 2.0, nearZ, farZ),
                XMDMatrixOrthographicOffCenterLH(-1.0, 3.0, -2.0, 1.0, nearZ, farZ),
                XMDMatrixOrthographicOffCenterRH(-1.0, 3.0, -2.0, 1.0, nearZ, farZ)
            };
            for (size_t i = 0; i < 10; ++i)
            {
                const double direction = (i & 1) ? -1.0 : 1.0;
                const bool offCenter = i == 4 || i == 5 || i >= 8;
                const double centerX = offCenter ? 1.0 : 0.0, centerY = offCenter ? -0.5 : 0.0;
                const double halfWidth = (i == 2 || i == 3) ? 2.0 * nearZ : 2.0;
                const double halfHeight = (i == 2 || i == 3) ? nearZ : offCenter ? 1.5 : 1.0;
                const double farScale = i < 6 ? farZ / nearZ : 1.0;
                size_t lane = 0;
                passed = passed && vectors_near(XMDVector3TransformCoord(
                    XMDVectorSet(centerX - halfWidth, centerY - halfHeight, direction * nearZ, 1.0), projections[i]),
                    XMDVectorSet(-1.0, -1.0, 0.0, 1.0), 1.0e-13, &lane);
                passed = passed && vectors_near(XMDVector3TransformCoord(
                    XMDVectorSet((centerX + halfWidth) * farScale, (centerY + halfHeight) * farScale, direction * farZ, 1.0), projections[i]),
                    XMDVectorSet(1.0, 1.0, 1.0, 1.0), 1.0e-13, &lane);
            }
        }
        int failures = !check_condition("XMDMatrix projections LH/RH and normal/reverse depth", passed);
        const XMDMATRIX projection = XMDMatrixPerspectiveFovLH(XMD_PIDIV2, 2.0, 0.25, 1000.0);
        const XMDMATRIX identity = XMDMatrixIdentity();
        const XMDVECTOR projected = XMDVector3Project(XMDVectorSet(0.0, 0.0, 0.25, 1.0),
            10.0, 20.0, 800.0, 400.0, 0.0, 1.0, projection, identity, identity);
        failures += !check_vector("XMDVector3Project viewport", projected, XMDVectorSet(410.0, 220.0, 0.0, 0.0), c_mathTolerance);
        failures += !check_vector("XMDVector3Unproject viewport",
            XMDVector3Unproject(XMDVectorSet(410.0, 220.0, 0.0, 1.0), 10.0, 20.0, 800.0, 400.0,
                0.0, 1.0, projection, identity, identity), XMDVectorSet(0.0, 0.0, 0.25, 1.0), c_mathTolerance);
        return failures;
    }

    int run_plane_color_tests()
    {
        using namespace DirectX;
        int failures = 0;
        const XMDVECTOR plane = XMDVectorSet(0.0, 1.0, 0.0, -3.0);
        failures += !check_vector("XMDPlaneFromPointNormal", XMDPlaneFromPointNormal(
            XMDVectorSet(1.0, 3.0, 2.0, 1.0), XMDVectorSet(0.0, 1.0, 0.0, 0.0)), plane, c_mathTolerance);
        failures += !check_vector("XMDPlaneFromPoints", XMDPlaneFromPoints(XMDVectorSet(0.0, 3.0, 0.0, 1.0),
            XMDVectorSet(0.0, 3.0, 1.0, 1.0), XMDVectorSet(1.0, 3.0, 0.0, 1.0)), plane, c_mathTolerance);
        failures += !check_vector("XMDPlaneNormalize", XMDPlaneNormalize(XMDVectorSet(0.0, 2.0, 0.0, -6.0)), plane, c_mathTolerance);
        const XMDVECTOR point = XMDVectorSet(1.0, 5.0, 2.0, 7.0);
        failures += !check_vector("XMDPlaneDot", XMDPlaneDot(plane, point), XMDVectorReplicate(-16.0), c_mathTolerance);
        failures += !check_vector("XMDPlaneDotCoord", XMDPlaneDotCoord(plane, point), XMDVectorReplicate(2.0), c_mathTolerance);
        failures += !check_vector("XMDPlaneDotNormal", XMDPlaneDotNormal(plane, point), XMDVectorReplicate(5.0), c_mathTolerance);
        failures += !check_vector("XMDPlaneIntersectLine", XMDPlaneIntersectLine(plane,
            XMDVectorSet(1.0, 0.0, 2.0, 0.0), XMDVectorSet(1.0, 6.0, 2.0, 0.0)), XMDVectorSet(1.0, 3.0, 2.0, 0.0), c_mathTolerance);
        const XMDMATRIX inverseTranspose = XMDMatrixTranspose(XMDMatrixInverse(nullptr, XMDMatrixTranslation(2.0, 4.0, 6.0)));
        failures += !check_vector("XMDPlaneTransform inverse transpose", XMDPlaneTransform(plane, inverseTranspose),
            XMDVectorSet(0.0, 1.0, 0.0, -7.0), c_mathTolerance);
        const double colors[][3] = { {1.0, 0.0, 0.0}, {1.0, 1.0, 0.0}, {0.0, 1.0, 0.0},
            {0.0, 1.0, 1.0}, {0.0, 0.0, 1.0}, {1.0, 0.0, 1.0} };
        for (size_t i = 0; i < 6; ++i)
        {
            const XMDVECTOR rgb = XMDVectorSet(colors[i][0], colors[i][1], colors[i][2], -0.375);
            const XMDVECTOR hsl = XMDVectorSet(static_cast<double>(i) / 6.0, 1.0, 0.5, -0.375);
            const XMDVECTOR hsv = XMDVectorSet(static_cast<double>(i) / 6.0, 1.0, 1.0, -0.375);
            failures += !check_vector("XMDColorRGBToHSL", XMDColorRGBToHSL(rgb), hsl, c_mathTolerance);
            failures += !check_vector("XMDColorHSLToRGB", XMDColorHSLToRGB(hsl), rgb, c_mathTolerance);
            failures += !check_vector("XMDColorRGBToHSV", XMDColorRGBToHSV(rgb), hsv, c_mathTolerance);
            failures += !check_vector("XMDColorHSVToRGB", XMDColorHSVToRGB(hsv), rgb, c_mathTolerance);
        }
        failures += !check_vector("XMDColorRGBToSRGB transfer and alpha", XMDColorRGBToSRGB(XMDVectorSet(0.0031308, 0.5, 1.0, -2.0)),
            XMDVectorSet(0.04044990748269014, 0.7353569830524495, 1.0, -2.0), c_mathTolerance);
        failures += !check_vector("XMDColorSRGBToRGB transfer and alpha", XMDColorSRGBToRGB(XMDVectorSet(0.04045, 0.5, 1.0, -2.0)),
            XMDVectorSet(0.0031308049535603713, 0.21404114048223255, 1.0, -2.0), c_mathTolerance);
        return failures;
    }

    bool same_number(double actual, double expected) noexcept
    {
        if (std::isnan(expected))
            return std::isnan(actual);
        if (std::isinf(expected))
            return actual == expected;
        return near_equal(actual, expected, c_mathTolerance);
    }

    int run_color_transfer_tests()
    {
        using namespace DirectX;
        const double infinity = std::numeric_limits<double>::infinity();
        const double values[] = { -infinity, -0.2, -0.0, 0.0, 0.001,
            std::nextafter(0.0031308, 0.0), 0.0031308, std::nextafter(0.0031308, 1.0),
            std::nextafter(0.04045, 0.0), 0.04045, std::nextafter(0.04045, 1.0),
            0.5, 1.0, 2.0, infinity, std::numeric_limits<double>::quiet_NaN() };
        const uint64_t alphaBits[] = { 0x8000000000000000ULL, 0xBFE8000000000000ULL,
            0x7FF0000000000000ULL, 0x7FF8123456789ABCULL };
        const long double toXYZ[3][3] = { { 0.4124L, 0.3576L, 0.1805L },
            { 0.2126L, 0.7152L, 0.0722L }, { 0.0193L, 0.1192L, 0.9505L } };
        const long double fromXYZ[3][3] = { { 3.2406L, -1.5372L, -0.4986L },
            { -0.9689L, 1.8758L, 0.0415L }, { 0.0557L, -0.2040L, 1.0570L } };
        bool passed = true;
        size_t index = 0;
        for (double r : values)
        {
            for (double g : values)
            {
                for (double b : values)
                {
                    const uint64_t alpha = alphaBits[index++ % 4];
                    const XMDVECTOR input = XMDVectorSetIntW(XMDVectorSet(r, g, b, 0.0), alpha);
                    const XMDVECTOR encoded = XMDColorRGBToSRGB(input);
                    const XMDVECTOR decoded = XMDColorSRGBToRGB(input);
                    const XMDVECTOR xyz = XMDColorSRGBToXYZ(input);
                    const XMDVECTOR srgb = XMDColorXYZToSRGB(input);
                    const long double channels[] = { r, g, b };
                    long double linear[3];
                    for (size_t lane = 0; lane < 3; ++lane)
                    {
                        long double v = channels[lane] < 0.0L ? 0.0L :
                            channels[lane] > 1.0L ? 1.0L : channels[lane];
#if defined(_XM_DOUBLE_AVX_INTRINSICS_)
                        // Match the float SSE saturate contract: max(NaN, 0) is 0.
                        if (std::isnan(v)) v = 0.0L;
#endif
                        const double expectedEncoded = static_cast<double>(v < 0.0031308 ?
                            v * 12.92L : 1.055L * std::pow(v, 1.0L / 2.4L) - 0.055L);
                        const double expectedDecoded = static_cast<double>(v > 0.04045 ?
                            std::pow((v + 0.055L) / 1.055L, 2.4L) : v / 12.92L);
                        passed = passed && same_number(XMDVectorGetByIndex(encoded, lane), expectedEncoded) &&
                            same_number(XMDVectorGetByIndex(decoded, lane), expectedDecoded);
                        linear[lane] = channels[lane] > 0.04045 ?
                            std::pow((channels[lane] + 0.055L) / 1.055L, 2.4L) : channels[lane] / 12.92L;
                    }
                    for (size_t lane = 0; lane < 3; ++lane)
                    {
                        long double expectedXYZ = 0.0L, rgb = 0.0L;
                        for (size_t channel = 0; channel < 3; ++channel)
                        {
                            expectedXYZ += linear[channel] * toXYZ[lane][channel];
                            rgb += channels[channel] * fromXYZ[lane][channel];
                        }
                        const double expectedSRGB = static_cast<double>(rgb > 0.0031308 ?
                            1.055L * std::pow(rgb, 1.0L / 2.4L) - 0.055L : rgb * 12.92L);
                        passed = passed && same_number(XMDVectorGetByIndex(xyz, lane), static_cast<double>(expectedXYZ)) &&
                            same_number(XMDVectorGetByIndex(srgb, lane), expectedSRGB);
                    }
                    passed = passed && XMDVectorGetIntW(encoded) == alpha && XMDVectorGetIntW(decoded) == alpha &&
                        XMDVectorGetIntW(xyz) == alpha && XMDVectorGetIntW(srgb) == alpha;
                    if (!passed)
                    {
                        std::printf("Color transfer mismatch at (%.17g, %.17g, %.17g)\n", r, g, b);
                        return 1;
                    }
                }
            }
        }
        return !check_condition("Color transfers: thresholds, mixed lanes, saturation, non-finite values and alpha bits", passed);
    }

    template<typename T> struct PaddedDouble
    {
        double before;
        T value;
        double after;
    };

    template<typename T> void reset_stream(PaddedDouble<T> (&stream)[6])
    {
        const double marker[] = { -9876.5, -9876.5, -9876.5, -9876.5 };
        for (auto& element : stream)
        {
            element.before = element.after = marker[0];
            element.value = T(marker);
        }
    }

    template<typename T> bool check_stream(const PaddedDouble<T> (&stream)[6],
        const DirectX::XMDOUBLE4 (&expected)[6], size_t count)
    {
        for (size_t i = 0; i < 6; ++i)
        {
            if (stream[i].before != -9876.5 || stream[i].after != -9876.5)
                return false;
            double actual[4], reference[4];
            std::memcpy(actual, &stream[i].value, sizeof(T));
            std::memcpy(reference, &expected[i], sizeof(reference));
            for (size_t lane = 0; lane < sizeof(T) / sizeof(double); ++lane)
                if (!near_equal(actual[lane], i < count ? reference[lane] : -9876.5, 1.0e-14))
                    return false;
        }
        return true;
    }

    DirectX::XMDOUBLE4 stream_reference(double x, double y, double z, double w)
    {
        return DirectX::XMDOUBLE4(2.0 * x - y + 4.0 * z + 10.0 * w,
            x + 3.0 * y - 2.0 * z - 20.0 * w, -x + 0.5 * y + 2.0 * z + 30.0 * w, w);
    }

    int run_strided_stream_tests()
    {
        using namespace DirectX;
        int failures = 0;
        const XMDMATRIX matrix = XMDMatrixSet(2.0, 1.0, -1.0, 0.0, -1.0, 3.0, 0.5, 0.0,
            4.0, -2.0, 2.0, 0.0, 10.0, -20.0, 30.0, 1.0);
        // Values start eight bytes past an aligned address; input and output
        // strides differ and neither the padding nor unused entries may change.
        alignas(32) PaddedDouble<XMDOUBLE2> input2[6], output2[6];
        alignas(32) PaddedDouble<XMDOUBLE3> input3[6], output3[6];
        alignas(32) PaddedDouble<XMDOUBLE4> input4[6], output4[6];
        XMDOUBLE4 expected2[6], expected3[6], expected4[6], normal2[6], normal3[6];
        reset_stream(input2);
        reset_stream(input3);
        reset_stream(input4);
        for (size_t i = 0; i < 6; ++i)
        {
            const double x = static_cast<double>(i) + 1.0, y = -2.0 * x, z = 0.5 * x, w = -0.5;
            input2[i].value = XMDOUBLE2(x, y);
            input3[i].value = XMDOUBLE3(x, y, z);
            input4[i].value = XMDOUBLE4(x, y, z, w);
            expected2[i] = stream_reference(x, y, 0.0, 1.0);
            expected3[i] = stream_reference(x, y, z, 1.0);
            expected4[i] = stream_reference(x, y, z, w);
            normal2[i] = stream_reference(x, y, 0.0, 0.0);
            normal3[i] = stream_reference(x, y, z, 0.0);
        }
        const size_t counts[] = { 0, 1, 2, 3, 5 };
        for (size_t count : counts)
        {
            reset_stream(output4);
            auto result4 = XMDVector2TransformStream(&output4[0].value, sizeof(output4[0]),
                &input2[0].value, sizeof(input2[0]), count, matrix);
            failures += !check_condition("XMDVector2TransformStream strides/counts",
                result4 == &output4[0].value && check_stream(output4, expected2, count));
            reset_stream(output2);
            auto result2 = XMDVector2TransformCoordStream(&output2[0].value, sizeof(output2[0]),
                &input2[0].value, sizeof(input2[0]), count, matrix);
            failures += !check_condition("XMDVector2TransformCoordStream strides/counts",
                result2 == &output2[0].value && check_stream(output2, expected2, count));
            reset_stream(output2);
            result2 = XMDVector2TransformNormalStream(&output2[0].value, sizeof(output2[0]),
                &input2[0].value, sizeof(input2[0]), count, matrix);
            failures += !check_condition("XMDVector2TransformNormalStream strides/counts",
                result2 == &output2[0].value && check_stream(output2, normal2, count));
            reset_stream(output4);
            result4 = XMDVector3TransformStream(&output4[0].value, sizeof(output4[0]),
                &input3[0].value, sizeof(input3[0]), count, matrix);
            failures += !check_condition("XMDVector3TransformStream strides/counts",
                result4 == &output4[0].value && check_stream(output4, expected3, count));
            reset_stream(output3);
            auto result3 = XMDVector3TransformCoordStream(&output3[0].value, sizeof(output3[0]),
                &input3[0].value, sizeof(input3[0]), count, matrix);
            failures += !check_condition("XMDVector3TransformCoordStream strides/counts",
                result3 == &output3[0].value && check_stream(output3, expected3, count));
            reset_stream(output3);
            result3 = XMDVector3TransformNormalStream(&output3[0].value, sizeof(output3[0]),
                &input3[0].value, sizeof(input3[0]), count, matrix);
            failures += !check_condition("XMDVector3TransformNormalStream strides/counts",
                result3 == &output3[0].value && check_stream(output3, normal3, count));
            reset_stream(output4);
            result4 = XMDVector4TransformStream(&output4[0].value, sizeof(output4[0]),
                &input4[0].value, sizeof(input4[0]), count, matrix);
            failures += !check_condition("XMDVector4TransformStream strides/counts",
                result4 == &output4[0].value && check_stream(output4, expected4, count));
            reset_stream(output4);
            result4 = XMDPlaneTransformStream(&output4[0].value, sizeof(output4[0]),
                &input4[0].value, sizeof(input4[0]), count, matrix);
            failures += !check_condition("XMDPlaneTransformStream strides/counts",
                result4 == &output4[0].value && check_stream(output4, expected4, count));
        }
        return failures;
    }

    int run_transform_stream_tests()
    {
        int failures = 0;

        const DirectX::XMDMATRIX transform = DirectX::XMDMatrixSet(
            0.5, -1.25, 2.0, 0.125, 1.5, 0.75, -0.5, 0.25, -2.25, 1.0, 0.625, -0.125, 4.0, -3.0, 2.5, 1.0);
        const size_t count = 5;

        DirectX::XMDOUBLE2 input2[count];
        DirectX::XMDOUBLE3 input3[count];
        DirectX::XMDOUBLE4 input4[count];
        for (size_t index = 0; index < count; ++index)
        {
            const double base = 1.0 + static_cast<double>(index);
            input2[index] = DirectX::XMDOUBLE2(base, -base * 0.5);
            input3[index] = DirectX::XMDOUBLE3(base, -base * 0.5, base * 0.25);
            input4[index] = DirectX::XMDOUBLE4(base, -base * 0.5, base * 0.25, base * 0.75);
        }

        DirectX::XMDOUBLE4 output4[count];
        DirectX::XMDVector2TransformStream(output4, sizeof(DirectX::XMDOUBLE4), input2,
                                           sizeof(DirectX::XMDOUBLE2), count, transform);
        bool streamPassed = true;
        for (size_t index = 0; index < count; ++index)
        {
            streamPassed = streamPassed &&
                           DirectX::XMDVector4Equal(DirectX::XMDLoadDouble4(&output4[index]),
                                                    DirectX::XMDVector2Transform(
                                                        DirectX::XMDLoadDouble2(&input2[index]), transform));
        }
        failures += !check_condition("XMDVector2TransformStream packed", streamPassed);

        DirectX::XMDOUBLE2 output2[count];
        DirectX::XMDVector2TransformCoordStream(output2, sizeof(DirectX::XMDOUBLE2), input2,
                                                sizeof(DirectX::XMDOUBLE2), count, transform);
        streamPassed = true;
        for (size_t index = 0; index < count; ++index)
        {
            DirectX::XMDOUBLE2 expected;
            DirectX::XMDStoreDouble2(&expected, DirectX::XMDVector2TransformCoord(
                                                    DirectX::XMDLoadDouble2(&input2[index]), transform));
            streamPassed = streamPassed && output2[index].x == expected.x && output2[index].y == expected.y;
        }
        failures += !check_condition("XMDVector2TransformCoordStream packed", streamPassed);

        DirectX::XMDVector2TransformNormalStream(output2, sizeof(DirectX::XMDOUBLE2), input2,
                                                 sizeof(DirectX::XMDOUBLE2), count, transform);
        streamPassed = true;
        for (size_t index = 0; index < count; ++index)
        {
            DirectX::XMDOUBLE2 expected;
            DirectX::XMDStoreDouble2(&expected, DirectX::XMDVector2TransformNormal(
                                                    DirectX::XMDLoadDouble2(&input2[index]), transform));
            streamPassed = streamPassed && output2[index].x == expected.x && output2[index].y == expected.y;
        }
        failures += !check_condition("XMDVector2TransformNormalStream packed", streamPassed);

        DirectX::XMDVector3TransformStream(output4, sizeof(DirectX::XMDOUBLE4), input3,
                                           sizeof(DirectX::XMDOUBLE3), count, transform);
        streamPassed = true;
        for (size_t index = 0; index < count; ++index)
        {
            streamPassed = streamPassed &&
                           DirectX::XMDVector4Equal(DirectX::XMDLoadDouble4(&output4[index]),
                                                    DirectX::XMDVector3Transform(
                                                        DirectX::XMDLoadDouble3(&input3[index]), transform));
        }
        failures += !check_condition("XMDVector3TransformStream packed", streamPassed);

        DirectX::XMDOUBLE3 output3[count];
        DirectX::XMDVector3TransformCoordStream(output3, sizeof(DirectX::XMDOUBLE3), input3,
                                                sizeof(DirectX::XMDOUBLE3), count, transform);
        streamPassed = true;
        for (size_t index = 0; index < count; ++index)
        {
            DirectX::XMDOUBLE3 expected;
            DirectX::XMDStoreDouble3(&expected, DirectX::XMDVector3TransformCoord(
                                                    DirectX::XMDLoadDouble3(&input3[index]), transform));
            streamPassed = streamPassed && output3[index].x == expected.x && output3[index].y == expected.y &&
                           output3[index].z == expected.z;
        }
        failures += !check_condition("XMDVector3TransformCoordStream packed", streamPassed);

        DirectX::XMDVector3TransformNormalStream(output3, sizeof(DirectX::XMDOUBLE3), input3,
                                                 sizeof(DirectX::XMDOUBLE3), count, transform);
        streamPassed = true;
        for (size_t index = 0; index < count; ++index)
        {
            DirectX::XMDOUBLE3 expected;
            DirectX::XMDStoreDouble3(&expected, DirectX::XMDVector3TransformNormal(
                                                    DirectX::XMDLoadDouble3(&input3[index]), transform));
            streamPassed = streamPassed && output3[index].x == expected.x && output3[index].y == expected.y &&
                           output3[index].z == expected.z;
        }
        failures += !check_condition("XMDVector3TransformNormalStream packed", streamPassed);

        DirectX::XMDVector4TransformStream(output4, sizeof(DirectX::XMDOUBLE4), input4,
                                           sizeof(DirectX::XMDOUBLE4), count, transform);
        streamPassed = true;
        for (size_t index = 0; index < count; ++index)
        {
            streamPassed = streamPassed &&
                           DirectX::XMDVector4Equal(DirectX::XMDLoadDouble4(&output4[index]),
                                                    DirectX::XMDVector4Transform(
                                                        DirectX::XMDLoadDouble4(&input4[index]), transform));
        }
        failures += !check_condition("XMDVector4TransformStream packed", streamPassed);

        return failures;
    }

    int run_packed_xyz_tail_tests()
    {
        using namespace DirectX;
        const XMDMATRIX matrix = XMDMatrixSet(2.0, 1.0, -1.0, 0.0, -1.0, 3.0, 0.5, 0.0,
            4.0, -2.0, 2.0, 0.0, 10.0, -20.0, 30.0, 1.0);
        // Offset the packed records by eight bytes to exercise unaligned loads
        // and stores, all four AVX tail sizes, and multiple complete batches.
        alignas(32) struct { double guard; XMDOUBLE3 values[18]; } input, output3;
        alignas(32) struct { double guard; XMDOUBLE4 values[18]; } output4;
        const double marker = -9876.5;
        input.guard = marker;
        for (size_t i = 0; i < 18; ++i)
        {
            const double index = static_cast<double>(i);
            input.values[i] = XMDOUBLE3(1.0 + index, 0.25 - 2.0 * index, 3.0 + 0.5 * index);
        }
        bool passed = true;
        for (size_t count = 0; count <= 17; ++count)
        {
            output4.guard = marker;
            for (auto& value : output4.values)
                value = XMDOUBLE4(marker, marker, marker, marker);
            XMDVector3TransformStream(output4.values, sizeof(XMDOUBLE4), input.values,
                sizeof(XMDOUBLE3), count, matrix);
            for (size_t i = 0; i < 18; ++i)
            {
                const XMDOUBLE3& v = input.values[i];
                const XMDOUBLE4 expected = i < count ? stream_reference(v.x, v.y, v.z, 1.0) :
                    XMDOUBLE4(marker, marker, marker, marker);
                passed = passed && XMDVector4Equal(XMDLoadDouble4(&output4.values[i]), XMDLoadDouble4(&expected));
            }
            for (int normal = 0; normal < 2; ++normal)
            {
                output3.guard = marker;
                for (auto& value : output3.values)
                    value = XMDOUBLE3(marker, marker, marker);
                if (normal)
                    XMDVector3TransformNormalStream(output3.values, sizeof(XMDOUBLE3), input.values,
                        sizeof(XMDOUBLE3), count, matrix);
                else
                    XMDVector3TransformCoordStream(output3.values, sizeof(XMDOUBLE3), input.values,
                        sizeof(XMDOUBLE3), count, matrix);
                for (size_t i = 0; i < 18; ++i)
                {
                    const XMDOUBLE3& v = input.values[i];
                    const XMDOUBLE4 expected = i < count ? stream_reference(v.x, v.y, v.z, normal ? 0.0 : 1.0) :
                        XMDOUBLE4(marker, marker, marker, marker);
                    passed = passed && XMDVector3Equal(XMDLoadDouble3(&output3.values[i]), XMDLoadDouble4(&expected));
                }
                passed = passed && output3.guard == marker;
            }
            passed = passed && input.guard == marker && output4.guard == marker;
        }
        return !check_condition("Packed xyz streams: unaligned batches, tails and guards", passed);
    }

    int run_double_precision_regression_tests()
    {
        int failures = 0;

        // Exercise indexed insertions as a recurrence, preserving every other lane.
        bool indexedPassed = true;
        DirectX::XMDVECTOR indexed = DirectX::XMDVectorZero();
        double expectedLanes[4] = {};
        uint64_t expectedBits[4] = {};
        DirectX::XMDVECTOR integerIndexed = DirectX::XMDVectorZero();
        for (size_t iteration = 0; iteration < 32; ++iteration)
        {
            for (size_t lane = 0; lane < 4; ++lane)
            {
                const double value = static_cast<double>(iteration * 4 + lane) - 64.5;
                expectedLanes[lane] = value;
                indexed = DirectX::XMDVectorSetByIndex(indexed, value, lane);
                // Include infinities and NaN payloads as raw bits.
                expectedBits[lane] = 0xFFF0000000000000ULL | (iteration * 4 + lane);
                integerIndexed = DirectX::XMDVectorSetIntByIndex(integerIndexed, expectedBits[lane], lane);
                for (size_t check = 0; check < 4; ++check)
                {
                    indexedPassed = indexedPassed && DirectX::XMDVectorGetByIndex(indexed, check) == expectedLanes[check];
                    indexedPassed = indexedPassed && DirectX::XMDVectorGetIntByIndex(integerIndexed, check) == expectedBits[check];
                }
            }
        }
        failures += !check_condition("XMDVectorSetByIndex/SetIntByIndex repeated insertions", indexedPassed);

        bool scaledConversionsPassed = true;
        const int64_t signedValues[4] = { -12345678901234567LL, -17, 31, 12345678901234567LL };
        const uint64_t unsignedValues[4] = { 0, 17, 0x8000000000000000ULL, 0xFFFFFFFFFFFFFFFFULL };
        const DirectX::XMDVECTOR signedVector = DirectX::XMDVectorSetInt(
            static_cast<uint64_t>(signedValues[0]), static_cast<uint64_t>(signedValues[1]),
            static_cast<uint64_t>(signedValues[2]), static_cast<uint64_t>(signedValues[3]));
        const DirectX::XMDVECTOR unsignedVector = DirectX::XMDLoadLongLong4(unsignedValues);
        for (uint32_t exponent = 0; exponent < 64; ++exponent)
        {
            const DirectX::XMDVECTOR convertedSigned = DirectX::XMDConvertVectorIntToDouble(signedVector, exponent);
            const DirectX::XMDVECTOR convertedUnsigned = DirectX::XMDConvertVectorUIntToDouble(unsignedVector, exponent);
            for (size_t lane = 0; lane < 4; ++lane)
            {
                scaledConversionsPassed = scaledConversionsPassed &&
                    DirectX::XMDVectorGetByIndex(convertedSigned, lane) ==
                        std::ldexp(static_cast<double>(signedValues[lane]), -static_cast<int>(exponent));
                scaledConversionsPassed = scaledConversionsPassed &&
                    DirectX::XMDVectorGetByIndex(convertedUnsigned, lane) ==
                        std::ldexp(static_cast<double>(unsignedValues[lane]), -static_cast<int>(exponent));
            }
            const double scale = std::ldexp(1.0, -static_cast<int>(exponent));
            const DirectX::XMDVECTOR values = DirectX::XMDVectorSet(-3.75 * scale, 1.25 * scale, 17.5 * scale, 0.0);
            const DirectX::XMDVECTOR signedResult = DirectX::XMDConvertVectorDoubleToInt(values, exponent);
            const DirectX::XMDVECTOR unsignedResult = DirectX::XMDConvertVectorDoubleToUInt(values, exponent);
            scaledConversionsPassed = scaledConversionsPassed &&
                DirectX::XMDVector4EqualInt(signedResult, DirectX::XMDVectorSetInt(static_cast<uint64_t>(-3LL), 1, 17, 0)) &&
                DirectX::XMDVector4EqualInt(unsignedResult, DirectX::XMDVectorSetInt(0, 1, 17, 0));
        }
        failures += !check_condition("XMDConvertVector scaled conversions all exponents", scaledConversionsPassed);

        bool slerpPassed = true;
        const DirectX::XMDVECTOR rotations[] = {
            DirectX::XMDQuaternionIdentity(),
            DirectX::XMDQuaternionRotationRollPitchYaw(0.3, -0.4, 0.5),
            DirectX::XMDQuaternionRotationRollPitchYaw(-1.7, 0.6, -0.2),
            DirectX::XMDVectorSet(1.0, 0.0, 0.0, 0.0),
            DirectX::XMDVectorSet(0.0, 0.0, 0.0, -1.0),
            DirectX::XMDQuaternionRotationRollPitchYaw(1e-7, -2e-7, 3e-7)
        };
        const double interpolationParameters[] = { -1.0, 0.0, 0.2, 0.5, 1.0, 2.0 };
        for (const auto& first : rotations)
        {
            for (const auto& second : rotations)
            {
                long double dot = 0.0L;
                for (size_t lane = 0; lane < 4; ++lane)
                    dot += static_cast<long double>(DirectX::XMDVectorGetByIndex(first, lane)) *
                        static_cast<long double>(DirectX::XMDVectorGetByIndex(second, lane));
                const long double sign = dot < 0.0L ? -1.0L : 1.0L;
                dot *= sign;
                for (double t : interpolationParameters)
                {
                    long double weight0 = 1.0L - t;
                    long double weight1 = t;
                    if (dot < 1.0L - 1e-15L)
                    {
                        const long double sine = std::sqrt((1.0L - dot) * (1.0L + dot));
                        const long double omega = std::atan2(sine, dot);
                        weight0 = std::sin(weight0 * omega) / sine;
                        weight1 = std::sin(weight1 * omega) / sine;
                    }
                    const DirectX::XMDVECTOR actual = DirectX::XMDQuaternionSlerp(first, second, t);
                    const DirectX::XMDVECTOR actualV = DirectX::XMDQuaternionSlerpV(first, second, DirectX::XMDVectorReplicate(t));
                    for (size_t lane = 0; lane < 4; ++lane)
                    {
                        const double expected = static_cast<double>(
                            weight0 * DirectX::XMDVectorGetByIndex(first, lane) +
                            weight1 * sign * DirectX::XMDVectorGetByIndex(second, lane));
                        slerpPassed = slerpPassed && near_equal(DirectX::XMDVectorGetByIndex(actual, lane), expected, c_mathTolerance);
                        slerpPassed = slerpPassed && near_equal(DirectX::XMDVectorGetByIndex(actualV, lane), expected, c_mathTolerance);
                    }
                }
            }
        }
        failures += !check_condition("XMDQuaternionSlerp scalar reference, endpoints and extrapolation", slerpPassed);

        const DirectX::XMDVECTOR positions[4] = {
            DirectX::XMDVectorSet(-2.0, 3.0, 0.5, 7.0),
            DirectX::XMDVectorSet(1.0, -4.0, 2.0, 0.0),
            DirectX::XMDVectorSet(3.0, 2.0, -1.0, 8.0),
            DirectX::XMDVectorSet(6.0, -5.0, 4.0, -2.0)
        };
        const double parameters[] = { 0.0, 0.25, 0.5, 1.0, -0.5, 1.5 };
        for (double t : parameters)
        {
            DirectX::XMDVECTOR expected = DirectX::XMDVectorZero();
            for (std::size_t lane = 0; lane < 4; ++lane)
            {
                const double p0 = DirectX::XMDVectorGetByIndex(positions[0], lane);
                const double p1 = DirectX::XMDVectorGetByIndex(positions[1], lane);
                const double p2 = DirectX::XMDVectorGetByIndex(positions[2], lane);
                const double p3 = DirectX::XMDVectorGetByIndex(positions[3], lane);
                const double value = 0.5 * (2.0 * p1 + t * (p2 - p0 + t *
                    (2.0 * p0 - 5.0 * p1 + 4.0 * p2 - p3 + t * (-p0 + 3.0 * p1 - 3.0 * p2 + p3))));
                expected = DirectX::XMDVectorSetByIndex(expected, value, lane);
            }
            failures += !check_vector("XMDVectorCatmullRom polynomial",
                DirectX::XMDVectorCatmullRom(positions[0], positions[1], positions[2], positions[3], t),
                expected, c_mathTolerance);
            failures += !check_vector("XMDVectorCatmullRomV polynomial",
                DirectX::XMDVectorCatmullRomV(positions[0], positions[1], positions[2], positions[3],
                    DirectX::XMDVectorReplicate(t)), expected, c_mathTolerance);
        }
        failures += !check_vector("XMDVectorCatmullRomV per-lane parameters",
            DirectX::XMDVectorCatmullRomV(positions[0], positions[1], positions[2], positions[3],
                DirectX::XMDVectorSet(0.0, 1.0, 0.5, -0.5)),
            DirectX::XMDVectorSet(1.0, 2.0, 0.28125, 7.8125), c_mathTolerance);

        const DirectX::XMDVECTOR expectedRotation =
            DirectX::XMDQuaternionRotationRollPitchYaw(0.25, -0.5, 0.75);
        const DirectX::XMDMATRIX tinyScaleMatrix = DirectX::XMDMatrixMultiply(
            DirectX::XMDMatrixScaling(1.0e-5, 1.0e-5, 1.0e-5),
            DirectX::XMDMatrixRotationQuaternion(expectedRotation));
        DirectX::XMDVECTOR decomposedScale;
        DirectX::XMDVECTOR decomposedRotation;
        DirectX::XMDVECTOR decomposedTranslation;
        const bool decomposed = DirectX::XMDMatrixDecompose(
            &decomposedScale, &decomposedRotation, &decomposedTranslation, tinyScaleMatrix);
        const double decomposedRotationAlignment = std::fabs(
            DirectX::XMDVectorGetX(DirectX::XMDQuaternionDot(expectedRotation, decomposedRotation)));
        failures += !check_condition(
            "XMDMatrixDecompose tiny scale rotation",
            decomposed && near_equal(DirectX::XMDVectorGetX(decomposedScale), 1.0e-5, c_mathTolerance) &&
                near_equal(DirectX::XMDVectorGetY(decomposedScale), 1.0e-5, c_mathTolerance) &&
                near_equal(DirectX::XMDVectorGetZ(decomposedScale), 1.0e-5, c_mathTolerance) &&
                near_equal(decomposedRotationAlignment, 1.0, c_mathTolerance) &&
                DirectX::XMDVector4Equal(decomposedTranslation, DirectX::XMDVectorSet(0.0, 0.0, 0.0, 1.0)));

        DirectX::XMDMATRIX shearedMatrix = DirectX::XMDMatrixIdentity();
        shearedMatrix.r[0] = DirectX::XMDVectorSet(1.0, 0.5, 0.0, 0.0);
        failures += !check_condition(
            "XMDMatrixDecompose rejects shear",
            !DirectX::XMDMatrixDecompose(&decomposedScale, &decomposedRotation, &decomposedTranslation,
                                         shearedMatrix));

        DirectX::XMDMATRIX slightShearMatrix = DirectX::XMDMatrixIdentity();
        slightShearMatrix.r[0] = DirectX::XMDVectorSet(1.0, 1.0e-6, 0.0, 0.0);
        failures += !check_condition(
            "XMDMatrixDecompose accepts near-orthonormal basis",
            DirectX::XMDMatrixDecompose(&decomposedScale, &decomposedRotation, &decomposedTranslation,
                                        slightShearMatrix));

        const double scales[] = { 1.0e-7, 1.0e-10, 1.0e-160, 1.0e-300, 1.0e160, 1.0e300 };
        for (double scale : scales)
        {
            const DirectX::XMDMATRIX matrix = DirectX::XMDMatrixMultiply(
                DirectX::XMDMatrixScaling(scale, scale, scale),
                DirectX::XMDMatrixRotationQuaternion(expectedRotation));
            const bool succeeded = DirectX::XMDMatrixDecompose(
                &decomposedScale, &decomposedRotation, &decomposedTranslation, matrix);
            failures += !check_condition("XMDMatrixDecompose scale range",
                succeeded && std::fabs(DirectX::XMDVectorGetX(decomposedScale) / scale - 1.0) < 1.0e-14 &&
                std::fabs(DirectX::XMDVectorGetY(decomposedScale) / scale - 1.0) < 1.0e-14 &&
                std::fabs(DirectX::XMDVectorGetZ(decomposedScale) / scale - 1.0) < 1.0e-14 &&
                std::fabs(std::fabs(DirectX::XMDVectorGetX(DirectX::XMDQuaternionDot(
                    expectedRotation, decomposedRotation))) - 1.0) < 1.0e-14);
        }

        const double closeDot = 0.999995;
        const DirectX::XMDVECTOR identityQuaternion = DirectX::XMDQuaternionIdentity();
        const DirectX::XMDVECTOR closeQuaternion =
            DirectX::XMDVectorSet(std::sqrt(1.0 - closeDot * closeDot), 0.0, 0.0, closeDot);
        const DirectX::XMDVECTOR closeSlerp =
            DirectX::XMDQuaternionSlerp(identityQuaternion, closeQuaternion, 0.3);
        failures += !check_scalar("XMDQuaternionSlerp close unit length",
                                  DirectX::XMDVectorGetX(DirectX::XMDQuaternionLength(closeSlerp)), 1.0,
                                  c_mathTolerance);

        const double smallWeight = 1.0e-8;
        const DirectX::XMDVECTOR barycentricQ1 = DirectX::XMDQuaternionRotationNormal(
            DirectX::XMDVectorSet(0.0, 0.0, 1.0, 0.0), DirectX::XMD_PIDIV2);
        const DirectX::XMDVECTOR barycentricQ2 = DirectX::XMDQuaternionRotationNormal(
            DirectX::XMDVectorSet(1.0, 0.0, 0.0, 0.0), DirectX::XMD_PIDIV2);
        const DirectX::XMDVECTOR expectedBarycentric =
            DirectX::XMDQuaternionSlerp(identityQuaternion, barycentricQ1, smallWeight);
        failures += !check_vector(
            "XMDQuaternionBaryCentric small nonzero weight",
            DirectX::XMDQuaternionBaryCentric(identityQuaternion, barycentricQ1, barycentricQ2, smallWeight, 0.0),
            expectedBarycentric, c_mathTolerance);
        failures += !check_vector(
            "XMDQuaternionBaryCentricV small nonzero weight",
            DirectX::XMDQuaternionBaryCentricV(identityQuaternion, barycentricQ1, barycentricQ2,
                                                DirectX::XMDVectorReplicate(smallWeight), DirectX::XMDVectorZero()),
            expectedBarycentric, c_mathTolerance);

        const DirectX::XMDVECTOR matrixQuaternions[4] = {
            DirectX::XMDQuaternionNormalize(DirectX::XMDVectorSet(0.8, 0.2, 0.1, 0.55)),
            DirectX::XMDQuaternionNormalize(DirectX::XMDVectorSet(0.1, 0.8, 0.2, 0.55)),
            DirectX::XMDQuaternionNormalize(DirectX::XMDVectorSet(0.2, 0.1, 0.8, 0.55)),
            DirectX::XMDQuaternionNormalize(DirectX::XMDVectorSet(0.2, 0.1, 0.55, 0.8))
        };
        bool matrixQuaternionPassed = true;
        for (std::size_t index = 0; index < 4; ++index)
        {
            const DirectX::XMDVECTOR extracted = DirectX::XMDQuaternionRotationMatrix(
                DirectX::XMDMatrixRotationQuaternion(matrixQuaternions[index]));
            const double alignment = std::fabs(
                DirectX::XMDVectorGetX(DirectX::XMDQuaternionDot(matrixQuaternions[index], extracted)));
            const double length = DirectX::XMDVectorGetX(DirectX::XMDQuaternionLength(extracted));
            matrixQuaternionPassed = matrixQuaternionPassed && near_equal(alignment, 1.0, c_mathTolerance) &&
                                     near_equal(length, 1.0, c_mathTolerance);
        }
        failures += !check_condition("XMDQuaternionRotationMatrix dominant components", matrixQuaternionPassed);

        return failures;
    }

    int run_quaternion_transcendental_tests()
    {
        using namespace DirectX;
        // References evaluated with mpmath at 100 decimal digits from the exact
        // double inputs. Ln uses acos(w) / sin(acos(w)) inside its existing bounds.
        const double logarithms[][3] = {
            { -1.0, 0.0, 0.0 },
            { -0.99999999999900002, 1.4141979198679218e-06, 3.141591239391873 },
            { -0.99999999999900013, 1.4141194121975103e-06, 1.4141194121975103e-06 },
            { -0.99999999999899991, 1.4142764231803067e-06, 3.14159123931337 },
            { -0.99999899999999997, 0.0014142132088399936, 3.1401784399095485 },
            { -0.75, 0.66143782776614768, 2.4188584057763776 },
            { -0.25, 0.96824583655185426, 1.8234765819369754 },
            { 0.0, 1.0, 1.5707963267948966 },
            { 0.25, 0.96824583655185426, 1.318116071652818 },
            { 0.75, 0.66143782776614768, 0.72273424781341566 },
            { 0.99999899999999997, 0.0014142132088399936, 0.0014142136802445852 },
            { 0.99999999999899991, 1.4142764231803067e-06, 1.4142764231807781e-06 },
            { 0.99999999999900002, 1.4141979198679218e-06, 1.4141979198683931e-06 },
            { 0.99999999999900013, 1.4141194121975103e-06, 1.4141194121975103e-06 },
            { 1.0, 0.0, 0.0 }
        };
        bool logarithmsPassed = true;
        for (const auto& reference : logarithms)
        {
            const XMDVECTOR actual = XMDQuaternionLn(XMDVectorSet(reference[1], 0.0, 0.0, reference[0]));
            logarithmsPassed = logarithmsPassed &&
                std::fabs(XMDVectorGetX(actual) - reference[2]) <=
                    8.0 * std::numeric_limits<double>::epsilon() * std::fabs(reference[2]) &&
                XMDVectorGetY(actual) == 0.0 && XMDVectorGetZ(actual) == 0.0 && XMDVectorGetW(actual) == 0.0;
        }
        const double outside[] = { -2.0, 2.0, -std::numeric_limits<double>::infinity(),
            std::numeric_limits<double>::infinity(), std::numeric_limits<double>::quiet_NaN() };
        for (double w : outside)
        {
            logarithmsPassed = logarithmsPassed && XMDVector4EqualInt(
                XMDQuaternionLn(XMDVectorSet(0.25, -0.0, -0.5, w)), XMDVectorSet(0.25, -0.0, -0.5, 0.0));
        }

        // w, x, t, expected x and w for slerp(identity, (x,0,0,w), t).
        // Near-identity references use spherical interpolation (80-digit Decimal
        // arithmetic, exact binary64 inputs); the linear cutoff is now 1e-15.
        const double interpolations[][5] = {
            { -0.99999999999900002, 1.4141979198679218e-06, 0.25, -3.5354947996709092e-07, 0.99999999999993749 },
            { -0.99999999999900002, 1.4141979198679218e-06, -2, 2.8283958397330153e-06, 0.99999999999600009 },
            { 0.99999999999900002, 1.4141979198679218e-06, 0.25, 3.5354947996709092e-07, 0.99999999999993749 },
            { 0.99999999999900002, 1.4141979198679218e-06, 2, 2.8283958397330153e-06, 0.99999999999600009 },
            { 0.99999899999999997, 0.0014142132088399936, 0.75, 0.0010606600613096181, 0.99999943749995901 },
            { -0.99999899999999997, 0.0014142132088399936, -0.5, 0.00070710678119671419, 0.99999974999996877 },
            { 0.0, 1.0, 0.35, 0.5224985647159488, 0.85264016435409229 },
            { 0.25, 0.96824583655185426, 0.5, 0.61237243569579458, 0.79056941504209488 },
            { -0.75, 0.66143782776614768, 2.0, -0.99215674164922152, 0.125 },
            { 0.75, 0.66143782776614768, -1.0, -0.66143782776614768, 0.75 },
            { 0.99999999999900013, 1.4141194121975103e-06, 0.25, 3.5352985304948807e-07, 0.99999999999993749 }
        };
        bool interpolationsPassed = true;
        for (const auto& reference : interpolations)
        {
            const XMDVECTOR q = XMDVectorSet(reference[1], 0.0, 0.0, reference[0]);
            const XMDVECTOR actual = XMDQuaternionSlerp(XMDQuaternionIdentity(), q, reference[2]);
            const XMDVECTOR actualV = XMDQuaternionSlerpV(XMDQuaternionIdentity(), q, XMDVectorReplicate(reference[2]));
            const XMDVECTOR expected = XMDVectorSet(reference[3], 0.0, 0.0, reference[4]);
            size_t lane = 0;
            interpolationsPassed = interpolationsPassed && vectors_near(actual, expected, c_mathTolerance, &lane) &&
                vectors_near(actualV, expected, c_mathTolerance, &lane);
        }
        const XMDVECTOR rotations[] = {
            XMDVectorSet(0.10259783520851541, 0.20519567041703082, 0.30779350562554619, 0.92338051687663869),
            XMDVectorSet(-0.21693045781865616, 0.43386091563731233, 0.10846522890932808, 0.86772183127462466),
            XMDVectorSet(0.58123819371909646, -0.2324952774876386, 0.34874291623145787, 0.69748583246291573),
            XMDVectorSet(0.78756153064821677, 0.11250879009260241, -0.22501758018520482, 0.56254395046301198)
        };
        // q0..q3 indices (4..7 negate the rotation) and reference index. Cover
        // all-active, mixed-active, and all-inactive logarithm scales, plus signs.
        const unsigned setups[][5] = { {0, 1, 2, 3, 0}, {4, 1, 6, 3, 0},
            {0, 1, 1, 3, 1}, {0, 0, 2, 2, 2}, {1, 1, 1, 1, 3} };
        // The original squad construction evaluated at 100 decimal digits.
        const double setupReferences[][3][4] = {
            {
                { -0.48050040543356259, 0.57332801015596568, -0.045653731558649505, 0.66206501942298202 },
                { 0.59280074474710476, -0.45855353747950367, 0.46934853998871084, 0.46693455462492495 },
                { 0.58123819371909646, -0.2324952774876386, 0.34874291623145787, 0.69748583246291573 }
            },
            {
                { -0.292496539226623, 0.47910555455058357, 0.053596686198481881, 0.82585170422283916 },
                { -0.48266885638135543, 0.42520718308092903, 0.18732137522249953, 0.74238826022550175 },
                { -0.21693045781865616, 0.43386091563731233, 0.10846522890932808, 0.86772183127462466 }
            },
            {
                { -0.034974718198529764, 0.30726275545348875, 0.27228803725495893, 0.91116715972751405 },
                { 0.66452839569123023, -0.33239534177298807, 0.33213305391824216, 0.58103612846586428 },
                { 0.58123819371909646, -0.2324952774876386, 0.34874291623145787, 0.69748583246291573 }
            },
            {
                { -0.21693045781865616, 0.43386091563731233, 0.10846522890932808, 0.86772183127462466 },
                { -0.21693045781865616, 0.43386091563731233, 0.10846522890932808, 0.86772183127462466 },
                { -0.21693045781865616, 0.43386091563731233, 0.10846522890932808, 0.86772183127462466 }
            }
        };
        bool setupsPassed = true;
        for (const auto& setup : setups)
        {
            XMDVECTOR q[4], actual[3];
            for (size_t i = 0; i < 4; ++i)
                q[i] = setup[i] < 4 ? rotations[setup[i]] : XMDVectorNegate(rotations[setup[i] - 4]);
            XMDQuaternionSquadSetup(&actual[0], &actual[1], &actual[2], q[0], q[1], q[2], q[3]);
            for (size_t i = 0; i < 3; ++i)
            {
                const double* reference = setupReferences[setup[4]][i];
                const XMDVECTOR expected = XMDVectorSet(reference[0], reference[1], reference[2], reference[3]);
                size_t lane = 0;
                setupsPassed = setupsPassed && vectors_near(actual[i], expected, c_mathTolerance, &lane);
            }
        }
        return !check_condition("XMDQuaternionLn high precision reference and threshold neighbors", logarithmsPassed) +
            !check_condition("XMDQuaternionSlerp high precision reference and shortest-path extrapolation", interpolationsPassed) +
            !check_condition("XMDQuaternionSquadSetup high precision reference, signs and mixed log scales", setupsPassed);
    }

    bool trig_near(double actual, double expected) noexcept
    {
        if (std::isnan(expected))
            return std::isnan(actual);
        if (expected == 0.0)
            return actual == 0.0 && std::signbit(actual) == std::signbit(expected);
        // A relative bound also detects lost precision close to multiples of pi/2.
        return std::fabs(actual - expected) <= 8.0 * std::numeric_limits<double>::epsilon() *
            std::fabs(expected) + 8.0 * std::numeric_limits<double>::denorm_min();
    }

    int check_sin_cos(const double (&input)[4])
    {
        const DirectX::XMDVECTOR angles = DirectX::XMDVectorSet(input[0], input[1], input[2], input[3]);
        const DirectX::XMDVECTOR sine = DirectX::XMDVectorSin(angles);
        const DirectX::XMDVECTOR cosine = DirectX::XMDVectorCos(angles);
        DirectX::XMDVECTOR pairedSine, pairedCosine;
        DirectX::XMDVectorSinCos(&pairedSine, &pairedCosine, angles);
        DirectX::XMDVECTOR aliasSine = angles, aliasCosine;
        DirectX::XMDVectorSinCos(&aliasSine, &aliasCosine, aliasSine);
        DirectX::XMDVECTOR aliasCosineInput = angles, aliasSineOutput;
        DirectX::XMDVectorSinCos(&aliasSineOutput, &aliasCosineInput, aliasCosineInput);
        for (std::size_t lane = 0; lane < 4; ++lane)
        {
            const double angle = input[lane];
            double expectedSin, expectedCos;
            DoubleTest::ReferenceSinCos(angle, expectedSin, expectedCos);
            if (!trig_near(DirectX::XMDVectorGetByIndex(sine, lane), expectedSin) ||
                !trig_near(DirectX::XMDVectorGetByIndex(cosine, lane), expectedCos) ||
                !trig_near(DirectX::XMDVectorGetByIndex(pairedSine, lane), expectedSin) ||
                !trig_near(DirectX::XMDVectorGetByIndex(pairedCosine, lane), expectedCos) ||
                !trig_near(DirectX::XMDVectorGetByIndex(aliasSine, lane), expectedSin) ||
                !trig_near(DirectX::XMDVectorGetByIndex(aliasCosine, lane), expectedCos) ||
                !trig_near(DirectX::XMDVectorGetByIndex(aliasSineOutput, lane), expectedSin) ||
                !trig_near(DirectX::XMDVectorGetByIndex(aliasCosineInput, lane), expectedCos))
            {
                std::printf("XMDVectorSin/Cos/SinCos: FAIL (angle %.17g, sin %.17g/%.17g, cos %.17g/%.17g)\n",
                    angle, DirectX::XMDVectorGetByIndex(sine, lane), expectedSin,
                    DirectX::XMDVectorGetByIndex(cosine, lane), expectedCos);
                return 1;
            }
        }
        return 0;
    }

    int run_trig_range_tests()
    {
        int failures = 0;
        const double angles[] = { 0.0, -0.0, 1.0e-300, -1.0e-300, DirectX::XMD_PIDIV4,
            DirectX::XMD_PIDIV2, DirectX::XMD_PI, DirectX::XMD_2PI, 100.0, 524288.0,
            1.0e6, 1.0e12, 1.0e20, 1.0e100, std::numeric_limits<double>::max() };
        for (double angle : angles)
        {
            failures += check_sin_cos({ angle, -angle,
                std::nextafter(angle, std::numeric_limits<double>::infinity()),
                std::nextafter(angle, -std::numeric_limits<double>::infinity()) });
        }
        // Exercise every quadrant and cancellation near quadrant boundaries.
        for (int quadrant = -64; quadrant <= 64; ++quadrant)
        {
            const double angle = static_cast<double>(quadrant) * DirectX::XMD_PIDIV2;
            failures += check_sin_cos({ angle, angle + 0.125,
                std::nextafter(angle, angle + 1.0), std::nextafter(angle, angle - 1.0) });
        }
        for (int index = -1024; index <= 1024; ++index)
        {
            const double angle = static_cast<double>(index) * 511.9375;
            failures += check_sin_cos({ angle, angle + 0.25, angle + 0.5, angle + 0.75 });
        }
        const double infinity = std::numeric_limits<double>::infinity();
        // Every combination of polynomial and runtime fallback lanes, including
        // output/input aliasing in check_sin_cos.
        const double exceptional[] = { 1.0e100, -1.0e300, infinity,
            std::numeric_limits<double>::quiet_NaN() };
        for (unsigned mask = 0; mask < 16; ++mask)
        {
            double mixed[4];
            for (unsigned lane = 0; lane < 4; ++lane)
                mixed[lane] = (mask & (1U << lane)) ? exceptional[lane] : 0.125 * lane - 0.25;
            failures += check_sin_cos(mixed);
        }
        const DirectX::XMDVECTOR special = DirectX::XMDVectorSet(-0.0, infinity, -infinity,
            std::numeric_limits<double>::quiet_NaN());
        DirectX::XMDVECTOR sine, cosine;
        DirectX::XMDVectorSinCos(&sine, &cosine, special);
        failures += !check_condition("XMDVectorSinCos signed zero and non-finite arguments",
            DirectX::XMDVectorGetX(sine) == 0.0 && std::signbit(DirectX::XMDVectorGetX(sine)) &&
            trig_near(DirectX::XMDVectorGetX(cosine), 1.0) &&
            std::isnan(DirectX::XMDVectorGetY(sine)) && std::isnan(DirectX::XMDVectorGetZ(sine)) &&
            std::isnan(DirectX::XMDVectorGetW(sine)) && std::isnan(DirectX::XMDVectorGetY(cosine)) &&
            std::isnan(DirectX::XMDVectorGetZ(cosine)) && std::isnan(DirectX::XMDVectorGetW(cosine)));
        return failures + !check_condition("XMDVectorSin/Cos/SinCos range reduction", failures == 0);
    }

    int run_estimate_tests()
    {
        int failures = 0;

        const DirectX::XMDVECTOR squareValues = DirectX::XMDVectorSet(4.0, 16.0, 64.0, 256.0);
        failures += !check_vector("XMDVectorSqrtEst", DirectX::XMDVectorSqrtEst(squareValues),
                                  DirectX::XMDVectorSet(2.0, 4.0, 8.0, 16.0), c_sqrtEstimateTolerance);
        failures += !check_vector("XMDVectorReciprocalEst",
                                  DirectX::XMDVectorReciprocalEst(DirectX::XMDVectorSet(2.0, 4.0, 8.0, 16.0)),
                                  DirectX::XMDVectorSet(0.5, 0.25, 0.125, 0.0625), c_rawEstimateTolerance);
        failures += !check_vector("XMDVectorReciprocalSqrtEst", DirectX::XMDVectorReciprocalSqrtEst(squareValues),
                                  DirectX::XMDVectorSet(0.5, 0.25, 0.125, 0.0625), c_rawEstimateTolerance);

        const DirectX::XMDVECTOR angles = DirectX::XMDVectorSet(0.1, 0.2, 0.3, 0.4);
        const DirectX::XMDVECTOR positive = DirectX::XMDVectorSet(1.0, 2.0, 3.0, 4.0);
        failures += !check_vector("XMDVectorSinEst", DirectX::XMDVectorSinEst(angles),
                                  DirectX::XMDVectorSet(std::sin(0.1), std::sin(0.2), std::sin(0.3), std::sin(0.4)),
                                  c_mathTolerance);
        failures += !check_vector("XMDVectorCosEst", DirectX::XMDVectorCosEst(angles),
                                  DirectX::XMDVectorSet(std::cos(0.1), std::cos(0.2), std::cos(0.3), std::cos(0.4)),
                                  c_mathTolerance);

        DirectX::XMDVECTOR sine;
        DirectX::XMDVECTOR cosine;
        DirectX::XMDVectorSinCosEst(&sine, &cosine, angles);
        failures += !check_vector_pair(
            "XMDVectorSinCosEst", sine,
            DirectX::XMDVectorSet(std::sin(0.1), std::sin(0.2), std::sin(0.3), std::sin(0.4)), cosine,
            DirectX::XMDVectorSet(std::cos(0.1), std::cos(0.2), std::cos(0.3), std::cos(0.4)), c_mathTolerance);
        failures += !check_vector("XMDVectorTanEst", DirectX::XMDVectorTanEst(angles),
                                  DirectX::XMDVectorSet(std::tan(0.1), std::tan(0.2), std::tan(0.3), std::tan(0.4)),
                                  c_mathTolerance);
        failures += !check_vector("XMDVectorASinEst", DirectX::XMDVectorASinEst(angles),
                                  DirectX::XMDVectorSet(std::asin(0.1), std::asin(0.2), std::asin(0.3), std::asin(0.4)),
                                  c_mathTolerance);
        failures += !check_vector("XMDVectorACosEst", DirectX::XMDVectorACosEst(angles),
                                  DirectX::XMDVectorSet(std::acos(0.1), std::acos(0.2), std::acos(0.3), std::acos(0.4)),
                                  c_mathTolerance);
        failures += !check_vector("XMDVectorATanEst", DirectX::XMDVectorATanEst(angles),
                                  DirectX::XMDVectorSet(std::atan(0.1), std::atan(0.2), std::atan(0.3), std::atan(0.4)),
                                  c_mathTolerance);
        failures += !check_vector("XMDVectorATan2Est", DirectX::XMDVectorATan2Est(angles, positive),
                                  DirectX::XMDVectorSet(std::atan2(0.1, 1.0), std::atan2(0.2, 2.0),
                                                        std::atan2(0.3, 3.0), std::atan2(0.4, 4.0)),
                                  c_mathTolerance);

        const DirectX::XMDVECTOR vector2 = DirectX::XMDVectorSet(3.0, 4.0, 0.0, 0.0);
        failures += !check_vector("XMDVector2LengthEst", DirectX::XMDVector2LengthEst(vector2),
                                  DirectX::XMDVectorReplicate(5.0), c_sqrtEstimateTolerance);
        failures += !check_vector("XMDVector2ReciprocalLengthEst", DirectX::XMDVector2ReciprocalLengthEst(vector2),
                                  DirectX::XMDVectorReplicate(0.2), c_rawEstimateTolerance);
        failures += !check_vector("XMDVector2NormalizeEst", DirectX::XMDVector2NormalizeEst(vector2),
                                  DirectX::XMDVectorSet(0.6, 0.8, 0.0, 0.0), c_rawEstimateTolerance);
        failures += !check_vector("XMDVector2AngleBetweenNormalsEst",
                                  DirectX::XMDVector2AngleBetweenNormalsEst(DirectX::XMDVectorSet(1.0, 0.0, 0.0, 0.0),
                                                                            DirectX::XMDVectorSet(0.0, 1.0, 0.0, 0.0)),
                                  DirectX::XMDVectorReplicate(DirectX::XMD_PIDIV2), c_mathTolerance);

        const DirectX::XMDVECTOR vector3 = DirectX::XMDVectorSet(2.0, 3.0, 6.0, 0.0);
        failures += !check_vector("XMDVector3LengthEst", DirectX::XMDVector3LengthEst(vector3),
                                  DirectX::XMDVectorReplicate(7.0), c_sqrtEstimateTolerance);
        failures += !check_vector("XMDVector3ReciprocalLengthEst", DirectX::XMDVector3ReciprocalLengthEst(vector3),
                                  DirectX::XMDVectorReplicate(1.0 / 7.0), c_rawEstimateTolerance);
        failures += !check_vector("XMDVector3NormalizeEst", DirectX::XMDVector3NormalizeEst(vector3),
                                  DirectX::XMDVectorSet(2.0 / 7.0, 3.0 / 7.0, 6.0 / 7.0, 0.0), c_rawEstimateTolerance);
        failures += !check_vector("XMDVector3AngleBetweenNormalsEst",
                                  DirectX::XMDVector3AngleBetweenNormalsEst(DirectX::XMDVectorSet(1.0, 0.0, 0.0, 0.0),
                                                                            DirectX::XMDVectorSet(0.0, 0.0, 1.0, 0.0)),
                                  DirectX::XMDVectorReplicate(DirectX::XMD_PIDIV2), c_mathTolerance);

        const DirectX::XMDVECTOR vector4 = DirectX::XMDVectorSet(1.0, 2.0, 2.0, 4.0);
        failures += !check_vector("XMDVector4LengthEst", DirectX::XMDVector4LengthEst(vector4),
                                  DirectX::XMDVectorReplicate(5.0), c_sqrtEstimateTolerance);
        failures += !check_vector("XMDVector4ReciprocalLengthEst", DirectX::XMDVector4ReciprocalLengthEst(vector4),
                                  DirectX::XMDVectorReplicate(0.2), c_rawEstimateTolerance);
        failures += !check_vector("XMDVector4NormalizeEst", DirectX::XMDVector4NormalizeEst(vector4),
                                  DirectX::XMDVectorSet(0.2, 0.4, 0.4, 0.8), c_rawEstimateTolerance);
        failures += !check_vector("XMDVector4AngleBetweenNormalsEst",
                                  DirectX::XMDVector4AngleBetweenNormalsEst(DirectX::XMDVectorSet(1.0, 0.0, 0.0, 0.0),
                                                                            DirectX::XMDVectorSet(0.0, 0.0, 0.0, 1.0)),
                                  DirectX::XMDVectorReplicate(DirectX::XMD_PIDIV2), c_mathTolerance);

        failures += !check_vector("XMDQuaternionNormalizeEst",
                                  DirectX::XMDQuaternionNormalizeEst(DirectX::XMDVectorSet(0.0, 0.0, 0.0, 2.0)),
                                  DirectX::XMDVectorSet(0.0, 0.0, 0.0, 1.0), c_rawEstimateTolerance);
        failures += !check_vector("XMDPlaneNormalizeEst",
                                  DirectX::XMDPlaneNormalizeEst(DirectX::XMDVectorSet(0.0, 2.0, 0.0, -4.0)),
                                  DirectX::XMDVectorSet(0.0, 1.0, 0.0, -2.0), c_rawEstimateTolerance);

        const double scalarAngle = 0.25;
        failures += !check_scalar("XMDScalarSinEst", DirectX::XMDScalarSinEst(scalarAngle), std::sin(scalarAngle),
                                  c_mathTolerance);
        failures += !check_scalar("XMDScalarCosEst", DirectX::XMDScalarCosEst(scalarAngle), std::cos(scalarAngle),
                                  c_mathTolerance);

        double scalarSine = 0.0;
        double scalarCosine = 0.0;
        DirectX::XMDScalarSinCosEst(&scalarSine, &scalarCosine, scalarAngle);
        failures += !check_scalar_pair("XMDScalarSinCosEst", scalarSine, std::sin(scalarAngle), scalarCosine,
                                       std::cos(scalarAngle), c_mathTolerance);
        failures += !check_scalar("XMDScalarASinEst", DirectX::XMDScalarASinEst(scalarAngle), std::asin(scalarAngle),
                                  c_mathTolerance);
        failures += !check_scalar("XMDScalarACosEst", DirectX::XMDScalarACosEst(scalarAngle), std::acos(scalarAngle),
                                  c_mathTolerance);

        return failures;
    }

    int run_special_value_tests()
    {
        int failures = 0;
        const double infinity = std::numeric_limits<double>::infinity();

        const DirectX::XMDVECTOR sqrtEstimate =
            DirectX::XMDVectorSqrtEst(DirectX::XMDVectorSet(0.0, infinity, 4.0, 9.0));
        failures +=
            !check_condition("XMDVectorSqrtEst special values", DirectX::XMDVectorGetX(sqrtEstimate) == 0.0 &&
                                                                    std::isinf(DirectX::XMDVectorGetY(sqrtEstimate)) &&
                                                                    DirectX::XMDVectorGetY(sqrtEstimate) > 0.0);

        const DirectX::XMDVECTOR reciprocalEstimate =
            DirectX::XMDVectorReciprocalEst(DirectX::XMDVectorSet(0.0, infinity, 2.0, 4.0));
        failures += !check_condition("XMDVectorReciprocalEst special values",
                                     std::isinf(DirectX::XMDVectorGetX(reciprocalEstimate)) &&
                                         DirectX::XMDVectorGetX(reciprocalEstimate) > 0.0 &&
                                         DirectX::XMDVectorGetY(reciprocalEstimate) == 0.0);

        const DirectX::XMDVECTOR reciprocalSqrtEstimate =
            DirectX::XMDVectorReciprocalSqrtEst(DirectX::XMDVectorSet(0.0, infinity, 4.0, 16.0));
        failures += !check_condition("XMDVectorReciprocalSqrtEst special values",
                                     std::isinf(DirectX::XMDVectorGetX(reciprocalSqrtEstimate)) &&
                                         DirectX::XMDVectorGetX(reciprocalSqrtEstimate) > 0.0 &&
                                         DirectX::XMDVectorGetY(reciprocalSqrtEstimate) == 0.0);

        const DirectX::XMDVECTOR signedSqrtEstimate =
            DirectX::XMDVectorSqrtEst(DirectX::XMDVectorSet(-0.0, -1.0, 4.0, 9.0));
        failures += !check_condition("XMDVectorSqrtEst signed edge values",
                                     DirectX::XMDVectorGetX(signedSqrtEstimate) == 0.0 &&
                                         std::signbit(DirectX::XMDVectorGetX(signedSqrtEstimate)) &&
                                         std::isnan(DirectX::XMDVectorGetY(signedSqrtEstimate)));

        const DirectX::XMDVECTOR signedReciprocalEstimate =
            DirectX::XMDVectorReciprocalEst(DirectX::XMDVectorSet(-0.0, -infinity, 2.0, 4.0));
        failures += !check_condition("XMDVectorReciprocalEst signed edge values",
                                     std::isinf(DirectX::XMDVectorGetX(signedReciprocalEstimate)) &&
                                         std::signbit(DirectX::XMDVectorGetX(signedReciprocalEstimate)) &&
                                         DirectX::XMDVectorGetY(signedReciprocalEstimate) == 0.0 &&
                                         std::signbit(DirectX::XMDVectorGetY(signedReciprocalEstimate)));

        const DirectX::XMDVECTOR signedReciprocalSqrtEstimate =
            DirectX::XMDVectorReciprocalSqrtEst(DirectX::XMDVectorSet(-0.0, -1.0, 4.0, 16.0));
        failures += !check_condition("XMDVectorReciprocalSqrtEst signed edge values",
                                     std::isinf(DirectX::XMDVectorGetX(signedReciprocalSqrtEstimate)) &&
                                         std::signbit(DirectX::XMDVectorGetX(signedReciprocalSqrtEstimate)) &&
                                         std::isnan(DirectX::XMDVectorGetY(signedReciprocalSqrtEstimate)));

        const DirectX::XMDVECTOR zero = DirectX::XMDVectorZero();
        const DirectX::XMDVECTOR infiniteValue = DirectX::XMDVectorSet(infinity, 1.0, 2.0, 3.0);
        failures += !check_condition("XMDVector2LengthEst special values",
                                     all_zero(DirectX::XMDVector2LengthEst(zero)) &&
                                         all_positive_infinity(DirectX::XMDVector2LengthEst(infiniteValue)));
        failures += !check_condition("XMDVector2ReciprocalLengthEst special values",
                                     all_positive_infinity(DirectX::XMDVector2ReciprocalLengthEst(zero)) &&
                                         all_zero(DirectX::XMDVector2ReciprocalLengthEst(infiniteValue)));
        failures += !check_condition("XMDVector3LengthEst special values",
                                     all_zero(DirectX::XMDVector3LengthEst(zero)) &&
                                         all_positive_infinity(DirectX::XMDVector3LengthEst(infiniteValue)));
        failures += !check_condition("XMDVector3ReciprocalLengthEst special values",
                                     all_positive_infinity(DirectX::XMDVector3ReciprocalLengthEst(zero)) &&
                                         all_zero(DirectX::XMDVector3ReciprocalLengthEst(infiniteValue)));
        failures += !check_condition("XMDVector4LengthEst special values",
                                     all_zero(DirectX::XMDVector4LengthEst(zero)) &&
                                         all_positive_infinity(DirectX::XMDVector4LengthEst(infiniteValue)));
        failures += !check_condition("XMDVector4ReciprocalLengthEst special values",
                                     all_positive_infinity(DirectX::XMDVector4ReciprocalLengthEst(zero)) &&
                                         all_zero(DirectX::XMDVector4ReciprocalLengthEst(infiniteValue)));
        failures +=
            !check_condition("XMDVector2NormalizeEst special values",
                             all_nan(DirectX::XMDVector2NormalizeEst(zero)) &&
                                 has_infinite_normalization_shape(DirectX::XMDVector2NormalizeEst(infiniteValue)));
        failures +=
            !check_condition("XMDVector3NormalizeEst special values",
                             all_nan(DirectX::XMDVector3NormalizeEst(zero)) &&
                                 has_infinite_normalization_shape(DirectX::XMDVector3NormalizeEst(infiniteValue)));
        failures +=
            !check_condition("XMDVector4NormalizeEst special values",
                             all_nan(DirectX::XMDVector4NormalizeEst(zero)) &&
                                 has_infinite_normalization_shape(DirectX::XMDVector4NormalizeEst(infiniteValue)));
        failures +=
            !check_condition("XMDQuaternionNormalizeEst special values",
                             all_nan(DirectX::XMDQuaternionNormalizeEst(zero)) &&
                                 has_infinite_normalization_shape(DirectX::XMDQuaternionNormalizeEst(infiniteValue)));
        failures +=
            !check_condition("XMDPlaneNormalizeEst special values",
                             all_nan(DirectX::XMDPlaneNormalizeEst(zero)) &&
                                 has_infinite_normalization_shape(DirectX::XMDPlaneNormalizeEst(infiniteValue)));

        return failures;
    }
} // namespace

int double_test_main()
{
    std::printf("DirectXMathDouble backend: %s\n", backend_name());
    const int failures = !check_condition("XMDVerifyCPUSupport", DirectX::XMDVerifyCPUSupport()) +
                         run_select_constant_tests() + run_conversion_tests() + run_integer_range_tests() + run_vector_load_store_tests() +
                         run_matrix_load_store_tests() + run_multiply_add_tests() + run_swizzle_tests() +
                         run_vector_parity_tests() + run_transform_stream_tests() + run_strided_stream_tests() + run_packed_xyz_tail_tests() +
                         run_double_precision_regression_tests() + run_estimate_tests() + run_special_value_tests() +
                         run_trig_range_tests() + run_comparison_tests() + run_matrix_operation_tests() +
                         run_projection_tests() + run_plane_color_tests() + run_color_transfer_tests() +
                         run_quaternion_transcendental_tests() + DoubleTest::VectorTests() +
                         DoubleTest::VectorGeometryTests() + DoubleTest::MatrixTests() +
                         DoubleTest::MiscTests() + DoubleTest::ConversionTests();
    std::printf("DirectXMathDouble tests: %s (%d failure%s)\n", failures == 0 ? "PASS" : "FAIL", failures,
                failures == 1 ? "" : "s");
    return failures == 0 ? 0 : 1;
}
