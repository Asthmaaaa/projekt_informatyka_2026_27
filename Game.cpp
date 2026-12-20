#include "Game.h"
#include <iostream>
#include <optional>

Game::Game()
    : m_window(sf::VideoMode({(unsigned)SZEROKOSC, (unsigned)WYSOKOSC}), "Arkanoid"),
      m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
      m_pilka(320.f, 300.f, 4.f, 3.f, 8.f),
      m_koniec(false)
{
    m_window.setFramerateLimit(60);
    generujPoziom();
}

void Game::generujPoziom() {
    const int KOLUMNY = 6;
    const int WIERSZE = 6;
    const float BLOK_Y = 25.f;
    const float BLOK_X = (SZEROKOSC - (KOLUMNY - 1) * 2.f) / KOLUMNY;

    m_bloki.clear();
    for (int w = 0; w < WIERSZE; w++) {
        for (int k = 0; k < KOLUMNY; k++) {
            float posX = k * (BLOK_X + 2.f);
            float posY = w * (BLOK_Y + 2.f) + 50.f;
            int L = (w < 2) ? 3 : (w < 4) ? 2 : 1;
            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(BLOK_X, BLOK_Y), L);
        }
    }
}

void Game::nowaGra() {
    m_paletka = Paletka(320.f, 440.f, 100.f, 20.f, 8.f);
    m_pilka = Pilka(320.f, 300.f, 4.f, 3.f, 8.f);
    generujPoziom();
    m_koniec = false;
}

void Game::run() {
    while (m_window.isOpen()) {
        processEvents();
        update();
        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>())
            m_window.close();
    }
}

void Game::update() {
    if (m_koniec) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R))
            nowaGra();
        return;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        m_paletka.moveLeft();
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        m_paletka.moveRight();
    m_paletka.clampToBounds(SZEROKOSC);

    m_pilka.move();
    m_pilka.collideWalls(SZEROKOSC, WYSOKOSC);
    m_pilka.collidePaddle(m_paletka);

    for (size_t i = 0; i < m_bloki.size(); i++) {
        if (m_pilka.collideStone(m_bloki[i])) {
            m_bloki[i].trafienie();
            if (m_bloki[i].isDestroyed())
                m_bloki.erase(m_bloki.begin() + i);
            break;
        }
    }

    if (m_bloki.empty()) {
        std::cout << "WYGRANA! (R = od nowa)\n";
        m_koniec = true;
    }
    if (m_pilka.getY() - m_pilka.getRadius() > WYSOKOSC) {
        std::cout << "MISS! KONIEC GRY (R = od nowa)\n";
        m_koniec = true;
    }
}

void Game::render() {
    m_window.clear(sf::Color(20, 20, 30));
    for (size_t i = 0; i < m_bloki.size(); i++)
        m_bloki[i].draw(m_window);
    m_paletka.draw(m_window);
    m_pilka.draw(m_window);
    m_window.display();
}
