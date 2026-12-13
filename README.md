# Test Suite for _DirectX Math_

Copyright (c) Microsoft Corporation.

This repo contains the test suite for [DirectXMath](https://github.com/Microsoft/DirectXMath). For setup instructions, see the [wiki](https://github.com/walbourn/directxmathtest/wiki).

## WebAssembly

Use the matching DirectXMath headers and a separate build directory for
each target. From the test repository, run the Emscripten suite with Node.js.

```sh
emcmake cmake -S . -B build-em -DCMAKE_BUILD_TYPE=Release -DBUILD_WASM_SIMD=ON
cmake --build build-em
ctest --test-dir build-em --output-on-failure
```

For native WebAssembly, set ``WASI_SDK_PATH`` to the WASI SDK installation
and use the included WASI Preview 1 runner with Node.js 24 or later. The
MatrixStack test also needs WebAssembly exception handling. These examples
were tested with Emscripten 7.0.5, WASI SDK 35 and Node.js 26.

```sh
cmake -S . -B build-wasi -DCMAKE_BUILD_TYPE=Release -DBUILD_WASM_SIMD=ON \
  -DCMAKE_TOOLCHAIN_FILE="$WASI_SDK_PATH/share/cmake/wasi-sdk-p1.cmake" \
  -DCMAKE_CROSSCOMPILING_EMULATOR="node;$PWD/wasi.cjs"
cmake --build build-wasi
ctest --test-dir build-wasi --output-on-failure
```

``BUILD_WASM_SIMD`` enables native SIMD128. For Emscripten AVX compatibility,
use ``-DBUILD_WASM_AVX=ON`` instead. Omit both options for a baseline build.
``BUILD_NO_INTRINSICS`` overrides both options. The header test checks the
selected backend, vector layout and bit-preserving lane operations.

All content and source code for this package are subject to the terms of the [MIT License](https://opensource.org/licenses/MIT).

This project has adopted the [Microsoft Open Source Code of Conduct](https://opensource.microsoft.com/codeofconduct/). For more information see the [Code of Conduct FAQ](https://opensource.microsoft.com/codeofconduct/faq/) or contact [opencode@microsoft.com](mailto:opencode@microsoft.com) with any additional questions or comments.
