#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <chrono>
#include <algorithm>

using namespace std;

class AquariumBoard {
public:
    class Cell {
    private:
        int tankNumber;
        bool hasWater;

    public:
        Cell(int tankNumber = 0, bool hasWater = false) {
            this->tankNumber = tankNumber;
            this->hasWater = hasWater;
        }
        int getTankNumber() const { return tankNumber; }
        void setTankNumber(int tankNum) { tankNumber = tankNum; }
        bool getHasWater() const { return hasWater; }
        void setHasWater(bool water) { hasWater = water; }
    };

private:
    int size;
    vector<vector<Cell>> matrix;
    vector<int> rowClues;
    vector<int> colClues;

public:
    AquariumBoard(int size) {
        this->size = size;
        matrix.resize(size, vector<Cell>(size));
        rowClues.resize(size, 0);
        colClues.resize(size, 0);
    }
    void setClues(const vector<int>& rClues, const vector<int>& cClues) {
        rowClues = rClues;
        colClues = cClues;
    }
    void setTankLayout(const vector<vector<int>>& tankGrid) {
        for (int r = 0; r < size; r++) {
            for (int c = 0; c < size; c++) {
                matrix[r][c].setTankNumber(tankGrid[r][c]);
            }
        }
    }
    int getSize() const { return size; }
    int getRowClue(int r) const { return rowClues[r]; }
    int getColClue(int c) const { return colClues[c]; }
    Cell& getCell(int r, int c) { return matrix[r][c]; }
};

struct Tank {
    int tankId;
    vector<vector<pair<int, int>>> rows;
};

struct TraceStep {
    vector<vector<int>> grid;
    int pruneRow;
    long long nodes;
    long long prunes;
    string text;
};

vector<Tank> getTanks(AquariumBoard& board) {
    int n = board.getSize();
    int maxTankId = 0;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            maxTankId = max(maxTankId, board.getCell(r, c).getTankNumber());
        }
    }

    vector<Tank> tanks;
    for (int id = 1; id <= maxTankId; id++) {
        Tank t;
        t.tankId = id;
        for (int r = n - 1; r >= 0; r--) {
            vector<pair<int, int>> cells;
            for (int c = 0; c < n; c++) {
                if (board.getCell(r, c).getTankNumber() == id) {
                    cells.push_back({r, c});
                }
            }
            if (!cells.empty()) {
                t.rows.push_back(cells);
            }
        }
        if (!t.rows.empty()) {
            tanks.push_back(t);
        }
    }
    return tanks;
}

bool checkClues(AquariumBoard& board, const vector<int>& rowWater, const vector<int>& colWater) {
    int n = board.getSize();
    for (int i = 0; i < n; i++) {
        if (rowWater[i] > board.getRowClue(i) || colWater[i] > board.getColClue(i)) {
            return false;
        }
    }
    return true;
}

vector<vector<int>> snapshotGrid(AquariumBoard& board) {
    int n = board.getSize();
    vector<vector<int>> snap(n, vector<int>(n, 0));
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            snap[r][c] = board.getCell(r, c).getHasWater() ? 1 : 0;
        }
    }
    return snap;
}

