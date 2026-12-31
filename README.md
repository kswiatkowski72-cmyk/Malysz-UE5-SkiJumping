# Malysz-UE5-SkiJumping
Malysz-UE5-SkiJumping
# Skoki Narciarskie ("Małysz") – Unreal Engine 5.1 (C++)

Otwarty prototyp gry o skokach narciarskich inspirowany kultowym Deluxe Ski Jump 2, stworzony w całości w C++ na silniku Unreal Engine 5.1.

## Funkcje w obecnej wersji:
- Proceduralnie generowana skocznia (rozbieg, próg, bula, zeskok, linie K-120 i HS-134).
- Fizyka lotu zależna od kąta nachylenia skoczka oraz losowego wiatru (czołowego i tylnego).
- Pomiar odległości w metrach, punktacja (odległość + noty za telemark) oraz tabela wyników TOP 5.
- Pełny kod źródłowy w czystym C++ (`ASkiJumper`, `ASkiJumpHill`).

## Sterowanie:
- **Spacja / LPM** – wybicie z progu oraz przygotowanie telemarku przed lądowaniem.
- **Mysz (góra / dół)** – sterowanie kątem pochylenia w locie.
- **R** – natychmiastowy powrót na belkę startową.
- **TAB** – wyświetlenie tabeli wyników TOP 5.

## Jak uruchomić i modyfikować u siebie:
1. Pobierz repozytorium (`Code -> Download ZIP`) i rozpakuj.
2. Kliknij prawym przyciskiem myszy na `malysz1.uproject` -> **Generate Visual Studio project files**.
3. Otwórz projekt w **Unreal Engine 5.1** i skompiluj kod.
4. Kod fizyki i skoczni znajduje się w folderze `Source/malysz1/`. Modyfikuj do woli!

Sterowanie nowe funkcje:
• Strzałki Góra / Dół – wybór belki startowej (1–15) z automatyczną rekompensatą punktową.
• TAB – wyświetlenie tabeli wyników TOP 5.
