#include"Bullet.h"
#include"Game.h"

void Bullet::print() {
    if(direction == Direction::UP || direction == Direction::DOWN) {
        game->paintAt(pos.x, pos.y, '|');
    } else {
        game->paintAt(pos.x, pos.y, '-');
    }
}

void Bullet::update(size_t count){
    if(Active) {
        switch(direction) {
            case Direction::UP:
                pos.y--;
                break;
            case Direction::DOWN:
                pos.y++;
                break;
            case Direction::LEFT:
                pos.x--;
                break;
            case Direction::RIGHT:
                pos.x++;
                break;
        }
        distance++;
        if(distance>=20 || pos.x<0 || pos.x>=game->getWidth() || pos.y<0 || pos.y>=game->getHeight()) {
            Active = false;
        }
    }
}