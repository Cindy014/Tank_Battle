#include"LightTank.h"
#include"Game.h"
#include<iostream>
using namespace std;

LightTank::LightTank(Game* g, int x, int y) : EnemyTank(g, x, y), speed(1.0f) {
    maxHealth = 100;
    health = maxHealth;
}

void LightTank::update(size_t count) {
    if (!alive_) return;
    ++lifeTime;
    decideMove();
    int index=rand()%10;
    if(index==0) shoot();
    int updatecount=lifeTime%100;
    if(updatecount==0&&rand()%2==0) placeMine();
}

void LightTank::print() {
    game->paintAt(this->pos.x,this->pos.y,'o',1);
}

void LightTank::decideMove() {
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

int LightTank::calculateDamage(AttackType attackType) {
    return health;
}