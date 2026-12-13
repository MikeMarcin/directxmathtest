//-------------------------------------------------------------------------------------
// double_surface.cpp - DirectXMath Extensions Test Suite
//
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.
//
// https://go.microsoft.com/fwlink/?LinkID=615560
//-------------------------------------------------------------------------------------

#include <DirectXMath.h>
#include <DirectXMathDouble.h>

#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace double_surface
{
    using DirectX::CXMDMATRIX;
    using DirectX::CXMDVECTOR;
    using DirectX::FXMDMATRIX;
    using DirectX::FXMDVECTOR;
    using DirectX::GXMDVECTOR;
    using DirectX::HXMDVECTOR;
    using DirectX::XMConvertMatrixDoubleToFloat;
    using DirectX::XMConvertVectorDoubleToFloat;
    using DirectX::XMD_1DIV2PI;
    using DirectX::XMD_1DIVPI;
    using DirectX::XMD_2PI;
    using DirectX::XMD_PI;
    using DirectX::XMD_PIDIV2;
    using DirectX::XMD_PIDIV4;
    using DirectX::XMD_SELECT_0;
    using DirectX::XMD_SELECT_1;
    using DirectX::XMDColorAdjustContrast;
    using DirectX::XMDColorAdjustSaturation;
    using DirectX::XMDColorEqual;
    using DirectX::XMDColorGreater;
    using DirectX::XMDColorGreaterOrEqual;
    using DirectX::XMDColorHSLToRGB;
    using DirectX::XMDColorHSVToRGB;
    using DirectX::XMDColorIsInfinite;
    using DirectX::XMDColorIsNaN;
    using DirectX::XMDColorLess;
    using DirectX::XMDColorLessOrEqual;
    using DirectX::XMDColorModulate;
    using DirectX::XMDColorNegative;
    using DirectX::XMDColorNotEqual;
    using DirectX::XMDColorRGBToHSL;
    using DirectX::XMDColorRGBToHSV;
    using DirectX::XMDColorRGBToSRGB;
    using DirectX::XMDColorRGBToXYZ;
    using DirectX::XMDColorRGBToYUV;
    using DirectX::XMDColorRGBToYUV_HD;
    using DirectX::XMDColorRGBToYUV_UHD;
    using DirectX::XMDColorSRGBToRGB;
    using DirectX::XMDColorSRGBToXYZ;
    using DirectX::XMDColorXYZToRGB;
    using DirectX::XMDColorXYZToSRGB;
    using DirectX::XMDColorYUVToRGB;
    using DirectX::XMDColorYUVToRGB_HD;
    using DirectX::XMDColorYUVToRGB_UHD;
    using DirectX::XMDConvertMatrixFloatToDouble;
    using DirectX::XMDConvertToDegrees;
    using DirectX::XMDConvertToRadians;
    using DirectX::XMDConvertVectorDoubleToInt;
    using DirectX::XMDConvertVectorDoubleToUInt;
    using DirectX::XMDConvertVectorFloatToDouble;
    using DirectX::XMDConvertVectorIntToDouble;
    using DirectX::XMDConvertVectorUIntToDouble;
    using DirectX::XMDFresnelTerm;
    using DirectX::XMDLoadLongLong;
    using DirectX::XMDLoadLongLong2;
    using DirectX::XMDLoadLongLong2A;
    using DirectX::XMDLoadLongLong3;
    using DirectX::XMDLoadLongLong3A;
    using DirectX::XMDLoadLongLong4;
    using DirectX::XMDLoadLongLong4A;
    using DirectX::XMDLoadDouble;
    using DirectX::XMDLoadDouble2;
    using DirectX::XMDLoadDouble2A;
    using DirectX::XMDLoadDouble3;
    using DirectX::XMDLoadDouble3A;
    using DirectX::XMDLoadDouble3x3;
    using DirectX::XMDLoadDouble3x4;
    using DirectX::XMDLoadDouble3x4A;
    using DirectX::XMDLoadDouble4;
    using DirectX::XMDLoadDouble4A;
    using DirectX::XMDLoadSLongLong2;
    using DirectX::XMDLoadSLongLong3;
    using DirectX::XMDLoadSLongLong4;
    using DirectX::XMDLoadULongLong2;
    using DirectX::XMDLoadULongLong3;
    using DirectX::XMDLoadULongLong4;
    using DirectX::XMDLoadDouble4x3;
    using DirectX::XMDLoadDouble4x3A;
    using DirectX::XMDLoadDouble4x4;
    using DirectX::XMDLoadDouble4x4A;
    using DirectX::XMDMATRIX;
    using DirectX::XMDMatrixAffineTransformation;
    using DirectX::XMDMatrixAffineTransformation2D;
    using DirectX::XMDMatrixDecompose;
    using DirectX::XMDMatrixDeterminant;
    using DirectX::XMDMatrixIdentity;
    using DirectX::XMDMatrixInverse;
    using DirectX::XMDMatrixIsIdentity;
    using DirectX::XMDMatrixIsInfinite;
    using DirectX::XMDMatrixIsNaN;
    using DirectX::XMDMatrixLookAtLH;
    using DirectX::XMDMatrixLookAtRH;
    using DirectX::XMDMatrixLookToLH;
    using DirectX::XMDMatrixLookToRH;
    using DirectX::XMDMatrixMultiply;
    using DirectX::XMDMatrixMultiplyTranspose;
    using DirectX::XMDMatrixOrthographicLH;
    using DirectX::XMDMatrixOrthographicOffCenterLH;
    using DirectX::XMDMatrixOrthographicOffCenterRH;
    using DirectX::XMDMatrixOrthographicRH;
    using DirectX::XMDMatrixPerspectiveFovLH;
    using DirectX::XMDMatrixPerspectiveFovRH;
    using DirectX::XMDMatrixPerspectiveLH;
    using DirectX::XMDMatrixPerspectiveOffCenterLH;
    using DirectX::XMDMatrixPerspectiveOffCenterRH;
    using DirectX::XMDMatrixPerspectiveRH;
    using DirectX::XMDMatrixReflect;
    using DirectX::XMDMatrixRotationAxis;
    using DirectX::XMDMatrixRotationNormal;
    using DirectX::XMDMatrixRotationQuaternion;
    using DirectX::XMDMatrixRotationRollPitchYaw;
    using DirectX::XMDMatrixRotationRollPitchYawFromVector;
    using DirectX::XMDMatrixRotationX;
    using DirectX::XMDMatrixRotationY;
    using DirectX::XMDMatrixRotationZ;
    using DirectX::XMDMatrixScaling;
    using DirectX::XMDMatrixScalingFromVector;
    using DirectX::XMDMatrixSet;
    using DirectX::XMDMatrixShadow;
    using DirectX::XMDMatrixTransformation;
    using DirectX::XMDMatrixTransformation2D;
    using DirectX::XMDMatrixTranslation;
    using DirectX::XMDMatrixTranslationFromVector;
    using DirectX::XMDMatrixTranspose;
    using DirectX::XMDMatrixVectorTensorProduct;
    using DirectX::XMDOUBLE2;
    using DirectX::XMDOUBLE2A;
    using DirectX::XMDOUBLE3;
    using DirectX::XMDOUBLE3A;
    using DirectX::XMDOUBLE3X3;
    using DirectX::XMDOUBLE3X4;
    using DirectX::XMDOUBLE3X4A;
    using DirectX::XMDOUBLE4;
    using DirectX::XMDOUBLE4A;
    using DirectX::XMDOUBLE4X3;
    using DirectX::XMDOUBLE4X3A;
    using DirectX::XMDOUBLE4X4;
    using DirectX::XMDOUBLE4X4A;
    using DirectX::XMLONGLONG2;
    using DirectX::XMLONGLONG3;
    using DirectX::XMLONGLONG4;
    using DirectX::XMULONGLONG2;
    using DirectX::XMULONGLONG3;
    using DirectX::XMULONGLONG4;
    using DirectX::XMDPlaneDot;
    using DirectX::XMDPlaneDotCoord;
    using DirectX::XMDPlaneDotNormal;
    using DirectX::XMDPlaneEqual;
    using DirectX::XMDPlaneFromPointNormal;
    using DirectX::XMDPlaneFromPoints;
    using DirectX::XMDPlaneIntersectLine;
    using DirectX::XMDPlaneIntersectPlane;
    using DirectX::XMDPlaneIsInfinite;
    using DirectX::XMDPlaneIsNaN;
    using DirectX::XMDPlaneNearEqual;
    using DirectX::XMDPlaneNormalize;
    using DirectX::XMDPlaneNormalizeEst;
    using DirectX::XMDPlaneNotEqual;
    using DirectX::XMDPlaneTransform;
    using DirectX::XMDPlaneTransformStream;
    using DirectX::XMDQuaternionBaryCentric;
    using DirectX::XMDQuaternionBaryCentricV;
    using DirectX::XMDQuaternionConjugate;
    using DirectX::XMDQuaternionDot;
    using DirectX::XMDQuaternionEqual;
    using DirectX::XMDQuaternionExp;
    using DirectX::XMDQuaternionIdentity;
    using DirectX::XMDQuaternionInverse;
    using DirectX::XMDQuaternionIsIdentity;
    using DirectX::XMDQuaternionIsInfinite;
    using DirectX::XMDQuaternionIsNaN;
    using DirectX::XMDQuaternionLength;
    using DirectX::XMDQuaternionLengthSq;
    using DirectX::XMDQuaternionLn;
    using DirectX::XMDQuaternionMultiply;
    using DirectX::XMDQuaternionNormalize;
    using DirectX::XMDQuaternionNormalizeEst;
    using DirectX::XMDQuaternionNotEqual;
    using DirectX::XMDQuaternionReciprocalLength;
    using DirectX::XMDQuaternionRotationAxis;
    using DirectX::XMDQuaternionRotationMatrix;
    using DirectX::XMDQuaternionRotationNormal;
    using DirectX::XMDQuaternionRotationRollPitchYaw;
    using DirectX::XMDQuaternionRotationRollPitchYawFromVector;
    using DirectX::XMDQuaternionSlerp;
    using DirectX::XMDQuaternionSlerpV;
    using DirectX::XMDQuaternionSquad;
    using DirectX::XMDQuaternionSquadSetup;
    using DirectX::XMDQuaternionSquadV;
    using DirectX::XMDQuaternionToAxisAngle;
    using DirectX::XMDScalarACos;
    using DirectX::XMDScalarACosEst;
    using DirectX::XMDScalarASin;
    using DirectX::XMDScalarASinEst;
    using DirectX::XMDScalarCos;
    using DirectX::XMDScalarCosEst;
    using DirectX::XMDScalarModAngle;
    using DirectX::XMDScalarNearEqual;
    using DirectX::XMDScalarSin;
    using DirectX::XMDScalarSinCos;
    using DirectX::XMDScalarSinCosEst;
    using DirectX::XMDScalarSinEst;
    using DirectX::XMDStoreDouble;
    using DirectX::XMDStoreDouble2;
    using DirectX::XMDStoreDouble2A;
    using DirectX::XMDStoreDouble3;
    using DirectX::XMDStoreDouble3A;
    using DirectX::XMDStoreDouble3x3;
    using DirectX::XMDStoreDouble3x4;
    using DirectX::XMDStoreDouble3x4A;
    using DirectX::XMDStoreDouble4;
    using DirectX::XMDStoreDouble4A;
    using DirectX::XMDStoreDouble4x3;
    using DirectX::XMDStoreDouble4x3A;
    using DirectX::XMDStoreDouble4x4;
    using DirectX::XMDStoreDouble4x4A;
    using DirectX::XMDStoreLongLong;
    using DirectX::XMDStoreLongLong2;
    using DirectX::XMDStoreLongLong2A;
    using DirectX::XMDStoreLongLong3;
    using DirectX::XMDStoreLongLong3A;
    using DirectX::XMDStoreLongLong4;
    using DirectX::XMDStoreLongLong4A;
    using DirectX::XMDStoreSLongLong2;
    using DirectX::XMDStoreSLongLong3;
    using DirectX::XMDStoreSLongLong4;
    using DirectX::XMDStoreULongLong2;
    using DirectX::XMDStoreULongLong3;
    using DirectX::XMDStoreULongLong4;
    using DirectX::XMDVECTOR;
    using DirectX::XMDVECTORF64;
    using DirectX::XMDVECTORI64;
    using DirectX::XMDVECTORU64;
    using DirectX::XMDVector2AngleBetweenNormals;
    using DirectX::XMDVector2AngleBetweenNormalsEst;
    using DirectX::XMDVector2AngleBetweenVectors;
    using DirectX::XMDVector2ClampLength;
    using DirectX::XMDVector2ClampLengthV;
    using DirectX::XMDVector2Cross;
    using DirectX::XMDVector2Dot;
    using DirectX::XMDVector2Equal;
    using DirectX::XMDVector2EqualInt;
    using DirectX::XMDVector2EqualIntR;
    using DirectX::XMDVector2EqualR;
    using DirectX::XMDVector2Greater;
    using DirectX::XMDVector2GreaterOrEqual;
    using DirectX::XMDVector2GreaterOrEqualR;
    using DirectX::XMDVector2GreaterR;
    using DirectX::XMDVector2InBounds;
    using DirectX::XMDVector2IntersectLine;
    using DirectX::XMDVector2IsInfinite;
    using DirectX::XMDVector2IsNaN;
    using DirectX::XMDVector2Length;
    using DirectX::XMDVector2LengthEst;
    using DirectX::XMDVector2LengthSq;
    using DirectX::XMDVector2Less;
    using DirectX::XMDVector2LessOrEqual;
    using DirectX::XMDVector2LinePointDistance;
    using DirectX::XMDVector2NearEqual;
    using DirectX::XMDVector2Normalize;
    using DirectX::XMDVector2NormalizeEst;
    using DirectX::XMDVector2NotEqual;
    using DirectX::XMDVector2NotEqualInt;
    using DirectX::XMDVector2Orthogonal;
    using DirectX::XMDVector2ReciprocalLength;
    using DirectX::XMDVector2ReciprocalLengthEst;
    using DirectX::XMDVector2Reflect;
    using DirectX::XMDVector2Refract;
    using DirectX::XMDVector2RefractV;
    using DirectX::XMDVector2Transform;
    using DirectX::XMDVector2TransformCoord;
    using DirectX::XMDVector2TransformCoordStream;
    using DirectX::XMDVector2TransformNormal;
    using DirectX::XMDVector2TransformNormalStream;
    using DirectX::XMDVector2TransformStream;
    using DirectX::XMDVector3AngleBetweenNormals;
    using DirectX::XMDVector3AngleBetweenNormalsEst;
    using DirectX::XMDVector3AngleBetweenVectors;
    using DirectX::XMDVector3ClampLength;
    using DirectX::XMDVector3ClampLengthV;
    using DirectX::XMDVector3ComponentsFromNormal;
    using DirectX::XMDVector3Cross;
    using DirectX::XMDVector3Dot;
    using DirectX::XMDVector3Equal;
    using DirectX::XMDVector3EqualInt;
    using DirectX::XMDVector3EqualIntR;
    using DirectX::XMDVector3EqualR;
    using DirectX::XMDVector3Greater;
    using DirectX::XMDVector3GreaterOrEqual;
    using DirectX::XMDVector3GreaterOrEqualR;
    using DirectX::XMDVector3GreaterR;
    using DirectX::XMDVector3InBounds;
    using DirectX::XMDVector3InverseRotate;
    using DirectX::XMDVector3IsInfinite;
    using DirectX::XMDVector3IsNaN;
    using DirectX::XMDVector3Length;
    using DirectX::XMDVector3LengthEst;
    using DirectX::XMDVector3LengthSq;
    using DirectX::XMDVector3Less;
    using DirectX::XMDVector3LessOrEqual;
    using DirectX::XMDVector3LinePointDistance;
    using DirectX::XMDVector3NearEqual;
    using DirectX::XMDVector3Normalize;
    using DirectX::XMDVector3NormalizeEst;
    using DirectX::XMDVector3NotEqual;
    using DirectX::XMDVector3NotEqualInt;
    using DirectX::XMDVector3Orthogonal;
    using DirectX::XMDVector3Project;
    using DirectX::XMDVector3ProjectStream;
    using DirectX::XMDVector3ReciprocalLength;
    using DirectX::XMDVector3ReciprocalLengthEst;
    using DirectX::XMDVector3Reflect;
    using DirectX::XMDVector3Refract;
    using DirectX::XMDVector3RefractV;
    using DirectX::XMDVector3Rotate;
    using DirectX::XMDVector3Transform;
    using DirectX::XMDVector3TransformCoord;
    using DirectX::XMDVector3TransformCoordStream;
    using DirectX::XMDVector3TransformNormal;
    using DirectX::XMDVector3TransformNormalStream;
    using DirectX::XMDVector3TransformStream;
    using DirectX::XMDVector3Unproject;
    using DirectX::XMDVector3UnprojectStream;
    using DirectX::XMDVector4AngleBetweenNormals;
    using DirectX::XMDVector4AngleBetweenNormalsEst;
    using DirectX::XMDVector4AngleBetweenVectors;
    using DirectX::XMDVector4ClampLength;
    using DirectX::XMDVector4ClampLengthV;
    using DirectX::XMDVector4Cross;
    using DirectX::XMDVector4Dot;
    using DirectX::XMDVector4Equal;
    using DirectX::XMDVector4EqualInt;
    using DirectX::XMDVector4EqualIntR;
    using DirectX::XMDVector4EqualR;
    using DirectX::XMDVector4Greater;
    using DirectX::XMDVector4GreaterOrEqual;
    using DirectX::XMDVector4GreaterOrEqualR;
    using DirectX::XMDVector4GreaterR;
    using DirectX::XMDVector4InBounds;
    using DirectX::XMDVector4IsInfinite;
    using DirectX::XMDVector4IsNaN;
    using DirectX::XMDVector4Length;
    using DirectX::XMDVector4LengthEst;
    using DirectX::XMDVector4LengthSq;
    using DirectX::XMDVector4Less;
    using DirectX::XMDVector4LessOrEqual;
    using DirectX::XMDVector4NearEqual;
    using DirectX::XMDVector4Normalize;
    using DirectX::XMDVector4NormalizeEst;
    using DirectX::XMDVector4NotEqual;
    using DirectX::XMDVector4NotEqualInt;
    using DirectX::XMDVector4Orthogonal;
    using DirectX::XMDVector4ReciprocalLength;
    using DirectX::XMDVector4ReciprocalLengthEst;
    using DirectX::XMDVector4Reflect;
    using DirectX::XMDVector4Refract;
    using DirectX::XMDVector4RefractV;
    using DirectX::XMDVector4Transform;
    using DirectX::XMDVector4TransformStream;
    using DirectX::XMDVectorAbs;
    using DirectX::XMDVectorACos;
    using DirectX::XMDVectorACosEst;
    using DirectX::XMDVectorAdd;
    using DirectX::XMDVectorAddAngles;
    using DirectX::XMDVectorAndCInt;
    using DirectX::XMDVectorAndInt;
    using DirectX::XMDVectorASin;
    using DirectX::XMDVectorASinEst;
    using DirectX::XMDVectorATan;
    using DirectX::XMDVectorATan2;
    using DirectX::XMDVectorATan2Est;
    using DirectX::XMDVectorATanEst;
    using DirectX::XMDVectorBaryCentric;
    using DirectX::XMDVectorBaryCentricV;
    using DirectX::XMDVectorCatmullRom;
    using DirectX::XMDVectorCatmullRomV;
    using DirectX::XMDVectorCeiling;
    using DirectX::XMDVectorClamp;
    using DirectX::XMDVectorCos;
    using DirectX::XMDVectorCosEst;
    using DirectX::XMDVectorCosH;
    using DirectX::XMDVectorDivide;
    using DirectX::XMDVectorEqual;
    using DirectX::XMDVectorEqualInt;
    using DirectX::XMDVectorEqualIntR;
    using DirectX::XMDVectorEqualR;
    using DirectX::XMDVectorExp;
    using DirectX::XMDVectorExp10;
    using DirectX::XMDVectorExp2;
    using DirectX::XMDVectorExpE;
    using DirectX::XMDVectorFalseInt;
    using DirectX::XMDVectorFloor;
    using DirectX::XMDVectorGetByIndex;
    using DirectX::XMDVectorGetByIndexPtr;
    using DirectX::XMDVectorGetIntByIndex;
    using DirectX::XMDVectorGetIntByIndexPtr;
    using DirectX::XMDVectorGetIntW;
    using DirectX::XMDVectorGetIntWPtr;
    using DirectX::XMDVectorGetIntX;
    using DirectX::XMDVectorGetIntXPtr;
    using DirectX::XMDVectorGetIntY;
    using DirectX::XMDVectorGetIntYPtr;
    using DirectX::XMDVectorGetIntZ;
    using DirectX::XMDVectorGetIntZPtr;
    using DirectX::XMDVectorGetW;
    using DirectX::XMDVectorGetWPtr;
    using DirectX::XMDVectorGetX;
    using DirectX::XMDVectorGetXPtr;
    using DirectX::XMDVectorGetY;
    using DirectX::XMDVectorGetYPtr;
    using DirectX::XMDVectorGetZ;
    using DirectX::XMDVectorGetZPtr;
    using DirectX::XMDVectorGreater;
    using DirectX::XMDVectorGreaterOrEqual;
    using DirectX::XMDVectorGreaterOrEqualR;
    using DirectX::XMDVectorGreaterR;
    using DirectX::XMDVectorHermite;
    using DirectX::XMDVectorHermiteV;
    using DirectX::XMDVectorInBounds;
    using DirectX::XMDVectorInBoundsR;
    using DirectX::XMDVectorInsert;
    using DirectX::XMDVectorIsInfinite;
    using DirectX::XMDVectorIsNaN;
    using DirectX::XMDVectorLerp;
    using DirectX::XMDVectorLerpV;
    using DirectX::XMDVectorLess;
    using DirectX::XMDVectorLessOrEqual;
    using DirectX::XMDVectorLog;
    using DirectX::XMDVectorLog10;
    using DirectX::XMDVectorLog2;
    using DirectX::XMDVectorLogE;
    using DirectX::XMDVectorMax;
    using DirectX::XMDVectorMergeXY;
    using DirectX::XMDVectorMergeZW;
    using DirectX::XMDVectorMin;
    using DirectX::XMDVectorMod;
    using DirectX::XMDVectorModAngles;
    using DirectX::XMDVectorMultiply;
    using DirectX::XMDVectorMultiplyAdd;
    using DirectX::XMDVectorNearEqual;
    using DirectX::XMDVectorNegate;
    using DirectX::XMDVectorNegativeMultiplySubtract;
    using DirectX::XMDVectorNorInt;
    using DirectX::XMDVectorNotEqual;
    using DirectX::XMDVectorNotEqualInt;
    using DirectX::XMDVectorOrInt;
    using DirectX::XMDVectorPermute;
    using DirectX::XMDVectorPow;
    using DirectX::XMDVectorReciprocal;
    using DirectX::XMDVectorReciprocalEst;
    using DirectX::XMDVectorReciprocalSqrt;
    using DirectX::XMDVectorReciprocalSqrtEst;
    using DirectX::XMDVectorReplicate;
    using DirectX::XMDVectorReplicateInt;
    using DirectX::XMDVectorReplicateIntPtr;
    using DirectX::XMDVectorReplicatePtr;
    using DirectX::XMDVectorRotateLeft;
    using DirectX::XMDVectorRotateRight;
    using DirectX::XMDVectorRound;
    using DirectX::XMDVectorSaturate;
    using DirectX::XMDVectorScale;
    using DirectX::XMDVectorSelect;
    using DirectX::XMDVectorSelectControl;
    using DirectX::XMDVectorSet;
    using DirectX::XMDVectorSetBinaryConstant;
    using DirectX::XMDVectorSetByIndex;
    using DirectX::XMDVectorSetByIndexPtr;
    using DirectX::XMDVectorSetInt;
    using DirectX::XMDVectorSetIntByIndex;
    using DirectX::XMDVectorSetIntByIndexPtr;
    using DirectX::XMDVectorSetIntW;
    using DirectX::XMDVectorSetIntWPtr;
    using DirectX::XMDVectorSetIntX;
    using DirectX::XMDVectorSetIntXPtr;
    using DirectX::XMDVectorSetIntY;
    using DirectX::XMDVectorSetIntYPtr;
    using DirectX::XMDVectorSetIntZ;
    using DirectX::XMDVectorSetIntZPtr;
    using DirectX::XMDVectorSetW;
    using DirectX::XMDVectorSetWPtr;
    using DirectX::XMDVectorSetX;
    using DirectX::XMDVectorSetXPtr;
    using DirectX::XMDVectorSetY;
    using DirectX::XMDVectorSetYPtr;
    using DirectX::XMDVectorSetZ;
    using DirectX::XMDVectorSetZPtr;
    using DirectX::XMDVectorShiftLeft;
    using DirectX::XMDVectorSin;
    using DirectX::XMDVectorSinCos;
    using DirectX::XMDVectorSinCosEst;
    using DirectX::XMDVectorSinEst;
    using DirectX::XMDVectorSinH;
    using DirectX::XMDVectorSplatConstant;
    using DirectX::XMDVectorSplatConstantInt;
    using DirectX::XMDVectorSplatEpsilon;
    using DirectX::XMDVectorSplatInfinity;
    using DirectX::XMDVectorSplatOne;
    using DirectX::XMDVectorSplatQNaN;
    using DirectX::XMDVectorSplatSignMask;
    using DirectX::XMDVectorSplatW;
    using DirectX::XMDVectorSplatX;
    using DirectX::XMDVectorSplatY;
    using DirectX::XMDVectorSplatZ;
    using DirectX::XMDVectorSqrt;
    using DirectX::XMDVectorSqrtEst;
    using DirectX::XMDVectorSubtract;
    using DirectX::XMDVectorSubtractAngles;
    using DirectX::XMDVectorSum;
    using DirectX::XMDVectorSwizzle;
    using DirectX::XMDVectorTan;
    using DirectX::XMDVectorTanEst;
    using DirectX::XMDVectorTanH;
    using DirectX::XMDVectorTrueInt;
    using DirectX::XMDVectorTruncate;
    using DirectX::XMDVectorXorInt;
    using DirectX::XMDVectorZero;
    using DirectX::XMDVerifyCPUSupport;
} // namespace double_surface

