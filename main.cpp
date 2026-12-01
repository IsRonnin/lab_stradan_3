#include "Queue.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

constexpr int mazeSize = 10;

struct Cell {
    int row;
    int col;
};

bool operator==(Cell a, Cell b) {
    return a.row == b.row && a.col == b.col;
}

bool isOpen(const int maze[][mazeSize], Cell cell) {
    return cell.row >= 0 && cell.row < mazeSize && cell.col >= 0 && cell.col < mazeSize
        && maze[cell.row][cell.col] == 0;
}

bool isOnEdge(Cell cell) {
    return cell.row == 0 || cell.row == mazeSize - 1
        || cell.col == 0 || cell.col == mazeSize - 1;
}

vector<Cell> findPath(const int maze[][mazeSize], Cell start, Cell treasure) {
    bool visited[mazeSize][mazeSize]{};
    Cell previous[mazeSize][mazeSize]{};
    const Cell directions[] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    Queue<Cell> queue;
    queue.push(start);
    visited[start.row][start.col] = true;

    while (!queue.empty()) {
        Cell current = queue.pop();
        if (current == treasure) {
            break;
        }

        for (Cell direction : directions) {
            Cell next{current.row + direction.row, current.col + direction.col};
            if (isOpen(maze, next) && !visited[next.row][next.col]) {
                visited[next.row][next.col] = true;
                previous[next.row][next.col] = current;
                queue.push(next);
            }
        }
    }

    if (!visited[treasure.row][treasure.col]) {
        return {};
    }

    vector<Cell> path;
    Cell current = treasure;
    while (!(current == start)) {
        path.push_back(current);
        current = previous[current.row][current.col];
    }
    path.push_back(start);
    reverse(path.begin(), path.end());
    return path;
}

int main() {
    ifstream input("input.txt");
    int maze[mazeSize][mazeSize];
    for (auto& row : maze) {
        for (int& cell : row) {
            if (!(input >> cell) || (cell != 0 && cell != 1)) {
                cerr << "Could not read the maze from input.txt\n";
                return 1;
            }
        }
    }

    Cell start, treasure;
    if (!(input >> start.row >> start.col >> treasure.row >> treasure.col)
        || !isOpen(maze, start) || !isOnEdge(start) || !isOpen(maze, treasure)) {
        cerr << "Invalid start or treasure coordinates\n";
        return 1;
    }

    vector<Cell> path = findPath(maze, start, treasure);
    if (path.empty()) {
        cout << "No path to the treasure\n";
        return 0;
    }

    cout << "Shortest path length: " << path.size() - 1 << '\n';
    for (size_t i = 0; i < path.size(); ++i) {
        if (i > 0) {
            cout << " -> ";
        }
        cout << '(' << path[i].row << ", " << path[i].col << ')';
    }
    cout << '\n';
}
