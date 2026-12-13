//-------------------------------------------------------------------------------------
// xmdmat.cpp - DirectXMath Extensions Test Suite
//
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.
//-------------------------------------------------------------------------------------

#include "doubletest.h"

using namespace DirectX;
using namespace DoubleTest;

namespace
{
    bool Matrix(const char* name, FXMDMATRIX actual, const double expected[4][4], uint64_t ulps = 8)
    {
        bool passed = true;
        for (size_t row = 0; row < 4; ++row)
            passed = CheckVector(name, actual.r[row], expected[row], ulps) && passed;
        return passed;
    }
}

int DoubleTest::MatrixTests()
{
    int failures = 0;
    const double identity[4][4] = { { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 }, { 0, 0, 0, 1 } };
    const XMDMATRIX I = XMDMatrixIdentity();
    failures += !Matrix("XMDMatrixIdentity", I, identity, 0);
    failures += !Matrix("XMDMatrixRotationRollPitchYaw exact zero", XMDMatrixRotationRollPitchYaw(0, 0, 0), identity, 0);
    failures += !Matrix("XMDMatrixRotationRollPitchYawFromVector exact zero", XMDMatrixRotationRollPitchYawFromVector(XMDVectorZero()), identity, 0);
    failures += !Check(XMDMatrixIsIdentity(I) && !XMDMatrixIsNaN(I) && !XMDMatrixIsInfinite(I), "XMDMatrix predicates finite identity");
    for (size_t row = 0; row < 4; ++row)
    {
        for (size_t column = 0; column < 4; ++column)
        {
            XMDMATRIX M = I;
            M.r[row] = XMDVectorSetByIndex(M.r[row], 7.0, column);
            failures += !Check(!XMDMatrixIsIdentity(M), "XMDMatrixIsIdentity every element");
            M.r[row] = XMDVectorSetByIndex(M.r[row], std::numeric_limits<double>::quiet_NaN(), column);
            failures += !Check(XMDMatrixIsNaN(M) && !XMDMatrixIsInfinite(M), "XMDMatrixIsNaN every element");
            for (double sign : { -1.0, 1.0 })
            {
                M.r[row] = XMDVectorSetByIndex(M.r[row], sign * std::numeric_limits<double>::infinity(), column);
                failures += !Check(!XMDMatrixIsNaN(M) && XMDMatrixIsInfinite(M), "XMDMatrixIsInfinite every element");
            }
            // A signaling NaN and an infinity in the same reduction must both be reported.
            M.r[row] = XMDVectorSetIntByIndex(M.r[row], 0xfff0000000000001ULL, column ^ 2);
            failures += !Check(XMDMatrixIsNaN(M) && XMDMatrixIsInfinite(M), "XMDMatrix mixed signaling NaN and infinity");
            for (uint64_t bits : { 0xfff8000000000001ULL, 0x7ff0000000000000ULL, 0xfff0000000000000ULL })
            {
                XMDMATRIX nonfinite = I;
                nonfinite.r[row] = XMDVectorSetIntByIndex(nonfinite.r[row], bits, column);
                XMDVECTOR s, q, t;
                failures += !Check(!XMDMatrixDecompose(&s, &q, &t, nonfinite), "XMDMatrixDecompose non-finite element");
            }
        }
    }
    // A near plane at 2 and a far plane at 10 map to depths 0 and 1.
    for (bool leftHanded : { true, false })
    {
        const double sign = leftHanded ? 1.0 : -1.0;
        double perspective[4][4] = { { 0.5, 0, 0, 0 }, { 0, 1, 0, 0 },
            { 0, 0, sign * 1.25, sign }, { 0, 0, -2.5, 0 } };
        failures += !Matrix("Perspective field of view", leftHanded
            ? XMDMatrixPerspectiveFovLH(XMD_PIDIV2, 2, 2, 10) : XMDMatrixPerspectiveFovRH(XMD_PIDIV2, 2, 2, 10),
            perspective, 4);
        failures += !Matrix("Perspective width and height", leftHanded
            ? XMDMatrixPerspectiveLH(8, 4, 2, 10) : XMDMatrixPerspectiveRH(8, 4, 2, 10), perspective, 0);
        perspective[2][0] = perspective[2][1] = -sign * 0.5;
        failures += !Matrix("Off-center perspective", leftHanded ? XMDMatrixPerspectiveOffCenterLH(-2, 6, -1, 3, 2, 10)
            : XMDMatrixPerspectiveOffCenterRH(-2, 6, -1, 3, 2, 10), perspective, 0);

        double ortho[4][4] = { { 0.25, 0, 0, 0 }, { 0, 0.5, 0, 0 },
            { 0, 0, sign * 0.125, 0 }, { 0, 0, -0.25, 1 } };
        failures += !Matrix("Orthographic width and height", leftHanded
            ? XMDMatrixOrthographicLH(8, 4, 2, 10) : XMDMatrixOrthographicRH(8, 4, 2, 10), ortho, 0);
        ortho[3][0] = ortho[3][1] = -0.5;
        failures += !Matrix("Off-center orthographic", leftHanded ? XMDMatrixOrthographicOffCenterLH(-2, 6, -1, 3, 2, 10)
            : XMDMatrixOrthographicOffCenterRH(-2, 6, -1, 3, 2, 10), ortho, 0);
    }

    const double translation[4][4] = { { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 }, { 2, -3, 5, 1 } };
    failures += !Matrix("XMDMatrixTranslation", XMDMatrixTranslation(2, -3, 5), translation, 0);
    failures += !Matrix("XMDMatrixTranslationFromVector", XMDMatrixTranslationFromVector(XMDVectorSet(2, -3, 5, 7)), translation, 0);
    const double scaling[4][4] = { { 2, 0, 0, 0 }, { 0, -3, 0, 0 }, { 0, 0, 5, 0 }, { 0, 0, 0, 1 } };
    failures += !Matrix("XMDMatrixScaling", XMDMatrixScaling(2, -3, 5), scaling, 0);
    failures += !Matrix("XMDMatrixScalingFromVector", XMDMatrixScalingFromVector(XMDVectorSet(2, -3, 5, 7)), scaling, 0);
    const double a[4] = { 2, -3, 5, -7 }, b[4] = { 11, 13, -17, 19 };
    double expected[4][4];
    for (size_t i = 0; i < 4; ++i)
        for (size_t j = 0; j < 4; ++j)
            expected[i][j] = a[i] * b[j];
    failures += !Matrix("XMDMatrixVectorTensorProduct", XMDMatrixVectorTensorProduct(
        XMDVectorSet(a[0], a[1], a[2], a[3]), XMDVectorSet(b[0], b[1], b[2], b[3])), expected, 0);

    const double pitch = 0.31, yaw = -0.47, roll = 0.73;
    const double cp = std::cos(pitch), sp = std::sin(pitch), cy = std::cos(yaw), sy = std::sin(yaw);
    const double cr = std::cos(roll), sr = std::sin(roll);
    // Row-vector convention: roll about Z, then pitch about X, then yaw about Y.
    const double rotation[4][4] = { { cr * cy + sr * sp * sy, sr * cp, sr * sp * cy - cr * sy, 0 },
        { cr * sp * sy - sr * cy, cr * cp, sr * sy + cr * sp * cy, 0 },
        { cp * sy, -sp, cp * cy, 0 }, { 0, 0, 0, 1 } };
    failures += !Matrix("XMDMatrixRotationRollPitchYaw", XMDMatrixRotationRollPitchYaw(pitch, yaw, roll), rotation, 16);
    failures += !Matrix("XMDMatrixRotationRollPitchYawFromVector", XMDMatrixRotationRollPitchYawFromVector(XMDVectorSet(pitch, yaw, roll, 9)), rotation, 16);
    const double rotateX[4][4] = { { 1, 0, 0, 0 }, { 0, cp, sp, 0 }, { 0, -sp, cp, 0 }, { 0, 0, 0, 1 } };
    const double rotateY[4][4] = { { cp, 0, -sp, 0 }, { 0, 1, 0, 0 }, { sp, 0, cp, 0 }, { 0, 0, 0, 1 } };
    const double rotateZ[4][4] = { { cp, sp, 0, 0 }, { -sp, cp, 0, 0 }, { 0, 0, 1, 0 }, { 0, 0, 0, 1 } };
    failures += !Matrix("XMDMatrixRotationX", XMDMatrixRotationX(pitch), rotateX, 2);
    failures += !Matrix("XMDMatrixRotationY", XMDMatrixRotationY(pitch), rotateY, 2);
    failures += !Matrix("XMDMatrixRotationZ", XMDMatrixRotationZ(pitch), rotateZ, 2);
    failures += !Matrix("XMDMatrixRotationNormal", XMDMatrixRotationNormal(XMDVectorSet(0, 1, 0, 0), pitch), rotateY, 2);
    failures += !Matrix("XMDMatrixRotationAxis", XMDMatrixRotationAxis(XMDVectorSet(0, 3, 0, 0), pitch), rotateY, 2);
    const XMDVECTOR origin = XMDVectorSet(1, 2, 3, 0), scale = XMDVectorSet(2, 3, 4, 0);
    const XMDVECTOR translate = XMDVectorSet(5, 6, 7, 0), quaternion = XMDVectorSet(0, 0, 0, 1);
    const double transform2D[4][4] = { { 2, 0, 0, 0 }, { 0, 3, 0, 0 }, { 0, 0, 1, 0 }, { 4, 2, 0, 1 } };
    const double transform3D[4][4] = { { 2, 0, 0, 0 }, { 0, 3, 0, 0 }, { 0, 0, 4, 0 }, { 4, 2, -2, 1 } };
    const double affine2D[4][4] = { { 2, 0, 0, 0 }, { 0, 3, 0, 0 }, { 0, 0, 1, 0 }, { 5, 6, 0, 1 } };
    const double affine3D[4][4] = { { 2, 0, 0, 0 }, { 0, 3, 0, 0 }, { 0, 0, 4, 0 }, { 5, 6, 7, 1 } };
    failures += !Matrix("XMDMatrixTransformation2D", XMDMatrixTransformation2D(origin, 0, scale, origin, 0, translate), transform2D, 0);
    failures += !Matrix("XMDMatrixTransformation", XMDMatrixTransformation(origin, quaternion, scale, origin, quaternion, translate), transform3D, 0);
    failures += !Matrix("XMDMatrixAffineTransformation2D", XMDMatrixAffineTransformation2D(scale, origin, 0, translate), affine2D, 0);
    failures += !Matrix("XMDMatrixAffineTransformation", XMDMatrixAffineTransformation(scale, origin, quaternion, translate), affine3D, 0);
    const double reflect[4][4] = { { 1, 0, 0, 0 }, { 0, -1, 0, 0 }, { 0, 0, 1, 0 }, { 0, 4, 0, 1 } };
    failures += !Matrix("XMDMatrixReflect", XMDMatrixReflect(XMDVectorSet(0, 1, 0, -2)), reflect, 0);
    const double shadow[4][4] = { { 2, 0, 0, 0 }, { -1, 0, -3, 0 }, { 0, 0, 2, 0 }, { 0, 0, 0, 2 } };
    failures += !Matrix("XMDMatrixShadow", XMDMatrixShadow(XMDVectorSet(0, 1, 0, 0), XMDVectorSet(1, 2, 3, 0)), shadow, 0);
    const XMDVECTOR eye = XMDVectorSet(2, -3, 5, 0), up = XMDVectorSet(0, 1, 0, 0);
    const double view[4][4] = { { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 }, { -2, 3, -5, 1 } };
    failures += !Matrix("XMDMatrixLookAtLH", XMDMatrixLookAtLH(eye, XMDVectorSet(2, -3, 6, 0), up), view, 0);
    failures += !Matrix("XMDMatrixLookAtRH", XMDMatrixLookAtRH(eye, XMDVectorSet(2, -3, 4, 0), up), view, 0);
    failures += !Matrix("XMDMatrixLookToLH", XMDMatrixLookToLH(eye, XMDVectorSet(0, 0, 1, 0), up), view, 0);
    failures += !Matrix("XMDMatrixLookToRH", XMDMatrixLookToRH(eye, XMDVectorSet(0, 0, -1, 0), up), view, 0);

    // The dimensionless shear policy is inherited from the float API.
    const double shears[] = { 0.02, 0.05, 0.10, 0.14, 0.20 };
    for (double shear : shears)
    {
        XMDMATRIX M = I;
        M.r[0] = XMDVectorSet(1, shear, 0, 0);
        XMDVECTOR s, q, t;
        const bool result = XMDMatrixDecompose(&s, &q, &t, M);
        failures += !Check(result == (shear < 0.20), "XMDMatrixDecompose shear tolerance");
    }

    // Duplicating a row makes the determinant exactly zero, even with large integer cofactors.
    const XMDMATRIX duplicateRows(-1737, -7362, 24703, -27619, 31476, -9448, 16480, 6928,
        31476, -9448, 16480, 6928, 154, -18341, -14345, 19514);
    XMDVECTOR determinant;
    const XMDMATRIX singular = XMDMatrixInverse(&determinant, duplicateRows);
    const double zero[4] = {};
    failures += !CheckVector("XMDMatrixInverse singular determinant", determinant, zero, 0);
    failures += !Check(XMDMatrixIsNaN(singular) || XMDMatrixIsInfinite(singular), "XMDMatrixInverse singular result");

    const XMDMATRIX A(2, -3, 5, -7, 11, 13, -17, 19, -23, 29, 31, -37, 41, -43, 47, 53);
    XMDOUBLE4X4 stored;
    XMDStoreDouble4x4(&stored, A);
    XMDMATRIX result = A;
    result += I;
    for (size_t i = 0; i < 4; ++i)
        for (size_t j = 0; j < 4; ++j)
            expected[i][j] = stored.m[i][j] + identity[i][j];
    failures += !Matrix("XMDMATRIX operator+=", result, expected, 0);
    result = A;
    result -= I;
    for (size_t i = 0; i < 4; ++i)
        for (size_t j = 0; j < 4; ++j)
            expected[i][j] = stored.m[i][j] - identity[i][j];
    failures += !Matrix("XMDMATRIX operator-=", result, expected, 0);
    result = A;
    result *= 2.0;
    for (size_t i = 0; i < 4; ++i)
        for (size_t j = 0; j < 4; ++j)
            expected[i][j] = stored.m[i][j] * 2;
    failures += !Matrix("XMDMATRIX operator*= scalar", result, expected, 0);
    result = A;
    result /= 2.0;
    for (size_t i = 0; i < 4; ++i)
        for (size_t j = 0; j < 4; ++j)
            expected[i][j] = stored.m[i][j] / 2;
    failures += !Matrix("XMDMATRIX operator/=", result, expected, 0);
    result = A;
    result *= XMDMatrixScaling(2, -3, 5);
    const double factors[] = { 2, -3, 5, 1 };
    for (size_t i = 0; i < 4; ++i)
        for (size_t j = 0; j < 4; ++j)
            expected[i][j] = stored.m[i][j] * factors[j];
    failures += !Matrix("XMDMATRIX operator*= matrix", result, expected, 0);
    return failures;
}
