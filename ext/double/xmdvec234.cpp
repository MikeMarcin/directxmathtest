//-------------------------------------------------------------------------------------
// xmdvec234.cpp - DirectXMath Extensions Test Suite
//
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.
//-------------------------------------------------------------------------------------

#include "doubletest.h"
#include <type_traits>

using namespace DirectX;
using namespace DoubleTest;

namespace
{
    using Unary = XMDVECTOR(XM_CALLCONV*)(FXMDVECTOR);
    using Binary = XMDVECTOR(XM_CALLCONV*)(FXMDVECTOR, FXMDVECTOR);
    using Clamp = XMDVECTOR(XM_CALLCONV*)(FXMDVECTOR, double, double);
    using ClampV = XMDVECTOR(XM_CALLCONV*)(FXMDVECTOR, FXMDVECTOR, FXMDVECTOR);
    struct GeometryTest
    {
        const char* name;
        unsigned dimensions;
        Binary dot;
        Unary lengthSq, length, reciprocalLength, normalize, normalizeEst;
        Clamp clamp;
        ClampV clampV;
        Binary reflect, angle;
    };
    const GeometryTest geometryTests[] =
    {
        { "XMDVector2", 2, XMDVector2Dot, XMDVector2LengthSq, XMDVector2Length, XMDVector2ReciprocalLength,
            XMDVector2Normalize, XMDVector2NormalizeEst, XMDVector2ClampLength, XMDVector2ClampLengthV,
            XMDVector2Reflect, XMDVector2AngleBetweenVectors },
        { "XMDVector3", 3, XMDVector3Dot, XMDVector3LengthSq, XMDVector3Length, XMDVector3ReciprocalLength,
            XMDVector3Normalize, XMDVector3NormalizeEst, XMDVector3ClampLength, XMDVector3ClampLengthV,
            XMDVector3Reflect, XMDVector3AngleBetweenVectors },
        { "XMDVector4", 4, XMDVector4Dot, XMDVector4LengthSq, XMDVector4Length, XMDVector4ReciprocalLength,
            XMDVector4Normalize, XMDVector4NormalizeEst, XMDVector4ClampLength, XMDVector4ClampLengthV,
            XMDVector4Reflect, XMDVector4AngleBetweenVectors },
    };

    enum class StreamOperation { Transform, Normal, Coord, Project, Unproject };

    template<class T, size_t Padding> struct StreamSlot { T value; double padding[Padding]; };
    template<class T> struct StreamSlot<T, 0> { T value; };

    template<class T, size_t Padding>
    bool CheckStreamOutput(const char* name, const StreamSlot<T, Padding> (&output)[19],
        size_t count, const double (&expected)[17][4])
    {
        for (size_t i = 0; i < 19; ++i)
        {
            const bool active = i > 0 && i <= count;
            if (active)
            {
                double lanes[4];
                std::memcpy(lanes, &output[i].value, sizeof(T));
                for (size_t lane = 0; lane < sizeof(T) / sizeof(double); ++lane)
                {
                    if (!Compare(lanes[lane], expected[i - 1][lane], 32))
                    {
                        std::printf("%s: point %zu lane %zu, expected %.17g, actual %.17g\n",
                            name, i - 1, lane, expected[i - 1][lane], lanes[lane]);
                        return false;
                    }
                }
            }
            const auto bytes = reinterpret_cast<const unsigned char*>(&output[i]);
            for (size_t j = active ? sizeof(T) : 0; j < sizeof(output[i]); ++j)
                if (bytes[j] != 0xA5) return Check(false, name);
        }
        return true;
    }

    XMDOUBLE3* XM_CALLCONV Project(XMDOUBLE3* out, size_t os, const XMDOUBLE3* in, size_t is, size_t count, FXMDMATRIX projection)
    {
        return XMDVector3ProjectStream(out, os, in, is, count, 10, 20, 640, 480, 0.25, 0.75,
            projection, XMDMatrixScaling(0.5, 2, 1), XMDMatrixTranslation(1, -2, 3));
    }

    XMDOUBLE3* XM_CALLCONV Unproject(XMDOUBLE3* out, size_t os, const XMDOUBLE3* in, size_t is, size_t count, FXMDMATRIX projection)
    {
        return XMDVector3UnprojectStream(out, os, in, is, count, 10, 20, 640, 480, 0.25, 0.75,
            projection, XMDMatrixScaling(0.5, 2, 1), XMDMatrixTranslation(1, -2, 3));
    }

    template<class In, class Out>
    using Stream = Out*(XM_CALLCONV*)(Out*, size_t, const In*, size_t, size_t, FXMDMATRIX);

