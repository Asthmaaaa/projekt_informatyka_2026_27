#pragma once
#include <SFML/Graphics.hpp>
#include <array>

class Stone : public sf::RectangleShape {
private:
    int m_punktyZycia;
    bool m_jestZniszczony;
    static inline const std::array<sf::Color, 4> m_colorLUT = {
        sf::Color::Transparent,
        sf::Color(128, 0, 128),
        sf::Color(255, 105, 180),
        sf::Color::White
    };

public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
        : m_punktyZycia(L), m_jestZniszczony(false)
    {
        setPosition(startPos);
        setSize(rozmiar);
        setOutlineThickness(2.f);
        setOutlineColor(sf::Color(20, 20, 30));
        aktualizujKolor();
    }

    void trafienie() {
        if (m_jestZniszczony)
            return;
        m_punktyZycia--;
        aktualizujKolor();
        if (m_punktyZycia <= 0)
            m_jestZniszczony = true;
    }

    void aktualizujKolor() {
        if (m_punktyZycia >= 0 && m_punktyZycia < (int)m_colorLUT.size())
            setFillColor(m_colorLUT[m_punktyZycia]);
    }

    bool isDestroyed() const { return m_jestZniszczony; }
    int getHP() const { return m_punktyZycia; }

    void draw(sf::RenderTarget& target) const {
        if (!m_jestZniszczony)
            target.draw(*this);
    }
};