#if defined(__cpp_noexcept_function_type)
#define DOUBLE_TEST_NOEXCEPT noexcept
#else
#define DOUBLE_TEST_NOEXCEPT
#endif

int main()
{
    using VectorFloatToDoubleFunction = DirectX::XMDVECTOR (XM_CALLCONV *)(DirectX::FXMVECTOR) DOUBLE_TEST_NOEXCEPT;
    using VectorDoubleToFloatFunction = DirectX::XMVECTOR (XM_CALLCONV *)(DirectX::FXMDVECTOR) DOUBLE_TEST_NOEXCEPT;
    using MatrixFloatToDoubleFunction = DirectX::XMDMATRIX (XM_CALLCONV *)(DirectX::FXMMATRIX) DOUBLE_TEST_NOEXCEPT;
    using MatrixDoubleToFloatFunction = DirectX::XMMATRIX (XM_CALLCONV *)(DirectX::FXMDMATRIX) DOUBLE_TEST_NOEXCEPT;
    using MatrixInverseFunction =
        DirectX::XMDMATRIX (XM_CALLCONV *)(DirectX::XMDVECTOR*, DirectX::FXMDMATRIX) DOUBLE_TEST_NOEXCEPT;
    using VectorSetBinaryConstantFunction = DirectX::XMDVECTOR (XM_CALLCONV *)(
        std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) DOUBLE_TEST_NOEXCEPT;
    using VectorSplatConstantFunction = DirectX::XMDVECTOR (XM_CALLCONV *)(std::int32_t, std::uint32_t) DOUBLE_TEST_NOEXCEPT;
    using VectorSplatConstantIntFunction = DirectX::XMDVECTOR (XM_CALLCONV *)(std::int32_t) DOUBLE_TEST_NOEXCEPT;
    using LoadLongLongFunction = DirectX::XMDVECTOR (XM_CALLCONV *)(const std::uint64_t*) DOUBLE_TEST_NOEXCEPT;
    using StoreLongLongFunction = void (XM_CALLCONV *)(std::uint64_t*, DirectX::FXMDVECTOR) DOUBLE_TEST_NOEXCEPT;
    using VectorScaleConvertFunction = DirectX::XMDVECTOR (XM_CALLCONV *)(DirectX::FXMDVECTOR, std::uint32_t) DOUBLE_TEST_NOEXCEPT;
    using LoadSLongLong2Function = DirectX::XMDVECTOR (XM_CALLCONV *)(const DirectX::XMLONGLONG2*) DOUBLE_TEST_NOEXCEPT;
    using LoadSLongLong3Function = DirectX::XMDVECTOR (XM_CALLCONV *)(const DirectX::XMLONGLONG3*) DOUBLE_TEST_NOEXCEPT;
    using LoadSLongLong4Function = DirectX::XMDVECTOR (XM_CALLCONV *)(const DirectX::XMLONGLONG4*) DOUBLE_TEST_NOEXCEPT;
    using LoadULongLong2Function = DirectX::XMDVECTOR (XM_CALLCONV *)(const DirectX::XMULONGLONG2*) DOUBLE_TEST_NOEXCEPT;
    using LoadULongLong3Function = DirectX::XMDVECTOR (XM_CALLCONV *)(const DirectX::XMULONGLONG3*) DOUBLE_TEST_NOEXCEPT;
    using LoadULongLong4Function = DirectX::XMDVECTOR (XM_CALLCONV *)(const DirectX::XMULONGLONG4*) DOUBLE_TEST_NOEXCEPT;
    using StoreSLongLong2Function = void (XM_CALLCONV *)(DirectX::XMLONGLONG2*, DirectX::FXMDVECTOR) DOUBLE_TEST_NOEXCEPT;
    using StoreSLongLong3Function = void (XM_CALLCONV *)(DirectX::XMLONGLONG3*, DirectX::FXMDVECTOR) DOUBLE_TEST_NOEXCEPT;
    using StoreSLongLong4Function = void (XM_CALLCONV *)(DirectX::XMLONGLONG4*, DirectX::FXMDVECTOR) DOUBLE_TEST_NOEXCEPT;
    using StoreULongLong2Function = void (XM_CALLCONV *)(DirectX::XMULONGLONG2*, DirectX::FXMDVECTOR) DOUBLE_TEST_NOEXCEPT;
    using StoreULongLong3Function = void (XM_CALLCONV *)(DirectX::XMULONGLONG3*, DirectX::FXMDVECTOR) DOUBLE_TEST_NOEXCEPT;
    using StoreULongLong4Function = void (XM_CALLCONV *)(DirectX::XMULONGLONG4*, DirectX::FXMDVECTOR) DOUBLE_TEST_NOEXCEPT;

    static_assert(std::is_convertible<decltype(&DirectX::XMDConvertVectorFloatToDouble),
                                      VectorFloatToDoubleFunction>::value,
                  "XMDConvertVectorFloatToDouble signature mismatch");
    static_assert(std::is_convertible<decltype(&DirectX::XMConvertVectorDoubleToFloat),
                                      VectorDoubleToFloatFunction>::value,
                  "XMConvertVectorDoubleToFloat signature mismatch");
    static_assert(std::is_convertible<decltype(&DirectX::XMDConvertMatrixFloatToDouble),
                                      MatrixFloatToDoubleFunction>::value,
                  "XMDConvertMatrixFloatToDouble signature mismatch");
    static_assert(std::is_convertible<decltype(&DirectX::XMConvertMatrixDoubleToFloat),
                                      MatrixDoubleToFloatFunction>::value,
                  "XMConvertMatrixDoubleToFloat signature mismatch");
    static_assert(std::is_convertible<decltype(&DirectX::XMDMatrixInverse), MatrixInverseFunction>::value,
                  "XMDMatrixInverse signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDVectorSetBinaryConstant),
                               VectorSetBinaryConstantFunction>::value,
                  "XMDVectorSetBinaryConstant signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDVectorSplatConstant), VectorSplatConstantFunction>::value,
                  "XMDVectorSplatConstant signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDVectorSplatConstantInt),
                               VectorSplatConstantIntFunction>::value,
                  "XMDVectorSplatConstantInt signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDLoadLongLong), LoadLongLongFunction>::value,
                  "XMDLoadLongLong signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDLoadLongLong2), LoadLongLongFunction>::value,
                  "XMDLoadLongLong2 signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDLoadLongLong2A), LoadLongLongFunction>::value,
                  "XMDLoadLongLong2A signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDLoadLongLong3), LoadLongLongFunction>::value,
                  "XMDLoadLongLong3 signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDLoadLongLong3A), LoadLongLongFunction>::value,
                  "XMDLoadLongLong3A signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDLoadLongLong4), LoadLongLongFunction>::value,
                  "XMDLoadLongLong4 signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDLoadLongLong4A), LoadLongLongFunction>::value,
                  "XMDLoadLongLong4A signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDStoreLongLong), StoreLongLongFunction>::value,
                  "XMDStoreLongLong signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDStoreLongLong2), StoreLongLongFunction>::value,
                  "XMDStoreLongLong2 signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDStoreLongLong2A), StoreLongLongFunction>::value,
                  "XMDStoreLongLong2A signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDStoreLongLong3), StoreLongLongFunction>::value,
                  "XMDStoreLongLong3 signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDStoreLongLong3A), StoreLongLongFunction>::value,
                  "XMDStoreLongLong3A signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDStoreLongLong4), StoreLongLongFunction>::value,
                  "XMDStoreLongLong4 signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDStoreLongLong4A), StoreLongLongFunction>::value,
                  "XMDStoreLongLong4A signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDLoadSLongLong2), LoadSLongLong2Function>::value,
                  "XMDLoadSLongLong2 signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDLoadSLongLong3), LoadSLongLong3Function>::value,
                  "XMDLoadSLongLong3 signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDLoadSLongLong4), LoadSLongLong4Function>::value,
                  "XMDLoadSLongLong4 signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDLoadULongLong2), LoadULongLong2Function>::value,
                  "XMDLoadULongLong2 signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDLoadULongLong3), LoadULongLong3Function>::value,
                  "XMDLoadULongLong3 signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDLoadULongLong4), LoadULongLong4Function>::value,
                  "XMDLoadULongLong4 signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDStoreSLongLong2), StoreSLongLong2Function>::value,
                  "XMDStoreSLongLong2 signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDStoreSLongLong3), StoreSLongLong3Function>::value,
                  "XMDStoreSLongLong3 signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDStoreSLongLong4), StoreSLongLong4Function>::value,
                  "XMDStoreSLongLong4 signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDStoreULongLong2), StoreULongLong2Function>::value,
                  "XMDStoreULongLong2 signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDStoreULongLong3), StoreULongLong3Function>::value,
                  "XMDStoreULongLong3 signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDStoreULongLong4), StoreULongLong4Function>::value,
                  "XMDStoreULongLong4 signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDConvertVectorIntToDouble), VectorScaleConvertFunction>::value,
                  "XMDConvertVectorIntToDouble signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDConvertVectorDoubleToInt), VectorScaleConvertFunction>::value,
                  "XMDConvertVectorDoubleToInt signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDConvertVectorUIntToDouble), VectorScaleConvertFunction>::value,
                  "XMDConvertVectorUIntToDouble signature mismatch");
    static_assert(std::is_same<decltype(&DirectX::XMDConvertVectorDoubleToUInt), VectorScaleConvertFunction>::value,
                  "XMDConvertVectorDoubleToUInt signature mismatch");
    static_assert(noexcept(DirectX::XMDLoadLongLong(static_cast<const std::uint64_t*>(nullptr))) &&
                      noexcept(DirectX::XMDLoadLongLong2(static_cast<const std::uint64_t*>(nullptr))) &&
                      noexcept(DirectX::XMDLoadLongLong2A(static_cast<const std::uint64_t*>(nullptr))) &&
                      noexcept(DirectX::XMDLoadLongLong3(static_cast<const std::uint64_t*>(nullptr))) &&
                      noexcept(DirectX::XMDLoadLongLong3A(static_cast<const std::uint64_t*>(nullptr))) &&
                      noexcept(DirectX::XMDLoadLongLong4(static_cast<const std::uint64_t*>(nullptr))) &&
                      noexcept(DirectX::XMDLoadLongLong4A(static_cast<const std::uint64_t*>(nullptr))),
                  "XMDLoadLongLong functions must be noexcept");
    static_assert(noexcept(DirectX::XMDStoreLongLong(static_cast<std::uint64_t*>(nullptr),
                                                 std::declval<DirectX::FXMDVECTOR>())) &&
                      noexcept(DirectX::XMDStoreLongLong4A(static_cast<std::uint64_t*>(nullptr),
                                                       std::declval<DirectX::FXMDVECTOR>())) &&
                      noexcept(DirectX::XMDLoadSLongLong4(static_cast<const DirectX::XMLONGLONG4*>(nullptr))) &&
                      noexcept(DirectX::XMDLoadULongLong4(static_cast<const DirectX::XMULONGLONG4*>(nullptr))) &&
                      noexcept(DirectX::XMDStoreSLongLong4(static_cast<DirectX::XMLONGLONG4*>(nullptr),
                                                       std::declval<DirectX::FXMDVECTOR>())) &&
                      noexcept(DirectX::XMDStoreULongLong4(static_cast<DirectX::XMULONGLONG4*>(nullptr),
                                                       std::declval<DirectX::FXMDVECTOR>())) &&
                      noexcept(DirectX::XMDConvertVectorIntToDouble(std::declval<DirectX::FXMDVECTOR>(), 0U)) &&
                      noexcept(DirectX::XMDConvertVectorDoubleToInt(std::declval<DirectX::FXMDVECTOR>(), 0U)) &&
                      noexcept(DirectX::XMDConvertVectorUIntToDouble(std::declval<DirectX::FXMDVECTOR>(), 0U)) &&
                      noexcept(DirectX::XMDConvertVectorDoubleToUInt(std::declval<DirectX::FXMDVECTOR>(), 0U)),
                  "double integer load/store/convert functions must be noexcept");
    static_assert(noexcept(DirectX::XMDConvertVectorFloatToDouble(std::declval<DirectX::FXMVECTOR>())),
                  "XMDConvertVectorFloatToDouble must be noexcept");
    static_assert(noexcept(DirectX::XMConvertVectorDoubleToFloat(std::declval<DirectX::FXMDVECTOR>())),
                  "XMConvertVectorDoubleToFloat must be noexcept");
    static_assert(noexcept(DirectX::XMDConvertMatrixFloatToDouble(std::declval<DirectX::FXMMATRIX>())),
                  "XMDConvertMatrixFloatToDouble must be noexcept");
    static_assert(noexcept(DirectX::XMConvertMatrixDoubleToFloat(std::declval<DirectX::FXMDMATRIX>())),
                  "XMConvertMatrixDoubleToFloat must be noexcept");

    static_assert(sizeof(DirectX::XMDOUBLE4) == sizeof(double) * 4, "unexpected XMDOUBLE4 layout");
    static_assert(sizeof(DirectX::XMLONGLONG2) == sizeof(std::int64_t) * 2, "unexpected XMLONGLONG2 layout");
    static_assert(sizeof(DirectX::XMLONGLONG3) == sizeof(std::int64_t) * 3, "unexpected XMLONGLONG3 layout");
    static_assert(sizeof(DirectX::XMLONGLONG4) == sizeof(std::int64_t) * 4, "unexpected XMLONGLONG4 layout");
    static_assert(sizeof(DirectX::XMULONGLONG2) == sizeof(std::uint64_t) * 2, "unexpected XMULONGLONG2 layout");
    static_assert(sizeof(DirectX::XMULONGLONG3) == sizeof(std::uint64_t) * 3, "unexpected XMULONGLONG3 layout");
    static_assert(sizeof(DirectX::XMULONGLONG4) == sizeof(std::uint64_t) * 4, "unexpected XMULONGLONG4 layout");
    static_assert(alignof(DirectX::XMLONGLONG2) == alignof(std::int64_t), "unexpected XMLONGLONG2 alignment");
    static_assert(alignof(DirectX::XMLONGLONG3) == alignof(std::int64_t), "unexpected XMLONGLONG3 alignment");
    static_assert(alignof(DirectX::XMLONGLONG4) == alignof(std::int64_t), "unexpected XMLONGLONG4 alignment");
    static_assert(alignof(DirectX::XMULONGLONG2) == alignof(std::uint64_t), "unexpected XMULONGLONG2 alignment");
    static_assert(alignof(DirectX::XMULONGLONG3) == alignof(std::uint64_t), "unexpected XMULONGLONG3 alignment");
    static_assert(alignof(DirectX::XMULONGLONG4) == alignof(std::uint64_t), "unexpected XMULONGLONG4 alignment");
    static_assert(offsetof(DirectX::XMLONGLONG4, w) == sizeof(std::int64_t) * 3,
                  "unexpected XMLONGLONG4 member offsets");
    static_assert(offsetof(DirectX::XMULONGLONG4, w) == sizeof(std::uint64_t) * 3,
                  "unexpected XMULONGLONG4 member offsets");
    static_assert(std::is_standard_layout<DirectX::XMLONGLONG2>::value, "XMLONGLONG2 must have standard layout");
    static_assert(std::is_standard_layout<DirectX::XMLONGLONG3>::value, "XMLONGLONG3 must have standard layout");
    static_assert(std::is_standard_layout<DirectX::XMLONGLONG4>::value, "XMLONGLONG4 must have standard layout");
    static_assert(std::is_standard_layout<DirectX::XMULONGLONG2>::value, "XMULONGLONG2 must have standard layout");
    static_assert(std::is_standard_layout<DirectX::XMULONGLONG3>::value, "XMULONGLONG3 must have standard layout");
    static_assert(std::is_standard_layout<DirectX::XMULONGLONG4>::value, "XMULONGLONG4 must have standard layout");
    static_assert(std::is_trivially_copyable<DirectX::XMLONGLONG2>::value, "XMLONGLONG2 must be trivially copyable");
    static_assert(std::is_trivially_copyable<DirectX::XMLONGLONG3>::value, "XMLONGLONG3 must be trivially copyable");
    static_assert(std::is_trivially_copyable<DirectX::XMLONGLONG4>::value, "XMLONGLONG4 must be trivially copyable");
    static_assert(std::is_trivially_copyable<DirectX::XMULONGLONG2>::value, "XMULONGLONG2 must be trivially copyable");
    static_assert(std::is_trivially_copyable<DirectX::XMULONGLONG3>::value, "XMULONGLONG3 must be trivially copyable");
    static_assert(std::is_trivially_copyable<DirectX::XMULONGLONG4>::value, "XMULONGLONG4 must be trivially copyable");
    static_assert(std::is_nothrow_constructible<DirectX::XMLONGLONG2, const std::int64_t*>::value,
                  "XMLONGLONG2 pointer construction must be noexcept");
    static_assert(std::is_nothrow_constructible<DirectX::XMLONGLONG3, const std::int64_t*>::value,
                  "XMLONGLONG3 pointer construction must be noexcept");
    static_assert(std::is_nothrow_constructible<DirectX::XMLONGLONG4, const std::int64_t*>::value,
                  "XMLONGLONG4 pointer construction must be noexcept");
    static_assert(std::is_nothrow_constructible<DirectX::XMULONGLONG2, const std::uint64_t*>::value,
                  "XMULONGLONG2 pointer construction must be noexcept");
    static_assert(std::is_nothrow_constructible<DirectX::XMULONGLONG3, const std::uint64_t*>::value,
                  "XMULONGLONG3 pointer construction must be noexcept");
    static_assert(std::is_nothrow_constructible<DirectX::XMULONGLONG4, const std::uint64_t*>::value,
                  "XMULONGLONG4 pointer construction must be noexcept");
    static_assert(!std::is_convertible<const std::int64_t*, DirectX::XMLONGLONG2>::value,
                  "XMLONGLONG2 pointer constructor must be explicit");
    static_assert(!std::is_convertible<const std::uint64_t*, DirectX::XMULONGLONG2>::value,
                  "XMULONGLONG2 pointer constructor must be explicit");
    static_assert(sizeof(DirectX::XMDVECTOR) == sizeof(double) * 4, "unexpected XMDVECTOR size");
    static_assert(sizeof(DirectX::XMDMATRIX) == sizeof(double) * 16, "unexpected XMDMATRIX size");
    static_assert(alignof(DirectX::XMDMATRIX) == alignof(DirectX::XMDVECTOR),
                  "XMDMATRIX alignment must match XMDVECTOR");
#if defined(_XM_DOUBLE_AVX_INTRINSICS_)
    static_assert(std::is_same<DirectX::XMDVECTOR, __m256d>::value, "AVX XMDVECTOR must use the native register type");
    static_assert(alignof(DirectX::XMDVECTOR) == 32, "unexpected AVX XMDVECTOR alignment");
    static_assert(alignof(DirectX::XMDMATRIX) == 32, "unexpected AVX XMDMATRIX alignment");
#elif defined(_XM_DOUBLE_WASM_SIMD_INTRINSICS_)
    static_assert(sizeof(DirectX::XMDVECTOR) == 2 * sizeof(v128_t), "unexpected WebAssembly XMDVECTOR size");
    static_assert(alignof(DirectX::XMDVECTOR) == 16, "unexpected WebAssembly XMDVECTOR alignment");
    static_assert(alignof(DirectX::XMDMATRIX) == 16, "unexpected WebAssembly XMDMATRIX alignment");
#elif defined(_XM_DOUBLE_ARM_NEON_INTRINSICS_)
    static_assert(std::is_same<DirectX::XMDVECTOR, DirectX::__vector4d>::value,
                  "NEON XMDVECTOR must use the DirectX register-pair type");
    static_assert(sizeof(DirectX::XMDVECTOR) == sizeof(float64x2x2_t), "unexpected NEON XMDVECTOR size");
    static_assert(alignof(DirectX::XMDVECTOR) == 16, "unexpected NEON XMDVECTOR alignment");
    static_assert(alignof(DirectX::XMDMATRIX) == 16, "unexpected NEON XMDMATRIX alignment");
#else
    static_assert(std::is_same<DirectX::XMDVECTOR, DirectX::__vector4d>::value,
                  "scalar XMDVECTOR must use the scalar fallback type");
    static_assert(alignof(DirectX::XMDVECTOR) == alignof(double), "unexpected scalar XMDVECTOR alignment");
    static_assert(alignof(DirectX::XMDMATRIX) == alignof(double), "unexpected scalar XMDMATRIX alignment");
#endif
    static_assert(alignof(DirectX::XMDOUBLE2A) == 32, "unexpected XMDOUBLE2A alignment");
    static_assert(alignof(DirectX::XMDOUBLE3A) == 32, "unexpected XMDOUBLE3A alignment");
    static_assert(alignof(DirectX::XMDOUBLE4A) == 32, "unexpected XMDOUBLE4A alignment");
    static_assert(alignof(DirectX::XMDOUBLE4X3A) == 32, "unexpected XMDOUBLE4X3A alignment");
    static_assert(alignof(DirectX::XMDOUBLE3X4A) == 32, "unexpected XMDOUBLE3X4A alignment");
    static_assert(alignof(DirectX::XMDOUBLE4X4A) == 32, "unexpected XMDOUBLE4X4A alignment");
    static_assert(sizeof(DirectX::XMDVECTORF64) == sizeof(double) * 4, "unexpected XMDVECTORF64 size");
    static_assert(sizeof(DirectX::XMDVECTORI64) == sizeof(std::int64_t) * 4, "unexpected XMDVECTORI64 size");
    static_assert(sizeof(DirectX::XMDVECTORU64) == sizeof(std::uint64_t) * 4, "unexpected XMDVECTORU64 size");
    static_assert(alignof(DirectX::XMDVECTORF64) == 32, "unexpected XMDVECTORF64 alignment");
    static_assert(alignof(DirectX::XMDVECTORI64) == 32, "unexpected XMDVECTORI64 alignment");
    static_assert(alignof(DirectX::XMDVECTORU64) == 32, "unexpected XMDVECTORU64 alignment");
    static_assert(std::is_standard_layout<DirectX::XMDVECTORF64>::value, "XMDVECTORF64 must have standard layout");
    static_assert(std::is_standard_layout<DirectX::XMDVECTORI64>::value, "XMDVECTORI64 must have standard layout");
    static_assert(std::is_standard_layout<DirectX::XMDVECTORU64>::value, "XMDVECTORU64 must have standard layout");
    static_assert(std::is_trivially_copyable<DirectX::XMDVECTORF64>::value, "XMDVECTORF64 must be trivially copyable");
    static_assert(std::is_trivially_copyable<DirectX::XMDVECTORI64>::value, "XMDVECTORI64 must be trivially copyable");
    static_assert(std::is_trivially_copyable<DirectX::XMDVECTORU64>::value, "XMDVECTORU64 must be trivially copyable");
    static_assert(std::is_trivially_default_constructible<DirectX::XMDVECTOR>::value,
                  "XMDVECTOR default construction must remain trivial");
    static_assert(std::is_trivially_default_constructible<DirectX::XMDMATRIX>::value,
                  "XMDMATRIX default construction must remain trivial");
    static_assert(std::is_copy_constructible<DirectX::XMDMATRIX>::value,
                  "XMDMATRIX must remain copy constructible");
    static_assert(std::is_copy_assignable<DirectX::XMDMATRIX>::value,
                  "XMDMATRIX must remain copy assignable");
    static_assert(std::is_move_constructible<DirectX::XMDMATRIX>::value,
                  "XMDMATRIX must remain move constructible");
    static_assert(std::is_move_assignable<DirectX::XMDMATRIX>::value,
                  "XMDMATRIX must remain move assignable");
#if _XM_VECTORCALL_ && defined(_XM_DOUBLE_AVX_INTRINSICS_)
    static_assert(std::is_same<DirectX::FXMDMATRIX, const DirectX::XMDMATRIX>::value,
                  "AVX vectorcall must pass the first XMDMATRIX by value");
#else
    static_assert(std::is_same<DirectX::FXMDMATRIX, const DirectX::XMDMATRIX&>::value,
                  "non-AVX-vectorcall XMDMATRIX parameters must pass by reference");
#endif
    static_assert(std::is_same<DirectX::CXMDMATRIX, const DirectX::XMDMATRIX&>::value,
                  "second and later XMDMATRIX parameters must pass by reference");
#if (defined(_M_IX86) || defined(_M_ARM) || defined(_M_ARM64) || _XM_VECTORCALL_ || defined(__i386__) ||            \
     defined(__arm__) || defined(__aarch64__)) && !defined(_XM_DOUBLE_NO_INTRINSICS_)
    static_assert(std::is_same<DirectX::FXMDVECTOR, const DirectX::XMDVECTOR>::value,
                  "first through third XMDVECTOR parameters must pass by value");
