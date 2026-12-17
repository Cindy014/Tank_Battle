#include"HeavyTank.h"
#include"Game.h"
#include<iostream>
using namespace std;
HeavyTank::HeavyTank(Game* g, int x, int y) : EnemyTank(g, x, y), speed(0.25f) {
    maxHealth = 200;
    health = maxHealth;
}

void HeavyTank::update(size_t count) {
    if (!alive_) return;

    ++lifeTime;

    decideMove();

    if (rand() % 4 == 0) {
        shoot();
    }

    if (lifeTime % 200 == 0 && rand() % 2 == 0) {
        fireRocket();
    }
}

void HeavyTank::print() {
    game->paintAt(this->pos.x,this->pos.y,'H',3);
}

int HeavyTank::calculateDamage(AttackType attackType) {
    switch (attackType) {
        case AttackType::BULLET:
            return 20;
        case AttackType::MINE:
            return 80;
        case AttackType::ROCKET:
            return 80;
        default:
            return 0;
    }
}

void HeavyTank::decideMove() {
//向玩家坦克的方向移动
    Position playerPos = game->getPlayerTankPosition();
    if (playerPos.x < pos.x) {
        setDirection(Direction::LEFT);
    } 
    else if (playerPos.x > pos.x) {
        setDirection(Direction::RIGHT);
    } 
    else if (playerPos.y < pos.y) {
        setDirection(Direction::UP);
    } 
    else if (playerPos.y > pos.y) {
        setDirection(Direction::DOWN);
    }
    move(speed);
}
