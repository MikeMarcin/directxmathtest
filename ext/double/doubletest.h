//-------------------------------------------------------------------------------------
// doubletest.h - DirectXMath Extensions Test Suite
//
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.
//-------------------------------------------------------------------------------------

#pragma once

#include <DirectXMathDouble.h>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>
#include <initializer_list>

#ifdef _MSC_VER
#pragma warning(disable: 4514 4710 4711 4820 5045)
#endif

namespace DoubleTest
{
    inline uint64_t Bits(double value) noexcept
    {
        uint64_t bits;
        std::memcpy(&bits, &value, sizeof(bits));
        return bits;
    }

    inline double FromBits(uint64_t bits) noexcept
    {
        double value;
        std::memcpy(&value, &bits, sizeof(value));
        return value;
    }

    inline bool Check(bool passed, const char* name)
    {
        if (!passed)
            std::printf("%s: FAIL\n", name);
        return passed;
    }

    inline bool Compare(double actual, double expected, uint64_t ulps = 8) noexcept
    {
        if (actual == expected)
            return true;
        if (std::isnan(expected))
            return std::isnan(actual);
        if (!std::isfinite(actual) || !std::isfinite(expected))
            return false;
        uint64_t a = Bits(actual);
        uint64_t b = Bits(expected);
        a = (a >> 63) ? ~a : a | (1ULL << 63);
        b = (b >> 63) ? ~b : b | (1ULL << 63);
        return (a > b ? a - b : b - a) <= ulps;
    }

    inline bool CheckVector(const char* name, DirectX::FXMDVECTOR actual, const double* expected, uint64_t ulps = 8)
    {
        DirectX::XMDOUBLE4 result;
        DirectX::XMDStoreDouble4(&result, actual);
        const double lanes[] = { result.x, result.y, result.z, result.w };
        for (size_t i = 0; i < 4; ++i)
        {
            if (!Compare(lanes[i], expected[i], ulps))
            {
                std::printf("%s: FAIL lane %zu, expected %.17g, actual %.17g (limit %llu ulp)\n",
                    name, i, expected[i], lanes[i], static_cast<unsigned long long>(ulps));
                return false;
            }
        }
        return true;
    }

    inline bool CheckBits(const char* name, DirectX::FXMDVECTOR actual, const uint64_t* expected)
    {
        uint64_t lanes[4];
        DirectX::XMDStoreLongLong4(lanes, actual);
        for (size_t i = 0; i < 4; ++i)
        {
            if (lanes[i] != expected[i])
            {
                std::printf("%s: FAIL lane %zu, expected %016llx, actual %016llx\n", name, i,
                    static_cast<unsigned long long>(expected[i]), static_cast<unsigned long long>(lanes[i]));
                return false;
            }
        }
        return true;
    }

    void ReferenceSinCos(double angle, double& sine, double& cosine);

    int VectorTests();
    int VectorGeometryTests();
    int MatrixTests();
    int MiscTests();
    int ConversionTests();
}
