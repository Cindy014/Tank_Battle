#ifndef _PLAYERTANK_H_
#define _PLAYERTANK_H_

#include "Tank.h"
#include<iostream>

class PlayerTank : public Tank {
public:
    PlayerTank(Game* g, int x, int y);
    virtual ~PlayerTank(){};
    void update(size_t count) override;
    void print() override;
    void handleInput(int input);
    void heal();
    int calculateDamage(AttackType attacktype) override;
private:
    int maxHealth;
    int maxBulletAmmo;
    int maxMineAmmo;
    int maxRocketAmmo;
};

#endif