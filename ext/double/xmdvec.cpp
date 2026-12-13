//-------------------------------------------------------------------------------------
// xmdvec.cpp - DirectXMath Extensions Test Suite
//
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.
//-------------------------------------------------------------------------------------

#include "doubletest.h"

using namespace DirectX;
using namespace DoubleTest;

namespace
{
    using Unary = XMDVECTOR(XM_CALLCONV*)(FXMDVECTOR);

    struct UnaryTest
    {
        const char* name;
        Unary function;
        double (*reference)(double);
        uint64_t ulps;
    };

    double SinReference(double x) { double s, c; ReferenceSinCos(x, s, c); return s; }
    double CosReference(double x) { double s, c; ReferenceSinCos(x, s, c); return c; }
    double TanReference(double x) { double s, c; ReferenceSinCos(x, s, c); return s / c; }
    double Exp10(double value) { return std::pow(10.0, value); }
    double Reciprocal(double value) { return 1.0 / value; }
    double ReciprocalSqrt(double value) { return 1.0 / std::sqrt(value); }
    double RoundEven(double value)
    {
        if (!std::isfinite(value) || std::fabs(value) >= 4503599627370496.0)
            return value;
        const double lower = std::floor(value);
        const double fraction = value - lower;
        if (fraction < 0.5) return lower;
        if (fraction > 0.5) return lower + 1.0;
        return std::fmod(lower, 2.0) == 0.0 ? lower : lower + 1.0;
    }

    const UnaryTest unaryTests[] =
    {
        { "XMDVectorExp2", XMDVectorExp2, std::exp2, 8 },
        { "XMDVectorExp", XMDVectorExp, std::exp2, 8 },
        { "XMDVectorExpE", XMDVectorExpE, std::exp, 8 },
        { "XMDVectorExp10", XMDVectorExp10, Exp10, 8 },
        { "XMDVectorLog2", XMDVectorLog2, std::log2, 8 },
        { "XMDVectorLog", XMDVectorLog, std::log2, 8 },
        { "XMDVectorLogE", XMDVectorLogE, std::log, 8 },
        { "XMDVectorLog10", XMDVectorLog10, std::log10, 8 },
        { "XMDVectorSin", XMDVectorSin, SinReference, 8 },
        { "XMDVectorCos", XMDVectorCos, CosReference, 8 },
        { "XMDVectorTan", XMDVectorTan, TanReference, 8 },
        { "XMDVectorSinEst", XMDVectorSinEst, SinReference, 8 },
        { "XMDVectorCosEst", XMDVectorCosEst, CosReference, 8 },
        { "XMDVectorTanEst", XMDVectorTanEst, TanReference, 8 },
        { "XMDVectorSinH", XMDVectorSinH, std::sinh, 8 },
        { "XMDVectorCosH", XMDVectorCosH, std::cosh, 8 },
        { "XMDVectorTanH", XMDVectorTanH, std::tanh, 8 },
        { "XMDVectorASin", XMDVectorASin, std::asin, 8 },
        { "XMDVectorACos", XMDVectorACos, std::acos, 8 },
        { "XMDVectorATan", XMDVectorATan, std::atan, 8 },
        { "XMDVectorASinEst", XMDVectorASinEst, std::asin, 8 },
        { "XMDVectorACosEst", XMDVectorACosEst, std::acos, 8 },
        { "XMDVectorATanEst", XMDVectorATanEst, std::atan, 8 },
        { "XMDVectorReciprocal", XMDVectorReciprocal, Reciprocal, 0 },
        { "XMDVectorReciprocalEst", XMDVectorReciprocalEst, Reciprocal, 0 },
        { "XMDVectorReciprocalSqrt", XMDVectorReciprocalSqrt, ReciprocalSqrt, 1 },
        { "XMDVectorReciprocalSqrtEst", XMDVectorReciprocalSqrtEst, ReciprocalSqrt, 1 },
        { "XMDVectorSqrt", XMDVectorSqrt, std::sqrt, 0 },
        { "XMDVectorSqrtEst", XMDVectorSqrtEst, std::sqrt, 0 },
        { "XMDVectorAbs", XMDVectorAbs, std::fabs, 0 },
        { "XMDVectorRound", XMDVectorRound, RoundEven, 0 },
        { "XMDVectorFloor", XMDVectorFloor, std::floor, 0 },
        { "XMDVectorCeiling", XMDVectorCeiling, std::ceil, 0 },
        { "XMDVectorTruncate", XMDVectorTruncate, std::trunc, 0 },
    };

