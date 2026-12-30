#include <iostream>
#include <vector>
#include <string>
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

struct TankSegment {
    int tankId;
    vector<int> cols;
};

struct TraceStep {
    vector<vector<int>> grid;
    int pruneRow;
    long long nodes;
    long long prunes;
    string text;
};

bool checkGravity(int tankId, const vector<bool>& tankStopped) {
    return !tankStopped[tankId];
}

vector<TankSegment> getRowSegments(AquariumBoard& board, int row) {
    vector<TankSegment> seg;
    for (int i = 0; i < board.getSize(); i++) {
        int tId = board.getCell(row, i).getTankNumber();
        bool found = false;
        for (TankSegment& s : seg) {
            if (s.tankId == tId) {
                found = true;
                s.cols.push_back(i);
                break;
            }
        }
        if (!found) {
            seg.push_back({tId, {i}});
        }
    }
    return seg;
}

//Same as subset sum problem
void findSubsets(const vector<TankSegment>& seg, int rowClue, int index, int currentSum,
                 vector<TankSegment>& currCombo, vector<vector<TankSegment>>& validCombos) {
    if (currentSum > rowClue) return;
    if (index == (int)seg.size()) {
        if (currentSum == rowClue) {
            validCombos.push_back(currCombo);
        }
        return;
    }

    //Include this particular branch
    currCombo.push_back(seg[index]);
    findSubsets(seg, rowClue, index + 1, currentSum + (int)seg[index].cols.size(), currCombo, validCombos);
    //Exclude this particular branch
    currCombo.pop_back();
    findSubsets(seg, rowClue, index + 1, currentSum, currCombo, validCombos);
}

vector<vector<TankSegment>> makeCombos(const vector<TankSegment>& seg, int rowClue) {
    vector<vector<TankSegment>> validCombos;
    vector<TankSegment> currCombo;  
    findSubsets(seg, rowClue, 0, 0, currCombo, validCombos);
    return validCombos;
}

bool checkCol(const AquariumBoard& board, int row, const vector<int>& colWater) {
    for (int i = 0; i < board.getSize(); i++) {
        if (colWater[i] > board.getColClue(i)) return false;
        if (row == 0 && colWater[i] != board.getColClue(i)) return false;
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

string formatTankList(const vector<TankSegment>& combo) {
    if (combo.empty()) return "None";
    string out = "";
    for (size_t i = 0; i < combo.size(); i++) {
        if (i > 0) out += ", ";
        out += "T" + to_string(combo[i].tankId);
    }
    return out;
}

bool fillWater(AquariumBoard& board, int row, vector<int>& colWater, vector<bool>& tankStopped,
               long long& nodes, long long& prunes, vector<TraceStep>& steps) {
    if (row < 0) return true;
    nodes++;

    vector<TankSegment> seg = getRowSegments(board, row);
    vector<vector<TankSegment>> combos = makeCombos(seg, board.getRowClue(row));

    if (combos.empty()) {
        prunes++;
        steps.push_back({
            snapshotGrid(board), row, nodes, prunes,
            "Row " + to_string(row + 1) + ": No segment combination sums to clue " +
            to_string(board.getRowClue(row)) + ". Backtracking!"
        });
        return false;
    }

    for (const vector<TankSegment>& combo : combos) {
        string labels = formatTankList(combo);

        // 1. Gravity check
        int blockedTank = -1;
        for (const TankSegment& s : combo) {
            if (!checkGravity(s.tankId, tankStopped)) {
                blockedTank = s.tankId;
                break;
            }
        }
        if (blockedTank != -1) {
            prunes++;
            steps.push_back({
                snapshotGrid(board), row, nodes, prunes,
                "Row " + to_string(row + 1) + ": Pruned [" + labels + "] — Tank T" +
                to_string(blockedTank) + " was left empty below (Gravity violation)."
            });
            continue;
        }

        // 2. Apply water
        for (const TankSegment& s : combo) {
            for (int c : s.cols) {
                board.getCell(row, c).setHasWater(true);
                colWater[c]++;
            }
        }

        // 3. Mark unselected tanks in this row as stopped for higher rows
        vector<int> newlyStopped;
        for (const TankSegment& s : seg) {
            bool inCombo = false;
            for (const TankSegment& chosen : combo) {
                if (chosen.tankId == s.tankId) {
                    inCombo = true;
                    break;
                }
            }
            if (!inCombo && !tankStopped[s.tankId]) {
                tankStopped[s.tankId] = true;
                newlyStopped.push_back(s.tankId);
            }
        }

        steps.push_back({
            snapshotGrid(board), -1, nodes, prunes,
            "Row " + to_string(row + 1) + ": Filled [" + labels + "] to match clue " +
            to_string(board.getRowClue(row)) + ". Checking columns..."
        });

        // 4. Column check & upward recursion
        if (checkCol(board, row, colWater)) {
            if (fillWater(board, row - 1, colWater, tankStopped, nodes, prunes, steps)) {
                return true;
            }
        } else {
            prunes++;
            steps.push_back({
                snapshotGrid(board), row, nodes, prunes,
                "Row " + to_string(row + 1) + ": Column clue mismatch after filling [" +
                labels + "]. Pruning & backtracking!"
            });
        }

        // 5. Backtrack
        for (const TankSegment& s : combo) {
            for (int c : s.cols) {
                board.getCell(row, c).setHasWater(false);
                colWater[c]--;
            }
        }
        for (int tId : newlyStopped) {
            tankStopped[tId] = false;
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
    int maxTankId = 0;
    for (int r = 0; r < size; r++) {
        for (int c = 0; c < size; c++) {
            cin >> tankGrid[r][c];
            maxTankId = max(maxTankId, tankGrid[r][c]);
        }
    }

    vector<int> rClues(size), cClues(size);
    for (int r = 0; r < size; r++) cin >> rClues[r];
    for (int c = 0; c < size; c++) cin >> cClues[c];

    AquariumBoard board(size);
    board.setTankLayout(tankGrid);
    board.setClues(rClues, cClues);

    vector<int> colWater(size, 0);
    vector<bool> tankStopped(maxTankId + 1, false);
    vector<TraceStep> steps;
    long long nodes = 0, prunes = 0;

    auto t0 = chrono::high_resolution_clock::now();
    bool solved = fillWater(board, size - 1, colWater, tankStopped, nodes, prunes, steps);
    auto t1 = chrono::high_resolution_clock::now();
    double timeMs = chrono::duration<double, milli>(t1 - t0).count();
    // cout << t0 << " " << t1;

    string finalMsg = solved
        ? "C++ (./bt1) Solved! Satisfied all clues & gravity in " + to_string(nodes) + " nodes."
        : "C++ (./bt1): No solution exists after " + to_string(nodes) + " nodes and " + to_string(prunes) + " prunes.";

    steps.push_back({snapshotGrid(board), solved ? -1 : 0, nodes, prunes, finalMsg});

    // Print JSON to stdout for server.py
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
