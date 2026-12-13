// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

// WASI Preview 1 runner for CMAKE_CROSSCOMPILING_EMULATOR.
const { readFileSync } = require('node:fs');
const { WASI } = require('node:wasi');

const args = process.argv.slice(2);
const wasi = new WASI({ version: 'preview1', args });
const binary = new WebAssembly.Module(readFileSync(args[0]));
const instance = new WebAssembly.Instance(binary, wasi.getImportObject());
process.exitCode = wasi.start(instance);
