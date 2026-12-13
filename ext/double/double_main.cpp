//-------------------------------------------------------------------------------------
// double_main.cpp - DirectXMath Extensions Test Suite
//
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.
//
// https://go.microsoft.com/fwlink/?LinkID=615560
//-------------------------------------------------------------------------------------

#include <cstdio>

#if defined(__AVX__) || defined(__AVX2__)
#error Compile the double test entry point without AVX support.
#endif

#if defined(_MSC_VER) && (defined(_M_IX86) || defined(_M_X64))
#include <intrin.h>
#endif

int double_test_main();

namespace
{
    bool cpu_supported() noexcept
    {
#if defined(DOUBLE_TEST_EXPECT_FLOAT_AVX) || defined(DOUBLE_TEST_EXPECT_AVX) || defined(DOUBLE_TEST_EXPECT_FMA3) || \
    defined(DOUBLE_TEST_EXPECT_FMA3_CAPABLE) || defined(DOUBLE_TEST_EXPECT_AVX2)
        bool avx = false, fma = false, f16c = false, avx2 = false;
#if defined(_MSC_VER) && (defined(_M_IX86) || defined(_M_X64))
        int info[4] = {};
        __cpuid(info, 0);
        const int maxLeaf = info[0];
        if (maxLeaf >= 1)
        {
            __cpuidex(info, 1, 0);
            // XGETBV is safe only after checking OSXSAVE.
            avx = (info[2] & 0x18000000) == 0x18000000 && (_xgetbv(0) & 6) == 6;
            fma = (info[2] & (1 << 12)) != 0;
            f16c = (info[2] & (1 << 29)) != 0;
        }
        if (maxLeaf >= 7)
        {
            __cpuidex(info, 7, 0);
            avx2 = (info[1] & (1 << 5)) != 0;
        }
#elif (defined(__clang__) || defined(__GNUC__)) && (defined(__i386__) || defined(__x86_64__))
        // These builtins include OS support for saving the YMM register state.
        __builtin_cpu_init();
        avx = __builtin_cpu_supports("avx");
        fma = __builtin_cpu_supports("fma");
        f16c = __builtin_cpu_supports("f16c");
        avx2 = __builtin_cpu_supports("avx2");
#endif
        bool supported = avx;
#if defined(DOUBLE_TEST_EXPECT_FMA3) || defined(DOUBLE_TEST_EXPECT_FMA3_CAPABLE) || defined(DOUBLE_TEST_EXPECT_AVX2)
        supported = supported && fma;
#endif
#if defined(DOUBLE_TEST_EXPECT_FMA3_CAPABLE) || defined(DOUBLE_TEST_EXPECT_AVX2)
        supported = supported && f16c && avx2;
#endif
        if (!supported)
            std::printf("Detected AVX with OS YMM state=%d, FMA3=%d, F16C=%d, AVX2=%d\n", avx, fma, f16c, avx2);
        return supported;
#else
        return true;
#endif
    }
}

int main()
{
    if (!cpu_supported())
    {
        std::puts("DirectXMathDouble tests: SKIP (required CPU or OS support unavailable)");
        return 77;
    }
    return double_test_main();
}
