#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>
#include "Paletka.h"
#include "Stone.h"

class Pilka {
private:
    float x, y;
    float vx, vy;
    float radius;
    sf::CircleShape shape;

public:
    Pilka(float x, float y, float vx, float vy, float radius)
        : x(x), y(y), vx(vx), vy(vy), radius(radius)
    {
        shape.setRadius(radius);
        shape.setOrigin({radius, radius});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::White);
    }

    void move() {
        x += vx;
        y += vy;
        shape.setPosition({x, y});
    }

    void bounceX() { vx = -vx; }
    void bounceY() { vy = -vy; }

    void collideWalls(float width, float height) {
        if (x - radius <= 0.f) {
            bounceX();
            x = radius;
        } else if (x + radius >= width) {
            bounceX();
            x = width - radius;
        }
        if (y - radius <= 0.f) {
            bounceY();
            y = radius;
        }
        shape.setPosition({x, y});
    }

    bool collidePaddle(const Paletka& p) {
        float gora = p.getY() - p.getWysokosc() / 2.f;
        bool poziomo = (x >= p.getX() - p.getSzerokosc() / 2.f) &&
                       (x <= p.getX() + p.getSzerokosc() / 2.f);
        bool odGory = (y + radius >= gora) && (y - radius < gora);

        if (poziomo && odGory) {
            vy = -std::abs(vy);
            y = gora - radius;
            shape.setPosition({x, y});
            return true;
        }
        return false;
    }

    bool collideStone(const Stone& s) {
        float lewy = s.getPosition().x;
        float gora = s.getPosition().y;
        float prawy = lewy + s.getSize().x;
        float dol = gora + s.getSize().y;

        float bx = x;
        if (bx < lewy) bx = lewy;
        if (bx > prawy) bx = prawy;
        float by = y;
        if (by < gora) by = gora;
        if (by > dol) by = dol;

        float dx = x - bx;
        float dy = y - by;
        if (dx * dx + dy * dy > radius * radius)
            return false;

        if (dx == 0.f && dy == 0.f) {
            bounceY();
            return true;
        }
        if (std::abs(dx) > std::abs(dy)) {
            if (dx * vx < 0.f) {
                bounceX();
                return true;
            }
        } else {
            if (dy * vy < 0.f) {
                bounceY();
                return true;
            }
        }
        return false;
    }

    void draw(sf::RenderTarget& target) {
        target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
};