    int TestMath()
    {
        const double special[] = { 0.0, -0.0, 1.0, -1.0, 0.5, -0.5, 1.5, -1.5,
            2.5, -2.5, 4503599627370495.5, -4503599627370495.5,
            4503599627370496.0, -4503599627370496.0, 1024.0, -1075.0,
            (std::numeric_limits<double>::max)(), (std::numeric_limits<double>::min)(),
            std::numeric_limits<double>::denorm_min(), std::numeric_limits<double>::infinity(),
            -std::numeric_limits<double>::infinity(), std::numeric_limits<double>::quiet_NaN(),
            std::nextafter(0.5, 0.0), std::nextafter(1.0, 0.0), std::nextafter(1.0, 2.0) };
        int failures = 0;
        for (const auto& test : unaryTests)
        {
            bool passed = true;
            for (size_t i = 0; i < 300 && passed; ++i)
            {
                double input[4], expected[4];
                for (size_t lane = 0; lane < 4; ++lane)
                {
                    const size_t n = i * 4 + lane;
                    input[lane] = n < sizeof(special) / sizeof(special[0]) ? special[n]
                        : (static_cast<double>(n) - 600.0) / 73.0;
                    expected[lane] = test.reference(input[lane]);
                }
                passed = CheckVector(test.name, test.function(XMDVectorSet(input[0], input[1], input[2], input[3])), expected, test.ulps);
            }
            failures += !passed;
        }
        for (size_t i = 0; i < 200; ++i)
        {
            double a[4], b[4], p[4], angle[4];
            for (size_t lane = 0; lane < 4; ++lane)
            {
                a[lane] = (static_cast<double>(i) - 90.0 + static_cast<double>(lane)) / 19.0;
                b[lane] = (static_cast<double>(i) - 70.0 - static_cast<double>(lane)) / 23.0;
                p[lane] = std::pow(a[lane], b[lane]);
                angle[lane] = std::atan2(a[lane], b[lane]);
            }
            const XMDVECTOR A = XMDVectorSet(a[0], a[1], a[2], a[3]);
            const XMDVECTOR B = XMDVectorSet(b[0], b[1], b[2], b[3]);
            failures += !CheckVector("XMDVectorPow", XMDVectorPow(A, B), p);
            failures += !CheckVector("XMDVectorATan2", XMDVectorATan2(A, B), angle);
            failures += !CheckVector("XMDVectorATan2Est", XMDVectorATan2Est(A, B), angle);
        }
        return failures;
    }

    const uint64_t source[8] = { 0x7ff8000000000123ULL, 0x8000000000000000ULL,
        0xfff0000000000000ULL, 0x0123456789abcdefULL, 0x7ff0000000000001ULL,
        0x3ff0000000000000ULL, 0xfedcba9876543210ULL, 0xffffffffffffffffULL };

    template<unsigned Begin, unsigned Count> struct Permutes
    {
        static int Run(FXMDVECTOR A, FXMDVECTOR B)
        {
            return Permutes<Begin, Count / 2>::Run(A, B)
                + Permutes<Begin + Count / 2, Count - Count / 2>::Run(A, B);
        }
    };
    template<unsigned N> struct Permutes<N, 1>
    {
        static int Run(FXMDVECTOR A, FXMDVECTOR B)
        {
            const uint64_t expected[] = { source[N & 7], source[(N >> 3) & 7], source[(N >> 6) & 7], source[(N >> 9) & 7] };
            return !CheckBits("XMDVectorPermute template", XMDVectorPermute<N & 7, (N >> 3) & 7, (N >> 6) & 7, (N >> 9) & 7>(A, B), expected);
        }
    };

