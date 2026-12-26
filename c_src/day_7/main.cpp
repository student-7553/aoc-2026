#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
// #include <optional>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <variant>
#include <vector>

using namespace std;

enum EntryType { Direct, Between, Relative };

struct EntryBetween {
    string point1;
    string point2;
    string betweenPoint;
};

struct EntryRelative {
    string point;
    string fromPoint;
    int fromXposition;
    int fromYposition;
};

struct Entry {
    int xPosition = 0;
    int yPosition = 0;
    bool isLocationFound = false;

    vector<variant<EntryBetween, EntryRelative>> connections =
        vector<variant<EntryBetween, EntryRelative>>();
};

// Helper to determine which variant type is stored in a connection.
// It prints a simple identifier for debugging purposes.
// void printConnectionType(const variant<EntryBetween, EntryRelative> &conn) {
//     if (holds_alternative<EntryBetween>(conn)) {
//         cout << "EntryBetween" << endl;
//     } else if (holds_alternative<EntryRelative>(conn)) {
//         cout << "EntryRelative" << endl;
//     } else {
//         cout << "Unknown variant type" << endl;
//     }
// }

struct Dummy1 {
    int id;
};

struct Dummy2 {
    string name;
};

// Parses a single input line and updates the map with the corresponding Entry.
void parseLine(const string &line, unordered_map<string, Entry> &pointMapped) {

    size_t pos = line.find(' ');
    string stringPoint = line.substr(0, pos);

    Entry &newEntry = pointMapped[stringPoint];

    // check if line contains "at"
    bool hasAt = line.find("at") != string::npos;
    if (hasAt) {
        size_t lastColon = line.find_last_of(',');
        string numberString = line.substr(lastColon + 1);

        size_t lastSpace = line.find_last_of(' ', lastColon);

        string secondNumberString =
            line.substr(lastSpace + 1, lastColon - lastSpace - 1);

        // Convert the extracted number strings to integers
        int firstNumber = stoi(secondNumberString);
        int secondNumber = stoi(numberString);

        newEntry.isLocationFound = true;

        newEntry.xPosition = firstNumber;
        newEntry.yPosition = secondNumber;
        return;
    }

    bool hasFrom = line.find("from") != string::npos;
    if (hasFrom) {
        size_t lastSpace = line.find_last_of(' ');
        string fromEntry = line.substr(lastSpace + 1);

        size_t firstColon = line.find_first_of(',');
        string firstNumberString = line.substr(pos + 4, firstColon - (pos + 4));
        int firstNumber = stoi(firstNumberString);

        size_t endOfNumberIndex = line.find_first_of(' ', firstColon);
        string secondNumberString =
            line.substr(firstColon + 1, endOfNumberIndex - firstColon - 1);
        int secondNumber = stoi(secondNumberString);

        EntryRelative relative;
        relative.fromXposition = firstNumber;
        relative.fromYposition = secondNumber;
        relative.fromPoint = fromEntry;

        relative.point = stringPoint;

        newEntry.connections.push_back(relative);

        // Also add a reverse relative entry to the fromEntry point
        Entry &fromEntryEntry = pointMapped[fromEntry];

        EntryRelative reverseRelative;
        reverseRelative.point = fromEntry;
        reverseRelative.fromPoint = stringPoint;
        reverseRelative.fromXposition = -firstNumber;
        reverseRelative.fromYposition = -secondNumber;
        fromEntryEntry.connections.push_back(reverseRelative);
        return;
    }

    size_t lastEmptySpace = line.find_last_of(' ');
    string firstNumberString = line.substr(lastEmptySpace + 1);

    size_t startingPoint = line.find_last_of(' ', lastEmptySpace - 5);

    string secondNumberString = line.substr(
        startingPoint + 1, (lastEmptySpace - 4) - (startingPoint + 1));

    EntryBetween between;
    between.betweenPoint = stringPoint;
    between.point1 = firstNumberString;
    between.point2 = secondNumberString;

    newEntry.connections.push_back(between);

    // Only add connections if the target entries exist in the map
    Entry &firstEntry = pointMapped[firstNumberString];
    firstEntry.connections.push_back(between);

    // auto it2 = pointMapped.find(secondNumberString);
    // if (it2 == pointMapped.end()) {
    //     Entry newEntry;
    //     newEntry.xPosition = 0;
    //     newEntry.yPosition = 0;
    //     newEntry.isLocationFound = false;
    //     pointMapped[secondNumberString] = newEntry;
    //     it2 = pointMapped.find(secondNumberString);
    // }
    // it2->second.connections.push_back(between);

    // Entry &fromEntryEntry = pointMapped[firstNumberString];
    // fromEntryEntry.connections.push_back(between);
    Entry &secondEntry = pointMapped[secondNumberString];
    secondEntry.connections.push_back(between);

    // pointMapped[stringPoint] = newEntry;
}

