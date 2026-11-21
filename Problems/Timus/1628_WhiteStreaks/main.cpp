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

using BlackPointsSetType = unordered_set<BlackPoint, BlackPointHash>;

bool isWhite(int day, int week, BlackPointsSetType& blackPoints, int width, int height) {
    if (day < 0 || day >= width) {
        return false;
    }
    if (week < 0 || week >= height) {
        return false;
    }

    BlackPoint target{week, day};
    return blackPoints.find(target) == blackPoints.end();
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
        BlackPointsSetType blackPointsSet;
        vector<BlackPoint> blackPoints;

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
            // FIXME: for test 18 this is 3 size instead of 4
            blackPointsSet.insert({weekNumber - 1, dayNumber - 1});
        }

        // sort points by weekNumber and then by DayNumber
        sort(blackPoints.begin(), blackPoints.end(), [](const BlackPoint& a, const BlackPoint& b) {
            if (a.week < b.week) {
                return true;
            } else if (a.week == b.week) {
                return a.day < b.day;
            }
            return false;
        });

#ifndef ONLINE_JUDGE
        cin >> answer;
#endif
        // TODO: test use case when height = 5 & width = 1 and opposite
        vector<int> cutsInRows(height, width > 1 || height == 1 ? 1 : 0);
        vector<int> cutsInColumns(width, height > 1 ? 1 : 0);

        if (blackPoints.empty()) {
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

        int lastRowIndex = -1;
        int lastSegmentEnd = -1;
        for (auto cell : blackPoints) {
            // count how many separate cuts in the row
            if (cell.week != lastRowIndex) {
                // finalizing previous row
                if (lastRowIndex > -1 && lastSegmentEnd > -1 && lastSegmentEnd + 2 < width) {
                    // if there some white space trailing/unaccounted for
                    // Note: length must be > 1 - if it is 1 - it will be accounted as a column
                    cutsInRows[lastRowIndex]++;
                }

                // entering new row
                lastRowIndex = cell.week;
                lastSegmentEnd = cell.day;
                cutsInRows[lastRowIndex] = lastSegmentEnd > 1;
                continue;
            } else {
                if (lastSegmentEnd + 2 < cell.day) {
                    cutsInRows[lastRowIndex]++;
                }
            }
            lastSegmentEnd = cell.day;
        }
        // finalizing previous row
        if (lastRowIndex > -1 && lastSegmentEnd + 2 < width) {
            // if there some white space trailing/unaccounted for
            cutsInRows[lastRowIndex]++;
        }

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
        lastSegmentEnd = -1;

        for (auto cell : blackPoints) {
            // count how many separate cuts in the column
            if (cell.day != lastColIndex) {
                // finalizing previous column
                if (lastColIndex > -1 && lastSegmentEnd > -1 && lastSegmentEnd + 1 < height) {
                    if (lastSegmentEnd + 2 == height) {
                        // last segment has height == 1
                        // check its adjacent cells
                        if (!isWhite(lastColIndex - 1, lastSegmentEnd + 1, blackPointsSet, width, height) &&
                            !isWhite(lastColIndex + 1, lastSegmentEnd + 1, blackPointsSet, width, height)) {
                            // if there some white space trailing/unaccounted for
                            cutsInColumns[lastColIndex]++;
                        }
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
            if (diff > 1 ||
                (diff == 1 && !isWhite(lastColIndex - 1, lastSegmentEnd + 1, blackPointsSet, width, height) &&
                 !isWhite(lastColIndex + 1, lastSegmentEnd + 1, blackPointsSet, width, height))) {
                cutsInColumns[lastColIndex]++;
            }
        }

        int sum = 0;
        if (width > 1) {
            for (auto cuts : cutsInRows) {
                sum += cuts;
            }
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
    }
#endif
    return 0;
}