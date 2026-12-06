# Vamana with directional cone pruning

This example compares USearch's HNSW index with the in-memory Vamana graph
implementation in `include/usearch/vamana.hpp`. Vamana uses the directional
cone pruning rule (NSSG/SSG style) with a configurable angle; the default is
60 degrees. The implementation and comparison program do not bundle datasets.

## Build

From the repository root, with a C++17 compiler:

```sh
g++ -std=c++17 -O3 -I include Vamana/compare_sift.cpp -o Vamana/compare_sift
```

On Windows with MinGW, add `-march=native` and use an `.exe` output name if
desired.

## Run

The arguments are point limit, query limit, `k`, engine (`both`, `hnsw`, or
`vamana`), base `.fvecs` path, query `.fvecs` path, and optional ground-truth
`.ivecs` path. Supply your own SIFT files; no dataset files are stored here.

For a small run, omit the ground-truth path to calculate exact neighbors over
the selected base subset:

```sh
Vamana/compare_sift 1000 10 10 both /path/to/sift_base.fvecs /path/to/sift_query.fvecs
```

For the full 1M base, pass the matching official ground truth:

```sh
Vamana/compare_sift 1000000 50 10 both /path/to/sift_base.fvecs /path/to/sift_query.fvecs /path/to/sift_groundtruth.ivecs
```

The program reports build time, average query time, and recall. Subset runs
measure recall against exact neighbors within the loaded subset; full-base runs
can use the official ground truth.