pair<bool, pair<int, int>>
getPosition(string point, unordered_map<string, Entry> &pointMapped,
            unordered_set<string> &visited) {

    Entry &targetEntry = pointMapped[point];

    if (targetEntry.isLocationFound) {
        return {true, {targetEntry.xPosition, targetEntry.yPosition}};
    }

    if (visited.count(point)) {
        return {false, {0, 0}};
    }

    visited.insert(point);

    for (const variant<EntryBetween, EntryRelative> &singleConnection :
         targetEntry.connections) {
        if (holds_alternative<EntryRelative>(singleConnection)) {
            const EntryRelative &rel = get<EntryRelative>(singleConnection);
            auto [found, pos] =
                getPosition(rel.fromPoint, pointMapped, visited);

            if (!found) {
                // throw std::runtime_error("This should never be called");
                continue;
            }
            int fx = pos.first;
            int fy = pos.second;
            targetEntry.xPosition = fx + rel.fromXposition;
            targetEntry.yPosition = fy + rel.fromYposition;
            targetEntry.isLocationFound = true;

            return {true, {targetEntry.xPosition, targetEntry.yPosition}};
        } else if (holds_alternative<EntryBetween>(singleConnection)) {
            const EntryBetween &b = get<EntryBetween>(singleConnection);
            if (point == b.betweenPoint) {
                auto [found1, pos1] =
                    getPosition(b.point1, pointMapped, visited);
                if (!found1) {
                    continue;
                }
                int x1 = pos1.first;
                int y1 = pos1.second;
                auto [found2, pos2] =
                    getPosition(b.point2, pointMapped, visited);
                if (!found2) {
                    continue;
                }
                int x2 = pos2.first;
                int y2 = pos2.second;
                targetEntry.xPosition = (x1 + x2) / 2;
                targetEntry.yPosition = (y1 + y2) / 2;
            } else if (point == b.point1) {
                auto [found2, pos2] =
                    getPosition(b.point2, pointMapped, visited);
                if (!found2) {
                    continue;
                }
                int x2 = pos2.first;
                int y2 = pos2.second;
                auto [foundB, posB] =
                    getPosition(b.betweenPoint, pointMapped, visited);
                if (!foundB) {
                    continue;
                }
                int bx = posB.first;
                int by = posB.second;
                targetEntry.xPosition = 2 * bx - x2;
                targetEntry.yPosition = 2 * by - y2;
            } else if (point == b.point2) {
                auto [found1, pos1] =
                    getPosition(b.point1, pointMapped, visited);
                if (!found1) {
                    continue;
                }
                int x1 = pos1.first;
                int y1 = pos1.second;
                auto [foundB, posB] =
                    getPosition(b.betweenPoint, pointMapped, visited);
                if (!foundB) {
                    continue;
                }
                int bx = posB.first;
                int by = posB.second;
                targetEntry.xPosition = 2 * bx - x1;
                targetEntry.yPosition = 2 * by - y1;
            } else {
                // Fallback: treat as between point calculation (midpoint of
                // point1 and point2)
                auto [found1, pos1] =
                    getPosition(b.point1, pointMapped, visited);
                if (!found1) {
                    continue;
                }
                int x1 = pos1.first;
                int y1 = pos1.second;
                auto [found2, pos2] =
                    getPosition(b.point2, pointMapped, visited);
                if (!found2) {
                    continue;
                }
                int x2 = pos2.first;
                int y2 = pos2.second;
                targetEntry.xPosition = (x1 + x2) / 2;
                targetEntry.yPosition = (y1 + y2) / 2;
            }
            targetEntry.isLocationFound = true;
            return {true, {targetEntry.xPosition, targetEntry.yPosition}};
        }
    }

    visited.erase(point);
    return {false, {0, 0}};
}