    template<unsigned N> struct Inserts
    {
        static int Run(FXMDVECTOR A, FXMDVECTOR B)
        {
            const unsigned rotation = N & 3;
            const unsigned mask = N >> 2;
            uint64_t expected[4];
            for (size_t lane = 0; lane < 4; ++lane)
                expected[lane] = (mask & (1U << lane)) ? source[4 + ((rotation + lane) & 3)] : source[lane];
            return !CheckBits("XMDVectorInsert template", XMDVectorInsert<N & 3, (N >> 2) & 1, (N >> 3) & 1, (N >> 4) & 1, (N >> 5) & 1>(A, B), expected)
                + Inserts<N - 1>::Run(A, B);
        }
    };
    template<> struct Inserts<0>
    {
        static int Run(FXMDVECTOR A, FXMDVECTOR B)
        { return !CheckBits("XMDVectorInsert template", XMDVectorInsert<0, 0, 0, 0, 0>(A, B), source); }
    };

    template<unsigned R> int Rotates(FXMDVECTOR A, FXMDVECTOR B)
    {
        uint64_t left[4], right[4], shift[4];
        for (size_t lane = 0; lane < 4; ++lane)
        {
            left[lane] = source[(R + lane) & 3];
            right[lane] = source[(4 - R + lane) & 3];
            shift[lane] = source[R + lane];
        }
        return !CheckBits("XMDVectorRotateLeft template", XMDVectorRotateLeft<R>(A), left)
            + !CheckBits("XMDVectorRotateRight template", XMDVectorRotateRight<R>(A), right)
            + !CheckBits("XMDVectorShiftLeft template", XMDVectorShiftLeft<R>(A, B), shift);
    }

    int TestPermutes()
    {
        const XMDVECTOR A = XMDLoadLongLong4(source);
        const XMDVECTOR B = XMDLoadLongLong4(source + 4);
        int failures = Permutes<0, 4096>::Run(A, B) + Inserts<63>::Run(A, B);
        failures += Rotates<0>(A, B) + Rotates<1>(A, B) + Rotates<2>(A, B) + Rotates<3>(A, B);
        for (volatile uint32_t n = 0; n < 4096; ++n)
        {
            const uint32_t x = n & 7, y = (n >> 3) & 7, z = (n >> 6) & 7, w = (n >> 9) & 7;
            const uint64_t expected[] = { source[x], source[y], source[z], source[w] };
            failures += !CheckBits("XMDVectorPermute runtime", XMDVectorPermute(A, B, x, y, z, w), expected);
        }
        for (uint32_t r = 0; r < 4; ++r)
        {
            uint64_t left[4], right[4], shift[4];
            for (uint32_t lane = 0; lane < 4; ++lane)
            {
                left[lane] = source[(r + lane) & 3];
                right[lane] = source[(4 - r + lane) & 3];
                shift[lane] = source[r + lane];
            }
            failures += !CheckBits("XMDVectorRotateLeft", XMDVectorRotateLeft(A, r), left);
            failures += !CheckBits("XMDVectorRotateRight", XMDVectorRotateRight(A, r), right);
            failures += !CheckBits("XMDVectorShiftLeft", XMDVectorShiftLeft(A, B, r), shift);
            for (uint32_t mask = 0; mask < 16; ++mask)
            {
                uint64_t expected[4];
                for (uint32_t lane = 0; lane < 4; ++lane)
                    expected[lane] = (mask & (1U << lane)) ? source[4 + ((r + lane) & 3)] : source[lane];
                failures += !CheckBits("XMDVectorInsert", XMDVectorInsert(A, B, r, mask & 1, (mask >> 1) & 1, (mask >> 2) & 1, (mask >> 3) & 1), expected);
            }
        }
        const uint64_t xy[] = { source[0], source[4], source[1], source[5] };
        const uint64_t zw[] = { source[2], source[6], source[3], source[7] };
        failures += !CheckBits("XMDVectorMergeXY", XMDVectorMergeXY(A, B), xy);
        failures += !CheckBits("XMDVectorMergeZW", XMDVectorMergeZW(A, B), zw);
        const uint64_t masks[] = { 0x123456789abcdef0ULL, 0x5555555555555555ULL, 0x8000000000000001ULL, 0xffff0000ffff0000ULL };
        uint64_t expected[4];
        for (size_t i = 0; i < 4; ++i)
            expected[i] = (source[i] & ~masks[i]) | (source[i + 4] & masks[i]);
        failures += !CheckBits("XMDVectorSelect partial masks", XMDVectorSelect(A, B, XMDLoadLongLong4(masks)), expected);
        return failures;
    }