#else
    static_assert(std::is_same<DirectX::FXMDVECTOR, const DirectX::XMDVECTOR&>::value,
                  "first through third XMDVECTOR parameters must pass by reference");
#endif
#if (defined(_M_ARM) || defined(_M_ARM64) || defined(_M_HYBRID_X86_ARM64) || defined(_M_ARM64EC) ||               \
     _XM_VECTORCALL_ || defined(__arm__) || defined(__aarch64__)) && !defined(_XM_DOUBLE_NO_INTRINSICS_)
    static_assert(std::is_same<DirectX::GXMDVECTOR, const DirectX::XMDVECTOR>::value,
                  "fourth XMDVECTOR parameter must pass by value");
#else
    static_assert(std::is_same<DirectX::GXMDVECTOR, const DirectX::XMDVECTOR&>::value,
                  "fourth XMDVECTOR parameter must pass by reference");
#endif
#if _XM_VECTORCALL_ && defined(_XM_DOUBLE_AVX_INTRINSICS_)
    static_assert(std::is_same<DirectX::HXMDVECTOR, const DirectX::XMDVECTOR>::value,
                  "fifth and sixth AVX vectorcall parameters must pass by value");
#else
    static_assert(std::is_same<DirectX::HXMDVECTOR, const DirectX::XMDVECTOR&>::value,
                  "fifth and sixth XMDVECTOR parameters must pass by reference");
