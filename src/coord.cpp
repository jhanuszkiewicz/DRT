#include "coord.hpp"

#include <memory>
#include <stdexcept>

namespace drt {

int perm_rank(const uint8_t* p, int n) {
  int r = 0;
  for (int i = 0; i < n; ++i) {
    int c = 0;
    for (int j = i + 1; j < n; ++j) c += p[j] < p[i];
    r = r * (n - i) + c;
  }
  return r;
}

void perm_unrank(int r, uint8_t* p, int n) {
  int digits[8];
  for (int i = n - 1; i >= 0; --i) {
    digits[i] = r % (n - i);
    r /= (n - i);
  }
  bool used[8] = {};
  for (int i = 0; i < n; ++i) {
    int c = digits[i];
    for (int v = 0; v < n; ++v) {
      if (used[v]) continue;
      if (c-- == 0) { p[i] = static_cast<uint8_t>(v); used[v] = true; break; }
    }
  }
}

int perm_parity(int r, int n) {
  int s = 0;
  for (int i = n - 1; i >= 0; --i) {
    s += r % (n - i);
    r /= (n - i);
  }
  return s & 1;
}

bool parity_ok(const DR& s) {
  return perm_parity(s.cp, 8) == (perm_parity(s.ud, 8) ^ perm_parity(s.e, 4));
}

namespace {

std::array<Cubie, N_DMOVES> build_dmoves() {
  static constexpr int face[N_DMOVES] = {FU, FU, FU, FD, FD, FD, FR, FL, FF, FB};
  static constexpr int pow[N_DMOVES] = {1, 2, 3, 1, 2, 3, 2, 2, 2, 2};
  std::array<Cubie, N_DMOVES> m;
  for (int i = 0; i < N_DMOVES; ++i) m[i] = face_move(face[i], pow[i]);
  return m;
}

const std::array<Cubie, N_DMOVES>& dmoves() {
  static const std::array<Cubie, N_DMOVES> m = build_dmoves();
  return m;
}

std::unique_ptr<MoveTables> build_tables() {
  auto t = std::make_unique<MoveTables>();
  const auto& mv = dmoves();
  uint8_t p[8], q[8];
  for (int r = 0; r < N_CP; ++r) {
    perm_unrank(r, p, 8);
    for (int m = 0; m < N_DMOVES; ++m) {
      for (int i = 0; i < 8; ++i) q[i] = p[mv[m].cp[i]];
      t->cp[r][m] = static_cast<uint16_t>(perm_rank(q, 8));
    }
  }
  for (int r = 0; r < N_UD; ++r) {
    perm_unrank(r, p, 8);
    for (int m = 0; m < N_DMOVES; ++m) {
      for (int i = 0; i < 8; ++i) q[i] = p[mv[m].ep[i]];  // ruchy domino nie wyprowadzają krawędzi U/D z pozycji 0..7
      t->ud[r][m] = static_cast<uint16_t>(perm_rank(q, 8));
    }
  }
  for (int r = 0; r < N_E; ++r) {
    perm_unrank(r, p, 4);
    for (int m = 0; m < N_DMOVES; ++m) {
      for (int i = 0; i < 4; ++i) q[i] = p[mv[m].ep[8 + i] - 8];
      t->e[r][m] = static_cast<uint8_t>(perm_rank(q, 4));
    }
  }
  return t;
}

}  // namespace

const MoveTables& move_tables() {
  static const std::unique_ptr<MoveTables> t = build_tables();
  return *t;
}

DR apply_seq(DR s, const Seq& seq) {
  const auto& t = move_tables();
  for (uint8_t m : seq) s = apply(t, s, m);
  return s;
}

Seq parse_dmoves(std::string_view s) {
  Seq out;
  for (uint8_t hm : parse_htm(s)) {
    int f = hm / 3, p = hm % 3 + 1;
    int m;
    switch (f) {
      case FU: m = mU + p - 1; break;
      case FD: m = mD + p - 1; break;
      case FR: m = p == 2 ? mR2 : -1; break;
      case FL: m = p == 2 ? mL2 : -1; break;
      case FF: m = p == 2 ? mF2 : -1; break;
      case FB: m = p == 2 ? mB2 : -1; break;
      default: m = -1;
    }
    if (m < 0) throw std::invalid_argument("not a domino move in: " + std::string(s));
    out.push_back(static_cast<uint8_t>(m));
  }
  return out;
}

std::string format_dmoves(const Seq& seq) {
  std::string s;
  for (size_t i = 0; i < seq.size(); ++i) {
    if (i) s += ' ';
    s += DMOVE_NAMES[seq[i]];
  }
  return s;
}

Seq invert(const Seq& seq) {
  Seq r(seq.rbegin(), seq.rend());
  for (auto& m : r) m = DMOVE_INV[m];
  return r;
}

const Cubie& dmove_cubie(int m) { return dmoves().at(m); }

DR from_cubie(const Cubie& c) {
  DR s;
  s.cp = static_cast<uint16_t>(perm_rank(c.cp.data(), 8));
  s.ud = static_cast<uint16_t>(perm_rank(c.ep.data(), 8));
  uint8_t e[4];
  for (int i = 0; i < 4; ++i) e[i] = static_cast<uint8_t>(c.ep[8 + i] - 8);
  s.e = static_cast<uint8_t>(perm_rank(e, 4));
  return s;
}

Cubie to_cubie(const DR& s) {
  Cubie c = Cubie::solved();
  perm_unrank(s.cp, c.cp.data(), 8);
  perm_unrank(s.ud, c.ep.data(), 8);
  uint8_t e[4];
  perm_unrank(s.e, e, 4);
  for (int i = 0; i < 4; ++i) c.ep[8 + i] = static_cast<uint8_t>(e[i] + 8);
  return c;
}

}  // namespace drt
