//-------------------------------------------------------------------------------------
// xmdmisc.cpp - DirectXMath Extensions Test Suite
//
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.
//-------------------------------------------------------------------------------------

#include "doubletest.h"

using namespace DirectX;
using namespace DoubleTest;

int DoubleTest::MiscTests()
{
    int failures = 0;
    const XMDVECTOR identity = XMDVectorSet(0, 0, 0, 1);
    const double identityValues[] = { 0, 0, 0, 1 };
    failures += !CheckVector("XMDQuaternionIdentity", XMDQuaternionIdentity(), identityValues, 0);
    failures += !CheckVector("zero-angle quaternion", XMDQuaternionRotationRollPitchYaw(0, 0, 0), identityValues, 0);
    const double ones[] = { 1, 1, 1, 1 };
    failures += !CheckVector("XMDVectorCos exact zero", XMDVectorCos(XMDVectorZero()), ones, 0);
    XMDVECTOR sine, cosine;
    XMDVectorSinCos(&sine, &cosine, XMDVectorZero());
    failures += !CheckVector("XMDVectorSinCos exact zero", cosine, ones, 0);

    // The quaternion half-angle is known independently of the library's dot and
    // inverse-trigonometric operations. Include extrapolation and negative dots.
    const double angles[] = { 0.5, 0.1, 0.01, 0.001, 0.0001, 0.00001, 0.000001, 0.0000001 };
    for (double angle : angles)
    {
        for (double sign : { -1.0, 1.0 })
        {
            const XMDVECTOR q = XMDVectorSet(0, 0, sign * std::sin(angle), sign * std::cos(angle));
            for (int sample = -20; sample <= 40; ++sample)
            {
                const double t = static_cast<double>(sample) / 20.0;
                const double expected[] = { 0, 0, std::sin(t * angle), std::cos(t * angle) };
                failures += !CheckVector("XMDQuaternionSlerp small angles", XMDQuaternionSlerp(identity, q, t), expected, 16);
                failures += !CheckVector("XMDQuaternionSlerpV small angles", XMDQuaternionSlerpV(identity, q, XMDVectorReplicate(t)), expected, 16);
            }
        }
    }

    const XMDVECTOR A = XMDVectorSet(1, -2, 3, 4), B = XMDVectorSet(-5, 6, 7, -8);
    const double product[] = { 4 * -5 + 1 * -8 + 3 * 6 - (-2) * 7,
        4 * 6 + (-2) * -8 + 1 * 7 - 3 * -5,
        4 * 7 + 3 * -8 + (-2) * -5 - 1 * 6,
        4 * -8 - 1 * -5 - (-2) * 6 - 3 * 7 };
    failures += !CheckVector("XMDQuaternionMultiply", XMDQuaternionMultiply(A, B), product, 0);
    const double conjugate[] = { -1, 2, -3, 4 }, inverse[] = { -1.0 / 30, 2.0 / 30, -3.0 / 30, 4.0 / 30 };
    failures += !CheckVector("XMDQuaternionConjugate", XMDQuaternionConjugate(A), conjugate, 0);
    failures += !CheckVector("XMDQuaternionInverse", XMDQuaternionInverse(A), inverse, 2);
    failures += !Check(XMDQuaternionEqual(A, A) && !XMDQuaternionEqual(A, B), "XMDQuaternionEqual");
    failures += !Check(!XMDQuaternionNotEqual(A, A) && XMDQuaternionNotEqual(A, B), "XMDQuaternionNotEqual");
    failures += !Check(XMDQuaternionIsIdentity(identity) && !XMDQuaternionIsIdentity(A), "XMDQuaternionIsIdentity");
    const double dot[] = { -28, -28, -28, -28 }, lengthSq[] = { 30, 30, 30, 30 };
    failures += !CheckVector("XMDQuaternionDot", XMDQuaternionDot(A, B), dot, 0);
    failures += !CheckVector("XMDQuaternionLengthSq", XMDQuaternionLengthSq(A), lengthSq, 0);
    const double pitch = 0.31, yaw = -0.47, roll = 0.73;
    const double sp = std::sin(pitch / 2), cp = std::cos(pitch / 2), sy = std::sin(yaw / 2), cy = std::cos(yaw / 2);
    const double sr = std::sin(roll / 2), cr = std::cos(roll / 2);
    const double rpy[] = { cr * sp * cy + sr * cp * sy, cr * cp * sy - sr * sp * cy,
        sr * cp * cy - cr * sp * sy, cr * cp * cy + sr * sp * sy };
    failures += !CheckVector("XMDQuaternionRotationRollPitchYaw", XMDQuaternionRotationRollPitchYaw(pitch, yaw, roll), rpy, 16);
    failures += !CheckVector("XMDQuaternionRotationRollPitchYawFromVector",
        XMDQuaternionRotationRollPitchYawFromVector(XMDVectorSet(pitch, yaw, roll, 9)), rpy, 16);
    const double reciprocalLength[] = { 1 / std::sqrt(30.0), 1 / std::sqrt(30.0), 1 / std::sqrt(30.0), 1 / std::sqrt(30.0) };
    failures += !CheckVector("XMDQuaternionReciprocalLength", XMDQuaternionReciprocalLength(A), reciprocalLength, 1);
    const double rotationAngle = 0.7;
    const double rotated[] = { 0, 0, std::sin(rotationAngle / 2), std::cos(rotationAngle / 2) };
    const XMDVECTOR rotatedQ = XMDQuaternionRotationAxis(XMDVectorSet(0, 0, 7, 0), rotationAngle);
    failures += !CheckVector("XMDQuaternionRotationAxis", rotatedQ, rotated, 4);
    double recoveredAngle = -1;
    XMDVECTOR recoveredAxis = XMDVectorZero();
    XMDQuaternionToAxisAngle(&recoveredAxis, &recoveredAngle, rotatedQ);
    failures += !Check(Compare(recoveredAngle, rotationAngle, 4), "XMDQuaternionToAxisAngle angle");
    failures += !CheckVector("XMDQuaternionToAxisAngle axis", recoveredAxis, rotated, 4);
    const XMDVECTOR q1 = XMDVectorSet(0, 0, std::sin(0.2), std::cos(0.2));
    const XMDVECTOR q2 = XMDVectorSet(0, 0, std::sin(0.4), std::cos(0.4));
    const XMDVECTOR q3 = XMDVectorSet(0, 0, std::sin(0.6), std::cos(0.6));
    for (double t : { 0.125, 0.25, 0.5, 0.75, 0.875 })
    {
        const double k = 2 * t * (1 - t);
        const double angle = (1 - k) * (0.6 * t) + k * (0.2 + 0.2 * t);
        const double expected[] = { 0, 0, std::sin(angle), std::cos(angle) };
        failures += !CheckVector("XMDQuaternionSquad", XMDQuaternionSquad(identity, q1, q2, q3, t), expected, 16);
        failures += !CheckVector("XMDQuaternionSquadV", XMDQuaternionSquadV(identity, q1, q2, q3, XMDVectorReplicate(t)), expected, 16);
    }

    const XMDVECTOR plane = XMDVectorSet(2, -3, 6, -14), point = XMDVectorSet(1, 5, -2, 3);
    const double planeDot[] = { -67, -67, -67, -67 }, coordDot[] = { -39, -39, -39, -39 };
    const double normalDot[] = { -25, -25, -25, -25 }, normal[] = { 2.0 / 7, -3.0 / 7, 6.0 / 7, -2 };
    failures += !CheckVector("XMDPlaneDot", XMDPlaneDot(plane, point), planeDot, 0);
    failures += !CheckVector("XMDPlaneDotCoord", XMDPlaneDotCoord(plane, point), coordDot, 0);
    failures += !CheckVector("XMDPlaneDotNormal", XMDPlaneDotNormal(plane, point), normalDot, 0);
    failures += !CheckVector("XMDPlaneNormalize", XMDPlaneNormalize(plane), normal, 2);
    failures += !CheckVector("XMDPlaneNormalizeEst", XMDPlaneNormalizeEst(plane), normal, 2);
    const double fromPoint[] = { 2, -3, 6, 25 };
    failures += !CheckVector("XMDPlaneFromPointNormal", XMDPlaneFromPointNormal(point, plane), fromPoint, 0);
    failures += !Check(XMDPlaneEqual(plane, plane) && !XMDPlaneEqual(plane, point), "XMDPlaneEqual");
    failures += !Check(!XMDPlaneNotEqual(plane, plane) && XMDPlaneNotEqual(plane, point), "XMDPlaneNotEqual");
    failures += !Check(XMDPlaneNearEqual(plane, XMDVectorScale(plane, 2), XMDVectorReplicate(1e-14))
        && !XMDPlaneNearEqual(plane, point, XMDVectorReplicate(1e-14)), "XMDPlaneNearEqual");
    XMDVECTOR line1 = XMDVectorZero(), line2 = XMDVectorZero();
    XMDPlaneIntersectPlane(&line1, &line2, XMDVectorSet(1, 0, 0, -2), XMDVectorSet(0, 1, 0, -3));
    const double line1Values[] = { 2, 3, 0, 0 }, line2Values[] = { 2, 3, -1, 0 };
    failures += !CheckVector("XMDPlaneIntersectPlane first point", line1, line1Values, 0);
    failures += !CheckVector("XMDPlaneIntersectPlane second point", line2, line2Values, 0);

    const XMDVECTOR color = XMDVectorSet(0.125, 0.375, 0.75, 0.625);
    const double negative[] = { 0.875, 0.625, 0.25, 0.625 };
    const double modulated[] = { 0.015625, 0.140625, 0.5625, 0.390625 };
    failures += !CheckVector("XMDColorNegative", XMDColorNegative(color), negative, 0);
    failures += !CheckVector("XMDColorModulate", XMDColorModulate(color, color), modulated, 0);
    const double gray = 0.125 * 0.2125 + 0.375 * 0.7154 + 0.75 * 0.0721;
    const double grayscale[] = { gray, gray, gray, 0.625 }, contrast[] = { -0.25, 0.25, 1, 0.625 };
    failures += !CheckVector("XMDColorAdjustSaturation", XMDColorAdjustSaturation(color, 0), grayscale, 4);
    failures += !CheckVector("XMDColorAdjustContrast", XMDColorAdjustContrast(color, 2), contrast, 0);
    // Check each sector and the wrap at one turn independently of RGBToHSV.
    const double sectors[][4] = {
        { 1, 0, 0, 0.625 }, { 1, 1, 0, 0.625 }, { 0, 1, 0, 0.625 },
        { 0, 1, 1, 0.625 }, { 0, 0, 1, 0.625 }, { 1, 0, 1, 0.625 }
    };
    for (unsigned i = 0; i <= 6; ++i)
        failures += !CheckVector("XMDColorHSVToRGB sector", XMDColorHSVToRGB(XMDVectorSet(i / 6.0, 1, 1, 0.625)), sectors[i % 6], 0);
    const double qnan = std::numeric_limits<double>::quiet_NaN();
    const double infinity = std::numeric_limits<double>::infinity();
    const double limit = (std::numeric_limits<double>::max)() / 6.0;
    failures += !CheckVector("XMDColorHSVToRGB last finite sector",
        XMDColorHSVToRGB(XMDVectorSet(std::nextafter(limit, 0.0), 1, 1, 0.625)), sectors[0], 0);
    const double invalidHue[] = { qnan, qnan, qnan, -0.0 };
    for (double hue : { qnan, infinity, -infinity, limit, -limit, (std::numeric_limits<double>::max)() })
    {
        const XMDVECTOR rgb = XMDColorHSVToRGB(XMDVectorSet(hue, 1, 1, -0.0));
        failures += !CheckVector("XMDColorHSVToRGB non-finite sector", rgb, invalidHue, 0);
        failures += !Check(XMDVectorGetIntW(rgb) == Bits(-0.0), "XMDColorHSVToRGB alpha bits");
    }

    using ColorFunction = XMDVECTOR(XM_CALLCONV*)(FXMDVECTOR);
    const ColorFunction colorFunctions[] = { XMDColorRGBToYUV, XMDColorYUVToRGB, XMDColorRGBToYUV_HD,
        XMDColorYUVToRGB_HD, XMDColorRGBToYUV_UHD, XMDColorYUVToRGB_UHD };
    const char* colorNames[] = { "XMDColorRGBToYUV", "XMDColorYUVToRGB", "XMDColorRGBToYUV_HD",
        "XMDColorYUVToRGB_HD", "XMDColorRGBToYUV_UHD", "XMDColorYUVToRGB_UHD" };
    // Decimal matrix products for RGB/YUV=(1/8, 3/8, 3/4), alpha=5/8.
    const double colorValues[][4] = { { 0.343, 0.20025, -0.19125, 0.625 }, { 0.98, -0.458875, 0.887, 0.625 },
        { 0.348925, 0.1880875, -0.1749, 0.625 }, { 1.085225, -0.2411875, 0.92465, 0.625 },
        { 0.3315625, 0.1935375, -0.1723125, 0.625 }, { 1.024175, -0.2942875, 0.93575, 0.625 } };
    for (size_t i = 0; i < 6; ++i)
        failures += !CheckVector(colorNames[i], colorFunctions[i](color), colorValues[i], 4);
    const double xyzRed[] = { 0.4887180 / 0.17697, 0.1762044 / 0.17697, 0, 0.625 };
    const double rgbX[] = { 2.3706743 * 0.17697, -0.5138850 * 0.17697, 0.0052982 * 0.17697, 0.625 };
    failures += !CheckVector("XMDColorRGBToXYZ", XMDColorRGBToXYZ(XMDVectorSet(1, 0, 0, 0.625)), xyzRed, 2);
    failures += !CheckVector("XMDColorXYZToRGB", XMDColorXYZToRGB(XMDVectorSet(1, 0, 0, 0.625)), rgbX, 2);
    failures += !Check(XMDColorEqual(color, color) && !XMDColorEqual(color, A), "XMDColorEqual");
    failures += !Check(!XMDColorNotEqual(color, color) && XMDColorNotEqual(color, A), "XMDColorNotEqual");
    failures += !Check(XMDColorGreater(color, XMDVectorZero()) && !XMDColorGreater(color, color), "XMDColorGreater");
    failures += !Check(XMDColorGreaterOrEqual(color, color) && !XMDColorGreaterOrEqual(color, XMDVectorSplatOne()), "XMDColorGreaterOrEqual");
    failures += !Check(XMDColorLess(color, XMDVectorSplatOne()) && !XMDColorLess(color, color), "XMDColorLess");
    failures += !Check(XMDColorLessOrEqual(color, color) && !XMDColorLessOrEqual(color, XMDVectorZero()), "XMDColorLessOrEqual");

    for (size_t lane = 0; lane < 4; ++lane)
    {
        const XMDVECTOR nan = XMDVectorSetByIndex(A, std::numeric_limits<double>::quiet_NaN(), lane);
        const XMDVECTOR inf = XMDVectorSetByIndex(A, -std::numeric_limits<double>::infinity(), lane);
        failures += !Check(XMDQuaternionIsNaN(nan) && !XMDQuaternionIsNaN(A), "XMDQuaternionIsNaN");
        failures += !Check(XMDQuaternionIsInfinite(inf) && !XMDQuaternionIsInfinite(A), "XMDQuaternionIsInfinite");
        failures += !Check(XMDPlaneIsNaN(nan) && !XMDPlaneIsNaN(A), "XMDPlaneIsNaN");
        failures += !Check(XMDPlaneIsInfinite(inf) && !XMDPlaneIsInfinite(A), "XMDPlaneIsInfinite");
        failures += !Check(XMDColorIsNaN(nan) && !XMDColorIsNaN(A), "XMDColorIsNaN");
        failures += !Check(XMDColorIsInfinite(inf) && !XMDColorIsInfinite(A), "XMDColorIsInfinite");
    }
    failures += !Check(XMDScalarModAngle(XMD_PI) == -XMD_PI && XMDScalarModAngle(-XMD_PI) == -XMD_PI,
        "XMDScalarModAngle endpoints");
    failures += !Check(XMDScalarModAngle(3 * XMD_PI) == -XMD_PI && XMDScalarModAngle(-3 * XMD_PI) == -XMD_PI,
        "XMDScalarModAngle odd multiples");
    const double small[] = { -0.0, 0.0, std::nextafter(XMD_PI, 0.0), std::nextafter(-XMD_PI, 0.0), -1e-300, -1e-20, 1e-20, 1e-300, 0.125, -0.125 };
    for (double value : small)
        failures += !Check(Bits(XMDScalarModAngle(value)) == Bits(value), "XMDScalarModAngle preserves small angles");
    failures += !Check(XMDScalarNearEqual(1, 1.125, 0.25) && !XMDScalarNearEqual(1, 1.5, 0.25), "XMDScalarNearEqual");
    // At normal incidence the Fresnel reflectance is ((n-1)/(n+1))^2.
    const double fresnel[] = { 0, 0.04, 1.0 / 9, 0.25 };
    failures += !CheckVector("XMDFresnelTerm normal incidence", XMDFresnelTerm(XMDVectorSplatOne(), XMDVectorSet(1, 1.5, 2, 3)), fresnel, 4);
#if defined(_XM_DOUBLE_AVX_INTRINSICS_)
    const double zeros[] = { 0, 0, 0, 0 };
    failures += !CheckVector("XMDFresnelTerm grazing equal indices", XMDFresnelTerm(XMDVectorZero(), XMDVectorSplatOne()), zeros, 0);
    failures += !CheckVector("XMDVectorSaturate NaN", XMDVectorSaturate(XMDVectorReplicate(std::numeric_limits<double>::quiet_NaN())), zeros, 0);
#endif
    return failures;
}
