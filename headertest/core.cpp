// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

// This test ensures that all public headers fully include all their dependancies, as well compile cleanly at maximum warning level

#include "DirectXMath.h"

#if defined(TEST_WASM_SIMD) && !defined(_XM_WASM_SIMD_INTRINSICS_)
#error Expected native WebAssembly SIMD.
#endif
#if defined(TEST_WASM_AVX) && !defined(_XM_AVX_INTRINSICS_)
#error Expected Emscripten AVX compatibility.
#endif

#if defined(_XM_WASM_SIMD_INTRINSICS_)
static_assert(sizeof(DirectX::XMVECTOR) == 16 && alignof(DirectX::XMVECTOR) == 16, "Unexpected SIMD128 vector layout");
static_assert(sizeof(DirectX::XMMATRIX) == 64 && alignof(DirectX::XMMATRIX) == 16, "Unexpected SIMD128 matrix layout");
#endif

int core()
{
#if defined(__wasm__)
    using namespace DirectX;
    if (!XMVerifyCPUSupport())
        return 1;

    // Exercise both register shuffles and runtime indices with a NaN payload and negative zero.
    const XMVECTOR a = XMVectorSetInt(0x7FC12345, 0x80000000, 2, 3);
    const XMVECTOR b = XMVectorSetInt(4, 5, 6, 7);
    volatile uint32_t index = 6;
    const XMVECTOR permuted = XMVectorPermute(a, b, index, 1, 0, 7);
    if (!XMVector4EqualInt(permuted, XMVectorPermute<6, 1, 0, 7>(a, b)))
        return 1;
    uint32_t lanes[4] = { 0, 0, 0, 0xDEADBEEF };
    XMStoreInt3(lanes, permuted);
    if (lanes[0] != 6 || lanes[1] != 0x80000000 || lanes[2] != 0x7FC12345 || lanes[3] != 0xDEADBEEF)
        return 1;
    if (!XMVector4EqualInt(XMLoadInt3(lanes), XMVectorSetInt(6, 0x80000000, 0x7FC12345, 0)))
        return 1;
#endif
    return 0;
}
