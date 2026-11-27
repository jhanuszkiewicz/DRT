// Stan DR (oś U/D) na współrzędnych + tablice ruchów dla 10 ruchów domino.
//   cp: permutacja rogów          (8!  = 40320)
//   ud: permutacja krawędzi U/D   (8!  = 40320; krawędzie UR..DB na pozycjach 0..7)
//   e : permutacja krawędzi E     (4!  = 24;    krawędzie FR..BR na pozycjach 8..11)
// Współrzędna = ranga Lehmera permutacji (identyczność = 0), więc ułożona kostka to (0,0,0).
#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include "cubie.hpp"

namespace drt {

constexpr int N_CP = 40320;
constexpr int N_UD = 40320;
constexpr int N_E = 24;
constexpr int N_DMOVES = 10;

// Ruchy domino. Kolejność: dla U i D potęgi 1,2,3 (indeks/3 = ściana dla 0..5).
enum DMove : uint8_t { mU = 0, mU2, mU3, mD, mD2, mD3, mR2, mL2, mF2, mB2 };
inline constexpr std::array<const char*, N_DMOVES> DMOVE_NAMES = {
    "U", "U2", "U'", "D", "D2", "D'", "R2", "L2", "F2", "B2"};
inline constexpr std::array<uint8_t, N_DMOVES> DMOVE_INV = {2, 1, 0, 5, 4, 3, 6, 7, 8, 9};
// Oś ruchu: 0 = U/D, 1 = R/L, 2 = F/B; ściana: U=0, D=1, R=2, L=3, F=4, B=5.
inline constexpr std::array<uint8_t, N_DMOVES> DMOVE_AXIS = {0, 0, 0, 0, 0, 0, 1, 1, 2, 2};
inline constexpr std::array<uint8_t, N_DMOVES> DMOVE_FACE = {0, 0, 0, 1, 1, 1, 2, 3, 4, 5};

using Seq = std::vector<uint8_t>;

struct DR {
  uint16_t cp = 0;
  uint16_t ud = 0;
  uint8_t e = 0;
  bool operator==(const DR&) const = default;
  bool solved() const { return cp == 0 && ud == 0 && e == 0; }
};

// Ranga Lehmera permutacji p[0..n) (n <= 8) i operacja odwrotna.
int perm_rank(const uint8_t* p, int n);
void perm_unrank(int r, uint8_t* p, int n);
// Parzystość permutacji o danej randze (suma cyfr Lehmera mod 2).
int perm_parity(int r, int n);

// Warunek osiągalności: parity(cp) == parity(ud) XOR parity(e).
bool parity_ok(const DR& s);

struct MoveTables {
  uint16_t cp[N_CP][N_DMOVES];
  uint16_t ud[N_UD][N_DMOVES];
  uint8_t e[N_E][N_DMOVES];
};

// Tablice ruchów budowane leniwie przy pierwszym wywołaniu (thread-safe).
const MoveTables& move_tables();

inline DR apply(const MoveTables& t, DR s, int m) {
  return DR{t.cp[s.cp][m], t.ud[s.ud][m], t.e[s.e][m]};
}
inline DR apply(DR s, int m) { return apply(move_tables(), s, m); }
DR apply_seq(DR s, const Seq& seq);

Seq parse_dmoves(std::string_view s);    // np. "U R2 D' F2"; rzuca wyjątek dla ruchu spoza domino
std::string format_dmoves(const Seq& seq);
Seq invert(const Seq& seq);

// Ruch domino jako ruch kostki referencyjnej.
const Cubie& dmove_cubie(int m);
// Konwersje. from_cubie zakłada is_dr(c).
DR from_cubie(const Cubie& c);
Cubie to_cubie(const DR& s);

}  // namespace drt
