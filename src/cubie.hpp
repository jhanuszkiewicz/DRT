// Prosta (referencyjna) reprezentacja kostki na tablicach permutacji i orientacji.
// Konwencje i definicje ruchów jak u Kociemby (cubie level):
//   rogi:     URF UFL ULB UBR DFR DLF DBL DRB          (0..7)
//   krawędzie: UR UF UL UB DR DF DL DB FR FL BL BR      (0..11)
// Krawędzie 0..7 to krawędzie U/D, 8..11 to krawędzie E-slice.
// Konwencja "replaced by": (a*b).cp[i] = a.cp[b.cp[i]], stan po ruchu = stan * ruch.
#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace drt {

struct Cubie {
  std::array<uint8_t, 8> cp{}, co{};
  std::array<uint8_t, 12> ep{}, eo{};

  static Cubie solved();
  bool operator==(const Cubie&) const = default;
};

enum Face : uint8_t { FU = 0, FR, FF, FD, FL, FB };

Cubie multiply(const Cubie& a, const Cubie& b);
Cubie inverse(const Cubie& a);

// Ruch ściany `face` o `power` ćwierćobrotów w prawo (1, 2 lub 3).
const Cubie& face_move(int face, int power);

// Pełna notacja HTM (18 ruchów), np. "R U2 F' D". Ruch kodowany jako 3*face + (power-1).
std::vector<uint8_t> parse_htm(std::string_view s);
Cubie apply_htm(Cubie c, const std::vector<uint8_t>& seq);

// Stan DR względem osi U/D: zerowa orientacja rogów i krawędzi, krawędzie E w warstwie E.
bool is_dr(const Cubie& c);

}  // namespace drt
