#include "Gui.h"

void Gui::init() {
    win = initscr();
    if(has_colors()) {
        start_color();
        use_default_colors();
        init_pair(1, COLOR_RED, -1);
        init_pair(2, COLOR_GREEN, -1);
        init_pair(3, COLOR_YELLOW, -1);
        init_pair(4, COLOR_CYAN, -1);
    }
    if (!win) return;

    noecho();
    cbreak();

    keypad(win, true);
    nodelay(win, true);

    curs_set(0);
    flushinp();

    wrefresh(win);
}

int Gui::get() {
    return win ? wgetch(win) : ERR;
}

void Gui::paintat(size_t col, size_t row, char ch,short colorPair) {
    if (win) {
        mvwaddch(win, static_cast<int>(col),static_cast<int>(row),static_cast<chtype>(ch) | COLOR_PAIR(colorPair));
    }
}

void Gui::printMsg(int col, int row, const char* prompt) {
    if (win && prompt) {
        mvwprintw(win, col, row, "%s", prompt);
    }
}

void Gui::clear() {
    if (win) werase(win);
}

void Gui::redraw() {
    if (win) wrefresh(win);
}

bool Gui::hasEnoughSpace(int requiredRows, int requiredCols) const {
    if (!win) return false;

    int actualRows = 0;
    int actualCols = 0;

    getmaxyx(win, actualRows, actualCols);

    return actualRows >= requiredRows &&
           actualCols >= requiredCols;
}

void Gui::end() {
    if (win) {
        endwin();
        win = nullptr;
    }
}