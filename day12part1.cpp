#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()
const ll inf = 1e18;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    map<char, vector<string>> p;
    map<char, vector<vector<ll>>> m;

    vector<vector<ll>> ib(4, vector<ll>(4));
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            ib[i][j] = inf;
        }
    }

    m['#'] =  ib;
    m['.'];

    int n;
    string _;
    while(1) {
        string name;
        cin >> _ >> name;
        char c = name[1];
        vector<string> board(1);
        cin >> board[0];
        n = sz(board[0]);
        board.resize(n);
        for(int i = 1; i < n; i++) {
            cin >> board[i];
        }
        p[c] = board;
        board.clear();
        board.resize(n);
        for(int i = 0; i < n; i++) {
            cin >> board[i];
        }



    }

    return 0;
}