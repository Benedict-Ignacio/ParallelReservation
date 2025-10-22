#ifndef VENUE_H
#define VENUE_H

#include <iostream>
#include <vector>

class Venue {
    public:
        Venue() {
            rows = 3;
            cols = 20;
            for (int i = 0; i < rows; i++) {
                v.push_back(std::vector<int>(cols, 0));
            }
        }
        Venue(int rows, int cols) : rows(rows), cols(cols) {
            for (int i = 0; i < rows; i++) {
                v.push_back(std::vector<int>(cols, 0));
            }
        }
        void setToOccupied(int row, int col, int time);
        void nextTick(double start, double end);
        void printMap();
        int getNumRows() {return rows;}
        int getNumCols() {return cols;}
        bool isOccupied(int row, int col);
    private:
        int rows;
        int cols;
        std::vector<std::vector<int>> v;
};

#endif