    using Binary = XMDVECTOR(XM_CALLCONV*)(FXMDVECTOR, FXMDVECTOR);
    using Record = XMDVECTOR(XM_CALLCONV*)(uint32_t*, FXMDVECTOR, FXMDVECTOR);
    enum Comparison { Equal, NotEqual, EqualInt, NotEqualInt, Greater, GreaterEqual, Less, LessEqual, InBounds };
    struct ComparisonTest { const char* name; Binary function; Record record; Comparison kind; };
    const ComparisonTest comparisonTests[] =
    {
        { "XMDVectorEqual", XMDVectorEqual, XMDVectorEqualR, Equal },
        { "XMDVectorNotEqual", XMDVectorNotEqual, nullptr, NotEqual },
        { "XMDVectorEqualInt", XMDVectorEqualInt, XMDVectorEqualIntR, EqualInt },
        { "XMDVectorNotEqualInt", XMDVectorNotEqualInt, nullptr, NotEqualInt },
        { "XMDVectorGreater", XMDVectorGreater, XMDVectorGreaterR, Greater },
        { "XMDVectorGreaterOrEqual", XMDVectorGreaterOrEqual, XMDVectorGreaterOrEqualR, GreaterEqual },
        { "XMDVectorLess", XMDVectorLess, nullptr, Less },
        { "XMDVectorLessOrEqual", XMDVectorLessOrEqual, nullptr, LessEqual },
        { "XMDVectorInBounds", XMDVectorInBounds, XMDVectorInBoundsR, InBounds },
    };

    bool CompareLane(double a, double b, Comparison kind)
    {
        switch (kind)
        {
        case Equal: return a == b;
        case NotEqual: return a != b;
        case EqualInt: return Bits(a) == Bits(b);
        case NotEqualInt: return Bits(a) != Bits(b);
        case Greater: return a > b;
        case GreaterEqual: return a >= b;
        case Less: return a < b;
        case LessEqual: return a <= b;
        case InBounds: return a >= -b && a <= b;
        }
        return false;
    }