    template<size_t IP, size_t OP, class In, class Out>
    bool TestStreamLayout(const char* name, Stream<In, Out> fn, StreamOperation op)
    {
        const XMDOUBLE4X4 transform(2, 0.25, -0.5, 0.125, -0.25, 3, 0.75, 0.25,
            0.5, -0.75, 4, 0.5, 2, 3, -4, 2);
        const XMDMATRIX projection(2, 0, 0, 0, 0, 4, 0, 0, 0, 0, 1, 1, 0, 0, 2, 0);
        const bool viewport = op == StreamOperation::Project || op == StreamOperation::Unproject;
        const XMDMATRIX M = viewport ? projection : XMDLoadDouble4x4(&transform);
        for (size_t count = 0; count <= 17; ++count)
        {
            StreamSlot<In, IP> input[19];
            StreamSlot<Out, OP> output[19];
            std::memset(static_cast<void*>(input), 0xA5, sizeof(input));
            std::memset(static_cast<void*>(output), 0xA5, sizeof(output));
            double expected[17][4] = {};
            for (size_t n = 0; n < count; ++n)
            {
                double v[4] = { 0, 0, 0, op == StreamOperation::Normal ? 0.0 : 1.0 };
                for (size_t c = 0; c < sizeof(In) / sizeof(double); ++c)
                    v[c] = 0.25 + static_cast<double>(n + 2 * c) * 0.125;
                double* r = expected[n];
                if (op == StreamOperation::Project)
                {
                    const double w = v[2] + 3;
                    r[0] = 330 + 320 * (v[0] + 1) / w;
                    r[1] = 260 - 1920 * (v[1] - 2) / w;
                    r[2] = 0.25 + 0.5 * (1 + 2 / w);
                }
                else if (op == StreamOperation::Unproject)
                {
                    v[0] = 590 + static_cast<double>(n);
                    v[1] = 140 - 2 * static_cast<double>(n);
                    v[2] = 1 + static_cast<double>(n) / 32;
                    const double w = 2 / ((v[2] - 0.25) * 2 - 1);
                    r[0] = (v[0] - 330) * w / 320 - 1;
                    r[1] = (260 - v[1]) * w / 1920 + 2;
                    r[2] = w - 3;
                }
                else
                {
                    for (size_t c = 0; c < 4; ++c)
                        for (size_t k = 0; k < 4; ++k)
                            r[c] += v[k] * transform.m[k][c];
                    if (op == StreamOperation::Coord)
                        for (size_t c = 0; c < sizeof(Out) / sizeof(double); ++c) r[c] /= r[3];
                }
                input[n + 1].value = In(v);
            }
            unsigned char original[sizeof(input)];
            std::memcpy(original, input, sizeof(input));
            Out* result = fn(&output[1].value, sizeof(output[0]), &input[1].value, sizeof(input[0]), count, M);
            if (result != &output[1].value || std::memcmp(original, input, sizeof(input)) ||
                !CheckStreamOutput(name, output, count, expected)) return false;
            if (std::is_same<In, Out>::value && IP == OP)
            {
                auto same = reinterpret_cast<Out*>(&input[1].value);
                if (fn(same, sizeof(input[0]), &input[1].value, sizeof(input[0]), count, M) != same ||
                    !CheckStreamOutput(name, input, count, expected)) return false;
            }
        }
        return true;
    }

    template<class In, class Out>
    int TestStream(const char* name, Stream<In, Out> fn, StreamOperation op)
    {
        return !Check(TestStreamLayout<0, 0>(name, fn, op) && TestStreamLayout<0, 1>(name, fn, op) &&
            TestStreamLayout<2, 0>(name, fn, op) && TestStreamLayout<1, 1>(name, fn, op) &&
            TestStreamLayout<2, 2>(name, fn, op), name);
    }

    int TestStreams()
    {
        return TestStream("XMDVector2TransformStream", XMDVector2TransformStream, StreamOperation::Transform)
            + TestStream("XMDVector3TransformStream", XMDVector3TransformStream, StreamOperation::Transform)
            + TestStream("XMDVector4TransformStream", XMDVector4TransformStream, StreamOperation::Transform)
            + TestStream("XMDPlaneTransformStream", XMDPlaneTransformStream, StreamOperation::Transform)
            + TestStream("XMDVector2TransformCoordStream", XMDVector2TransformCoordStream, StreamOperation::Coord)
            + TestStream("XMDVector3TransformCoordStream", XMDVector3TransformCoordStream, StreamOperation::Coord)
            + TestStream("XMDVector2TransformNormalStream", XMDVector2TransformNormalStream, StreamOperation::Normal)
            + TestStream("XMDVector3TransformNormalStream", XMDVector3TransformNormalStream, StreamOperation::Normal)
            + TestStream("XMDVector3ProjectStream", Project, StreamOperation::Project)
            + TestStream("XMDVector3UnprojectStream", Unproject, StreamOperation::Unproject);
    }
}

