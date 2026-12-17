#include"Rocket.h"
#include"Game.h"
Rocket::Rocket(Game* g, Position pos, Rocketdirection direction, GameObject* owner) : GameObject(g, pos.x, pos.y), Active(true), distance(0), direction(direction), owner(owner) {}

void Rocket::update(size_t count) {
    (void)count;

    if (!isActive()) return;

    // 每次移动一格，避免跳过碰撞检测。
    switch (direction) {
        case Rocketdirection::UP:
            --pos.y;
            break;

        case Rocketdirection::DOWN:
            ++pos.y;
            break;

        case Rocketdirection::LEFT:
            --pos.x;
            break;

        case Rocketdirection::RIGHT:
            ++pos.x;
            break;

        case Rocketdirection::UP_LEFT:
            --pos.x;
            --pos.y;
            break;

        case Rocketdirection::UP_RIGHT:
            ++pos.x;
            --pos.y;
            break;

        case Rocketdirection::DOWN_LEFT:
            --pos.x;
            ++pos.y;
            break;

        case Rocketdirection::DOWN_RIGHT:
            ++pos.x;
            ++pos.y;
            break;
    }

    ++distance;

    if (distance >= 40 ||pos.x < 0 || pos.x >= game->getWidth() ||pos.y < 0 || pos.y >= game->getHeight()) {
        Active = false;
    }
}

void Rocket::print() {
    if(isActive()) {
        game->paintAt(pos.x, pos.y, '*');
    }
}

