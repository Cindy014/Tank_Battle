#ifndef _GUI_H_
#define _GUI_H_

#include <ncurses.h>

class Gui {
    WINDOW* win;

public:
    Gui() : win(nullptr) {
        init();
    }

    ~Gui() {
        end();
    }

    void init();
    int get();

    void paintat(size_t row, size_t col, char ch,short colorPair = 0);
    void printMsg(int row, int col, const char* prompt);

    void clear();
    void redraw();

    bool hasEnoughSpace(int requiredRows, int requiredCols) const;

    void end();
};

#endif