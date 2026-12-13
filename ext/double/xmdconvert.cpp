//-------------------------------------------------------------------------------------
// xmdconvert.cpp - DirectXMath Extensions Test Suite
//
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.
//-------------------------------------------------------------------------------------

// The narrow store tests observe FP exception flags in the inline conversion routines.
#if defined(__clang__) && !defined(__wasm__)
#pragma STDC FENV_ACCESS ON
#elif defined(_MSC_VER)
#pragma fenv_access(on)
#endif

#include "doubletest.h"
#include <cstdlib>
#include <cfenv>
#ifdef _MSC_VER
#include <malloc.h>
#endif

using namespace DirectX;
using namespace DoubleTest;

namespace
{
    bool InactiveStoreLanes()
    {
#if defined(FE_INVALID)
        std::fenv_t saved;
        if (std::feholdexcept(&saved) != 0) return false;
#endif
        volatile uint64_t signalingNaNBits = 0x7ff0000000000001ULL;
        volatile uint64_t oneBits = 0x3ff0000000000000ULL;
        const uint64_t signalingNaN = signalingNaNBits;
        const uint64_t one = oneBits;
        const XMDVECTOR xy = XMDVectorSetInt(one, one, signalingNaN, signalingNaN);
        const XMDVECTOR xyz = XMDVectorSetInt(one, one, one, signalingNaN);
        XMLONGLONG2 s2;
        XMLONGLONG3 s3;
        XMULONGLONG2 u2;
        XMULONGLONG3 u3;
        XMDStoreSLongLong2(&s2, xy);
        XMDStoreSLongLong3(&s3, xyz);
        XMDStoreULongLong2(&u2, xy);
        XMDStoreULongLong3(&u3, xyz);
        const bool passed = s2.x == 1 && s2.y == 1 && s3.x == 1 && s3.y == 1 && s3.z == 1 &&
            u2.x == 1 && u2.y == 1 && u3.x == 1 && u3.y == 1 && u3.z == 1;
#if defined(FE_INVALID)
        const bool invalid = !!std::fetestexcept(FE_INVALID);
        std::fesetenv(&saved);
        return passed && !invalid;
#else
        return passed;
#endif
    }
}

