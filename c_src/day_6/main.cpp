#include <algorithm>
#include <cstdlib>
#include <exception>
#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

constexpr int kCount = 10000;

using Graph = unordered_map<int, vector<int>>;

// Parses one line of the form "a-b,c,d" and links `a` with every number after
// the dash, in both directions.
void populateStringToArray(Graph &mainEntries, const string &str) {
    size_t dash = str.find('-');
    if (dash == string::npos) {
        return;
    }

    int firstInt = stoi(str.substr(0, dash));

    stringstream rest(str.substr(dash + 1));
    string token;

    while (getline(rest, token, ',')) {
        int targetInt = stoi(token);
        mainEntries[firstInt].push_back(targetInt);
        mainEntries[targetInt].push_back(firstInt);
    }
}

void populateArray(Graph &mainEntries, istream &input) {
    string line;
    while (getline(input, line)) {
        if (line.empty()) {
            continue;
        }

        if (line.back() == '\r') {
            line.pop_back();
        }

        populateStringToArray(mainEntries, line);
    }
}
// Corners are the entries that have exactly 2 neighbours.
// Pushes the index of each corner into `corners`.
void findCorners(const Graph &mainEntries, vector<int> &corners) {
    for (const auto &[index, neighbours] : mainEntries) {
        if (neighbours.size() == 2) {
            corners.push_back(index);
        }
    }
    // unordered_map has no defined iteration order, so sort for stable output
    sort(corners.begin(), corners.end());
}

// Fills `distanceMapped` (must be zeroed by the caller) with the shortest
// distance from the corner to every entry. The corner itself is -1.
// Returns the index of the farthest entry.
int findDistanceCorner(const Graph &mainEntries, int cornerIndex,
                       vector<int> &distanceMapped) {
    distanceMapped[cornerIndex] = -1;

    queue<pair<int, int>> que; // {index, distance}
    for (int next : mainEntries.at(cornerIndex)) {
        distanceMapped[next] = 1;
        que.push({next, 1});
    }

    while (!que.empty()) {
        auto [index, distance] = que.front();
        que.pop();

        for (int next : mainEntries.at(index)) {
            if (distanceMapped[next] != 0) { // visited, or the corner (-1)
                continue;
            }
            distanceMapped[next] = distance + 1;
            que.push({next, distance + 1});
        }
    }

    int maxIndex = -1;
    int maxDistance = -1;
    for (int c = 0; c < (int)distanceMapped.size(); c++) {
        if (distanceMapped[c] > maxDistance) {
            maxIndex = c;
            maxDistance = distanceMapped[c];
        }
    }

    return maxIndex;
}

// Half of the largest distance in `distanceMapped`.
int findMidDistance(const vector<int> &distanceMapped) {
    int maxDistance = 0;
    for (int d : distanceMapped) {
        if (d > maxDistance) {
            maxDistance = d;
        }
    }
    return maxDistance / 2;
}

// Midway points are the entries whose distance from the corner is exactly half
// the largest distance in `distanceMapped`. Pushes each one's index into
// `midPoints`.
void findMidPoints(const vector<int> &distanceMapped, vector<int> &midPoints) {
    int midDistance = findMidDistance(distanceMapped);

    for (int i = 0; i < (int)distanceMapped.size(); i++) {
        if (distanceMapped[i] == midDistance) {
            midPoints.push_back(i);
        }
    }
}

// Returns the point that appears in both `a` and `b`, or -1 if there isn't
// exactly one shared point.
int findCommonPoint(const vector<int> &a, const vector<int> &b) {
    int found = -1;
    int matches = 0;

    for (int x : a) {
        for (int y : b) {
            if (x == y) {
                found = x;
                matches++;
            }
        }
    }

    return matches == 1 ? found : -1;
}

// Assumes the initial 3 corner cells (`[0][0]`, `[0][1]`, `[1][0]`) are set,
// then walks row by row from `(0, 0)` and fills each point's 2x2 block
// `([row][col], [row][col+1], [row+1][col], [row+1][col+1])`.
void populateGraph(const Graph &mainEntries, vector<vector<int>> &graph) {
    for (int row = 0; row + 1 < (int)graph.size() && graph[row][0] != 0;
         row++) {
        for (int col = 0;
             col + 1 < (int)graph[row].size() && graph[row][col] != 0; col++) {
            int curr = graph[row][col];
            int up = (row > 0) ? graph[row - 1][col] : 0;
            int left = (col > 0) ? graph[row][col - 1] : 0;

            if (graph[row][col + 1] == 0 && graph[row + 1][col] != 0) {
                for (int next : mainEntries.at(curr)) {
                    if (next != up && next != left &&
                        next != graph[row + 1][col]) {
                        graph[row][col + 1] = next;
                        break;
                    }
                }
            }

            if (graph[row + 1][col] == 0 && graph[row][col + 1] != 0) {
                for (int next : mainEntries.at(curr)) {
                    if (next != up && next != left &&
                        next != graph[row][col + 1]) {
                        graph[row + 1][col] = next;
                        break;
                    }
                }
            }

            int right = graph[row][col + 1];
            int down = graph[row + 1][col];
            if (right != 0 && down != 0 && graph[row + 1][col + 1] == 0) {
                const vector<int> &rightNeighbours = mainEntries.at(right);
                for (int next : mainEntries.at(down)) {
                    if (next != curr &&
                        find(rightNeighbours.begin(), rightNeighbours.end(),
                             next) != rightNeighbours.end()) {
                        graph[row + 1][col + 1] = next;
                        break;
                    }
                }
            }
        }
    }
}

