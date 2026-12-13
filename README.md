# Test Suite for _DirectX Math_

Copyright (c) Microsoft Corporation.

This repo contains the test suite for [DirectXMath](https://github.com/Microsoft/DirectXMath). For setup instructions, see the [wiki](https://github.com/walbourn/directxmathtest/wiki).

When the test suite is checked out below a DirectXMath tree containing ``Extensions/DirectXMathDouble.h``, CMake enables ``BUILD_DOUBLE_TEST`` by default. Run ``ctest --test-dir <build-directory> -L Double --output-on-failure`` after building to check the C++11 surface, scalar backend, platform backend, and built-in math kernels. On x86, the suite also builds AVX, FMA3, and AVX2 variants; a separate baseline entry point skips a variant when the CPU or OS lacks the required support.

The double suite also tests scalar doubles with float SIMD enabled (AVX on x86), compiles
the surface/ABI assertions with each x86 variant's flags, and checks storage-type
comparisons in C++20 when supported. MSVC builds include an AVX2 SVML runtime
variant unless ``BUILD_DISABLE_SVML`` is set. The built-in and default variants
can select the same backend; they additionally check configuration selection.
On MSVC, the FMA3-capable variant uses ``/arch:AVX2`` because that compiler has no
separate AVX-plus-FMA switch.

Double correctness targets override the float suite's fast floating-point mode
with ``/fp:precise`` or ``-fno-fast-math -ffp-contract=off``. Explicit SIMD FMA
instructions are still exercised. The tests require IEEE special-value behavior.

The ``ext/double/xmd*.cpp`` files add named assertions for accessors, bit masks,
all 4,096 runtime and template permutes, rounding boundaries, transcendental
functions, geometry, matrices, quaternions, planes, colors, and stream bounds.
New arithmetic checks use exact results or per-case ULP limits; composed operations
allow for their conditioning. The older integration checks use a bound of
``64 * DBL_EPSILON * (1 + abs(expected))``, with exact comparison when tolerance
is zero. Bit-preserving APIs and signed-zero requirements are checked separately.
Failures report the API and, for vector comparisons, the failing lane and values.

The trigonometric tests use MPFR reference values for large angles, including
their binary64 neighbors. Stream tests cover packed and padded input and output,
in-place operation, and counts from zero through 17. Narrow integer stores are
checked for floating-point exceptions from unused components.

All content and source code for this package are subject to the terms of the [MIT License](https://opensource.org/licenses/MIT).

This project has adopted the [Microsoft Open Source Code of Conduct](https://opensource.microsoft.com/codeofconduct/). For more information see the [Code of Conduct FAQ](https://opensource.microsoft.com/codeofconduct/faq/) or contact [opencode@microsoft.com](mailto:opencode@microsoft.com) with any additional questions or comments.