#endif
    static_assert(std::is_same<DirectX::CXMDVECTOR, const DirectX::XMDVECTOR&>::value,
                  "seventh and later XMDVECTOR parameters must pass by reference");
    static_assert(std::is_same<decltype(DirectX::XMD_SELECT_0), const std::uint64_t>::value,
                  "double select-zero must be a 64-bit mask");
    static_assert(std::is_same<decltype(DirectX::XMD_SELECT_1), const std::uint64_t>::value,
                  "double select-one must be a 64-bit mask");
    static_assert(DirectX::XMD_SELECT_0 == 0x0000000000000000ULL, "unexpected double select-zero constant");
    static_assert(DirectX::XMD_SELECT_1 == 0xFFFFFFFFFFFFFFFFULL, "unexpected double select-one constant");
    static const DirectX::XMDVECTORF64 floatingConstant = { { { 1.0, 2.0, 3.0, 4.0 } } };
    static const DirectX::XMDVECTORI64 signedConstant = { { { 1, 2, 3, 4 } } };
    static const DirectX::XMDVECTORU64 unsignedConstant = {
        { { 0x0123456789ABCDEFULL, 0xFEDCBA9876543210ULL, 0x8000000000000000ULL, 0xFFFFFFFFFFFFFFFFULL } }
    };
    constexpr DirectX::XMDVECTOR constexprMatrixRow{};
    constexpr DirectX::XMDMATRIX constexprMatrix{
        constexprMatrixRow, constexprMatrixRow, constexprMatrixRow, constexprMatrixRow
    };
    const DirectX::XMDVECTOR floatingConstantVector = floatingConstant;
    const DirectX::XMDVECTOR signedConstantVector = signedConstant;
    const DirectX::XMDVECTOR unsignedConstantVector = unsignedConstant;
    const double* floatingConstantData = floatingConstant;
