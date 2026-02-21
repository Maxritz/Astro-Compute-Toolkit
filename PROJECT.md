# Astro Compute Toolkit — Minimal scaffold

This repository is a minimal scaffold for the full Astro Compute Toolkit. It contains a tiny core library, a CSV loader, a precision control helper, and a small CLI `spatial_query` for verifying a k-NN-like nearest-neighbor query.

Files added in this scaffold:

- `include/core/types.h`
- `include/core/precision_control.h`
- `include/io/csv_loader.h`
- `src/core/precision_control.cpp`
- `src/io/csv_loader.cpp`
- `src/tools/spatial_query.cpp`
- `CMakeLists.txt` and `src/CMakeLists.txt`

See README and the full project specification (the long document included earlier) for the complete roadmap, design, and laptop‑friendly MVP details. This scaffold file is only a small slice of the overall plan.

## Packaging

Release binaries for Windows x64 and Linux x64 using GitHub Actions + `vcpkg`.
Provide Python wheels for the `_astro_compute` module. Declare optional
`astropy` dependency and include sample CSV datasets via Git LFS or download
script. License MIT or BSD-3-Clause.