bool solveTank(AquariumBoard& board, vector<Tank>& tanks, int tankIndex,
               vector<int>& rowWater, vector<int>& colWater,
               long long& nodes, long long& prunes, vector<TraceStep>& steps) {
    nodes++;

    if (tankIndex == (int)tanks.size()) {
        int n = board.getSize();
        for (int i = 0; i < n; i++) {
            if (rowWater[i] != board.getRowClue(i) || colWater[i] != board.getColClue(i)) {
                prunes++;
                steps.push_back({
                    snapshotGrid(board), 0, nodes, prunes,
                    "All tanks assigned, but final row/column clues do not match. Backtracking!"
                });
                return false;
            }
        }
        return true;
    }

    Tank& currentTank = tanks[tankIndex];
    int height = (int)currentTank.rows.size();

    for (int level = 0; level <= height; level++) {
        for (int i = 0; i < level; i++) {
            for (auto cell : currentTank.rows[i]) {
                int r = cell.first;
                int c = cell.second;
                board.getCell(r, c).setHasWater(true);
                rowWater[r]++;
                colWater[c]++;
            }
        }

        steps.push_back({
            snapshotGrid(board), -1, nodes, prunes,
            "Tank T" + to_string(currentTank.tankId) + ": Testing water level " +
            to_string(level) + "/" + to_string(height) + "."
        });

        if (checkClues(board, rowWater, colWater)) {
            if (solveTank(board, tanks, tankIndex + 1, rowWater, colWater, nodes, prunes, steps)) {
                return true;
            }
        } else {
            prunes++;
            steps.push_back({
                snapshotGrid(board), 0, nodes, prunes,
                "Tank T" + to_string(currentTank.tankId) + " at level " + to_string(level) +
                " exceeded a row/column clue. Pruning & backtracking!"
            });
        }

        for (int i = 0; i < level; i++) {
            for (auto cell : currentTank.rows[i]) {
                int r = cell.first;
                int c = cell.second;
                board.getCell(r, c).setHasWater(false);
                rowWater[r]--;
                colWater[c]--;
            }
        }
    }

    return false;
}

void printJsonGrid(const vector<vector<int>>& g) {
    cout << "[";
    for (size_t r = 0; r < g.size(); r++) {
        if (r > 0) cout << ",";
        cout << "[";
        for (size_t c = 0; c < g[r].size(); c++) {
            if (c > 0) cout << ",";
            cout << (g[r][c] ? "true" : "false");
        }
        cout << "]";
    }
    cout << "]";
}

int main() {
    int size;
    if (!(cin >> size)) return 1;

    vector<vector<int>> tankGrid(size, vector<int>(size));
    for (int r = 0; r < size; r++) {
        for (int c = 0; c < size; c++) {
            cin >> tankGrid[r][c];
        }
    }

    vector<int> rClues(size), cClues(size);
    for (int r = 0; r < size; r++) cin >> rClues[r];
    for (int c = 0; c < size; c++) cin >> cClues[c];

    AquariumBoard board(size);
    board.setTankLayout(tankGrid);
    board.setClues(rClues, cClues);

    vector<Tank> tanks = getTanks(board);
    vector<int> rowWater(size, 0);
    vector<int> colWater(size, 0);
    vector<TraceStep> steps;
    long long nodes = 0, prunes = 0;

    auto t0 = chrono::high_resolution_clock::now();
    bool solved = solveTank(board, tanks, 0, rowWater, colWater, nodes, prunes, steps);
    auto t1 = chrono::high_resolution_clock::now();
    double timeMs = chrono::duration<double, milli>(t1 - t0).count();

    string finalMsg = solved
        ? "C++ (./bt2) Solved! Tank-by-tank search finished in " + to_string(nodes) + " nodes."
        : "C++ (./bt2): No solution exists after " + to_string(nodes) + " nodes and " + to_string(prunes) + " prunes.";

    steps.push_back({snapshotGrid(board), solved ? -1 : 0, nodes, prunes, finalMsg});

    cout << "{\"solved\":" << (solved ? "true" : "false")
         << ",\"nodes\":" << nodes
         << ",\"prunes\":" << prunes
         << ",\"timeMs\":" << timeMs
         << ",\"finalGrid\":";
    printJsonGrid(snapshotGrid(board));
    cout << ",\"steps\":[";
    for (size_t i = 0; i < steps.size(); i++) {
        if (i > 0) cout << ",";
        cout << "{\"grid\":";
        printJsonGrid(steps[i].grid);
        cout << ",\"pruneRow\":" << steps[i].pruneRow
             << ",\"nodes\":" << steps[i].nodes
             << ",\"prunes\":" << steps[i].prunes
             << ",\"text\":\"" << steps[i].text << "\"}";
    }
    cout << "]}\n";

    return 0;
}
