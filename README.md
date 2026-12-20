# Arkanoid - Etap I s209002

## Klasy i odpowiedzialności
- **Paletka** - paletka gracza: pozycja, ruch w lewo/prawo, pilnowanie granic ekranu, rysowanie.
- **Pilka** - piłka: ruch, odbicia od ścian, paletki i bloków (cała fizyka kolizji jest w tej klasie).
- **Stone** - blok: punkty życia, kolor zależny od życia, trafienie, stan "zniszczony".
- **Game** - łączy obiekty: okno, pętla główna (`processEvents` / `update` / `render`), tworzenie poziomu.
- **main.cpp** - tworzy `Game` i wywołuje `run()`.

## Enkapsulacja
Wszystkie pola (pozycje, prędkości, HP) są prywatne. Z zewnątrz używa się metod
(`moveLeft`, `trafienie`, `collideStone`...) i getterów (`getX`, `getHP`, `isDestroyed`).

## Zarządzanie obiektami
Bloki trzymane są w `std::vector<Stone>`. Powstają w `generujPoziom()` przez `emplace_back`,
a zbity blok jest usuwany przez `erase`. Nie ma ręcznego `new`/`delete`, więc pamięć zwalniana
jest automatycznie (destruktory wektora i okna SFML).

## Testowalność
`Paletka`, `Pilka` i `Stone` nie zależą od `Game` ani od okna, więc `testy.cpp`
sprawdza je osobno (ruch, ściany, paletka, bloki, HP). Testy nie otwierają okna.

## Rozszerzalność
- nowy typ bloku: nowa klasa dziedzicząca po `Stone` albo zmiana tablicy kolorów,
- nowy poziom: zmiana `generujPoziom()`,
- nowe zdarzenia (menu, zapis): osobne metody w `Game`, bez zmian w klasach obiektów.

## Budowanie (SFML 3)
Gra:    `g++ main.cpp Game.cpp -std=c++17 -I<sfml>/include -L<sfml>/lib -lsfml-graphics -lsfml-window -lsfml-system -o arkanoid`
Testy:  `g++ testy.cpp -std=c++17 -I<sfml>/include -L<sfml>/lib -lsfml-graphics -lsfml-window -lsfml-system -o testy`

Sterowanie: A/D lub strzałki, R = od nowa po końcu gry.
