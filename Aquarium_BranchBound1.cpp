#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cmath>
#include <string>
#include <chrono>
#include <set>

using namespace std;

int R, C, T;
vector<vector<int>> tank;
vector<int> rowTarget, colTarget;
vector<int> uniqueTanks;

typedef pair<int, vector<int>> Node;

struct TraceStep {
    vector<vector<int>> grid;
    int pruneRow;
    long long nodes;
    long long prunes;
    string text;
};

//Branching → Priority Calculation → Bounding → Priority Queue → Goal Check

int priority(const vector<int>& s) {
    int score = 0;
    for (int i = 0; i < R; i++)
        score += abs(rowTarget[i] - s[1 + i]);
    for (int j = 0; j < C; j++)
        score += abs(colTarget[j] - s[1 + R + j]);
    return score;
}

bool promising(const vector<int>& s) {
    int index = s[0];

    // Check rows
    for (int i = 0; i < R; i++) {
        int minimum = s[1 + i];
        int maximum = s[1 + i];

        for (int t = index; t < T; t++) {
            int mn = R * C;
            int mx = 0;

            for (int cut = 0; cut <= R; cut++) {
                int count = 0;
                for (int r = 0; r < R; r++) {
                    for (int c = 0; c < C; c++) {
                        if (tank[r][c] == t && r >= cut && r == i)
                            count++;
                    }
                }
                mn = min(mn, count);
                mx = max(mx, count);
            }
            minimum += mn;
            maximum += mx;
        }
        if (rowTarget[i] < minimum || rowTarget[i] > maximum)
            return false;
    }

    // Check columns
    for (int j = 0; j < C; j++) {
        int minimum = s[1 + R + j];
        int maximum = s[1 + R + j];

        for (int t = index; t < T; t++) {
            int mn = R * C;
            int mx = 0;

            for (int cut = 0; cut <= R; cut++) {
                int count = 0;
                for (int r = 0; r < R; r++) {
                    for (int c = 0; c < C; c++) {
                        if (tank[r][c] == t && r >= cut && c == j)
                            count++;
                    }
                }
                mn = min(mn, count);
                mx = max(mx, count);
            }
            minimum += mn;
            maximum += mx;
        }
        if (colTarget[j] < minimum || colTarget[j] > maximum)
            return false;
    }

    return true;
}

vector<vector<int>> buildGridFromState(const vector<int>& state) {
    vector<vector<int>> g(R, vector<int>(C, 0));
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            int cut = state[1 + R + C + tank[i][j]];
            if (i >= cut) g[i][j] = 1;
        }
    }
    return g;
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

    // Normalize tank IDs to 0..T-1 for teammate's indexing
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

    priority_queue<Node, vector<Node>, greater<Node>> pq;
    vector<int> start(1 + R + C + T, 0);
    // Default cutoffs to R (empty) before each tank is assigned
    for (int t = 0; t < T; t++) start[1 + R + C + t] = R;

    vector<TraceStep> steps;
    long long nodes = 0, prunes = 0;
    bool solved = false;
    vector<vector<int>> finalGrid(R, vector<int>(C, 0));

    auto t0 = chrono::high_resolution_clock::now();
    pq.push({priority(start), start});

    while (!pq.empty()) {
        int curScore = pq.top().first;
        vector<int> current = pq.top().second;
        pq.pop();
        nodes++;

        int index = current[0];
        vector<vector<int>> curGrid = buildGridFromState(current);
        steps.push_back({
            curGrid, -1, nodes, prunes,
            "Popped best state from PQ (Tank " + to_string(index) + "/" + to_string(T) +
            ", Lower Bound P(S) = " + to_string(curScore) + ")."
        });

        if (index == T) {
            bool valid = true;
            for (int i = 0; i < R; i++) {
                if (current[1 + i] != rowTarget[i]) valid = false;
            }
            for (int j = 0; j < C; j++) {
                if (current[1 + R + j] != colTarget[j]) valid = false;
            }
            if (valid) {
                solved = true;
                finalGrid = curGrid;
                break;
            }
            continue;
        }

        for (int cut = 0; cut <= R; cut++) {
            vector<int> child = current;
            child[0] = index + 1;
            child[1 + R + C + index] = cut;

            for (int i = 0; i < R; i++) {
                for (int j = 0; j < C; j++) {
                    if (tank[i][j] == index && i >= cut) {
                        child[1 + i]++;
                        child[1 + R + j]++;
                    }
                }
            }

            if (promising(child)) {
                pq.push({priority(child), child});
            } else {
                prunes++;
            }
        }
    }

    auto t1 = chrono::high_resolution_clock::now();
    double timeMs = chrono::duration<double, milli>(t1 - t0).count();

    string finalMsg = solved
        ? "C++ (./bb1) Solved! Reached P(S) = 0 in " + to_string(nodes) + " popped states (" + to_string(prunes) + " pruned)."
        : "C++ (./bb1): PQ exhausted without solution (" + to_string(nodes) + " states, " + to_string(prunes) + " pruned).";

    steps.push_back({finalGrid, solved ? -1 : 0, nodes, prunes, finalMsg});

    cout << "{\"solved\":" << (solved ? "true" : "false")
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
