#include <iostream>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

int bledy = 0;

void sprawdz(bool warunek, const char* opis) {
    if (warunek) {
        std::cout << "OK      " << opis << "\n";
    } else {
        std::cout << "BLAD    " << opis << "\n";
        bledy++;
    }
}

void testPaletka() {
    Paletka p(100.f, 440.f, 100.f, 20.f, 8.f);

    p.moveLeft();
    sprawdz(p.getX() == 92.f, "Paletka: moveLeft przesuwa o predkosc");
    p.moveRight();
    p.moveRight();
    sprawdz(p.getX() == 108.f, "Paletka: moveRight przesuwa o predkosc");

    Paletka lewa(10.f, 440.f, 100.f, 20.f, 8.f);
    lewa.clampToBounds(640.f);
    sprawdz(lewa.getX() == 50.f, "Paletka: clamp przy lewej krawedzi");

    Paletka prawa(630.f, 440.f, 100.f, 20.f, 8.f);
    prawa.clampToBounds(640.f);
    sprawdz(prawa.getX() == 590.f, "Paletka: clamp przy prawej krawedzi");
}

void testPilkaRuch() {
    Pilka b(100.f, 100.f, 4.f, 3.f, 8.f);
    b.move();
    sprawdz(b.getX() == 104.f && b.getY() == 103.f, "Pilka: move zmienia pozycje o predkosc");

    b.bounceX();
    sprawdz(b.getVx() == -4.f, "Pilka: bounceX odwraca vx");
    b.bounceY();
    sprawdz(b.getVy() == -3.f, "Pilka: bounceY odwraca vy");
}

void testPilkaSciany() {
    Pilka lewa(5.f, 200.f, -4.f, 3.f, 8.f);
    lewa.collideWalls(640.f, 480.f);
    sprawdz(lewa.getVx() == 4.f && lewa.getX() == 8.f, "Pilka: odbicie od lewej sciany");

    Pilka prawa(635.f, 200.f, 4.f, 3.f, 8.f);
    prawa.collideWalls(640.f, 480.f);
    sprawdz(prawa.getVx() == -4.f && prawa.getX() == 632.f, "Pilka: odbicie od prawej sciany");

    Pilka gora(300.f, 5.f, 4.f, -3.f, 8.f);
    gora.collideWalls(640.f, 480.f);
    sprawdz(gora.getVy() == 3.f && gora.getY() == 8.f, "Pilka: odbicie od sufitu");

    Pilka dol(300.f, 500.f, 4.f, 3.f, 8.f);
    dol.collideWalls(640.f, 480.f);
    sprawdz(dol.getVy() == 3.f, "Pilka: brak odbicia od dolu");
}

void testPilkaPaletka() {
    Paletka p(320.f, 440.f, 100.f, 20.f, 8.f);

    Pilka trafia(320.f, 425.f, 4.f, 3.f, 8.f);
    bool wynik = trafia.collidePaddle(p);
    sprawdz(wynik && trafia.getVy() < 0.f, "Pilka: odbicie od paletki leci w gore");
    sprawdz(trafia.getY() == 422.f, "Pilka: po odbiciu stoi tuz nad paletka");

    Pilka obok(500.f, 425.f, 4.f, 3.f, 8.f);
    sprawdz(!obok.collidePaddle(p), "Pilka: brak kolizji, gdy pilka obok paletki");

    Pilka wysoko(320.f, 200.f, 4.f, 3.f, 8.f);
    sprawdz(!wysoko.collidePaddle(p), "Pilka: brak kolizji, gdy pilka wysoko");
}

void testPilkaBlok() {
    Stone s(sf::Vector2f(100.f, 100.f), sf::Vector2f(50.f, 25.f), 1);

    Pilka zDolu(125.f, 130.f, 0.f, -3.f, 8.f);
    sprawdz(zDolu.collideStone(s) && zDolu.getVy() > 0.f, "Pilka: odbicie od dolu bloku");

    Pilka zBoku(95.f, 112.f, 4.f, 0.f, 8.f);
    sprawdz(zBoku.collideStone(s) && zBoku.getVx() < 0.f, "Pilka: odbicie od boku bloku");

    Pilka daleko(400.f, 400.f, 4.f, 3.f, 8.f);
    sprawdz(!daleko.collideStone(s), "Pilka: brak kolizji z dalekim blokiem");

    Pilka odlatuje(125.f, 130.f, 0.f, 3.f, 8.f);
    sprawdz(!odlatuje.collideStone(s), "Pilka: brak podwojnego odbicia");
}

void testStone() {
    Stone s(sf::Vector2f(0.f, 0.f), sf::Vector2f(50.f, 25.f), 2);
    sprawdz(s.getHP() == 2 && !s.isDestroyed(), "Stone: poczatkowe HP i stan");

    s.trafienie();
    sprawdz(s.getHP() == 1 && !s.isDestroyed(), "Stone: pierwsze trafienie zmniejsza HP");
    s.trafienie();
    sprawdz(s.isDestroyed(), "Stone: po ostatnim trafieniu blok jest zniszczony");

    int hp = s.getHP();
    s.trafienie();
    sprawdz(s.getHP() == hp, "Stone: trafienie zniszczonego bloku nic nie zmienia");
}

int main() {
    testPaletka();
    testPilkaRuch();
    testPilkaSciany();
    testPilkaPaletka();
    testPilkaBlok();
    testStone();

    if (bledy == 0)
        std::cout << "\nWszystkie testy przeszly.\n";
    else
        std::cout << "\nLiczba bledow: " << bledy << "\n";
    return bledy;
}
