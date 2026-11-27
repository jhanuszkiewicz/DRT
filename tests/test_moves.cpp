// Etap 2: reprezentacja stanu DR na współrzędnych i tablice ruchów domino.
#include <random>

#include "coord.hpp"
#include "cubie.hpp"
#include "testing.hpp"

using namespace drt;

static Cubie power(const Cubie& c, int k) {
  Cubie r = Cubie::solved();
  for (int i = 0; i < k; ++i) r = multiply(r, c);
  return r;
}

static int order(const Cubie& c) {
  Cubie r = c;
  int k = 1;
  while (!(r == Cubie::solved())) { r = multiply(r, c); ++k; }
  return k;
}

int main() {
  const Cubie id = Cubie::solved();

  // --- 1. Model referencyjny (sanity check definicji ruchów) ---
  for (int f = 0; f < 6; ++f) {
    CHECK(power(face_move(f, 1), 4) == id);
    CHECK(!(face_move(f, 1) == id));
    CHECK(multiply(face_move(f, 1), face_move(f, 3)) == id);
    CHECK(inverse(face_move(f, 1)) == face_move(f, 3));
  }
  CHECK(apply_htm(id, parse_htm("R U R' U' R U R' U' R U R' U' R U R' U' R U R' U' R U R' U'")) == id);
  CHECK_EQ(order(apply_htm(id, parse_htm("R U"))), 105);
  CHECK_EQ(order(apply_htm(id, parse_htm("R U2 D' B D'"))), 1260);  // maksymalny rząd elementu grupy kostki
  {
    std::mt19937_64 rng(1);
    for (int it = 0; it < 200; ++it) {
      std::vector<uint8_t> s;
      for (int k = 0; k < 30; ++k) s.push_back(static_cast<uint8_t>(rng() % 18));
      Cubie c = apply_htm(id, s);
      CHECK(multiply(c, inverse(c)) == id);
    }
  }

  // --- 2. Ranking permutacji ---
  {
    uint8_t p[8];
    bool ok = true;
    for (int r = 0; r < 40320; ++r) {
      perm_unrank(r, p, 8);
      ok &= perm_rank(p, 8) == r;
    }
    CHECK(ok);
    uint8_t idp[8] = {0, 1, 2, 3, 4, 5, 6, 7};
    CHECK_EQ(perm_rank(idp, 8), 0);
    uint8_t sw[8] = {1, 0, 2, 3, 4, 5, 6, 7};
    CHECK_EQ(perm_parity(perm_rank(sw, 8), 8), 1);
  }

  // --- 3. Ruchy domino utrzymują stan DR ---
  for (int m = 0; m < N_DMOVES; ++m) CHECK(is_dr(dmove_cubie(m)));

  const MoveTables& t = move_tables();
  CHECK(DR{}.solved());

  // --- 4. Tożsamości na pełnych tablicach ruchów (wszystkie wartości współrzędnych) ---
  auto all_ok = [&](auto pred) {
    bool ok = true;
    for (int x = 0; x < N_CP; ++x) ok &= pred(x);
    return ok;
  };
  for (int base : {mU, mD}) {
    // X^4 = id, X^2 = X2, X X' = id
    CHECK(all_ok([&](int x) {
      int c = x, u = x;
      for (int k = 0; k < 4; ++k) { c = t.cp[c][base]; u = t.ud[u][base]; }
      return c == x && u == x;
    }));
    CHECK(all_ok([&](int x) {
      return t.cp[t.cp[x][base]][base] == t.cp[x][base + 1] &&
             t.ud[t.ud[x][base]][base] == t.ud[x][base + 1];
    }));
    CHECK(all_ok([&](int x) {
      return t.cp[t.cp[x][base]][base + 2] == x && t.ud[t.ud[x][base]][base + 2] == x;
    }));
  }
  for (int m = 0; m < N_DMOVES; ++m) {
    // ruch i ruch odwrotny dają identyczność; X2^2 = id
    CHECK(all_ok([&](int x) {
      int mi = DMOVE_INV[m];
      return t.cp[t.cp[x][m]][mi] == x && t.ud[t.ud[x][m]][mi] == x;
    }));
    bool eok = true;
    for (int x = 0; x < N_E; ++x) eok &= t.e[t.e[x][m]][DMOVE_INV[m]] == x;
    CHECK(eok);
  }
  for (int m : {mU2, mD2, mR2, mL2, mF2, mB2}) {
    CHECK(all_ok([&](int x) { return t.cp[t.cp[x][m]][m] == x && t.ud[t.ud[x][m]][m] == x; }));
  }
  // U i D przemienne; U/D nie ruszają krawędzi E
  CHECK(all_ok([&](int x) {
    return t.cp[t.cp[x][mU]][mD] == t.cp[t.cp[x][mD]][mU] &&
           t.ud[t.ud[x][mU]][mD] == t.ud[t.ud[x][mD]][mU];
  }));
  for (int x = 0; x < N_E; ++x)
    for (int m : {mU, mU2, mU3, mD, mD2, mD3}) CHECK_EQ(t.e[x][m], x);
  // każdy ruch jest permutacją zbioru współrzędnych (bijekcja)
  for (int m = 0; m < N_DMOVES; ++m) {
    std::vector<char> seen(N_CP, 0);
    for (int x = 0; x < N_CP; ++x) seen[t.cp[x][m]] = 1;
    bool ok = true;
    for (char v : seen) ok &= v == 1;
    CHECK(ok);
  }

  // --- 5. Sekwencja + odwrotność = id; zgodność z modelem referencyjnym ---
  std::mt19937_64 rng(12345);
  int mismatches = 0, inv_fail = 0, parity_fail = 0, dr_fail = 0, conv_fail = 0;
  for (int it = 0; it < 20000; ++it) {
    int len = 1 + static_cast<int>(rng() % 40);
    Seq s;
    for (int k = 0; k < len; ++k) s.push_back(static_cast<uint8_t>(rng() % N_DMOVES));

    DR d{};
    Cubie c = id;
    for (uint8_t m : s) {
      d = apply(t, d, m);
      c = multiply(c, dmove_cubie(m));
      if (!(from_cubie(c) == d)) ++mismatches;  // po każdym ruchu
    }
    if (!is_dr(c)) ++dr_fail;
    if (!parity_ok(d)) ++parity_fail;
    if (!(to_cubie(d) == c)) ++conv_fail;
    if (!apply_seq(d, invert(s)).solved()) ++inv_fail;
    // także na stanie startowym różnym od ułożonego
    if (!(apply_seq(apply_seq(d, s), invert(s)) == d)) ++inv_fail;
  }
  CHECK_EQ(mismatches, 0);
  CHECK_EQ(inv_fail, 0);
  CHECK_EQ(parity_fail, 0);
  CHECK_EQ(dr_fail, 0);
  CHECK_EQ(conv_fail, 0);

  // --- 6. Parsowanie / formatowanie ---
  {
    Seq s = parse_dmoves("U U' U2 D D' D2 R2 L2 F2 B2");
    CHECK_EQ(s.size(), 10u);
    CHECK(format_dmoves(s) == "U U' U2 D D' D2 R2 L2 F2 B2");
    bool threw = false;
    try { parse_dmoves("R"); } catch (const std::exception&) { threw = true; }
    CHECK(threw);
    // (R2 U2)^6 = id, zgodnie z modelem referencyjnym
    Seq z = parse_dmoves("R2 U2 R2 U2 R2 U2 R2 U2 R2 U2 R2 U2");
    CHECK(from_cubie(apply_htm(id, parse_htm("R2 U2 R2 U2 R2 U2 R2 U2 R2 U2 R2 U2"))) == apply_seq(DR{}, z));
    CHECK(apply_seq(DR{}, z).solved());  // (R2 U2) ma rząd 6
  }

  TEST_MAIN_END();
}
