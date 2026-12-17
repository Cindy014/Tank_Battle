#include"NormalTank.h"
#include"Game.h"
#include<iostream>
using namespace std;
NormalTank::NormalTank(Game* g, int x, int y) : EnemyTank(g, x, y), speed(0.5f) {
    maxHealth = 100;
    health = maxHealth;
}

void NormalTank::update(size_t count) {
    if (!alive_) return;

    ++lifeTime;

    decideMove();

    if (rand() % 4 == 0) {
        shoot();
    }
}

void NormalTank::print() {
    game->paintAt(this->pos.x,this->pos.y,'N',1);
}

void NormalTank::decideMove() {
    int index=rand()%4;
    switch(index){
        case 0:
            setDirection(Direction::UP);
            break;
        case 1:
            setDirection(Direction::DOWN);
            break;
        case 2:
            setDirection(Direction::LEFT);
            break;
        case 3:
            setDirection(Direction::RIGHT);
            break;
    }
    move(speed);
}

int NormalTank::calculateDamage(AttackType attackType) {
    switch (attackType) {
        case AttackType::BULLET:
            return 50;
        case AttackType::MINE:
            return health;
        case AttackType::ROCKET:
            return health;
        default:
            return 0;
    }
}