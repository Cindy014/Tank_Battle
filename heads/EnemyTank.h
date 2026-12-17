#ifndef _ENEMYTANK_H_
#define _ENEMYTANK_H_

#include "Tank.h"
#include<iostream>

class EnemyTank : public Tank {
public:
    EnemyTank(Game* g, int x, int y);
    virtual ~EnemyTank(){};
    virtual void update(size_t count)=0;
    virtual void print()=0;
protected:
    int maxHealth;
    virtual void decideMove()=0;
};

#endif