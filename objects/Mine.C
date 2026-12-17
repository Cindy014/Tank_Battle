#include"Mine.h"
#include"Game.h"

bool Mine::isInrange(Position targetPos){
    int dx=pos.x-targetPos.x;
    int dy=pos.y-targetPos.y;
    if(dx<=1 && dx>=-1 && dy<=1 && dy>=-1){
        return true;
    }
    return false;
}

void Mine::update(size_t count){
    if(!isActive()){
        return;
    }
    ++lifeTime;
    if(getLifeTime()>=1000){
        deactivate();
    }

}

void Mine::print(){
    if(isActive()){
        game->paintAt(pos.x,pos.y,'@');
    }
}