#include"Medicalpack.h"
#include"Game.h"

bool MedicalPack::isInrange(Position targetPos){
    int dx=pos.x-targetPos.x;
    int dy=pos.y-targetPos.y;
    if(dx<=1 && dx>=-1 && dy<=1 && dy>=-1){
        return true;
    }
    return false;
}

void MedicalPack::update(size_t count){}

void MedicalPack::print(){
    if(!used){
        game->paintAt(pos.x,pos.y,'+',4);
    }
}