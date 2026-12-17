#ifndef _NORMALTANK_H_
#define _NORMALTANK_H_

#include "EnemyTank.h"

class NormalTank : public EnemyTank {
public:
    NormalTank(Game* g, int x, int y);
    virtual ~NormalTank(){};
    void update(size_t count) override;
    void print() override;
    int calculateDamage(AttackType attackType) override;
private:
    void decideMove() override;
    float speed;
};
#endif