int DoubleTest::VectorGeometryTests()
{
    int failures = TestStreams();
    const double a[] = { 2.0, -3.0, 4.0, -5.0 }, b[] = { -7.0, 11.0, 13.0, 17.0 };
    const XMDVECTOR A = XMDVectorSet(a[0], a[1], a[2], a[3]);
    const XMDVECTOR B = XMDVectorSet(b[0], b[1], b[2], b[3]);
    for (const auto& test : geometryTests)
    {
        double lengthSq = 0, dot = 0, otherLengthSq = 0;
        for (size_t i = 0; i < test.dimensions; ++i)
        {
            lengthSq += a[i] * a[i];
            otherLengthSq += b[i] * b[i];
            dot += a[i] * b[i];
        }
        double expected[] = { dot, dot, dot, dot };
        failures += !CheckVector(test.name, test.dot(A, B), expected, 0);
        for (auto& value : expected) value = lengthSq;
        failures += !CheckVector(test.name, test.lengthSq(A), expected, 0);
        for (auto& value : expected) value = std::sqrt(lengthSq);
        failures += !CheckVector(test.name, test.length(A), expected, 0);
        for (auto& value : expected) value = 1.0 / std::sqrt(lengthSq);
        failures += !CheckVector(test.name, test.reciprocalLength(A), expected, 1);
        for (size_t i = 0; i < 4; ++i) expected[i] = a[i] / std::sqrt(lengthSq);
        failures += !CheckVector(test.name, test.normalize(A), expected, 2);
        failures += !CheckVector(test.name, test.normalizeEst(A), expected, 2);
        for (size_t i = 0; i < 4; ++i) expected[i] *= 2.0;
        failures += !CheckVector(test.name, test.clamp(A, 1, 2), expected, 4);
        failures += !CheckVector(test.name, test.clampV(A, XMDVectorReplicate(1), XMDVectorReplicate(2)), expected, 4);
        const double angle = std::acos(dot / std::sqrt(lengthSq * otherLengthSq));
        for (auto& value : expected) value = angle;
        // acos magnifies rounding in the normalized dot near +/-1. The 2D
        // inputs here are nearly antiparallel; allow for that conditioning.
        failures += !CheckVector(test.name, test.angle(A, B), expected, 32);
        for (size_t i = 0; i < 4; ++i) expected[i] = a[i] - 2 * dot * b[i];
        failures += !CheckVector(test.name, test.reflect(A, B), expected, 0);
    }
    const double dotExpected[] = { 1, 1, 1, 1 };
    failures += !CheckVector("XMDVector3Dot association", XMDVector3Dot(XMDVectorSet(1e16, -1e16, 1, 0), XMDVectorSplatOne()), dotExpected, 0);
    const Binary normals[] = { XMDVector2AngleBetweenNormals, XMDVector3AngleBetweenNormals, XMDVector4AngleBetweenNormals };
    const char* normalNames[] = { "XMDVector2AngleBetweenNormals", "XMDVector3AngleBetweenNormals", "XMDVector4AngleBetweenNormals" };
    using Bounds = bool(XM_CALLCONV*)(FXMDVECTOR, FXMDVECTOR);
    const Bounds bounds[] = { XMDVector2InBounds, XMDVector3InBounds, XMDVector4InBounds };
    const char* boundsNames[] = { "XMDVector2InBounds", "XMDVector3InBounds", "XMDVector4InBounds" };
    using Refract = XMDVECTOR(XM_CALLCONV*)(FXMDVECTOR, FXMDVECTOR, double);
    const Refract refracts[] = { XMDVector2Refract, XMDVector3Refract, XMDVector4Refract };
    const char* refractNames[] = { "XMDVector2Refract", "XMDVector3Refract", "XMDVector4Refract" };
    const ClampV refractsV[] = { XMDVector2RefractV, XMDVector3RefractV, XMDVector4RefractV };
    const char* refractVNames[] = { "XMDVector2RefractV", "XMDVector3RefractV", "XMDVector4RefractV" };
    const XMDVECTOR N = XMDVectorSet(0, 1, 0, 0), incident = XMDVectorSet(0.6, -0.8, 0, 0);
    const double refracted[] = { 0.3, -std::sqrt(0.91), 0, 0 }, zeros[] = { 0, 0, 0, 0 };
    const double angle[] = { std::acos(0.8), std::acos(0.8), std::acos(0.8), std::acos(0.8) };
    for (size_t dim = 0; dim < 3; ++dim)
    {
        failures += !CheckVector(normalNames[dim], normals[dim](N, XMDVectorSet(0.6, 0.8, 0, 0)), angle, 8);
        failures += !CheckVector(refractNames[dim], refracts[dim](incident, N, 0.5), refracted, 2);
        failures += !CheckVector(refractVNames[dim], refractsV[dim](incident, N, XMDVectorReplicate(0.5)), refracted, 2);
        failures += !CheckVector(refractNames[dim], refracts[dim](XMDVectorSet(1, 0, 0, 0), N, 2), zeros, 0);
        failures += !CheckVector(refractVNames[dim], refractsV[dim](XMDVectorSet(1, 0, 0, 0), N, XMDVectorReplicate(2)), zeros, 0);
        failures += !Check(bounds[dim](XMDVectorSet(-1, 1, -1, 1), XMDVectorSplatOne()), boundsNames[dim]);
        for (size_t lane = 0; lane < 4; ++lane)
            failures += !Check(bounds[dim](XMDVectorSetByIndex(XMDVectorZero(), 2, lane), XMDVectorSplatOne())
                == (lane >= dim + 2), boundsNames[dim]);
    }
    const double cross2[] = { 1, 1, 1, 1 }, orthogonal[] = { 3, 2, 0, 0 };
    failures += !CheckVector("XMDVector2Cross", XMDVector2Cross(A, B), cross2, 0);
    failures += !CheckVector("XMDVector2Orthogonal", XMDVector2Orthogonal(A), orthogonal, 0);
    const uint64_t orthogonalBits[] = { Bits(-0.0), Bits(7.0), Bits(-0.0), Bits(0.0) };
    failures += !CheckBits("XMDVector4Orthogonal signs",
        XMDVector4Orthogonal(XMDVectorSet(0.0, -0.0, -0.0, 7.0)), orthogonalBits);

    const double cross4[] = { -20, 40, 12, -24 };
    failures += !CheckVector("XMDVector4Cross", XMDVector4Cross(XMDVectorSet(1, 2, 3, 4),
        XMDVectorSet(5, 7, 11, 13), XMDVectorSet(17, 19, 23, 29)), cross4, 0);
    const XMDVECTOR lineStart = XMDVectorSet(1, 2, 3, 0), lineEnd = XMDVectorSet(5, 2, 3, 0);
    const XMDVECTOR point = XMDVectorSet(3, 5, 7, 0);
    const double distance2[] = { 3, 3, 3, 3 }, distance3[] = { 5, 5, 5, 5 };
    failures += !CheckVector("XMDVector2LinePointDistance", XMDVector2LinePointDistance(lineStart, lineEnd, point), distance2, 0);
    failures += !CheckVector("XMDVector3LinePointDistance", XMDVector3LinePointDistance(lineStart, lineEnd, point), distance3, 0);
    const double intersect[] = { 3, 2, 3, 0 };
    failures += !CheckVector("XMDVector2IntersectLine", XMDVector2IntersectLine(lineStart, lineEnd,
        XMDVectorSet(3, -1, 0, 0), XMDVectorSet(3, 5, 0, 0)), intersect, 0);
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double inf = std::numeric_limits<double>::infinity();
    const double noPoint[] = { nan, nan, nan, nan }, sameLine[] = { inf, inf, inf, inf };
    failures += !CheckVector("XMDVector2IntersectLine parallel", XMDVector2IntersectLine(lineStart, lineEnd,
        XMDVectorSet(1, 4, 0, 0), XMDVectorSet(5, 4, 0, 0)), noPoint, 0);
    failures += !CheckVector("XMDVector2IntersectLine coincident",
        XMDVector2IntersectLine(lineStart, lineEnd, lineEnd, lineStart), sameLine, 0);
    XMDVECTOR parallel = XMDVectorZero(), perpendicular = XMDVectorZero();
    XMDVector3ComponentsFromNormal(&parallel, &perpendicular, A, N);
    const double parallelValues[] = { 0, -3, 0, 0 }, perpendicularValues[] = { 2, 0, 4, -5 };
    failures += !CheckVector("XMDVector3ComponentsFromNormal parallel", parallel, parallelValues, 0);
    failures += !CheckVector("XMDVector3ComponentsFromNormal perpendicular", perpendicular, perpendicularValues, 0);
    return failures;
}