#if defined(_XM_DOUBLE_AVX_INTRINSICS_)
    const __m256i unsignedConstantBits = unsignedConstant;
    (void)unsignedConstantBits;
#elif defined(_XM_DOUBLE_ARM_NEON_INTRINSICS_) && (defined(__GNUC__) || defined(_ARM64_DISTINCT_NEON_TYPES))
    const int64x2x2_t signedConstantBits = signedConstant;
    const uint64x2x2_t unsignedConstantBits = unsignedConstant;
    (void)signedConstantBits;
    (void)unsignedConstantBits;
#endif
    const bool constantsValid = DirectX::XMDVectorGetX(floatingConstantVector) == 1.0 &&
                                DirectX::XMDVectorGetW(floatingConstantVector) == 4.0 &&
                                floatingConstantData[2] == 3.0 &&
                                DirectX::XMDVectorGetIntY(signedConstantVector) == 2ULL &&
                                DirectX::XMDVectorGetIntX(unsignedConstantVector) == 0x0123456789ABCDEFULL &&
                                DirectX::XMDVectorGetIntW(unsignedConstantVector) == 0xFFFFFFFFFFFFFFFFULL;
    constexpr DirectX::XMLONGLONG2 signedStorage2{-1, 2};
    constexpr DirectX::XMLONGLONG3 signedStorage3{-1, 2, -3};
    constexpr DirectX::XMLONGLONG4 signedStorage4{-1, 2, -3, 4};
    constexpr DirectX::XMULONGLONG2 unsignedStorage2{0, 0xFFFFFFFFFFFFFFFFULL};
    constexpr DirectX::XMULONGLONG3 unsignedStorage3{0, 0x8000000000000000ULL, 0xFFFFFFFFFFFFFFFFULL};
    constexpr DirectX::XMULONGLONG4 unsignedStorage4{
        0, 0x0123456789ABCDEFULL, 0x8000000000000000ULL, 0xFFFFFFFFFFFFFFFFULL
    };
    const std::int64_t signedStorageArray[4]{-4, 3, -2, 1};
    const std::uint64_t unsignedStorageArray[4]{
        0xFFFFFFFFFFFFFFFFULL, 0x8000000000000000ULL, 0xFEDCBA9876543210ULL, 0x0123456789ABCDEFULL
    };
    const DirectX::XMLONGLONG4 signedStorageFromArray{signedStorageArray};
    const DirectX::XMULONGLONG4 unsignedStorageFromArray{unsignedStorageArray};
    const bool integerStorageValid =
        signedStorage2.x == -1 && signedStorage2.y == 2 && signedStorage3.z == -3 && signedStorage4.w == 4 &&
        unsignedStorage2.y == 0xFFFFFFFFFFFFFFFFULL && unsignedStorage3.y == 0x8000000000000000ULL &&
        unsignedStorage4.z == 0x8000000000000000ULL && signedStorageFromArray.x == -4 &&
        signedStorageFromArray.w == 1 && unsignedStorageFromArray.x == 0xFFFFFFFFFFFFFFFFULL &&
        unsignedStorageFromArray.w == 0x0123456789ABCDEFULL;
    bool scalarMatrixAliasesValid = true;
