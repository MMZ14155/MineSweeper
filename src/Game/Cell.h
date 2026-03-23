#pragma once

enum class CellState {
    EMPTY,
    MINE
};

struct Cell {
    CellState state;
    int number;
    bool isRevealed;
    bool isPlayerMarked;
    bool isHintMarked;
    
    Cell() : state(CellState::EMPTY), number(0), isRevealed(false), isPlayerMarked(false), isHintMarked(false) {}
};