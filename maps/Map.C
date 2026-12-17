#include"Map.h"
#include<fstream>
#include<iostream>
using namespace std;

bool Map::loadMap(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Failed to open map file: " << filename << endl;
        return false;
    }
    vector<vector<Terra>> newMap;
    string line;
    int newWidth=-1;
    while(getline(file, line)) {
        if(line.empty()) continue;
        if(newWidth==-1) newWidth=static_cast<int>(line.size());
        else if(static_cast<int>(line.size())!=newWidth) {
            cerr << "Inconsistent line lengths in map file: " << filename << endl;
            return false;
        }
        vector<Terra> row;
        for(char c : line) {
            switch(c) {
                case '.':
                    row.push_back(Terra::EMPTY);
                    break;
                case '#':
                    row.push_back(Terra::DESTRUCTIBLE);
                    break;
                case 'X':                   
                    row.push_back(Terra::INDESTUCTIBLE);
                    break;
                default:
                    cerr << "Unknown terrain type: " <<endl;
                    return false;
            }
        }
        newMap.push_back(row);
    }
    if(newMap.empty()||newWidth<=0) {
        cerr << "Empty map file: " << filename << endl;
        return false;
    }
    terrainMap=newMap;
    width = newWidth;
    height=static_cast<int>(terrainMap.size());
    file.close();
    return true;
}

int Map::getWidth() const {
    return width;
}

int Map::getHeight() const {
    return height;
}

Terra Map::getTerrain(Position pos) const {
    if(pos.x<0||pos.x>=width||pos.y<0||pos.y>=height) return Terra::INDESTUCTIBLE;
    return terrainMap[pos.y][pos.x];
}

bool Map::isWalkable(Position pos) const {
    Terra terrain = getTerrain(pos);
    return terrain == Terra::EMPTY;
}

bool Map::isDestructible(Position pos) const {
    Terra terrain = getTerrain(pos);
    return terrain == Terra::DESTRUCTIBLE;
}

bool Map::destroyObstacle(Position pos) {
    if(isDestructible(pos)) {
        terrainMap[pos.y][pos.x] = Terra::EMPTY;
        return true;
    }
    return false;
}
void Map::draw(Gui& gui,int startRow) const {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            char ch = ' ';
            switch (terrainMap[y][x]) {
                case Terra::EMPTY: ch = ' '; break;
                case Terra::DESTRUCTIBLE: ch = '#'; break;
                case Terra::INDESTUCTIBLE: ch = 'X'; break;
            }
            if (ch != ' ') gui.paintat(static_cast<std::size_t>(y + startRow), static_cast<std::size_t>(x), ch);
        }
    }
}
