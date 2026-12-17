#include"Tank.h"
#include"Game.h"
#include"Rocket.h"
#include"EnemyTank.h"
#include<iostream>
#include "PlayerTank.h"
using namespace std;

void Tank::setDirection(Direction d) {
    direction = d;
}

void Tank::setPosition(Position newPos) {
    pos = newPos;
}

void Tank::takeDamage(int damage) {
    health -= damage;
    if (health <= 0) {
        alive_ = false;
    }
}

int Tank::getHealth() {
    return health;
}

void Tank::move(float speed) {
    if (!alive_ || speed <= 0.0f) return;

    // 累积移动进度，达到一格才真正移动。
    moveProgress_ += speed;

    if (moveProgress_ < 1.0f) return;

    moveProgress_ -= 1.0f;

    Position newPos = pos;

    switch (direction) {
        case Direction::UP:
            --newPos.y;
            break;

        case Direction::DOWN:
            ++newPos.y;
            break;

        case Direction::LEFT:
            --newPos.x;
            break;

        case Direction::RIGHT:
            ++newPos.x;
            break;
    }

    if (game->isPositionValid(newPos)) {
        pos = newPos;
    }
}

void Tank::shoot() {
        game->addBullet(pos,direction,this);
}

void Tank::fireRocket() {
    Position target = pos;
    int bestDistance = 0x7fffffff;
    for (Tank* candidate : game->getTanks()) {
        if (!candidate || !candidate->isAlive() || candidate == this) continue;
        Position p = candidate->getPosition();
        int dx = p.x - pos.x;
        int dy = p.y - pos.y;
        int distance = dx * dx + dy * dy;
        if (distance < bestDistance) { bestDistance = distance; target = p; }
    }
    int dx = target.x - pos.x;
    int dy = target.y - pos.y;
    Rocketdirection dir;
    if (dx == 0 && dy < 0) dir = Rocketdirection::UP;
    else if (dx == 0 && dy > 0) dir = Rocketdirection::DOWN;
    else if (dy == 0 && dx < 0) dir = Rocketdirection::LEFT;
    else if (dy == 0 && dx > 0) dir = Rocketdirection::RIGHT;
    else if (dx < 0 && dy < 0) dir = Rocketdirection::UP_LEFT;
    else if (dx > 0 && dy < 0) dir = Rocketdirection::UP_RIGHT;
    else if (dx < 0 && dy > 0) dir = Rocketdirection::DOWN_LEFT;
    else dir = Rocketdirection::DOWN_RIGHT;
    game->addRocket(pos, dir, this);
}

void Tank::placeMine() {
    game->addMine(pos, this);
}