# PLAN projektu DRT

**Pytanie badawcze:** czy z prostych, rozpoznawalnych przez człowieka cech stanu
Domino Reduction (DR) na kostce 3x3x3 da się przewidzieć długość dokończenia
rozwiązania, tak żeby w FMC lepiej wybierać, którego kandydata DR rozwijać?

## Konwencje

- Metryka: HTM (każdy ruch, także U2, liczy się jako 1).
- Oś DR: U/D. Ruchy domino (10): `U U' U2 D D' D2 R2 L2 F2 B2`.
- Stan DR: współrzędne `cp` (perm. rogów, 8!), `ud` (perm. krawędzi U/D, 8!),
  `e` (perm. krawędzi E, 4!), z warunkiem
  `parity(cp) == parity(ud) XOR parity(e)`; razem 8!·8!·4!/2 = 19 508 428 800 stanów.
- Stan HTR: osiągalny z ułożonej kostki ruchami `U2 D2 R2 L2 F2 B2`
  (grupa 663 552 stanów; przynależność wyłącznie z tablicy BFS — fake HTR istnieją).
- `L_dom`: optymalna liczba ruchów domino rozwiązująca stan DR.
- `L_htr`: min po sekwencjach DR→HTR (ruchy domino) o długości
  ≤ opt(DR→HTR) + 2 z [długość sekwencji + optymalna odległość HTR→ułożona
  w półobrotach]. Przybliżenie „ludzkiej” trasy przez HTR. Zawsze `L_htr ≥ L_dom`.

## Fazy

### Faza 0 — Rozeznanie
- nissy (solver FMC Sebastiano Tronto): co liczy, jakie kroki, formaty wyjścia.
- Statystyki przypadków HTR (przypadki rogów, liczba QT do HTR, rozkłady długości).
- Heurystyki wyboru DR używane w społeczności FMC.

### Faza 1 — Generator danych (bieżący etap)
1. Szkielet repo (git, CMake C++20 Release -O3, `src/ tests/ analysis/ data/`).
2. Reprezentacja stanu DR na współrzędnych + tablice ruchów dla 10 ruchów domino.
3. Tablice odcięć jak w fazie 2 Kociemby: (cp × e) i (ud × e), po 967 680 pozycji, zapis na dysk.
4. Solver IDA* dla `L_dom` (długość + jedno optymalne rozwiązanie).
5. Jednostajne losowanie stanów DR (seed jako parametr).
6. Grupa HTR: BFS (663 552 stany) z odległościami; solver DR→HTR; liczenie `L_htr`.
7. CLI: N stanów, seed, wątki → CSV `seed, idx, cp, ud, e, L_dom, sol_dom, L_htr`.
8. `analysis/01_rozklady.ipynb`: histogramy `L_dom`, `L_htr`, średnie, rozkład `L_htr − L_dom`.

### Faza 2 — Cechy rozpoznawalne przez człowieka
- Przypadek rogów / liczba QT do HTR.
- Krawędzie E na miejscu i czy slice układa się jednym ruchem.
- Gotowe pary róg–krawędź i bloki.
- Elementy na swoich pozycjach.
- Relacja parzystości.

### Faza 3 — Analiza
- Średnie `L` według cech.
- Baseline vs drzewo decyzyjne (głębokość 2–3) vs gradient boosting (sufit przewidywalności).

### Faza 4 — Symulacja decyzji na realnych scramblach
- Kandydaci DR z nissy.
- Strategie: „najkrótszy DR” vs „długość DR + reguła” vs wyrocznia.
- Metryka: zaoszczędzone ruchy na rozwiązanie.
- Walidacja na osobnym zbiorze scrambli.

### Faza 5 — Trener rozpoznawania
- Trafność i czas, w jakim człowiek stosuje regułę.

## Kryterium sukcesu
- Zysk ≥ 0,3–0,5 ruchu na rozwiązanie,
- reguła stosowalna w ≤ 10–15 s,
- wynik powtarzalny na nowym zbiorze.

## Ograniczenia
Etykiety nie uwzględniają leave-slice, skeletonów z insercjami ani NISS w dokończeniu.
