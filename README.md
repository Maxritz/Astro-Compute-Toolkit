# Astro Compute Toolkit

A collection of C++ command-line tools for astronomy and astrophysics, supporting catalog analysis, spatial queries, crossmatching, n-body simulation, and more. Designed for robust operation on real public datasets (Gaia, HYG, etc.).

## Features
- Catalog viewing and summary
- Spatial queries (nearest star, k-nearest neighbors)
- Crossmatching catalogs
- Radio image generation (stub)
- N-body simulation
- Orbit integration
- Smoothed Particle Hydrodynamics (SPH)
- Benchmarking k-NN search
- Placeholder tools for future expansion

## Build Instructions

### Prerequisites
- CMake (>=3.15)
- C++17 compiler (MSVC, GCC, Clang)
- Git (for dataset acquisition)

### Build
```
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

## Usage

All tools are located in `build/src/Release/` (or `Debug/`).

### Sample Data
- Place sample catalogs (e.g., `samples/hyg_sample.csv`, `samples/gaia_sample.csv`) in the `samples/` directory.

### Tool List & Examples

#### catalog_viewer
View basic info about stars in a catalog.
```
catalog_viewer <stars.csv>
```
Example:
```
catalog_viewer samples/hyg_sample.csv
```
**Sample Output:**
```
---------------------------------------
| Catalog Viewer |
---------------------------------------
| This tool displays basic information about the first few stars in the input catalog.
| Each line shows: star index, ID, 3D position (x,y,z), and magnitude.
| Example: 0: Sol (5e-06,0,0) mag=4.85
---------------------------------------
| Loaded 99 records |
---------------------------------------
0: Sol (5e-06,0,0) mag=4.85
1:  (219.741,0.003449,4.17706) mag=2.39
2:  (45.2109,0.003365,-16.009) mag=5.866
3:  (344.553,0.030213,277.615) mag=-1.619
4:  (82.8355,0.012476,-105.62) mag=2.421
---------------------------------------
```

#### spatial_query
Find the nearest star to a given 3D coordinate.
```
spatial_query <stars.csv> [qx qy qz]
```
Example:
```
spatial_query samples/hyg_sample.csv 0 0 0
```
**Sample Output:**
```
---------------------------------------
| Spatial Query |
---------------------------------------
| Finds the nearest star to the given 3D coordinates.
| Output shows: star ID, index, distance, and magnitude.
| Example: Nearest: Sol index=0 dist=5e-06 mag=4.85
---------------------------------------
Nearest: Sol index=0 dist=5e-06 mag=4.85
```

#### stellar_neighborhood
Find the k nearest stars to a given point.
```
stellar_neighborhood <stars.csv> <x> <y> <z> <k>
```
Example:
```
stellar_neighborhood samples/hyg_sample.csv 0 0 0 10
```
**Sample Output:**
```
---------------------------------------
| Stellar Neighborhood |
---------------------------------------
| Finds the k nearest stars to the given 3D coordinates.
| Each line shows: star ID and its distance from the query point.
| Example: Sol,5e-06 means Sol is 5e-06 units from the query.
---------------------------------------
Sol,5e-06
,29.8686
,31.5854
,35.1494
,38.8049
,40.7498
,42.3012
,43.7828
,44.5236
,44.8229
---------------------------------------
```

#### crossmatch_catalogs
Find pairs of stars from two catalogs within a radius.
```
crossmatch_catalogs <cat1.csv> <cat2.csv> [radius]
```
Example:
```
crossmatch_catalogs samples/hyg_sample.csv samples/hyg_sample.csv 0.1
```
**Sample Output:**
```
---------------------------------------
| Crossmatch Catalogs |
---------------------------------------
| Finds pairs of stars from two catalogs that are within the specified radius.
| Each line shows: indices of matching stars in catalog 1 and catalog 2.
| Example: 0,0 means star 0 in catalog 1 matches star 0 in catalog 2.
---------------------------------------
| Total matches found: 99 |
---------------------------------------
0,0
1,1
2,2
...
98,98
---------------------------------------
```

#### radio_image
Stub: Reports star count (future: radio image generation).
```
radio_image <stars.csv>
```
**Sample Output:**
```
---------------------------------------
| Radio Image Tool |
---------------------------------------
| Intended to generate radio images from star catalogs.
| Currently, it reports the number of stars loaded.
---------------------------------------
stars=99 (no uv data)
```

#### nbody_sim
Compute gravitational accelerations for all stars.
```
nbody_sim <stars.csv>
```
**Sample Output:**
```
---------------------------------------
| N-body Simulation |
---------------------------------------
| Computes gravitational accelerations for all stars.
| Each line shows: star index and acceleration vector (x,y,z).
---------------------------------------
...
---------------------------------------
```

#### orbit_integrate
Integrate orbits for a single time step.
```
orbit_integrate <stars.csv> <dt>
```
**Sample Output:**
```
---------------------------------------
| Orbit Integrate |
---------------------------------------
| Integrates the orbits of stars for a single time step.
| Each line shows: star index and new position (x,y,z) after integration.
---------------------------------------
...
---------------------------------------
```

#### sph_sim
Compute density at each particle using SPH.
```
sph_sim <stars.csv>
```
**Sample Output:**
```
---------------------------------------
| SPH Simulation |
---------------------------------------
| Computes density at each particle using Smoothed Particle Hydrodynamics.
| Output: density at the first particle.
---------------------------------------
density at first particle = ...
---------------------------------------
```

#### benchmark
Measure k-NN search time.
```
benchmark <stars.csv> [k]
```
**Sample Output:**
```
---------------------------------------
| Benchmark |
---------------------------------------
| Measures the time taken for k-NN search in the star catalog.
| Output: elapsed time in seconds.
---------------------------------------
k-NN search time: ... s
---------------------------------------
```

#### Not Implemented Tools
- image_subtract_tool
- gw_match_filter
- cmb_power_spectrum
- light_curve_analyze
- transient_detect

These tools print a placeholder message and are ready for future development.
**Sample Output:**
```
---------------------------------------
| Tool Name |
---------------------------------------
| This tool is not implemented yet. |
---------------------------------------
```

## Output Format
All tools print decorated, human-friendly output with headers, explanations, and clear summaries.

## Contributing
Pull requests and issues are welcome! Please ensure code is readable and outputs are user-friendly.

## License
MIT License

## Contact
For questions or contributions, open an issue or pull request on GitHub.
