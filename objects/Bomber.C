#include "Bomber.h"
#include "Game.h"
#include <cstdlib>

Bomber::Bomber(Game* g, Position start, int horizontalDirection)
    : GameObject(g, start.x, start.y), direction(horizontalDirection < 0 ? -1 : 1) {}

void Bomber::update(std::size_t count) {
    (void)count;
    if (!active) return;
    ++lifeTime;
    ++attackClock;
    pos.x += direction;
    if (pos.x < -5 || pos.x >= game->getWidth() + 5) {
        active = false;
        return;
    }

    if (attackClock >= 18) {
        attackClock = 0;
        if (ammunition == 3) {
            game->addBullet(Position(pos.x, pos.y), direction < 0 ? Direction::LEFT : Direction::RIGHT, this);
            game->addBullet(Position(pos.x, pos.y + 1), direction < 0 ? Direction::LEFT : Direction::RIGHT, this);
            game->addBullet(Position(pos.x, pos.y - 1), direction < 0 ? Direction::LEFT : Direction::RIGHT, this);
            ammunition = 0;
        } 
        else if (!hasDroppedMine) {
            game->addMine(Position(pos.x, pos.y));
            hasDroppedMine = true;
        }
    }
}

void Bomber::print() {
    if (!active) return;

    const int x = pos.x;
    const int y = pos.y;

    auto drawIfVisible = [this](int x, int y, char ch) {
        if (x < 0 || x >= game->getWidth() ||
            y < 0 || y >= game->getHeight()) {
            return;
        }

        game->paintAt(
            static_cast<std::size_t>(x),
            static_cast<std::size_t>(y),
            ch
        );
    };

    drawIfVisible(x, y, '<');
    drawIfVisible(x + 1, y, '=');
    drawIfVisible(x + 2, y, '>');
    drawIfVisible(x + 1, y - 1, '^');
    drawIfVisible(x + 1, y + 1, 'v');
}