struct Equation {
    map<string, double> terms;
    double x = 0;
    double y = 0;

    void add(const string &name, double coefficient) {
        terms[name] += coefficient;
        if (abs(terms[name]) < 1e-9)
            terms.erase(name);
    }
};

// target = target - factor * source
void eliminate(Equation &target, const Equation &source, double factor) {
    for (const auto &[name, coefficient] : source.terms) {
        target.add(name, -factor * coefficient);
    }
    target.x -= factor * source.x;
    target.y -= factor * source.y;
}

// Solves all location instructions together using Gaussian elimination.
void solveAll(unordered_map<string, Entry> &points) {
    vector<Equation> equations;

    for (const auto &[name, entry] : points) {
        if (entry.isLocationFound) {
            equations.push_back({{{name, 1}},
                                 double(entry.xPosition),
                                 double(entry.yPosition)});
        }
        for (const auto &connection : entry.connections) {
            Equation eq;
            if (const auto *r = get_if<EntryRelative>(&connection)) {
                // r->point - r->fromPoint = offset
                eq.add(r->point, 1);
                eq.add(r->fromPoint, -1);
                eq.x = r->fromXposition;
                eq.y = r->fromYposition;
            } else {
                const auto &b = get<EntryBetween>(connection);
                // 2 * middle - point1 - point2 = 0
                eq.add(b.betweenPoint, 2);
                eq.add(b.point1, -1);
                eq.add(b.point2, -1);
            }
            equations.push_back(eq);
        }
    }

    // Start with the shortest equations to keep the system sparse.
    vector<bool> used(equations.size(), false);
    map<string, size_t> pivots;

    while (true) {
        int best = -1;
        for (size_t i = 0; i < equations.size(); ++i) {
            if (!used[i] && !equations[i].terms.empty() &&
                (best == -1 ||
                 equations[i].terms.size() < equations[best].terms.size())) {
                best = i;
                if (equations[i].terms.size() == 1)
                    break;
            }
        }
        if (best == -1)
            break;

        Equation pivot = equations[best];
        auto [name, coefficient] = *pivot.terms.begin();
        for (auto &[n, c] : pivot.terms)
            c /= coefficient;
        pivot.x /= coefficient;
        pivot.y /= coefficient;

        used[best] = true;
        pivots[name] = best;
        equations[best] = pivot;

        for (size_t i = 0; i < equations.size(); ++i) {
            if (i == size_t(best))
                continue;
            auto it = equations[i].terms.find(name);
            if (it != equations[i].terms.end()) {
                eliminate(equations[i], pivot, it->second);
            }
        }
    }

    for (const auto &eq : equations) {
        if (eq.terms.empty() && (abs(eq.x) > 1e-6 || abs(eq.y) > 1e-6)) {
            throw runtime_error("contradictory location instructions");
        }
    }

    for (const auto &[name, i] : pivots) {
        const auto &eq = equations[i];
        if (eq.terms.size() == 1) {
            points[name].xPosition = lround(eq.x);
            points[name].yPosition = lround(eq.y);
            points[name].isLocationFound = true;
        }
    }
}

int main() {
    ifstream input("input.txt");
    if (!input) {
        cerr << "could not open input file" << endl;
        return EXIT_FAILURE;
    }

    unordered_map<string, Entry> pointMapped;

    string line;
    while (getline(input, line)) {
        if (!line.empty()) {
            parseLine(line, pointMapped);
        }
    }

    solveAll(pointMapped);

    for (const string name : {"SHOVEL", "X"}) {
        auto it = pointMapped.find(name);
        if (it != pointMapped.end() && it->second.isLocationFound) {
            cout << name << ": " << it->second.xPosition << ","
                 << it->second.yPosition << endl;
        } else {
            cout << name << ": not found" << endl;
        }
    }

    return 0;
}
