# DRT — Domino Reduction Trainer / badanie

Projekt badawczy: czy proste, rozpoznawalne przez człowieka cechy stanu DR
(oś U/D) na kostce 3x3x3 pozwalają przewidzieć długość dokończenia
rozwiązania w FMC. Szczegóły i fazy: [PLAN.md](PLAN.md).

## Budowanie i testy

```sh
cmake -S . -B build            # domyślnie Release (-O3)
cmake --build build -j
ctest --test-dir build --output-on-failure
```

Wymagania: CMake ≥ 3.20, kompilator C++20. Bez zależności zewnętrznych.

## Struktura

- `src/` — biblioteka `drt` (logika) + programy `src/main_*.cpp` → `drt_*`
- `tests/` — testy `tests/test_*.cpp` (rejestrowane w CTest)
- `analysis/` — notebooki Jupyter z analizą
- `data/` — dane generowane (CSV, tablice odcięć); nie są w repozytorium

## Trener DR (przeglądarka)

`web/index.html` (UI) + `web/drt-core.js` (logika kostki, bez DOM — ładuje się też w node) to trener FMC w przeglądarce:

- **Triggery** (ekran główny) — wybierasz rodziny triggerów EO → DR i długość optimum; scramble ma optymalne DR postaci setup (U D F2 B2 R2 L2) + trigger (od pierwszego ćwierćobrotu R/L do końca). Sprawdzanie ocenia długość i trigger, potem pokazuje wszystkie optymalne setupy oraz rozkład optymalnych DR według triggera.
- **EO → DR**, **DR → koniec** — swobodny trening z filtrami przypadku.
- **Statystyki** — w localStorage, z eksportem/importem JSON.

Otwiera się lokalnie albo przez GitHub Pages (workflow `.github/workflows/pages.yml` publikuje katalog `web/`).
