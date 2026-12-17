#ifndef _MEDICALPACK_H_
#define _MEDICALPACK_H_

#include "GameObject.h"
#include <iostream>

class MedicalPack : public GameObject {
public:
    MedicalPack(Game* g,Position pos) : GameObject(g, pos.x, pos.y), used(false) {};
    virtual ~MedicalPack(){};
    void update(size_t count) override;
    void print() override;
    bool isInrange(Position targetPos);
    bool isUsed() const { return used; }
    void markUsed() { used = true; }
private:
    bool used;
};

#endif