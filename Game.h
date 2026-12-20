#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game {
private:
    static constexpr float SZEROKOSC = 640.f;
    static constexpr float WYSOKOSC = 480.f;

    sf::RenderWindow m_window;
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    bool m_koniec;

    void generujPoziom();
    void nowaGra();
    void processEvents();
    void update();
    void render();

public:
    Game();
    void run();
};
