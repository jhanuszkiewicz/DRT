#include "prune.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>

#ifndef DRT_DATA_DIR
#define DRT_DATA_DIR "data"
#endif

namespace drt {

std::vector<uint8_t> build_prune_table(int which) {
  const MoveTables& t = move_tables();
  const int n = N_CP * N_E;
  std::vector<uint8_t> d(n, PRUNE_UNSET);
  d[0] = 0;
  int filled = 1;
  for (uint8_t depth = 0; filled < n; ++depth) {
    int added = 0;
    for (int i = 0; i < n; ++i) {
      if (d[i] != depth) continue;
      int p = i / N_E, e = i % N_E;
      for (int m = 0; m < N_DMOVES; ++m) {
        int p2 = which == 0 ? t.cp[p][m] : t.ud[p][m];
        int j = p2 * N_E + t.e[e][m];
        if (d[j] == PRUNE_UNSET) { d[j] = static_cast<uint8_t>(depth + 1); ++added; }
      }
    }
    if (added == 0) break;  // pozostałe pozycje nieosiągalne
    filled += added;
  }
  return d;
}

namespace {

constexpr char kMagic[4] = {'D', 'R', 'T', 'P'};
constexpr uint32_t kVersion = 1;

uint64_t fnv1a(const std::vector<uint8_t>& v) {
  uint64_t h = 1469598103934665603ULL;
  for (uint8_t b : v) { h ^= b; h *= 1099511628211ULL; }
  return h;
}

}  // namespace

bool save_table(const std::string& path, const std::vector<uint8_t>& data) {
  std::filesystem::path p(path);
  if (p.has_parent_path()) std::filesystem::create_directories(p.parent_path());
  std::string tmp = path + ".tmp";
  {
    std::ofstream f(tmp, std::ios::binary | std::ios::trunc);
    if (!f) return false;
    uint32_t ver = kVersion;
    uint64_t size = data.size(), sum = fnv1a(data);
    f.write(kMagic, 4);
    f.write(reinterpret_cast<const char*>(&ver), sizeof ver);
    f.write(reinterpret_cast<const char*>(&size), sizeof size);
    f.write(reinterpret_cast<const char*>(&sum), sizeof sum);
    f.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));
    if (!f) return false;
  }
  std::error_code ec;
  std::filesystem::rename(tmp, path, ec);  // atomowo – brak połowicznie zapisanych plików
  return !ec;
}

std::optional<std::vector<uint8_t>> load_table(const std::string& path, size_t expected_size) {
  std::ifstream f(path, std::ios::binary);
  if (!f) return std::nullopt;
  char magic[4];
  uint32_t ver = 0;
  uint64_t size = 0, sum = 0;
  f.read(magic, 4);
  f.read(reinterpret_cast<char*>(&ver), sizeof ver);
  f.read(reinterpret_cast<char*>(&size), sizeof size);
  f.read(reinterpret_cast<char*>(&sum), sizeof sum);
  if (!f || std::memcmp(magic, kMagic, 4) != 0 || ver != kVersion || size != expected_size)
    return std::nullopt;
  std::vector<uint8_t> data(size);
  f.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(size));
  if (!f || f.peek() != std::char_traits<char>::eof()) return std::nullopt;
  if (fnv1a(data) != sum) return std::nullopt;
  return data;
}

std::string data_dir() {
  if (const char* env = std::getenv("DRT_DATA_DIR"); env && *env) return env;
  return DRT_DATA_DIR;
}

namespace {

std::vector<uint8_t> load_or_build(const std::string& name, int which) {
  std::string path = data_dir() + "/" + name;
  if (auto t = load_table(path, N_CP * N_E)) return std::move(*t);
  std::fprintf(stderr, "[drt] generuję %s ...\n", path.c_str());
  auto t = build_prune_table(which);
  if (!save_table(path, t)) std::fprintf(stderr, "[drt] uwaga: nie udało się zapisać %s\n", path.c_str());
  return t;
}

PruneTables load_all() {
  PruneTables p;
  p.cpe = load_or_build("prun_cpe.bin", 0);
  p.ude = load_or_build("prun_ude.bin", 1);
  return p;
}

}  // namespace

const PruneTables& prune_tables() {
  static const PruneTables p = load_all();
  return p;
}

}  // namespace drt
