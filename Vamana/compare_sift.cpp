#include <usearch/vamana.hpp>

#include <cmath>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

static const std::size_t sift_points = 1000000;
static const std::size_t query_count = 50;
static const std::size_t neighbors_count = 50;
static const char* base_path = "Vamana/sift/sift_base.fvecs";
static const char* queries_path = "Vamana/sift/sift_query.fvecs";
static const char* index_path = "Vamana/vamana.index";
static const char* results_path = "Vamana/query_results.csv";

struct fvecs_t {
  std::size_t count = 0;
  std::size_t dimensions = 0;
  std::vector<float> values;
};

static bool read_fvecs(char const* path, std::size_t limit, fvecs_t& result) {
  std::ifstream input(path, std::ios::binary);
  if (!input)
    return false;
  while (result.count < limit) {
    std::int32_t dimensions = 0;
    input.read(reinterpret_cast<char*>(&dimensions), sizeof(dimensions));
    if (!input.eof() && !input)
      return false;
    if (input.eof())
      break;
    if (dimensions <= 0 || (result.dimensions && result.dimensions != static_cast<std::size_t>(dimensions)))
      return false;
    if (!result.dimensions)
      result.dimensions = static_cast<std::size_t>(dimensions);
    std::size_t offset = result.values.size();
    result.values.resize(offset + result.dimensions);
    input.read(reinterpret_cast<char*>(result.values.data() + offset),
        static_cast<std::streamsize>(result.dimensions * sizeof(float)));
    if (!input)
      return false;
    ++result.count;
  }
  return result.count == limit;
}

static void show_vamana_progress(std::size_t pass, std::size_t completed, std::size_t total, void*) {
  std::size_t step = (total + 9) / 10;
  if (completed == total || completed % step == 0)
    std::cout << "Vamana pass " << pass << ": " << (100 * completed / total) << "%\r" << std::flush;
}

static int build_index() {
  fvecs_t base;
  if (!read_fvecs(base_path, sift_points, base)) {
    std::cerr << "Could not read exactly 1M vectors from " << base_path << '\n';
    return 1;
  }

  unum::usearch::vamana_config_t config;
  config.max_degree = 32;
  config.expansion_build = 64;
  config.expansion_search = 64;
  config.theta_degrees = 60.0;
  config.progress = show_vamana_progress;

  unum::usearch::vamana_index_t index;
  std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
  if (!index.build(base.values.data(), base.count, base.dimensions, config)) {
    std::cerr << "Vamana build failed\n";
    return 1;
  }
  if (!index.save(index_path)) {
    std::cerr << "Could not save graph to " << index_path << '\n';
    return 1;
  }
  double elapsed = std::chrono::duration<double, std::milli>(
    std::chrono::steady_clock::now() - start).count();
  std::cout << "\nBuilt and saved " << index.size() << " vectors to " << index_path
      << " in " << elapsed << " ms\n";
  return 0;
}

static int query_index() {
  unum::usearch::vamana_index_t index;
  if (!index.load(index_path)) {
    std::cerr << "Could not load graph from " << index_path
        << ". Run `compare_sift.exe build` first.\n";
    return 1;
  }

  fvecs_t queries;
  if (!read_fvecs(queries_path, query_count, queries) || queries.dimensions != index.dimensions()) {
    std::cerr << "Could not read 50 compatible queries from " << queries_path << '\n';
    return 1;
  }
  std::ofstream csv(results_path, std::ios::out | std::ios::trunc);
  if (!csv) {
    std::cerr << "Could not write query results to " << results_path << '\n';
    return 1;
  }
  csv << "query,rank,vector_id,euclidean_distance\n" << std::fixed << std::setprecision(6);

  std::cout << "Loaded " << index.size() << " vectors. Searching " << query_count
      << " queries with k=" << neighbors_count << ". Top 5 per query:\n"
      << "query  rank  vector_id  euclidean_distance\n" << std::fixed << std::setprecision(6);
  for (std::size_t q = 0; q != queries.count; ++q) {
    std::vector<unum::usearch::vamana_match_t> found = index.search(
      queries.values.data() + q * queries.dimensions, neighbors_count);
    for (std::size_t rank = 0; rank != found.size(); ++rank) {
      unum::usearch::vamana_match_t const& match = found[rank];
      double distance = std::sqrt(match.distance);
      csv << q << ',' << (rank + 1) << ',' << match.key << ',' << distance << '\n';
      if (rank < 5)
        std::cout << std::setw(5) << q << "  " << std::setw(4) << (rank + 1) << "  "
            << std::setw(9) << match.key << "  " << distance << '\n';
    }
  }
  if (!csv) {
    std::cerr << "Failed while writing query results to " << results_path << '\n';
    return 1;
  }
  std::cout << "All " << queries.count * neighbors_count << " results saved to " << results_path << '\n';
  return 0;
}

int main(int argc, char** argv) {
  if (argc != 2 || (std::string(argv[1]) != "build" && std::string(argv[1]) != "query")) {
    std::cerr << "Usage: compare_sift.exe build|query\n"
        << "  build: build the Vamana graph from 1M SIFT vectors and save vamana.index\n"
        << "  query: load vamana.index and search 50 SIFT queries with k=50\n";
    return 2;
  }
  return std::string(argv[1]) == "build" ? build_index() : query_index();
}
