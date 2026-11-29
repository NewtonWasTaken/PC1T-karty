# PC1T-karty – Prší

Konzolová karetní hra **prší** pro 2–5 hráčů, zápočtový projekt předmětu BPC-PC1T.

## Funkce

- **Singleplayer:** hráč si zvolí přezdívku a počet soupeřů (1–4 boti). Hru vždy začíná hráč. Boti hrají náhodně některou z karet, které můžou zahrát. Když žádnou zahrát nemůžou, líznou si.
- **Multiplayer:** 2–5 hráčů u jednoho počítače. Před každým tahem se zobrazí obrazovka jen se jménem hráče na tahu, aby ostatní neviděli jeho karty.
- **Dva typy karet** (volba 4 v menu):
  - mariášové karty: 32 karet (7, 8, 9, 10, spodek, svršek, král, eso),
  - žolíkové karty bez žolíků: 52 karet (2–A).
- **Míchání** balíčku před každou hrou (Fisher–Yates).
- Když dojde balíček, doplní se z odhazovací hromádky (vrchní karta zůstane na stole). Karty se znovu **nemíchají**.
- **Statistiky** 10 hráčů s nejvíce výhrami se ukládají do textového souboru, takže zůstanou i po dalším spuštění.

## Pravidla

Na kartu na stole lze zahrát kartu **stejné barvy nebo stejné hodnoty**. Vyhrává ten, kdo se první zbaví všech karet.

| Karta | Mariášové | Žolíkové | Efekt |
|---|---|---|---|
| Sedma | 7 | 7 | Další hráč si lízne 2 karty, pokud ji nepřebije další sedmou. Sedmy se sčítají (2, 4, 6, 8). |
| Eso | A | A | Další hráč stojí, pokud ho nepřebije dalším esem. |
| Svršek (měnič) | Sv | Q | Lze zahrát na jakoukoli kartu. Hráč si vybere barvu, která se hraje dál. |

## Ovládání

- Karta se zahraje zadáním jejího **čísla** (čísla jsou vypsaná pod kartami v ruce).
- **0** znamená: líznout si kartu, při aktivní sedmě vzít trestné karty, při aktivním esu stát.
- Po zahrání svrška zadáte číslo barvy **0–3** podle nabídky.

Hlavní menu:

```
1 - Singleplayer
2 - Multiplayer
3 - Statistiky
4 - Změnit typ karet
0 - Konec
```

## Statistiky

Ukládají se do souboru `statistiky.txt` v pracovním adresáři programu. Na každém řádku je počet výher a jméno:

```
5 Pepa
3 Jana
```

Soubor se načte při spuštění a uloží po každé dohrané hře. Drží se v něm 10 hráčů s nejvíce výhrami.

## Sestavení a spuštění

Projekt je jen pro **Windows**: používá `windows.h` a `conio.h` a bezpečné funkce MSVC (`scanf_s`, `strcpy_s`). Potřebujete Visual Studio s podporou C++ a CMake.

**Visual Studio:** otevřete složku projektu (*Soubor → Otevřít → Složka*), vyberte konfiguraci `x64 Debug` nebo `x64 Release` a spusťte `PC1T-karty.exe`.

**Příkazová řádka** (Developer PowerShell for VS):

```powershell
cmake --preset x64-release
cmake --build out/build/x64-release
.\out\build\x64-release\PC1T-karty.exe
```

Barvy mariášových karet se vykreslují jako emoji (💖 🔔 🍃 🌰). Nejlépe se zobrazují ve **Windows Terminalu**. Klasická konzole je nemusí vykreslit správně.

## Struktura projektu

| Soubor | Obsah |
|---|---|
| `src/Card.h` | Struktura `Card`, typ karet `CardType`, názvy hodnot a barev, pravidla speciálních karet (`CardRules`), konstanty |
| `src/Deck.h/.cpp` | Balíček: vytvoření, míchání, líznutí karty, rozdání |
| `src/Player.h/.cpp` | Hráč: inicializace, odebrání karty z ruky, výběr karty pro bota, vykreslení ruky |
| `src/Table.h/.cpp` | Stůl: kontrola a zahrání karty, volba barvy, vykreslení stolu, doplnění balíčku, trestné karty |
| `src/Stats.h/.cpp` | Načítání, řazení, ukládání a zobrazení statistik |
| `src/PC1T-karty.h/.cpp` | Hlavní menu, nastavení hry a herní smyčka (`playGame`, `playRound`) |