#if defined(_XM_DOUBLE_NO_INTRINSICS_)
    DirectX::XMDMATRIX scalarMatrix{};
    scalarMatrix._11 = 1.0;
    scalarMatrix.m[1][2] = 7.0;
    scalarMatrix(3, 3) = 16.0;
    const DirectX::XMDMATRIX& constScalarMatrix = scalarMatrix;
    scalarMatrixAliasesValid =
        scalarMatrix.m[0][0] == 1.0 && DirectX::XMDVectorGetX(scalarMatrix.r[0]) == 1.0 &&
        constScalarMatrix(1, 2) == 7.0 && DirectX::XMDVectorGetZ(scalarMatrix.r[1]) == 7.0 &&
        scalarMatrix._44 == 16.0 && constScalarMatrix(3, 3) == 16.0 &&
        DirectX::XMDVectorGetW(scalarMatrix.r[3]) == 16.0;
#endif
#if (__cplusplus >= 202002L)
    constexpr DirectX::XMDOUBLE3X4 constexprMatrix3X4{0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    constexpr DirectX::XMDOUBLE4X3 constexprMatrix4X3{0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    static_assert(constexprMatrix3X4 == constexprMatrix3X4, "XMDOUBLE3X4 comparison must be constexpr");
    static_assert(constexprMatrix4X3 == constexprMatrix4X3, "XMDOUBLE4X3 comparison must be constexpr");
#endif

    const auto left = DirectX::XMDVectorSet(1.0, 2.0, 3.0, 4.0);
    const auto right = DirectX::XMDVectorSet(5.0, 6.0, 7.0, 8.0);
    const auto value = DirectX::XMDVectorAdd(left, right);
    const auto directValue =
        DirectX::XMDVectorAdd(DirectX::XMDVectorSet(1.0, 2.0, 3.0, 4.0), DirectX::XMDVectorSet(4.0, 3.0, 2.0, 1.0));
    const auto binaryConstant = DirectX::XMDVectorSetBinaryConstant(0U, 1U, 0U, 1U);
    const bool binaryConstantValid = DirectX::XMDVectorGetX(binaryConstant) == 0.0 &&
                                     DirectX::XMDVectorGetY(binaryConstant) == 1.0 &&
                                     DirectX::XMDVectorGetZ(binaryConstant) == 0.0 &&
                                     DirectX::XMDVectorGetW(binaryConstant) == 1.0;
    const auto splatConstant = DirectX::XMDVectorSplatConstant(15, 3);
    const auto splatConstantInt = DirectX::XMDVectorSplatConstantInt(-1);
    const bool splatConstantValid = DirectX::XMDVectorGetX(splatConstant) == 1.875 &&
                                    DirectX::XMDVectorGetW(splatConstant) == 1.875 &&
                                    DirectX::XMDVectorGetIntX(splatConstantInt) == 0xFFFFFFFFFFFFFFFFULL &&
                                    DirectX::XMDVectorGetIntW(splatConstantInt) == 0xFFFFFFFFFFFFFFFFULL;
    const DirectX::XMVECTOR floatConversionInput = DirectX::XMVectorSet(1.0f, 2.0f, 3.0f, 4.0f);
    const DirectX::XMDVECTOR convertedDoubleVector =
        DirectX::XMDConvertVectorFloatToDouble(floatConversionInput);
    const DirectX::XMVECTOR convertedFloatVector =
        DirectX::XMConvertVectorDoubleToFloat(convertedDoubleVector);
    static_assert(DirectX::XMDConvertToRadians(-90.0) == -DirectX::XMD_PIDIV2, "XMDConvertToRadians");
    static_assert(DirectX::XMDConvertToDegrees(DirectX::XMD_PI) == 180.0, "XMDConvertToDegrees");
    const bool cpuSupported = DirectX::XMDVerifyCPUSupport();
#ifndef _XM_DOUBLE_NO_XMDVECTOR_OVERLOADS_
    using namespace DirectX;

    const auto vectorSum = left + right;
    const auto vectorScaled = 2.0 * left;
    DirectX::XMDVECTOR vectorCompound = left;
    vectorCompound += right;
    vectorCompound *= 0.5;
#endif
    const auto swizzled = DirectX::XMDVectorSwizzle<DirectX::XM_SWIZZLE_W, DirectX::XM_SWIZZLE_X, DirectX::XM_SWIZZLE_Z,
                                                    DirectX::XM_SWIZZLE_Y>(value);
    const auto permuted = DirectX::XMDVectorPermute<DirectX::XM_PERMUTE_1W, DirectX::XM_PERMUTE_0X,
                                                    DirectX::XM_PERMUTE_1Y, DirectX::XM_PERMUTE_0Z>(value, right);
    const auto runtimeSwizzled = DirectX::XMDVectorSwizzle(value, 3, 0, 1, 2);
    const auto runtimePermuted = DirectX::XMDVectorPermute(value, right, 6, 1, 4, 3);
    const auto shifted = DirectX::XMDVectorShiftLeft<3>(value, right);
    const auto rotated = DirectX::XMDVectorRotateLeft<3>(value);
    const auto inserted = DirectX::XMDVectorInsert<3, 1, 0, 1, 0>(value, right);
    const auto cross3 = DirectX::XMDVector3Cross(value, right);
    const auto cross4 = DirectX::XMDVector4Cross(value, right, left);
    const auto product = DirectX::XMDQuaternionMultiply(value, right);
    const auto qNormal = DirectX::XMDQuaternionRotationNormal(value, 0.25);
    const auto qAxis = DirectX::XMDQuaternionRotationAxis(value, 0.25);
    const auto qAngles = DirectX::XMDQuaternionRotationRollPitchYawFromVector(value);
    const auto qLog = DirectX::XMDQuaternionLn(qAxis);
    const auto qExp = DirectX::XMDQuaternionExp(qLog);
    const auto qSlerp = DirectX::XMDQuaternionSlerp(qAxis, qExp, 0.5);
    const auto qSlerpV = DirectX::XMDQuaternionSlerpV(qAxis, qExp, DirectX::XMDVectorReplicate(0.5));
    const auto qSquad = DirectX::XMDQuaternionSquad(qAxis, qExp, qNormal, qAngles, 0.5);
    const auto qSquadV = DirectX::XMDQuaternionSquadV(qAxis, qExp, qNormal, qAngles, DirectX::XMDVectorReplicate(0.5));
    DirectX::XMDVECTOR qSetupA;
    DirectX::XMDVECTOR qSetupB;
    DirectX::XMDVECTOR qSetupC;
    DirectX::XMDQuaternionSquadSetup(&qSetupA, &qSetupB, &qSetupC, qAxis, qExp, qNormal, qAngles);
    const auto qBary = DirectX::XMDQuaternionBaryCentric(qAxis, qExp, qNormal, 0.25, 0.25);
    const auto qBaryV = DirectX::XMDQuaternionBaryCentricV(qAxis, qExp, qNormal, DirectX::XMDVectorReplicate(0.25),
                                                           DirectX::XMDVectorReplicate(0.25));
    const auto rotated3 = DirectX::XMDVector3Rotate(value, qAxis);
    const auto restored3 = DirectX::XMDVector3InverseRotate(rotated3, qAxis);
    DirectX::XMDVECTOR axis;
    double axisAngle = 0.0;
    DirectX::XMDQuaternionToAxisAngle(&axis, &axisAngle, qAxis);
    const auto mathDomain = DirectX::XMDVectorSet(0.1, 0.2, 0.3, 0.4);
    const auto positive = DirectX::XMDVectorSet(1.25, 1.5, 1.75, 2.0);
    const auto mod = DirectX::XMDVectorMod(value, right);
    const auto exp2 = DirectX::XMDVectorExp2(mathDomain);
    const auto exp10 = DirectX::XMDVectorExp10(mathDomain);
    const auto expE = DirectX::XMDVectorExpE(mathDomain);
    const auto expAlias = DirectX::XMDVectorExp(mathDomain);
    const auto log2 = DirectX::XMDVectorLog2(positive);
    const auto log10 = DirectX::XMDVectorLog10(positive);
    const auto logE = DirectX::XMDVectorLogE(positive);
    const auto logAlias = DirectX::XMDVectorLog(positive);
    const auto powValue = DirectX::XMDVectorPow(positive, mathDomain);
    const auto sinValue = DirectX::XMDVectorSin(mathDomain);
    const auto cosValue = DirectX::XMDVectorCos(mathDomain);
    DirectX::XMDVECTOR sinCosSin;
    DirectX::XMDVECTOR sinCosCos;
    DirectX::XMDVectorSinCos(&sinCosSin, &sinCosCos, mathDomain);
    const auto tanValue = DirectX::XMDVectorTan(mathDomain);
    const auto sinhValue = DirectX::XMDVectorSinH(mathDomain);
    const auto coshValue = DirectX::XMDVectorCosH(mathDomain);
    const auto tanhValue = DirectX::XMDVectorTanH(mathDomain);
    const auto asinValue = DirectX::XMDVectorASin(mathDomain);
    const auto acosValue = DirectX::XMDVectorACos(mathDomain);
    const auto atanValue = DirectX::XMDVectorATan(mathDomain);
    const auto atan2Value = DirectX::XMDVectorATan2(mathDomain, positive);
    const auto length2Est = DirectX::XMDVector2LengthEst(value);
    const auto length3Est = DirectX::XMDVector3LengthEst(value);
    const auto length4Est = DirectX::XMDVector4LengthEst(value);
    const auto reciprocalLength2Est = DirectX::XMDVector2ReciprocalLengthEst(value);
    const auto reciprocalLength3Est = DirectX::XMDVector3ReciprocalLengthEst(value);
    const auto reciprocalLength4Est = DirectX::XMDVector4ReciprocalLengthEst(value);
    const auto normalize2Est = DirectX::XMDVector2NormalizeEst(value);
    const auto normalize3Est = DirectX::XMDVector3NormalizeEst(value);
    const auto normalize4Est = DirectX::XMDVector4NormalizeEst(value);
    const auto sqrtEst = DirectX::XMDVectorSqrtEst(positive);
    const auto reciprocalEst = DirectX::XMDVectorReciprocalEst(positive);
    const auto reciprocalSqrtEst = DirectX::XMDVectorReciprocalSqrtEst(positive);
    const auto sinEst = DirectX::XMDVectorSinEst(mathDomain);
    const auto cosEst = DirectX::XMDVectorCosEst(mathDomain);
    DirectX::XMDVECTOR sinCosSinEst;
    DirectX::XMDVECTOR sinCosCosEst;
    DirectX::XMDVectorSinCosEst(&sinCosSinEst, &sinCosCosEst, mathDomain);
    const auto tanEst = DirectX::XMDVectorTanEst(mathDomain);
    const auto asinEst = DirectX::XMDVectorASinEst(mathDomain);
    const auto acosEst = DirectX::XMDVectorACosEst(mathDomain);
    const auto atanEst = DirectX::XMDVectorATanEst(mathDomain);
    const auto atan2Est = DirectX::XMDVectorATan2Est(mathDomain, positive);
    const auto angle2Est = DirectX::XMDVector2AngleBetweenNormalsEst(DirectX::XMDVectorSet(1.0, 0.0, 0.0, 0.0),
                                                                     DirectX::XMDVectorSet(0.0, 1.0, 0.0, 0.0));
    const auto angle3Est = DirectX::XMDVector3AngleBetweenNormalsEst(DirectX::XMDVectorSet(1.0, 0.0, 0.0, 0.0),
                                                                     DirectX::XMDVectorSet(0.0, 0.0, 1.0, 0.0));
    const auto angle4Est = DirectX::XMDVector4AngleBetweenNormalsEst(DirectX::XMDVectorSet(1.0, 0.0, 0.0, 0.0),
                                                                     DirectX::XMDVectorSet(0.0, 0.0, 0.0, 1.0));
    const auto quaternionNormalizeEst = DirectX::XMDQuaternionNormalizeEst(qAxis);
    const auto planeNormalizeEst = DirectX::XMDPlaneNormalizeEst(value);
    const double scalarSinEst = DirectX::XMDScalarSinEst(0.25);
    const double scalarCosEst = DirectX::XMDScalarCosEst(0.25);
    double scalarSinCosSinEst = 0.0;
    double scalarSinCosCosEst = 0.0;
    DirectX::XMDScalarSinCosEst(&scalarSinCosSinEst, &scalarSinCosCosEst, 0.25);
    const double scalarASinEst = DirectX::XMDScalarASinEst(0.25);
    const double scalarACosEst = DirectX::XMDScalarACosEst(0.25);
    const auto angles = DirectX::XMDVectorModAngles(value);
    const auto angleSum = DirectX::XMDVectorAddAngles(value, right);
    const auto angleSub = DirectX::XMDVectorSubtractAngles(value, right);
    const auto matrix =
        DirectX::XMDMATRIX{1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0, 11.0, 12.0, 13.0, 14.0, 15.0, 16.0};
    const DirectX::XMMATRIX floatConversionMatrix = DirectX::XMMatrixSet(
        1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    const DirectX::XMDMATRIX convertedDoubleMatrix =
        DirectX::XMDConvertMatrixFloatToDouble(floatConversionMatrix);
    const DirectX::XMMATRIX convertedFloatMatrix =
        DirectX::XMConvertMatrixDoubleToFloat(convertedDoubleMatrix);
    const double pointerMatrixValues[16]{
        1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0, 11.0, 12.0, 13.0, 14.0, 15.0, 16.0,
    };
    const DirectX::XMDMATRIX pointerMatrix{pointerMatrixValues};
    const auto matrixPositive = +matrix;
    const auto matrixNegative = -matrix;
    const auto matrixAdd = matrix + pointerMatrix;
    const auto matrixSubtract = matrix - pointerMatrix;
    const auto matrixOperatorProduct = matrix * pointerMatrix;
    const auto matrixScaleRight = matrix * 2.0;
    const auto matrixScaleLeft = 2.0 * matrix;
    const auto matrixDivide = matrix / 2.0;
    DirectX::XMDMATRIX matrixCompound = matrix;
    matrixCompound += pointerMatrix;
    matrixCompound -= pointerMatrix;
    matrixCompound *= DirectX::XMDMatrixIdentity();
    matrixCompound *= 2.0;
    matrixCompound /= 2.0;
    double storedDouble = 1.0;
    const auto loadedDouble = DirectX::XMDLoadDouble(&storedDouble);
    DirectX::XMDStoreDouble(&storedDouble, loadedDouble);
    DirectX::XMDOUBLE3X3 stored3X3{};
    DirectX::XMDStoreDouble3x3(&stored3X3, matrix);
    const auto loaded3X3 = DirectX::XMDLoadDouble3x3(&stored3X3);
    DirectX::XMDOUBLE4X3 stored4X3{};
    DirectX::XMDStoreDouble4x3(&stored4X3, matrix);
    const auto loaded4X3 = DirectX::XMDLoadDouble4x3(&stored4X3);
    DirectX::XMDOUBLE3X4 stored3X4{};
    DirectX::XMDStoreDouble3x4(&stored3X4, matrix);
    const auto loaded3X4 = DirectX::XMDLoadDouble3x4(&stored3X4);
    DirectX::XMDOUBLE2A stored2A{};
    DirectX::XMDStoreDouble2A(&stored2A, value);
    const auto loaded2A = DirectX::XMDLoadDouble2A(&stored2A);
    DirectX::XMDOUBLE3A stored3A{};
    DirectX::XMDStoreDouble3A(&stored3A, value);
    const auto loaded3A = DirectX::XMDLoadDouble3A(&stored3A);
    DirectX::XMDOUBLE4A stored4A{};
    DirectX::XMDStoreDouble4A(&stored4A, value);
    const auto loaded4A = DirectX::XMDLoadDouble4A(&stored4A);
    DirectX::XMDOUBLE4X3A stored4X3A{};
    DirectX::XMDStoreDouble4x3A(&stored4X3A, matrix);
    const auto loaded4X3A = DirectX::XMDLoadDouble4x3A(&stored4X3A);
    DirectX::XMDOUBLE3X4A stored3X4A{};
    DirectX::XMDStoreDouble3x4A(&stored3X4A, matrix);
    const auto loaded3X4A = DirectX::XMDLoadDouble3x4A(&stored3X4A);
    DirectX::XMDOUBLE4X4A stored4X4A{};
    DirectX::XMDStoreDouble4x4A(&stored4X4A, matrix);
    const auto loaded4X4A = DirectX::XMDLoadDouble4x4A(&stored4X4A);
    const auto matrixProduct = DirectX::XMDMatrixMultiply(matrix, matrix);
    const auto matricesEqual = [](const DirectX::XMDMATRIX& M1, const DirectX::XMDMATRIX& M2) noexcept {
        return DirectX::XMDVector4Equal(M1.r[0], M2.r[0]) &&
               DirectX::XMDVector4Equal(M1.r[1], M2.r[1]) &&
               DirectX::XMDVector4Equal(M1.r[2], M2.r[2]) &&
               DirectX::XMDVector4Equal(M1.r[3], M2.r[3]);
    };
    const DirectX::XMDMATRIX matrixNegativeExpected{
        -1.0, -2.0, -3.0, -4.0, -5.0, -6.0, -7.0, -8.0,
        -9.0, -10.0, -11.0, -12.0, -13.0, -14.0, -15.0, -16.0
    };
    const DirectX::XMDMATRIX matrixDoubledExpected{
        2.0, 4.0, 6.0, 8.0, 10.0, 12.0, 14.0, 16.0,
        18.0, 20.0, 22.0, 24.0, 26.0, 28.0, 30.0, 32.0
    };
    const DirectX::XMDMATRIX matrixHalvedExpected{
        0.5, 1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0,
        4.5, 5.0, 5.5, 6.0, 6.5, 7.0, 7.5, 8.0
    };
    const DirectX::XMDMATRIX matrixZeroExpected{
        0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
        0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0
    };
    const DirectX::XMDMATRIX matrixProductExpected{
        90.0, 100.0, 110.0, 120.0, 202.0, 228.0, 254.0, 280.0,
        314.0, 356.0, 398.0, 440.0, 426.0, 484.0, 542.0, 600.0
    };
    const bool matrixOperatorsValid =
        matricesEqual(matrixPositive, matrix) && matricesEqual(matrixNegative, matrixNegativeExpected) &&
        matricesEqual(matrixAdd, matrixDoubledExpected) && matricesEqual(matrixSubtract, matrixZeroExpected) &&
        matricesEqual(matrixOperatorProduct, matrixProductExpected) &&
        matricesEqual(matrixScaleRight, matrixDoubledExpected) &&
        matricesEqual(matrixScaleLeft, matrixDoubledExpected) &&
        matricesEqual(matrixDivide, matrixHalvedExpected) && matricesEqual(matrixCompound, matrix) &&
        matricesEqual(matrixProduct, matrixProductExpected);
    const auto matrixTranspose = DirectX::XMDMatrixMultiplyTranspose(matrix, matrix);
    const auto matrixTranslation = DirectX::XMDMatrixTranslationFromVector(value);
    const auto matrixScaling = DirectX::XMDMatrixScalingFromVector(value);
    const auto matrixRotation = DirectX::XMDMatrixRotationRollPitchYawFromVector(value);
    const auto qFromMatrix = DirectX::XMDQuaternionRotationMatrix(matrixRotation);
    const auto matrixReflect = DirectX::XMDMatrixReflect(value);
    const auto matrixShadow = DirectX::XMDMatrixShadow(value, right);
    const auto matrixLookTo = DirectX::XMDMatrixLookToLH(value, right, left);
    const auto matrixLookAt = DirectX::XMDMatrixLookAtRH(value, right, left);
    DirectX::XMDVECTOR decomposedScale;
    DirectX::XMDVECTOR decomposedRotation;
    DirectX::XMDVECTOR decomposedTranslation;
    const bool decomposed =
        DirectX::XMDMatrixDecompose(&decomposedScale, &decomposedRotation, &decomposedTranslation, matrixScaling);

    const DirectX::XMVECTOR zero = DirectX::XMVectorZero();
    (void)zero;
    (void)directValue;
    (void)constexprMatrix;
    (void)convertedDoubleVector;
    (void)convertedFloatVector;
    (void)cpuSupported;
#ifndef _XM_DOUBLE_NO_XMDVECTOR_OVERLOADS_
    (void)vectorSum;
    (void)vectorScaled;
    (void)vectorCompound;
#endif
    (void)swizzled;
    (void)permuted;
    (void)runtimeSwizzled;
    (void)runtimePermuted;
    (void)shifted;
    (void)rotated;
    (void)inserted;
    (void)cross3;
    (void)cross4;
    (void)product;
    (void)qNormal;
    (void)qAxis;
    (void)qAngles;
    (void)qLog;
    (void)qExp;
    (void)qSlerp;
    (void)qSlerpV;
    (void)qSquad;
    (void)qSquadV;
    (void)qSetupA;
    (void)qSetupB;
    (void)qSetupC;
    (void)qBary;
    (void)qBaryV;
    (void)rotated3;
    (void)restored3;
    (void)axis;
    (void)axisAngle;
    (void)mod;
    (void)exp2;
    (void)exp10;
    (void)expE;
    (void)expAlias;
    (void)log2;
    (void)log10;
    (void)logE;
    (void)logAlias;
    (void)powValue;
    (void)sinValue;
    (void)cosValue;
    (void)sinCosSin;
    (void)sinCosCos;
    (void)tanValue;
    (void)sinhValue;
    (void)coshValue;
    (void)tanhValue;
    (void)asinValue;
    (void)acosValue;
    (void)atanValue;
    (void)atan2Value;
    (void)length2Est;
    (void)length3Est;
    (void)length4Est;
    (void)reciprocalLength2Est;
    (void)reciprocalLength3Est;
    (void)reciprocalLength4Est;
    (void)normalize2Est;
    (void)normalize3Est;
    (void)normalize4Est;
    (void)sqrtEst;
    (void)reciprocalEst;
    (void)reciprocalSqrtEst;
    (void)sinEst;
    (void)cosEst;
    (void)sinCosSinEst;
    (void)sinCosCosEst;
    (void)tanEst;
    (void)asinEst;
    (void)acosEst;
    (void)atanEst;
    (void)atan2Est;
    (void)angle2Est;
    (void)angle3Est;
    (void)angle4Est;
    (void)quaternionNormalizeEst;
    (void)planeNormalizeEst;
    (void)scalarSinEst;
    (void)scalarCosEst;
    (void)scalarSinCosSinEst;
    (void)scalarSinCosCosEst;
    (void)scalarASinEst;
    (void)scalarACosEst;
    (void)angles;
    (void)angleSum;
    (void)angleSub;
    (void)convertedDoubleMatrix;
    (void)convertedFloatMatrix;
    (void)pointerMatrix;
    (void)storedDouble;
    (void)loaded3X3;
    (void)loaded4X3;
    (void)loaded3X4;
    (void)loaded2A;
    (void)loaded3A;
    (void)loaded4A;
    (void)loaded4X3A;
    (void)loaded3X4A;
    (void)loaded4X4A;
    (void)matrixTranspose;
    (void)matrixTranslation;
    (void)matrixScaling;
    (void)matrixRotation;
    (void)qFromMatrix;
    (void)matrixReflect;
    (void)matrixShadow;
    (void)matrixLookTo;
    (void)matrixLookAt;
    (void)decomposedScale;
    (void)decomposedRotation;
    (void)decomposedTranslation;
    (void)decomposed;
    return DirectX::XMDVectorGetX(value) == 6.0 && constantsValid && integerStorageValid && binaryConstantValid &&
                   splatConstantValid && scalarMatrixAliasesValid && matrixOperatorsValid
               ? 0
               : 1;
}
