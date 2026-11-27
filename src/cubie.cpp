#include "cubie.hpp"

#include <stdexcept>

namespace drt {

Cubie Cubie::solved() {
  Cubie c;
  for (int i = 0; i < 8; ++i) c.cp[i] = static_cast<uint8_t>(i);
  for (int i = 0; i < 12; ++i) c.ep[i] = static_cast<uint8_t>(i);
  return c;
}

Cubie multiply(const Cubie& a, const Cubie& b) {
  Cubie r;
  for (int i = 0; i < 8; ++i) {
    r.cp[i] = a.cp[b.cp[i]];
    r.co[i] = static_cast<uint8_t>((a.co[b.cp[i]] + b.co[i]) % 3);
  }
  for (int i = 0; i < 12; ++i) {
    r.ep[i] = a.ep[b.ep[i]];
    r.eo[i] = static_cast<uint8_t>((a.eo[b.ep[i]] + b.eo[i]) % 2);
  }
  return r;
}

Cubie inverse(const Cubie& a) {
  Cubie r;
  for (int i = 0; i < 8; ++i) {
    r.cp[a.cp[i]] = static_cast<uint8_t>(i);
  }
  for (int i = 0; i < 8; ++i) r.co[i] = static_cast<uint8_t>((3 - a.co[r.cp[i]]) % 3);
  for (int i = 0; i < 12; ++i) r.ep[a.ep[i]] = static_cast<uint8_t>(i);
  for (int i = 0; i < 12; ++i) r.eo[i] = a.eo[r.ep[i]];
  return r;
}

namespace {

enum Co { URF, UFL, ULB, UBR, DFR, DLF, DBL, DRB };
enum Ed { UR, UF, UL, UB, DR, DF, DL, DB, FR, FL, BL, BR };

Cubie make(std::array<uint8_t, 8> cp, std::array<uint8_t, 8> co,
           std::array<uint8_t, 12> ep, std::array<uint8_t, 12> eo) {
  Cubie c;
  c.cp = cp; c.co = co; c.ep = ep; c.eo = eo;
  return c;
}

// Ćwierćobroty w prawo (definicje Kociemby).
const std::array<Cubie, 6> kBase = {
    // U
    make({UBR, URF, UFL, ULB, DFR, DLF, DBL, DRB}, {0, 0, 0, 0, 0, 0, 0, 0},
         {UB, UR, UF, UL, DR, DF, DL, DB, FR, FL, BL, BR}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}),
    // R
    make({DFR, UFL, ULB, URF, DRB, DLF, DBL, UBR}, {2, 0, 0, 1, 1, 0, 0, 2},
         {FR, UF, UL, UB, BR, DF, DL, DB, DR, FL, BL, UR}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}),
    // F
    make({UFL, DLF, ULB, UBR, URF, DFR, DBL, DRB}, {1, 2, 0, 0, 2, 1, 0, 0},
         {UR, FL, UL, UB, DR, FR, DL, DB, UF, DF, BL, BR}, {0, 1, 0, 0, 0, 1, 0, 0, 1, 1, 0, 0}),
    // D
    make({URF, UFL, ULB, UBR, DLF, DBL, DRB, DFR}, {0, 0, 0, 0, 0, 0, 0, 0},
         {UR, UF, UL, UB, DF, DL, DB, DR, FR, FL, BL, BR}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}),
    // L
    make({URF, ULB, DBL, UBR, DFR, UFL, DLF, DRB}, {0, 1, 2, 0, 0, 2, 1, 0},
         {UR, UF, BL, UB, DR, DF, FL, DB, FR, UL, DL, BR}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}),
    // B
    make({URF, UFL, UBR, DRB, DFR, DLF, ULB, DBL}, {0, 0, 1, 2, 0, 0, 2, 1},
         {UR, UF, UL, BR, DR, DF, DL, BL, FR, FL, UB, DB}, {0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 1, 1}),
};

std::array<std::array<Cubie, 3>, 6> build_moves() {
  std::array<std::array<Cubie, 3>, 6> m;
  for (int f = 0; f < 6; ++f) {
    m[f][0] = kBase[f];
    m[f][1] = multiply(m[f][0], kBase[f]);
    m[f][2] = multiply(m[f][1], kBase[f]);
  }
  return m;
}

const std::array<std::array<Cubie, 3>, 6> kMoves = build_moves();

}  // namespace

const Cubie& face_move(int face, int power) { return kMoves.at(face).at(power - 1); }

std::vector<uint8_t> parse_htm(std::string_view s) {
  static constexpr std::string_view faces = "URFDLB";
  std::vector<uint8_t> out;
  size_t i = 0;
  while (i < s.size()) {
    if (s[i] == ' ' || s[i] == '\t') { ++i; continue; }
    auto f = faces.find(s[i]);
    if (f == std::string_view::npos) throw std::invalid_argument("bad move: " + std::string(s));
    ++i;
    int p = 1;
    if (i < s.size() && s[i] == '2') { p = 2; ++i; }
    else if (i < s.size() && s[i] == '\'') { p = 3; ++i; }
    out.push_back(static_cast<uint8_t>(3 * f + (p - 1)));
  }
  return out;
}

Cubie apply_htm(Cubie c, const std::vector<uint8_t>& seq) {
  for (uint8_t m : seq) c = multiply(c, face_move(m / 3, m % 3 + 1));
  return c;
}

bool is_dr(const Cubie& c) {
  for (int i = 0; i < 8; ++i) if (c.co[i] != 0) return false;
  for (int i = 0; i < 12; ++i) if (c.eo[i] != 0) return false;
  for (int i = 8; i < 12; ++i) if (c.ep[i] < 8) return false;
  return true;
}

}  // namespace drt
