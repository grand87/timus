#include <algorithm>
#include <cstdint>
#include <iostream>
#include <unordered_set>
#include <vector>

using namespace std;

struct BlackPoint {
    int week = 0;
    int day = 0;

    BlackPoint(int w, int d) {
        week = w;
        day = d;
    }
};

bool operator==(const BlackPoint& a, const BlackPoint& b) {
    return a.day == b.day && a.week == b.week;
}

struct BlackPointHash {
    std::size_t operator()(const BlackPoint& x) const {
        return std::hash<int>()(x.day) ^ std::hash<int>()(x.week);
    }
};

using PointsSet = unordered_set<BlackPoint, BlackPointHash>;

bool isWhite(int day, int week, const PointsSet& blackPoints, int width, int height) {
    if (day < 0 || day >= width) {
        return false;
    }
    if (week < 0 || week >= height) {
        return false;
    }

    BlackPoint target{week, day};
    return blackPoints.find(target) == blackPoints.end();
}

using BlackPointArray = vector<BlackPoint>;

vector<int> scanHorisontaly(BlackPointArray& blackPoints, int width, int height, PointsSet& singleWhiteCells) {
    vector<int> cutsInRows(height, width > 1 || height == 1 ? 1 : 0);
    // sort points by weekNumber and then by DayNumber
    sort(blackPoints.begin(), blackPoints.end(), [](const BlackPoint& a, const BlackPoint& b) {
        if (a.week < b.week) {
            return true;
        } else if (a.week == b.week) {
            return a.day < b.day;
        }
        return false;
    });

    int lastRowIndex = -1;
    int lastSegmentEnd = -1;
    for (auto cell : blackPoints) {
        // count how many separate cuts in the row
        if (cell.week != lastRowIndex) {
            // finalizing previous row
            if (lastRowIndex > -1 && lastSegmentEnd > -1) {
                int diff = width - lastSegmentEnd - 1;
                if (diff == 1 && height != 1) {
                    singleWhiteCells.insert({lastRowIndex, lastSegmentEnd + 1});
                } else if (diff > 1 || (diff == 1 && height == 1)) {
                    // Note: length must be > 1 - if it is 1 - it will be accounted as a column
                    cutsInRows[lastRowIndex]++;
                }
            }

            // entering new row
            lastRowIndex = cell.week;
            lastSegmentEnd = cell.day;
            cutsInRows[lastRowIndex] = 0;

            if (lastSegmentEnd == 1 && height != 1) {
                singleWhiteCells.insert({lastRowIndex, lastSegmentEnd - 1});
            } else if (lastSegmentEnd > 1 || (lastSegmentEnd == 1 && height == 1)) {
                cutsInRows[lastRowIndex]++;
            }
            continue;
        } else {
            int diff = cell.day - lastSegmentEnd - 1;
            if (diff == 1 && height != 1) {
                singleWhiteCells.insert({lastRowIndex, lastSegmentEnd - 1});
            } else if (diff > 1 || (diff == 1 && height == 1)) {
                // Note: length must be > 1 - if it is 1 - it will be accounted as a column
                cutsInRows[lastRowIndex]++;
            }                
        }
        lastSegmentEnd = cell.day;
    }
    // finalizing previous row
    if (lastRowIndex > -1) {
        int diff = width - lastSegmentEnd - 1;
        if (diff == 1 && height != 1) {
            singleWhiteCells.insert({lastRowIndex, lastSegmentEnd + 1});
        } else if (diff > 1 || (diff == 1 && height == 1)) {
            // Note: length must be > 1 - if it is 1 - it will be accounted as a column
            cutsInRows[lastRowIndex]++;
        }
    }

    return cutsInRows;
}

