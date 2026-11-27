// Etap 3: tablice odcięć (cp × e) i (ud × e).
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>

#include "prune.hpp"
#include "testing.hpp"

using namespace drt;

static void check_table(const std::vector<uint8_t>& d, int which, const char* name) {
  const MoveTables& t = move_tables();
  CHECK_EQ(d.size(), static_cast<size_t>(967680));
  int filled = 0, maxd = 0;
  int hist[32] = {};
  for (uint8_t v : d) {
    if (v != PRUNE_UNSET) { ++filled; maxd = std::max(maxd, int(v)); ++hist[v]; }
  }
  CHECK_EQ(filled, 967680);  // wypełnienie 100%
  CHECK_EQ(d[0], 0);
  CHECK_EQ(hist[0], 1);  // tylko stan ułożony ma odległość 0
  std::printf("%s: wypełnione %d / 967680 (%.1f%%), max = %d\n  rozkład:", name, filled,
              100.0 * filled / 967680, maxd);
  for (int k = 0; k <= maxd; ++k) std::printf(" %d:%d", k, hist[k]);
  std::printf("\n");

  // Spójność BFS: sąsiedzi różnią się o <= 1, a każda pozycja > 0 ma sąsiada o odległości d-1.
  int bad_lip = 0, bad_pred = 0;
  for (int i = 0; i < 967680; ++i) {
    int p = i / N_E, e = i % N_E;
    bool pred = d[i] == 0;
    for (int m = 0; m < N_DMOVES; ++m) {
      int p2 = which == 0 ? t.cp[p][m] : t.ud[p][m];
      int j = p2 * N_E + t.e[e][m];
      if (std::abs(int(d[i]) - int(d[j])) > 1) ++bad_lip;
      if (d[j] + 1 == d[i]) pred = true;
    }
    if (!pred) ++bad_pred;
  }
  CHECK_EQ(bad_lip, 0);
  CHECK_EQ(bad_pred, 0);
}

int main() {
  auto t0 = std::chrono::steady_clock::now();
  auto cpe = build_prune_table(0);
  auto ude = build_prune_table(1);
  double secs = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
  std::printf("budowa obu tablic: %.2f s\n", secs);
  check_table(cpe, 0, "cp x e");
  check_table(ude, 1, "ud x e");

  // Zapis / odczyt na dysk (katalog tymczasowy).
  auto dir = std::filesystem::temp_directory_path() / "drt_test_prune";
  std::filesystem::remove_all(dir);
  std::string path = (dir / "cpe.bin").string();
  CHECK(save_table(path, cpe));
  auto loaded = load_table(path, cpe.size());
  CHECK(loaded.has_value());
  CHECK(loaded && *loaded == cpe);
  CHECK(!load_table(path, cpe.size() + 1).has_value());  // zły rozmiar
  {
    std::fstream f(path, std::ios::in | std::ios::out | std::ios::binary);
    f.seekp(1000);
    f.put(static_cast<char>(0x7E));
  }
  CHECK(!load_table(path, cpe.size()).has_value());  // uszkodzony plik -> odrzucony (suma kontrolna)
  std::filesystem::remove_all(dir);

  // Globalne tablice (z data/ albo wygenerowane i zapisane) zgodne z wygenerowanymi.
  const PruneTables& pt = prune_tables();
  CHECK(pt.cpe == cpe);
  CHECK(pt.ude == ude);
  CHECK(std::filesystem::exists(data_dir() + "/prun_cpe.bin"));
  CHECK(std::filesystem::exists(data_dir() + "/prun_ude.bin"));

  TEST_MAIN_END();
}
