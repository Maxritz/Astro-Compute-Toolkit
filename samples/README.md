# Sample inputs and outputs for CLI tools

This folder contains example data and the corresponding output produced by
running the command-line utilities included in the project. These samples are
provided for documentation, testing, and ultimately inclusion in the public
repository so users can see expected behaviour.

## Structures

- `spatial_query/` – small CSV plus output for a query at the origin.
- `crossmatch/` – two catalogs and the crossmatch results with radius 1.5.
- `stellar_neighborhood/` – KNN example around (2,0,0).
- root-level output files for stub utilities (`nbody_sim_output.txt`, etc.)

Sample commands are in the repository `test/README.md` and the top-level
`README.md`.

## Adding more data

When external datasets are available (e.g. Gaia DR3 subsets) they should be
copied into appropriate subfolders with a short description and, if
suitable, the resulting outputs appended or stored in a `.txt` file.
