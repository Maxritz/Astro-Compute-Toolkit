# Sample data for testing

This directory contains minimal CSV files used to exercise the command‑line
utilities shipped with the toolkit.

## Files

- `stars1.csv` – ten stars along the x‑axis (ids `s0`..`s9`).
- `stars2.csv` – five stars offset in y for cross‑matching.

The columns are `id,x,y,z,mag` and a header row is included.

## Quick start examples

Run the spatial query tool to find the star nearest to the origin:

```
cd ../build/src/Debug
spatial_query.exe ..\..\test\data\stars1.csv 0 0 0
```

Perform a simple cross‑match between the two catalogs within radius `1.5`:

```
crossmatch_catalogs.exe ..\..\test\data\stars1.csv ..\..\test\data\stars2.csv 1.5
```

Compute the 3‑nearest neighbors of a point using the stellar neighborhood tool:

```
stellar_neighborhood.exe ..\..\test\data\stars1.csv 2 0 0 3
```

Adapt the commands to exercise other tools as they are implemented.
