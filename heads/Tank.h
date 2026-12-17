#ifndef _TANK_H_
#define _TANK_H_

#include<iostream>
#include "GameObject.h"
#include "Direction.h"
#include "AttackType.h"

class Weapon {
public:
    int bulletAmmo=0;
    int mineAmmo=0;
    int rocketAmmo=0;
};

class Tank : public GameObject {
public:
    Tank(Game* g, int x, int y): GameObject(g, x, y),alive_(true),direction(Direction::UP),moveProgress_(0.0f) {}
    virtual ~Tank(){};
    void move(float speed);
    void setDirection(Direction d);
    void setPosition(Position newPos);
    virtual int calculateDamage(AttackType attackType)=0;
    void takeDamage(int damage);
    void shoot();
    void fireRocket();
    void placeMine();
    virtual void update(size_t count)=0;
    virtual void print()=0;
    int getHealth();
    bool isAlive() const { return alive_; }
protected:
    int health;
    bool alive_;
    Direction direction;
    Weapon weapon;
    float moveProgress_;
};

#endif