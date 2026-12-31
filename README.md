# francaidl-generator

Command-line code generator for Franca IDL (`.fidl`) and Franca deployment (`.fdepl`) files. It depends on the `libfrancaidl` library (model, parser and reference resolution) and supports exactly three generators:

- `doc` — HTML API documentation
- `capi` — CommonAPI Core C++ code
- `someip` — CommonAPI SOME/IP C++ code

## Origin

`francaidl-generator` is derived from the command-line FIDL generator of [hanhai-modules/fidl-generator](https://gitee.com/hanhai-modules/fidl-generator) on Gitee, the Franca IDL (FIDL) generator published by Black Sesame Technologies (黑芝麻智能科技, `bstai` / Hanhai) under the Apache License, Version 2.0 (`Copyright (c) 2024 Black Sesame Technologies`).

It has been trimmed to the HTML documentation, CommonAPI Core and SOME/IP generators; the model/parser library lives in the companion repository `libfrancaidl`. All original copyright and attribution notices from the upstream source files are retained verbatim.

## Usage

```
usage: francaidl-generator [[-t TYPE] [-d DIR] [-l LIC] [-s] xxx.fidl/xxx.fdepl] [-v] [-h]
 -t TYPE, --type=TYPE     doc, capi, someip or auto (default: auto)
 -d DIR, --dest=DIR       Output directory (default: current directory)
 -l LIC, --license=LIC    License header file for generated files
 -s, --stub               Additionally generate stub code (capi/someip)
 -v, --version            Show version info
 -h, --help               Show help info
```

With `-t auto`, the generator detects `org.genivi.commonapi.core.deployment` (capi) and `org.genivi.commonapi.someip.deployment` (someip) in the parsed deployment model; if no deployment spec is found, it generates API documentation (`doc`).

`platform:/plugin/...` imports are resolved relative to the installed `plugin/` directory next to the executable's parent directory, or via the `FRANCAIDL_PLUGIN_ROOT` environment variable.

## Build dependencies

1. C++14 compiler (GCC >= 6.1) and CMake >= 3.15
2. `libfrancaidl` installed (or set `-DFRANCAIDL_SOURCE_DIR=<path>` to build against its source tree)
3. GoogleTest (only when building tests; `BUILD_TESTING=ON` by default)

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=/path/to/libfrancaidl-stage
cmake --build build
ctest --test-dir build --output-on-failure
cmake --install build --prefix /path/to/stage
```

To run from the build tree, use `-DFRANCAIDL_SOURCE_DIR=/path/to/libfrancaidl` instead of `CMAKE_PREFIX_PATH`.

## License

Licensed under the Apache License, Version 2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).

The four CommonAPI deployment specification files under `plugin/org.genivi.commonapi.*/deployment/` are Copyright (C) 2015 / 2019 Bayerische Motoren Werke AG (BMW) and are distributed under the Mozilla Public License, v. 2.0; see [LICENSE-MPL-2.0](LICENSE-MPL-2.0).

`libfrancaidl` (Apache-2.0) and its bundled `fmt` (MIT) are linked externally; GoogleTest (BSD-3-Clause) is used for tests only.