vector<int> scanVertically(BlackPointArray& blackPoints, int width, int height, const PointsSet& blackPointsSet,
                           const PointsSet& singleWhiteCells) {
    vector<int> cutsInColumns(width, height > 1 ? 1 : 0);

        // sort points by DayNumber and then by weekNumber
    sort(blackPoints.begin(), blackPoints.end(), [](const BlackPoint& a, const BlackPoint& b) {
        if (a.day < b.day) {
            return true;
        } else if (a.day == b.day) {
            return a.week < b.week;
        }
        return false;
    });

    // FIXME: during vertical scan do not count spans with height = 1
    // if they are part of horizontal spans with width > 1
    // test case 17

    int lastColIndex = -1;
    int lastSegmentEnd = -1;

    for (auto cell : blackPoints) {
        // count how many separate cuts in the column
        if (cell.day != lastColIndex) {
            // finalizing previous column
            if (lastColIndex > -1 && lastSegmentEnd > -1 && lastSegmentEnd + 1 < height) {
                if (lastSegmentEnd + 2 == height) {
                    if (singleWhiteCells.find({lastSegmentEnd + 1, lastColIndex}) != singleWhiteCells.end()) {
                        cutsInColumns[lastColIndex]++;
                    }
                    //// last segment has height == 1
                    //// check its adjacent cells
                    //if (!isWhite(lastColIndex - 1, lastSegmentEnd + 1, blackPointsSet, width, height) &&
                    //    !isWhite(lastColIndex + 1, lastSegmentEnd + 1, blackPointsSet, width, height)) {
                    //    // if there some white space trailing/unaccounted for
                    //    cutsInColumns[lastColIndex]++;
                    //}
                } else {
                    // if there some white space trailing/unaccounted for
                    cutsInColumns[lastColIndex]++;
                }
            }

            // entering new column/starting with resetting counters
            lastColIndex = cell.day;
            lastSegmentEnd = cell.week;
            cutsInColumns[lastColIndex] = 0;

            int diff = lastSegmentEnd;
            // if last segment has height == 1 and adjacent cells are black
            if (diff > 1 ||
                (diff == 1 && !isWhite(lastColIndex - 1, lastSegmentEnd - 1, blackPointsSet, width, height) &&
                 !isWhite(lastColIndex + 1, lastSegmentEnd - 1, blackPointsSet, width, height))) {
                cutsInColumns[lastColIndex]++;
            }
            continue;
        } else {
            int diff = cell.week - lastSegmentEnd - 1;
            // if last segment has height == 1 and adjacent cells are black
            if (diff > 1 ||
                (diff == 1 && !isWhite(lastColIndex - 1, lastSegmentEnd + 1, blackPointsSet, width, height) &&
                 !isWhite(lastColIndex + 1, lastSegmentEnd + 1, blackPointsSet, width, height))) {
                cutsInColumns[lastColIndex]++;
            }
        }
        lastSegmentEnd = cell.week;
    }
    // finalizing previous column
    if (lastColIndex > -1) {
        // if there some white space trailing/unaccounted for
        int diff = height - lastSegmentEnd - 1;
        // if last segment has height == 1 and adjacent cells are black
        if (diff > 1 || (diff == 1 && !isWhite(lastColIndex - 1, lastSegmentEnd + 1, blackPointsSet, width, height) &&
                         !isWhite(lastColIndex + 1, lastSegmentEnd + 1, blackPointsSet, width, height))) {
            cutsInColumns[lastColIndex]++;
        }
    }

    return cutsInColumns;
}

int main() {
#ifndef ONLINE_JUDGE
    FILE* input;
    freopen_s(&input, "input.txt", "rt", stdin);
    /*freopen("output.txt", "wt", stdout);*/
#endif

#ifndef ONLINE_JUDGE
    while (!cin.eof()) {
        int testIndex = 0;
        cin >> testIndex;
#endif
        PointsSet blackPointsSet;
        BlackPointArray blackPoints;

        int height, width, k, answer;
        cin >> height >> width >> k;
        for (int d = 0; d < k; d++) {
            int weekNumber, dayNumber;
            cin >> weekNumber >> dayNumber;
#ifndef ONLINE_JUDGE
            if (weekNumber > height) {
                cout << "Wrong week number for test case" << testIndex << endl;
            }
            if (dayNumber > width) {
                cout << "Wrong day number for test case" << testIndex << endl;
            }
#endif
            blackPoints.push_back({weekNumber - 1, dayNumber - 1});
            blackPointsSet.insert({weekNumber - 1, dayNumber - 1});
        }

#ifndef ONLINE_JUDGE
        cin >> answer;
#endif
        if (blackPoints.empty()) {
            // TODO: test use case when height = 5 & width = 1 and opposite
            vector<int> cutsInRows(height, width > 1 || height == 1 ? 1 : 0);
            vector<int> cutsInColumns(width, height > 1 ? 1 : 0);

            int sum = 0;
            for (auto cuts : cutsInRows) {
                sum += cuts;
            }
            if (height > 1) {
                for (auto cuts : cutsInColumns) {
                    sum += cuts;
                }
            }
            cout << sum << endl;
#ifndef ONLINE_JUDGE
            if (sum != answer) {
                cout << "Error test case " << testIndex << ": Expected " << answer << " vs " << sum << endl;
            }
            continue;
#else
        return 0;
#endif
        }

        PointsSet singleWhiteCells;
        int sum = 0;
        if (width > 1) {
            std::vector<int> cutsInRows = scanHorisontaly(blackPoints, width, height, singleWhiteCells);
            for (auto cuts : cutsInRows) {
                sum += cuts;
            }
        }
        if (height > 1) {
            std::vector<int> cutsInColumns =
                scanVertically(blackPoints, width, height, blackPointsSet, singleWhiteCells);
            for (auto cuts : cutsInColumns) {
                sum += cuts;
            }
        }

        cout << sum << endl;
#ifndef ONLINE_JUDGE
        if (sum != answer) {
            cout << "Error test case " << testIndex << ": Expected " << answer << " vs " << sum << endl;
        }
    }
#endif
    return 0;
}