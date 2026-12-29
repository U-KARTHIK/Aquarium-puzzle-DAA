#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <algorithm>
#include <chrono>

using namespace std;

int R, C, T;
vector<vector<int>> tank;
vector<int> rowTarget, colTarget;
vector<int> rowCount, colCount;
vector<int> cutLevel, solution;
vector<int> uniqueTanks;
bool found = false;

struct TraceStep {
    vector<vector<int>> grid;
    int pruneRow;
    long long nodes;
    long long prunes;
    string text;
};

vector<vector<int>> buildGridFromCuts(const vector<int>& cuts) {
    vector<vector<int>> g(R, vector<int>(C, 0));
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (i >= cuts[tank[i][j]]) {
                g[i][j] = 1;
            }
        }
    }
    return g;
}

bool promising(int depth) {
    for (int i = 0; i < R; i++) {
        int maximum = rowCount[i];
        for (int t = depth; t < T; t++) {
            for (int j = 0; j < C; j++) {
                if (tank[i][j] == t) maximum++;
            }
        }
        if (rowTarget[i] < rowCount[i] || rowTarget[i] > maximum)
            return false;
    }

    for (int j = 0; j < C; j++) {
        int maximum = colCount[j];
        for (int t = depth; t < T; t++) {
            for (int i = 0; i < R; i++) {
                if (tank[i][j] == t) maximum++;
            }
        }
        if (colTarget[j] < colCount[j] || colTarget[j] > maximum)
            return false;
    }

    return true;
}

void solve(int depth, long long& nodes, long long& prunes, vector<TraceStep>& steps) {
    if (found) return;
    nodes++;

    if (depth == T) {
        for (int i = 0; i < R; i++) {
            if (rowCount[i] != rowTarget[i]) return;
        }
        for (int j = 0; j < C; j++) {
            if (colCount[j] != colTarget[j]) return;
        }
        for (int t = 0; t < T; t++) solution[t] = cutLevel[t];
        found = true;
        return;
    }

    for (int cut = 0; cut <= R; cut++) {
        cutLevel[depth] = cut;

        for (int i = 0; i < R; i++) {
            for (int j = 0; j < C; j++) {
                if (tank[i][j] == depth && i >= cut) {
                    rowCount[i]++;
                    colCount[j]++;
                }
            }
        }

        steps.push_back({
            buildGridFromCuts(cutLevel), -1, nodes, prunes,
            "Tank T" + to_string(uniqueTanks[depth]) + ": Testing cutoff row " +
            to_string(cut) + "/" + to_string(R) + "."
        });

        if (promising(depth + 1)) {
            solve(depth + 1, nodes, prunes, steps);
        } else {
            prunes++;
            steps.push_back({
                buildGridFromCuts(cutLevel), 0, nodes, prunes,
                "Tank T" + to_string(uniqueTanks[depth]) + " cutoff " + to_string(cut) +
                " failed [min, max] reachability bound. Pruned!"
            });
        }

        if (found) return;

        for (int i = 0; i < R; i++) {
            for (int j = 0; j < C; j++) {
                if (tank[i][j] == depth && i >= cut) {
                    rowCount[i]--;
                    colCount[j]--;
                }
            }
        }
        cutLevel[depth] = R;
    }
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
    R = size;
    C = size;

    vector<vector<int>> rawTank(R, vector<int>(C));
    set<int> idSet;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            cin >> rawTank[i][j];
            idSet.insert(rawTank[i][j]);
        }
    }

    uniqueTanks.assign(idSet.begin(), idSet.end());
    T = (int)uniqueTanks.size();
    tank.assign(R, vector<int>(C, 0));
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            tank[i][j] = (int)(lower_bound(uniqueTanks.begin(), uniqueTanks.end(), rawTank[i][j]) - uniqueTanks.begin());
        }
    }

    rowTarget.resize(R);
    colTarget.resize(C);
    for (int i = 0; i < R; i++) cin >> rowTarget[i];
    for (int j = 0; j < C; j++) cin >> colTarget[j];

    rowCount.assign(R, 0);
    colCount.assign(C, 0);
    cutLevel.assign(T, R);
    solution.assign(T, R);
    found = false;

    vector<TraceStep> steps;
    long long nodes = 0, prunes = 0;

    auto t0 = chrono::high_resolution_clock::now();
    solve(0, nodes, prunes, steps);
    auto t1 = chrono::high_resolution_clock::now();
    double timeMs = chrono::duration<double, milli>(t1 - t0).count();

    vector<vector<int>> finalGrid = found ? buildGridFromCuts(solution) : vector<vector<int>>(R, vector<int>(C, 0));
    string finalMsg = found
        ? "C++ (./bb2) Solved! Depth-First B&B finished in " + to_string(nodes) + " nodes (" + to_string(prunes) + " pruned)."
        : "C++ (./bb2): No solution exists after " + to_string(nodes) + " nodes (" + to_string(prunes) + " pruned).";

    steps.push_back({finalGrid, found ? -1 : 0, nodes, prunes, finalMsg});

    cout << "{\"solved\":" << (found ? "true" : "false")
         << ",\"nodes\":" << nodes
         << ",\"prunes\":" << prunes
         << ",\"timeMs\":" << timeMs
         << ",\"finalGrid\":";
    printJsonGrid(finalGrid);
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
