//-------------------------------------------------------------------------------------
// double_storage.cpp - DirectXMath Extensions Test Suite
//
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.
//-------------------------------------------------------------------------------------

#include "doubletest.h"
#include <compare>

using namespace DirectX;

namespace
{
    template<typename T, typename Scalar, size_t N> int Storage(const char* name)
    {
        Scalar values[N] = {};
        const T zero(values);
        bool passed = zero == zero && !(zero != zero) && (zero <=> zero) == 0;
        for (size_t i = 0; i < N; ++i)
        {
            values[i] = 1;
            const T greater(values);
            passed = passed && zero != greater && !(zero == greater)
                && (zero <=> greater) < 0 && (greater <=> zero) > 0;
            values[i] = 0;
        }
        return !DoubleTest::Check(passed, name);
    }
}

int main()
{
    int failures = 0;
    failures += Storage<XMDOUBLE2, double, 2>("XMDOUBLE2 comparison");
    failures += Storage<XMDOUBLE2A, double, 2>("XMDOUBLE2A comparison");
    failures += Storage<XMDOUBLE3, double, 3>("XMDOUBLE3 comparison");
    failures += Storage<XMDOUBLE3A, double, 3>("XMDOUBLE3A comparison");
    failures += Storage<XMDOUBLE4, double, 4>("XMDOUBLE4 comparison");
    failures += Storage<XMDOUBLE4A, double, 4>("XMDOUBLE4A comparison");
    failures += Storage<XMLONGLONG2, int64_t, 2>("XMLONGLONG2 comparison");
    failures += Storage<XMLONGLONG3, int64_t, 3>("XMLONGLONG3 comparison");
    failures += Storage<XMLONGLONG4, int64_t, 4>("XMLONGLONG4 comparison");
    failures += Storage<XMULONGLONG2, uint64_t, 2>("XMULONGLONG2 comparison");
    failures += Storage<XMULONGLONG3, uint64_t, 3>("XMULONGLONG3 comparison");
    failures += Storage<XMULONGLONG4, uint64_t, 4>("XMULONGLONG4 comparison");
    failures += Storage<XMDOUBLE3X3, double, 9>("XMDOUBLE3X3 comparison");
    failures += Storage<XMDOUBLE4X3, double, 12>("XMDOUBLE4X3 comparison");
    failures += Storage<XMDOUBLE4X3A, double, 12>("XMDOUBLE4X3A comparison");
    failures += Storage<XMDOUBLE3X4, double, 12>("XMDOUBLE3X4 comparison");
    failures += Storage<XMDOUBLE3X4A, double, 12>("XMDOUBLE3X4A comparison");
    failures += Storage<XMDOUBLE4X4, double, 16>("XMDOUBLE4X4 comparison");
    failures += Storage<XMDOUBLE4X4A, double, 16>("XMDOUBLE4X4A comparison");
    const XMDOUBLE4 unordered(std::numeric_limits<double>::quiet_NaN(), 0, 0, 0);
    failures += !DoubleTest::Check((unordered <=> unordered) == std::partial_ordering::unordered
        && unordered != unordered, "XMDOUBLE4 unordered comparison");
    return failures ? 1 : 0;
}