    int TestComparisons()
    {
        int failures = 0;
        const double values[] = { -0.0, 0.0, -2.0, 1.0, 2.0, 2.125,
            std::numeric_limits<double>::infinity(), -std::numeric_limits<double>::infinity(),
            FromBits(0x7ff8000000001234ULL), FromBits(0x7ff8000000005678ULL) };
        for (const auto& test : comparisonTests)
        {
            for (size_t a = 0; a < 10; ++a)
            {
                for (size_t b = 0; b < 10; ++b)
                {
                    double lhs[4], rhs[4];
                    uint64_t expected[4];
                    unsigned matches = 0;
                    for (size_t lane = 0; lane < 4; ++lane)
                    {
                        lhs[lane] = values[(a + lane) % 10];
                        rhs[lane] = values[(b + lane * (a & 1)) % 10];
                        const bool equal = CompareLane(lhs[lane], rhs[lane], test.kind);
                        expected[lane] = equal ? UINT64_MAX : 0;
                        matches += equal ? 1U : 0U;
                    }
                    const XMDVECTOR A = XMDVectorSet(lhs[0], lhs[1], lhs[2], lhs[3]);
                    const XMDVECTOR B = XMDVectorSet(rhs[0], rhs[1], rhs[2], rhs[3]);
                    failures += !CheckBits(test.name, test.function(A, B), expected);
                    if (test.record)
                    {
                        uint32_t record = UINT32_MAX;
                        failures += !CheckBits(test.name, test.record(&record, A, B), expected);
                        // InBoundsR reports only the all-in-bounds bit.
                        const uint32_t wanted = test.kind == InBounds
                            ? (matches == 4 ? XM_CRMASK_CR6BOUNDS : 0)
                            : (matches == 4 ? XM_CRMASK_CR6TRUE : matches == 0 ? XM_CRMASK_CR6FALSE : 0);
                        failures += !Check(record == wanted, test.name);
                    }
                }
            }
        }
        for (size_t offset = 0; offset < 10; ++offset)
        {
            double lanes[4];
            uint64_t nan[4], inf[4];
            for (size_t lane = 0; lane < 4; ++lane)
            {
                lanes[lane] = values[(offset + lane) % 10];
                nan[lane] = std::isnan(lanes[lane]) ? UINT64_MAX : 0;
                inf[lane] = std::isinf(lanes[lane]) ? UINT64_MAX : 0;
            }
            const XMDVECTOR V = XMDVectorSet(lanes[0], lanes[1], lanes[2], lanes[3]);
            failures += !CheckBits("XMDVectorIsNaN", XMDVectorIsNaN(V), nan);
            failures += !CheckBits("XMDVectorIsInfinite", XMDVectorIsInfinite(V), inf);
            failures += !Check(XMDVector2IsNaN(V) == (nan[0] || nan[1]), "XMDVector2IsNaN");
            failures += !Check(XMDVector3IsNaN(V) == (nan[0] || nan[1] || nan[2]), "XMDVector3IsNaN");
            failures += !Check(XMDVector4IsNaN(V) == (nan[0] || nan[1] || nan[2] || nan[3]), "XMDVector4IsNaN");
            failures += !Check(XMDVector2IsInfinite(V) == (inf[0] || inf[1]), "XMDVector2IsInfinite");
            failures += !Check(XMDVector3IsInfinite(V) == (inf[0] || inf[1] || inf[2]), "XMDVector3IsInfinite");
            failures += !Check(XMDVector4IsInfinite(V) == (inf[0] || inf[1] || inf[2] || inf[3]), "XMDVector4IsInfinite");
        }
        const XMDVECTOR V = XMDVectorSet(1, -2, 3, -4), epsilon = XMDVectorSet(0.125, 0.25, 0.5, 1);
        for (size_t lane = 0; lane < 4; ++lane)
        {
            const XMDVECTOR B = XMDVectorSetByIndex(V, XMDVectorGetByIndex(V, lane) + XMDVectorGetByIndex(epsilon, lane), lane);
            uint64_t all[] = { UINT64_MAX, UINT64_MAX, UINT64_MAX, UINT64_MAX };
            failures += !CheckBits("XMDVectorNearEqual boundary", XMDVectorNearEqual(V, B, epsilon), all);
            const XMDVECTOR C = XMDVectorSetByIndex(B, std::nextafter(XMDVectorGetByIndex(B, lane), INFINITY), lane);
            all[lane] = 0;
            failures += !CheckBits("XMDVectorNearEqual outside", XMDVectorNearEqual(V, C, epsilon), all);
            failures += !Check(XMDVector2NearEqual(V, C, epsilon) == (lane >= 2), "XMDVector2NearEqual");
            failures += !Check(XMDVector3NearEqual(V, C, epsilon) == (lane >= 3), "XMDVector3NearEqual");
            failures += !Check(!XMDVector4NearEqual(V, C, epsilon), "XMDVector4NearEqual");
        }
        const XMDVECTOR A = XMDLoadLongLong4(source), B = XMDLoadLongLong4(source + 4);
        const Binary bits[] = { XMDVectorAndInt, XMDVectorAndCInt, XMDVectorOrInt, XMDVectorNorInt, XMDVectorXorInt };
        const char* names[] = { "XMDVectorAndInt", "XMDVectorAndCInt", "XMDVectorOrInt", "XMDVectorNorInt", "XMDVectorXorInt" };
        for (size_t op = 0; op < 5; ++op)
        {
            uint64_t expected[4];
            for (size_t lane = 0; lane < 4; ++lane)
            {
                const uint64_t x = source[lane], y = source[lane + 4];
                expected[lane] = op == 0 ? x & y : op == 1 ? x & ~y : op == 2 ? x | y : op == 3 ? ~(x | y) : x ^ y;
            }
            failures += !CheckBits(names[op], bits[op](A, B), expected);
        }
        return failures;
    }