// The width is the number of filled (non-zero) cells from the start of row 0.
// Node numbers start at 1, so 0 means the cell is empty.
int findGraphWidth(const vector<vector<int>> &graph) {
    if (graph.empty()) {
        return 0;
    }

    int width = 0;
    while (width < (int)graph[0].size() && graph[0][width] != 0) {
        width++;
    }
    return width;
}

// Returns `(row, col)` of `targetId` in `graph`, or `{-1, -1}` if not found.
pair<int, int> findLightPosition(const vector<vector<int>> &graph,
                                 int targetId) {
    for (int row = 0; row < (int)graph.size() && graph[row][0] != 0; row++) {
        for (int col = 0; col < (int)graph[row].size() && graph[row][col] != 0;
             col++) {
            if (graph[row][col] == targetId) {
                return {row, col};
            }
        }
    }
    return {-1, -1};
}

int main() {
    ifstream input("input.txt");
    if (!input) {
        cerr << "could not open input file" << endl;
        return EXIT_FAILURE;
    }

    Graph mainEntries;
    populateArray(mainEntries, input);

    vector<int> cornerIndexs;
    findCorners(mainEntries, cornerIndexs);

    for (int cornerIndex : cornerIndexs) {
        // cout << "cornerIndex:" << cornerIndex << "\n";
        for (int initialPoint : mainEntries[cornerIndex]) {
            vector<vector<int>> currentGraph(kCount, vector<int>(kCount));
            currentGraph[0][0] = cornerIndex;
            currentGraph[0][1] = initialPoint;
            currentGraph[1][0] = *(find_if(
                mainEntries[cornerIndex].begin(),
                mainEntries[cornerIndex].end(),
                [initialPoint](int point) { return point != initialPoint; }));

            populateGraph(mainEntries, currentGraph);

            int width = findGraphWidth(currentGraph);

            cout << "width:" << width << "\n";
            cout << "center point:" << currentGraph[width / 2][width / 2]
                 << "\n";

            // The light with ID 1 goes at coordinates 47,30.
            // The light with ID 2 goes at coordinates 29,59.
            // The light with ID 3 goes at coordinates 56,35.
            auto [r1, c1] = findLightPosition(currentGraph, 1);
            auto [r2, c2] = findLightPosition(currentGraph, 2);
            auto [r3, c3] = findLightPosition(currentGraph, 3);

            if (r1 == -1 || r2 == -1 || r3 == -1) {
                continue;
            }

            int originX = 47 - c1;
            int originY = 30 - r1;

            if (originX + c2 == 29 && originY + r2 == 59 &&
                originX + c3 == 56 && originY + r3 == 35) {

                auto [r2026, c2026] = findLightPosition(currentGraph, 2026);
                cout << "matched corner:" << cornerIndex
                     << " initialPoint:" << initialPoint << " origin:("
                     << originX << "," << originY << ")\n";

                cout << "light 2026:" << (originX + c2026) << ","
                     << (originY + r2026) << "\n";
            }
        }
    }

    // if (corners.empty()) {
    //     cerr << "no corners found" << endl;
    //     return EXIT_FAILURE;
    // }

    // cout << "base_corner:" << corners[0] << "\n";

    // vector<int> distanceMapped(kCount, 0);
    // int cornerIndex =
    //     findDistanceCorner(mainEntries, corners[0], distanceMapped);

    // cout << "far_corner:" << cornerIndex << "\n";

    // vector<int> midPoints;
    // findMidPoints(distanceMapped, midPoints);

    // // The far corner has the same midway line as the base corner, so use one
    // // of the two remaining corners to get a line that crosses it.
    // int sideCorner = -1;
    // for (int corner : corners) {
    //     if (corner != corners[0] && corner != cornerIndex) {
    //         sideCorner = corner;
    //         break;
    //     }
    // }
    // if (sideCorner == -1) {
    //     cerr << "no side corner found" << endl;
    //     return EXIT_FAILURE;
    // }

    // fill(distanceMapped.begin(), distanceMapped.end(), 0);
    // findDistanceCorner(mainEntries, sideCorner, distanceMapped);

    // vector<int> secondMidPoints;
    // findMidPoints(distanceMapped, secondMidPoints);

    // int centre = findCommonPoint(midPoints, secondMidPoints);
    // cout << "maybe_centre:" << centre << "\n";
}
