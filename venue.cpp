#include "venue.h"

// Helper function that prints out current task times for a tick
void Venue::printMap() {
    for (int i = rows-1; i >= 0; i--) {
        std::cout << "Floor " << i+1 << ":\t";
        for (int j = 0; j < cols; j++) {
            std::cout << v.at(i).at(j) << "\t";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

// Assign a seat with a task time
void Venue::setToOccupied(int row, int col, int time) {
    v.at(row).at(col) = time;
}

// Decrement task times by 1 per tick
void Venue::nextTick(double start, double end) {
    for (int i = start; i < end; i++) {
        if (v.at(i/cols).at(i%cols) > 0) {
            v.at(i/cols).at(i%cols) += -1;
        }
        else if (v.at(i/cols).at(i%cols) <= -1) {
            v.at(i/cols).at(i%cols) = 0;
        }
    }
}

// Check if seat is occupied
bool Venue::isOccupied(int row, int col) {
    if (v.at(row).at(col) != 0) {
        return true;
    }
    return false;
}