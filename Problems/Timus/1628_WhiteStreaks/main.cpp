#define _CRT_SECURE_NO_DEPRECATE

#include <algorithm>
#include <iostream>
#include <cstdint>
//#include <map>
#include <vector>
//#include <set>
#include <unordered_set>
#include <unordered_map>

using namespace std;

const int MAX_K = 30000;
uint8_t callendar[MAX_K][MAX_K] = {};

const int HORIZONTAL_SCAN = 1 << 2;
const int VERTICAL_SCAN = 1 << 3;
const int BLACK = 1 << 4;

struct pairhash {
public:
    template <typename T, typename U>
    std::size_t operator()(const std::pair<T, U>& x) const {
        return std::hash<T>()(x.first) ^ std::hash<U>()(x.second);
    }
};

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
        // set<pair<int, int>> blackPoints;
        vector<pair<int, int>> blackPoints;

        int height, width, k, answer;
        cin >> height >> width >> k;
        for (int d = 0; d < k; d++) {
            int weekNumber, dayNumber;
            cin >> weekNumber >> dayNumber;
            blackPoints.push_back(make_pair(dayNumber - 1, weekNumber - 1));
        }

        // sort points by weekNumber and thrn by DayNumber
        sort(blackPoints.begin(), blackPoints.end(),
             [](const pair<int, int>& a, const pair<int, int>& b) { 
            if (a.second < b.second) {
                return true;
            } else if (a.second == b.second) {
                return a.first < b.first;
            }
            return false;
        });

#ifndef ONLINE_JUDGE
        cin >> answer;
#endif
        vector<int> cutsInRows(height,1);
        vector<int> cutsInColumns(width, height > 1 ? width : 0);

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
#elif
            return 0;
#endif
        }


        int lastRowIndex = -1;
        int lastSegmentEnd = -1;
        for (auto cell : blackPoints) {
            // count how many separate cuts in the row
            if (cell.second != lastRowIndex) {
                // finalizing previous row
                if (lastRowIndex > -1 && lastSegmentEnd > -1 && lastSegmentEnd + 1 < width - 1) {
                    // if there some white space trailing/unaccounted for
                    // Note: length must be > 1 - if it is 1 - it will be accounted as a column 
                    cutsInRows[lastRowIndex]++;
                }

                // entering new row
                lastRowIndex = cell.second;
                lastSegmentEnd = cell.first;
                cutsInRows[lastRowIndex] = lastSegmentEnd > 1;
                continue;
            } else {
                if (lastSegmentEnd + 2 < cell.first) {
                    cutsInRows[lastRowIndex]++;
                }
            }
            lastSegmentEnd = cell.first;
        }
        // finalizing previous row
        if (lastRowIndex > -1 && lastSegmentEnd + 1 < width - 1) {
            // if there some white space trailing/unaccounted for
            cutsInRows[lastRowIndex]++;
        }

        // TODO: count how many separate cuts in the columns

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
#endif
#ifndef ONLINE_JUDGE
    }
#endif
    return 0;
}