// Tablice odcięć jak w fazie 2 algorytmu Kociemby (dla ruchów domino):
//   cpe[cp*24 + e]  – optymalna liczba ruchów domino rozwiązująca (rogi, krawędzie E)
//   ude[ud*24 + e]  – optymalna liczba ruchów domino rozwiązująca (krawędzie U/D, krawędzie E)
// Każda jest dolnym ograniczeniem L_dom, więc max(cpe, ude) to dopuszczalna heurystyka IDA*.
#pragma once
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "coord.hpp"

namespace drt {

constexpr int N_CPE = N_CP * N_E;  // 967 680
constexpr int N_UDE = N_UD * N_E;  // 967 680
constexpr uint8_t PRUNE_UNSET = 0xFF;

struct PruneTables {
  std::vector<uint8_t> cpe;  // N_CPE
  std::vector<uint8_t> ude;  // N_UDE

  uint8_t h(const DR& s) const {
    uint8_t a = cpe[s.cp * N_E + s.e], b = ude[s.ud * N_E + s.e];
    return a > b ? a : b;
  }
};

// BFS od ułożonego stanu po przestrzeni (perm. 8 elementów × perm. E).
// which = 0: rogi (tablica cp), which = 1: krawędzie U/D (tablica ud).
std::vector<uint8_t> build_prune_table(int which);

// Zapis / odczyt tablicy z nagłówkiem (magic, wersja, rozmiar, suma kontrolna FNV-1a).
bool save_table(const std::string& path, const std::vector<uint8_t>& data);
std::optional<std::vector<uint8_t>> load_table(const std::string& path, size_t expected_size);

// Katalog danych: zmienna środowiskowa DRT_DATA_DIR, inaczej DRT_DATA_DIR z kompilacji.
std::string data_dir();

// Wczytuje tablice z data_dir() albo generuje je i zapisuje (leniwie, thread-safe).
const PruneTables& prune_tables();

}  // namespace drt
