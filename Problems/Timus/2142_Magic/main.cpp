#include <cstdint>
#include <iostream>

using namespace std;

const char MSG_OK[] = "It is a kind of magic";
const char MSG_FAIL[] = "There are no miracles in life";

int solution(int64_t a, int64_t b, int64_t c, int64_t x, int64_t y, int64_t z) {
    int64_t diff_red = a - x;
    int64_t diff_blue = b - y;
    int64_t diff_any = c - z;

    if (diff_red > 0) {
        // we have extra red magic
        diff_any += diff_red;
    } else if (diff_red < 0) {
        if (diff_any > -diff_red) {
            // we do not have enough red magic - but we have extra any to take from
            diff_any += diff_red;
        } else {
            cout << MSG_FAIL << endl;
            return 0;
        }
    }

    if (diff_blue > 0) {
        // we have extra blue magic
        diff_any += diff_blue;
    } else if (diff_blue < 0) {
        if (diff_any > -diff_blue) {
            // we do not have enough blue magic - but we have extra any to take from
            diff_any += diff_blue;
        } else {
            cout << MSG_FAIL << endl;
            return 0;
        }
    }

    if (diff_any < 0) {
        cout << MSG_FAIL << endl;
        return 0;    
    }

    cout << MSG_OK << endl;

    return 1;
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
        int64_t a, b, c;
        int64_t x, y, z;

        cin >> a >> b >> c;
        cin >> x >> y >> z;

#ifndef ONLINE_JUDGE
        int answer;
        cin >> answer;
#endif
        int result = solution(a, b, c, x, y, z);
#ifndef ONLINE_JUDGE
        if (result != answer) {
            cout << "Error test case " << testIndex << ": Expected " << answer << " vs " << result << endl;
        }
    }
#endif
    return 0;
}