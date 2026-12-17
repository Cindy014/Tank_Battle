#include"PlayerTank.h"
#include"Game.h"
#include<iostream>
using namespace std;

PlayerTank::PlayerTank(Game* g, int x, int y) : Tank(g, x, y), maxHealth(100),maxBulletAmmo(20),maxMineAmmo(1),maxRocketAmmo(2) {
    health = maxHealth;
    weapon.bulletAmmo=20;
    weapon.mineAmmo=1;
    weapon.rocketAmmo=2;
}

void PlayerTank::print() {
    game->paintAt(this->pos.x,this->pos.y,'O',2);
}

void PlayerTank::handleInput(int input) {
    switch (input) {
        case KEY_UP:
            setDirection(Direction::UP);
            move(1.0f); 
            break;
        case KEY_DOWN:
            setDirection(Direction::DOWN);
            move(1.0f);
            break;
        case KEY_LEFT:
            setDirection(Direction::LEFT);
            move(1.0f);
            break;
        case KEY_RIGHT:
            setDirection(Direction::RIGHT);
            move(1.0f);
            break;
        case ' ':
            if(weapon.bulletAmmo>0){
                shoot();
                weapon.bulletAmmo--;
            }
            break;
        case 'a':
            if(weapon.mineAmmo>0){
                placeMine();
                weapon.mineAmmo--;
            }
            break;
        case 'd':
            if(weapon.rocketAmmo>0){
                fireRocket();
                weapon.rocketAmmo--;
            }
            break;
    }
}

void PlayerTank::heal(){
    if(alive_) health=maxHealth;
}



void PlayerTank::update(size_t count) {
    if(health<=0){
        return;
    }
    if(count%40==0&&weapon.bulletAmmo<maxBulletAmmo) weapon.bulletAmmo++;
    if(count%100==0&&weapon.mineAmmo<maxMineAmmo) weapon.mineAmmo++;
    if(count%100==0&&weapon.rocketAmmo<maxRocketAmmo) weapon.rocketAmmo++;
}

int PlayerTank::calculateDamage(AttackType attacktype) {
    switch (attacktype) {
        case AttackType::BULLET:
            return 10; // Damage for bullet attack
        case AttackType::MINE:
            return 40; // Damage for mine attack
        case AttackType::ROCKET:
            return 40; // Damage for rocket attack
        default:
            return 0; // No damage for unknown attack type
    }
}