int DoubleTest::ConversionTests()
{
    int failures = !Check(InactiveStoreLanes(), "Integer stores ignore unused signaling NaN lanes");
    alignas(32) const uint64_t raw[2] = { 0x3ff0000000000001ULL, 0xc004000000000003ULL };
    const uint64_t first[4] = { raw[0], 0, 0, 0 };
    const uint64_t pair[4] = { raw[0], raw[1], 0, 0 };
    failures += !CheckBits("XMDLoadLongLong finite bits", XMDLoadLongLong(raw), first);
    failures += !CheckBits("XMDLoadLongLong2 finite bits", XMDLoadLongLong2(raw), pair);
    failures += !CheckBits("XMDLoadLongLong2A finite bits", XMDLoadLongLong2A(raw), pair);
    const double values[4] = { -1.25, 2.5, -7.75, 13.125 };
    const uint64_t bits[4] = { 0x7ff0000000000001ULL, 0x8000000000000000ULL,
        0x0123456789abcdefULL, 0xfff8000000000123ULL };
    const XMDVECTOR V = XMDVectorSet(values[0], values[1], values[2], values[3]);
    const XMDVECTOR B = XMDVectorSetInt(bits[0], bits[1], bits[2], bits[3]);
    failures += !CheckVector("XMDVectorSet", V, values, 0);
    failures += !CheckBits("XMDVectorSetInt", B, bits);
    failures += !Check(XMDVectorGetX(V) == values[0], "XMDVectorGetX");
    {
        double value = 0;
        XMDVectorGetXPtr(&value, V);
        failures += !Check(value == values[0], "XMDVectorGetXPtr");
    }
    failures += !Check(XMDVectorGetIntX(B) == bits[0], "XMDVectorGetIntX");
    {
        uint64_t value = 0;
        XMDVectorGetIntXPtr(&value, B);
        failures += !Check(value == bits[0], "XMDVectorGetIntXPtr");
    }
    {
        double expected[] = { values[0], values[0], values[0], values[0] };
        failures += !CheckVector("XMDVectorSplatX", XMDVectorSplatX(V), expected, 0);
        expected[0] = values[0]; expected[1] = values[1]; expected[2] = values[2]; expected[3] = values[3];
        expected[0] = 9.25;
        const double replacement = 9.25;
        failures += !CheckVector("XMDVectorSetX", XMDVectorSetX(V, replacement), expected, 0);
        failures += !CheckVector("XMDVectorSetXPtr", XMDVectorSetXPtr(V, &replacement), expected, 0);
        uint64_t expectedBits[] = { bits[0], bits[1], bits[2], bits[3] };
        const uint64_t replacementBits = 0xfff0000000000001ULL;
        expectedBits[0] = replacementBits;
        failures += !CheckBits("XMDVectorSetIntX", XMDVectorSetIntX(B, replacementBits), expectedBits);
        failures += !CheckBits("XMDVectorSetIntXPtr", XMDVectorSetIntXPtr(B, &replacementBits), expectedBits);
    }
    failures += !Check(XMDVectorGetY(V) == values[1], "XMDVectorGetY");
    {
        double value = 0;
        XMDVectorGetYPtr(&value, V);
        failures += !Check(value == values[1], "XMDVectorGetYPtr");
    }
    failures += !Check(XMDVectorGetIntY(B) == bits[1], "XMDVectorGetIntY");
    {
        uint64_t value = 0;
        XMDVectorGetIntYPtr(&value, B);
        failures += !Check(value == bits[1], "XMDVectorGetIntYPtr");
    }
    {
        double expected[] = { values[1], values[1], values[1], values[1] };
        failures += !CheckVector("XMDVectorSplatY", XMDVectorSplatY(V), expected, 0);
        expected[0] = values[0]; expected[1] = values[1]; expected[2] = values[2]; expected[3] = values[3];
        expected[1] = 9.25;
        const double replacement = 9.25;
        failures += !CheckVector("XMDVectorSetY", XMDVectorSetY(V, replacement), expected, 0);
        failures += !CheckVector("XMDVectorSetYPtr", XMDVectorSetYPtr(V, &replacement), expected, 0);
        uint64_t expectedBits[] = { bits[0], bits[1], bits[2], bits[3] };
        const uint64_t replacementBits = 0xfff0000000000001ULL;
        expectedBits[1] = replacementBits;
        failures += !CheckBits("XMDVectorSetIntY", XMDVectorSetIntY(B, replacementBits), expectedBits);
        failures += !CheckBits("XMDVectorSetIntYPtr", XMDVectorSetIntYPtr(B, &replacementBits), expectedBits);
    }
    failures += !Check(XMDVectorGetZ(V) == values[2], "XMDVectorGetZ");
    {
        double value = 0;
        XMDVectorGetZPtr(&value, V);
        failures += !Check(value == values[2], "XMDVectorGetZPtr");
    }
    failures += !Check(XMDVectorGetIntZ(B) == bits[2], "XMDVectorGetIntZ");
    {
        uint64_t value = 0;
        XMDVectorGetIntZPtr(&value, B);
        failures += !Check(value == bits[2], "XMDVectorGetIntZPtr");
    }
    {
        double expected[] = { values[2], values[2], values[2], values[2] };
        failures += !CheckVector("XMDVectorSplatZ", XMDVectorSplatZ(V), expected, 0);
        expected[0] = values[0]; expected[1] = values[1]; expected[2] = values[2]; expected[3] = values[3];
        expected[2] = 9.25;
        const double replacement = 9.25;
        failures += !CheckVector("XMDVectorSetZ", XMDVectorSetZ(V, replacement), expected, 0);
        failures += !CheckVector("XMDVectorSetZPtr", XMDVectorSetZPtr(V, &replacement), expected, 0);
        uint64_t expectedBits[] = { bits[0], bits[1], bits[2], bits[3] };
        const uint64_t replacementBits = 0xfff0000000000001ULL;
        expectedBits[2] = replacementBits;
        failures += !CheckBits("XMDVectorSetIntZ", XMDVectorSetIntZ(B, replacementBits), expectedBits);
        failures += !CheckBits("XMDVectorSetIntZPtr", XMDVectorSetIntZPtr(B, &replacementBits), expectedBits);
    }
    failures += !Check(XMDVectorGetW(V) == values[3], "XMDVectorGetW");
    {
        double value = 0;
        XMDVectorGetWPtr(&value, V);
        failures += !Check(value == values[3], "XMDVectorGetWPtr");
    }
    failures += !Check(XMDVectorGetIntW(B) == bits[3], "XMDVectorGetIntW");
    {
        uint64_t value = 0;
        XMDVectorGetIntWPtr(&value, B);
        failures += !Check(value == bits[3], "XMDVectorGetIntWPtr");
    }
    {
        double expected[] = { values[3], values[3], values[3], values[3] };
        failures += !CheckVector("XMDVectorSplatW", XMDVectorSplatW(V), expected, 0);
        expected[0] = values[0]; expected[1] = values[1]; expected[2] = values[2]; expected[3] = values[3];
        expected[3] = 9.25;
        const double replacement = 9.25;
        failures += !CheckVector("XMDVectorSetW", XMDVectorSetW(V, replacement), expected, 0);
        failures += !CheckVector("XMDVectorSetWPtr", XMDVectorSetWPtr(V, &replacement), expected, 0);
        uint64_t expectedBits[] = { bits[0], bits[1], bits[2], bits[3] };
        const uint64_t replacementBits = 0xfff0000000000001ULL;
        expectedBits[3] = replacementBits;
        failures += !CheckBits("XMDVectorSetIntW", XMDVectorSetIntW(B, replacementBits), expectedBits);
        failures += !CheckBits("XMDVectorSetIntWPtr", XMDVectorSetIntWPtr(B, &replacementBits), expectedBits);
    }
    for (size_t i = 0; i < 4; ++i)
    {
        double value = 0;
        uint64_t integer = 0;
        failures += !Check(XMDVectorGetByIndex(V, i) == values[i], "XMDVectorGetByIndex");
        failures += !Check(XMDVectorGetIntByIndex(B, i) == bits[i], "XMDVectorGetIntByIndex");
        XMDVectorGetByIndexPtr(&value, V, i);
        XMDVectorGetIntByIndexPtr(&integer, B, i);
        failures += !Check(value == values[i], "XMDVectorGetByIndexPtr");
        failures += !Check(integer == bits[i], "XMDVectorGetIntByIndexPtr");
        double expected[] = { values[0], values[1], values[2], values[3] };
        expected[i] = 9.25;
        const double replacement = 9.25;
        failures += !CheckVector("XMDVectorSetByIndexPtr", XMDVectorSetByIndexPtr(V, &replacement, i), expected, 0);
        uint64_t expectedBits[] = { bits[0], bits[1], bits[2], bits[3] };
        const uint64_t replacementBits = 0xfff0000000000001ULL;
        expectedBits[i] = replacementBits;
        failures += !CheckBits("XMDVectorSetIntByIndexPtr", XMDVectorSetIntByIndexPtr(B, &replacementBits, i), expectedBits);
        const double replicate[] = { values[i], values[i], values[i], values[i] };
        const uint64_t replicateBits[] = { bits[i], bits[i], bits[i], bits[i] };
        failures += !CheckVector("XMDVectorReplicate", XMDVectorReplicate(values[i]), replicate, 0);
        failures += !CheckVector("XMDVectorReplicatePtr", XMDVectorReplicatePtr(values + i), replicate, 0);
        failures += !CheckBits("XMDVectorReplicateInt", XMDVectorReplicateInt(bits[i]), replicateBits);
        failures += !CheckBits("XMDVectorReplicateIntPtr", XMDVectorReplicateIntPtr(bits + i), replicateBits);
    }
    {
        const uint64_t expected[] = { 0, 0, 0, 0 };
        failures += !CheckBits("XMDVectorZero", XMDVectorZero(), expected);
    }
    {
        const uint64_t expected[] = { 0, 0, 0, 0 };
        failures += !CheckBits("XMDVectorFalseInt", XMDVectorFalseInt(), expected);
    }
    {
        const uint64_t expected[] = { UINT64_MAX, UINT64_MAX, UINT64_MAX, UINT64_MAX };
        failures += !CheckBits("XMDVectorTrueInt", XMDVectorTrueInt(), expected);
    }
    {
        const uint64_t expected[] = { 0x3ff0000000000000ULL, 0x3ff0000000000000ULL, 0x3ff0000000000000ULL, 0x3ff0000000000000ULL };
        failures += !CheckBits("XMDVectorSplatOne", XMDVectorSplatOne(), expected);
    }
    {
        const uint64_t expected[] = { 0x7ff0000000000000ULL, 0x7ff0000000000000ULL, 0x7ff0000000000000ULL, 0x7ff0000000000000ULL };
        failures += !CheckBits("XMDVectorSplatInfinity", XMDVectorSplatInfinity(), expected);
    }
    {
        const uint64_t expected[] = { 0x7ff8000000000000ULL, 0x7ff8000000000000ULL, 0x7ff8000000000000ULL, 0x7ff8000000000000ULL };
        failures += !CheckBits("XMDVectorSplatQNaN", XMDVectorSplatQNaN(), expected);
    }
    {
        const uint64_t expected[] = { 0x3cb0000000000000ULL, 0x3cb0000000000000ULL, 0x3cb0000000000000ULL, 0x3cb0000000000000ULL };
        failures += !CheckBits("XMDVectorSplatEpsilon", XMDVectorSplatEpsilon(), expected);
    }
    {
        const uint64_t expected[] = { 0x8000000000000000ULL, 0x8000000000000000ULL, 0x8000000000000000ULL, 0x8000000000000000ULL };
        failures += !CheckBits("XMDVectorSplatSignMask", XMDVectorSplatSignMask(), expected);
    }
    // Every output word and both neighboring guards are checked.
    for (size_t offset = 0; offset < 4; ++offset)
    {
        XM_ALIGNED_DATA(32) uint64_t sandbox[16];
        for (auto& word : sandbox) word = 0xdeadbeefdeadbeefULL;
        uint64_t* destination = sandbox + 4 + offset;
        XMDStoreLongLong3(destination, B);
        bool passed = true;
        for (size_t i = 0; i < 16; ++i)
            passed = passed && sandbox[i] == ((i >= 4 + offset && i < 7 + offset) ? bits[i - 4 - offset] : 0xdeadbeefdeadbeefULL);
        failures += !Check(passed, "XMDStoreLongLong3 guards");
    }
    for (size_t count = 3; count <= 4; ++count)
    {
        XM_ALIGNED_DATA(32) uint64_t sandbox[12];
        for (auto& word : sandbox) word = 0xdeadbeefdeadbeefULL;
        if (count == 3) XMDStoreLongLong3A(sandbox + 4, B);
        else XMDStoreLongLong4A(sandbox + 4, B);
        bool passed = true;
        for (size_t i = 0; i < 12; ++i)
            passed = passed && sandbox[i] == ((i >= 4 && i < 4 + count) ? bits[i - 4] : 0xdeadbeefdeadbeefULL);
        failures += !Check(passed, count == 3 ? "XMDStoreLongLong3A guards" : "XMDStoreLongLong4A guards");
    }
    // Allocate precisely three words so ASan catches an aligned 32-byte overread.
    void* allocation = nullptr;
#ifdef _MSC_VER
    allocation = _aligned_malloc(3 * sizeof(uint64_t), 32);
#else
    if (posix_memalign(&allocation, 32, 3 * sizeof(uint64_t)) != 0) allocation = nullptr;
#endif
    if (allocation)
    {
        auto data = static_cast<uint64_t*>(allocation);
        for (size_t i = 0; i < 3; ++i) data[i] = bits[i];
        const uint64_t expected[] = { bits[0], bits[1], bits[2], 0 };
        failures += !CheckBits("XMDLoadLongLong3A exact allocation", XMDLoadLongLong3A(data), expected);
#ifdef _MSC_VER
        _aligned_free(allocation);
#else
        std::free(allocation);
#endif
    }
    else
        failures += !Check(false, "aligned allocation");
    const double boundaries[] = { (std::numeric_limits<double>::max)(), -(std::numeric_limits<double>::max)(),
        static_cast<double>(std::numeric_limits<float>::denorm_min()),
        static_cast<double>(std::numeric_limits<float>::denorm_min()) * 0.25 };
    XMFLOAT4 converted;
    XMStoreFloat4(&converted, XMConvertVectorDoubleToFloat(XMDVectorSet(boundaries[0], boundaries[1], boundaries[2], boundaries[3])));
    failures += !Check(std::isinf(converted.x) && converted.x > 0 && std::isinf(converted.y) && converted.y < 0
        && converted.z == std::numeric_limits<float>::denorm_min() && converted.w == 0, "XMConvertVectorDoubleToFloat range");
    return failures;
}
