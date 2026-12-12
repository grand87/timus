#include <algorithm>
#include <cstdint>
#include <iostream>
#include <unordered_set>
#include <unordered_map>
#include <map>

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

//using PointsSet = unordered_set<BlackPoint, BlackPointHash>;
using PointsSet = unordered_map<BlackPoint, int, BlackPointHash>;

using BlackPointArray = vector<BlackPoint>;

int scanHorizontally(BlackPointArray& blackPoints, int width, int height, PointsSet& singleWhiteCells) {
    int cutsInRows = height * (width > 1 || height == 1 ? 1 : 0);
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
                if (diff == 1) {
                    singleWhiteCells[{lastRowIndex, lastSegmentEnd + 1}] = 1;
                } else if (diff > 1) {
                    // Note: length must be > 1 - if it is 1 - it will be accounted as a column
                    cutsInRows++;
                }
            }

            // entering new row
            lastRowIndex = cell.week;
            lastSegmentEnd = cell.day;
            cutsInRows -= 1;

            if (lastSegmentEnd == 1) {
                singleWhiteCells[{lastRowIndex, lastSegmentEnd - 1}] = 1;
            } else if (lastSegmentEnd > 1) {
                cutsInRows++;
            }
            continue;
        } else {
            int diff = cell.day - lastSegmentEnd - 1;
            if (diff == 1) {
                singleWhiteCells[{lastRowIndex, lastSegmentEnd + 1}] = 1;
            } else if (diff > 1) {
                // Note: length must be > 1 - if it is 1 - it will be accounted as a column
                cutsInRows++;
            }
        }
        lastSegmentEnd = cell.day;
    }
    // finalizing previous row
    if (lastRowIndex > -1) {
        int diff = width - lastSegmentEnd - 1;
        if (diff == 1) {
            singleWhiteCells[{lastRowIndex, lastSegmentEnd + 1}] = 1;
        } else if (diff > 1) {
            // Note: length must be > 1 - if it is 1 - it will be accounted as a column
            cutsInRows++;
        }
    }

    return cutsInRows;
}

int scanVertically(BlackPointArray& blackPoints, int width, int height, PointsSet& singleWhiteCells) {
    int cutsInColumns = width * (height > 1 ? 1 : 0);

    // sort points by DayNumber and then by weekNumber
    sort(blackPoints.begin(), blackPoints.end(), [](const BlackPoint& a, const BlackPoint& b) {
        if (a.day < b.day) {
            return true;
        } else if (a.day == b.day) {
            return a.week < b.week;
        }
        return false;
    });

    int lastColIndex = -1;
    int lastSegmentEnd = -1;

    for (auto cell : blackPoints) {
        // count how many separate cuts in the column
        if (cell.day != lastColIndex) {
            // finalizing previous column
            if (lastColIndex > -1) {
                int diff = height - lastSegmentEnd - 1;
                if (diff == 1) {
                    singleWhiteCells[{lastSegmentEnd + 1, lastColIndex}] += 1;
                } else if (diff > 1) {
                    cutsInColumns++;
                }
            }

            // entering new column/starting with resetting counters
            lastColIndex = cell.day;
            lastSegmentEnd = cell.week;
            cutsInColumns -= 1;

            int diff = lastSegmentEnd;
            // if last segment has height == 1 and this cell was marked with width == 1 during horizontal scan
            if (diff == 1) {
                singleWhiteCells[{lastSegmentEnd - 1, lastColIndex}] += 1;
            } else if (diff > 1) {
                cutsInColumns++;
            }
            continue;
        } else {
            int diff = cell.week - lastSegmentEnd - 1;
            // if last segment has height == 1 and this cell was marked with width == 1 during horizontal scan
            if (diff == 1) {
                singleWhiteCells[{lastSegmentEnd + 1, lastColIndex}] += 1;
            } else if (diff > 1) {
                cutsInColumns++;
            }
        }
        lastSegmentEnd = cell.week;
    }
    // finalizing previous column
    if (lastColIndex > -1) {
        // if there are some white space trailing/unaccounted for
        int diff = height - lastSegmentEnd - 1;
        // if last segment has height == 1 and this cell was marked with width == 1 during horizontal scan
        if (diff == 1) {
            singleWhiteCells[{lastSegmentEnd + 1, lastColIndex}] += 1;
        } else if (diff > 1) {
            cutsInColumns++;
        }
    }

    return cutsInColumns;
}

int solution(BlackPointArray& blackPoints, int width, int height) {
    if (blackPoints.empty()) {
        int cutsInRows = height * (width > 1 || height == 1 ? 1 : 0);
        int cutsInColumns = width * (height > 1 ? 1 : 0);
        int sum = cutsInColumns + cutsInRows;
        return sum;
    }

    PointsSet singleWhiteCells;
    int sum = 0;
    int scans = 0;
    if (width > 1) {
        sum += scanHorizontally(blackPoints, width, height, singleWhiteCells);
        scans++;
    }
    if (height > 1) {
        sum += scanVertically(blackPoints, width, height, singleWhiteCells);
        scans++;
    }

    for (auto& singleCell : singleWhiteCells) {
        if (singleCell.second == scans) {
            sum++;
        }
    }
    return sum;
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
        }

#ifndef ONLINE_JUDGE
        cin >> answer;
#endif
        int sum = solution(blackPoints, width, height);
        cout << sum << endl;
#ifndef ONLINE_JUDGE
        if (sum != answer) {
            cout << "Error test case " << testIndex << ": Expected " << answer << " vs " << sum << endl;
        }
    }
#endif
    return 0;
}