    int TestArithmetic()
    {
        int failures = 0;
        for (uint32_t exponent = 0; exponent < 64; ++exponent)
        {
            for (int value : { -16, -1, 0, 1, 15 })
            {
                const double scaled = std::ldexp(static_cast<double>(value), -static_cast<int>(exponent));
                const double lanes[] = { scaled, scaled, scaled, scaled };
                failures += !CheckVector("XMDVectorSplatConstant", XMDVectorSplatConstant(value, exponent), lanes, 0);
            }
        }
        const double a[] = { 1, -2, 3, -4 }, b[] = { -8, 4, 2, -1 }, c[] = { 7, -5, 11, 13 }, d[] = { -3, 6, 17, -9 };
        const XMDVECTOR A = XMDVectorSet(a[0], a[1], a[2], a[3]);
        const XMDVECTOR B = XMDVectorSet(b[0], b[1], b[2], b[3]);
        const XMDVECTOR C = XMDVectorSet(c[0], c[1], c[2], c[3]);
        const XMDVECTOR D = XMDVectorSet(d[0], d[1], d[2], d[3]);
        const Binary ops[] = { XMDVectorAdd, XMDVectorSubtract, XMDVectorMultiply, XMDVectorDivide, XMDVectorMin, XMDVectorMax };
        const char* names[] = { "XMDVectorAdd", "XMDVectorSubtract", "XMDVectorMultiply", "XMDVectorDivide", "XMDVectorMin", "XMDVectorMax" };
        double expected[4];
        for (size_t op = 0; op < 6; ++op)
        {
            for (size_t i = 0; i < 4; ++i)
                expected[i] = op == 0 ? a[i] + b[i] : op == 1 ? a[i] - b[i] : op == 2 ? a[i] * b[i]
                    : op == 3 ? a[i] / b[i] : op == 4 ? (a[i] < b[i] ? a[i] : b[i]) : (a[i] > b[i] ? a[i] : b[i]);
            failures += !CheckVector(names[op], ops[op](A, B), expected, 0);
        }
        for (size_t i = 0; i < 4; ++i) expected[i] = a[i] * 1.25;
        failures += !CheckVector("XMDVectorScale", XMDVectorScale(A, 1.25), expected, 0);
        for (size_t i = 0; i < 4; ++i) expected[i] = a[i] * b[i] + c[i];
        failures += !CheckVector("XMDVectorMultiplyAdd", XMDVectorMultiplyAdd(A, B, C), expected, 0);
        for (size_t i = 0; i < 4; ++i) expected[i] = c[i] - a[i] * b[i];
        failures += !CheckVector("XMDVectorNegativeMultiplySubtract", XMDVectorNegativeMultiplySubtract(A, B, C), expected, 0);
        for (auto& v : expected) v = -2;
        failures += !CheckVector("XMDVectorSum", XMDVectorSum(A), expected, 0);
        const XMDVECTOR cancellation = XMDVectorSet(1.e16, 1, -1.e16, 1);
#if defined(_XM_DOUBLE_NO_INTRINSICS_)
        const double sum[4] = { 1, 1, 1, 1 };
#else
        const double sum[4] = {};
#endif
        failures += !CheckVector("XMDVectorSum cancellation order", XMDVectorSum(cancellation), sum, 0);
        const double reduced[] = { 0.125, -0.25, 0.5, -0.75 };
        failures += !CheckVector("XMDVectorModAngles", XMDVectorModAngles(
            XMDVectorSet(0.125, -0.25, 0.5 + XMD_2PI, -0.75 - XMD_2PI)), reduced, 0);
        for (int n = -4; n <= 12; ++n)
        {
            const double t = n / 8.0, t2 = t * t, t3 = t2 * t;
            const XMDVECTOR T = XMDVectorReplicate(t);
            for (size_t i = 0; i < 4; ++i) expected[i] = (1 - t) * a[i] + t * b[i];
            failures += !CheckVector("XMDVectorLerp", XMDVectorLerp(A, B, t), expected, 0);
            failures += !CheckVector("XMDVectorLerpV", XMDVectorLerpV(A, B, T), expected, 0);
            for (size_t i = 0; i < 4; ++i)
                expected[i] = (2 * t3 - 3 * t2 + 1) * a[i] + (t3 - 2 * t2 + t) * b[i]
                    + (-2 * t3 + 3 * t2) * c[i] + (t3 - t2) * d[i];
            failures += !CheckVector("XMDVectorHermite", XMDVectorHermite(A, B, C, D, t), expected, 0);
            failures += !CheckVector("XMDVectorHermiteV", XMDVectorHermiteV(A, B, C, D, T), expected, 0);
            for (size_t i = 0; i < 4; ++i)
                expected[i] = 0.5 * ((-t3 + 2 * t2 - t) * a[i] + (3 * t3 - 5 * t2 + 2) * b[i]
                    + (-3 * t3 + 4 * t2 + t) * c[i] + (t3 - t2) * d[i]);
            failures += !CheckVector("XMDVectorCatmullRom", XMDVectorCatmullRom(A, B, C, D, t), expected, 0);
            failures += !CheckVector("XMDVectorCatmullRomV", XMDVectorCatmullRomV(A, B, C, D, T), expected, 0);
            for (size_t i = 0; i < 4; ++i) expected[i] = (1 - t - 0.25) * a[i] + t * b[i] + 0.25 * c[i];
            failures += !CheckVector("XMDVectorBaryCentric", XMDVectorBaryCentric(A, B, C, t, 0.25), expected, 0);
            failures += !CheckVector("XMDVectorBaryCentricV", XMDVectorBaryCentricV(A, B, C, T, XMDVectorReplicate(0.25)), expected, 0);
        }
#ifndef _XM_DOUBLE_NO_XMDVECTOR_OVERLOADS_
        for (size_t i = 0; i < 4; ++i) expected[i] = a[i];
        failures += !CheckVector("XMDVECTOR unary +", +A, expected, 0);
        for (size_t i = 0; i < 4; ++i) expected[i] = -a[i];
        failures += !CheckVector("XMDVECTOR unary -", -A, expected, 0);
        XMDVECTOR R = A;
        for (size_t i = 0; i < 4; ++i) expected[i] = a[i] + b[i];
        failures += !CheckVector("XMDVECTOR +", A + B, expected, 0);
        failures += !CheckVector("XMDVECTOR +=", R += B, expected, 0);
        R = A;
        for (size_t i = 0; i < 4; ++i) expected[i] = a[i] - b[i];
        failures += !CheckVector("XMDVECTOR -", A - B, expected, 0);
        failures += !CheckVector("XMDVECTOR -=", R -= B, expected, 0);
        R = A;
        for (size_t i = 0; i < 4; ++i) expected[i] = a[i] * b[i];
        failures += !CheckVector("XMDVECTOR *", A * B, expected, 0);
        failures += !CheckVector("XMDVECTOR *=", R *= B, expected, 0);
        R = A;
        for (size_t i = 0; i < 4; ++i) expected[i] = a[i] / b[i];
        failures += !CheckVector("XMDVECTOR /", A / B, expected, 0);
        failures += !CheckVector("XMDVECTOR /=", R /= B, expected, 0);
        R = A;
        for (size_t i = 0; i < 4; ++i) expected[i] = a[i] * 1.25;
        failures += !CheckVector("XMDVECTOR * scalar", A * 1.25, expected, 0);
        failures += !CheckVector("XMDVECTOR scalar *", 1.25 * A, expected, 0);
        failures += !CheckVector("XMDVECTOR *= scalar", R *= 1.25, expected, 0);
        R = A;
        for (size_t i = 0; i < 4; ++i) expected[i] = a[i] / 2;
        failures += !CheckVector("XMDVECTOR / scalar", A / 2.0, expected, 0);
        failures += !CheckVector("XMDVECTOR /= scalar", R /= 2.0, expected, 0);
#endif
        return failures;
    }
}

int DoubleTest::VectorTests()
{
    return TestMath() + TestPermutes() + TestComparisons() + TestArithmetic();
}
