#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

int dx[4]{1, -1, 0, 0}, dy[4]{0, 0, 1, -1};

template <typename T, std::size_t N>
std::ostream& operator<<(std::ostream& os, const std::array<T, N>& arr) {
    os << "[";
    for (std::size_t i = 0; i < N; ++i) {
        os << arr[i];
        if (i < N - 1) {
            os << ", ";
        }
    }
    os << "]";
    return os;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    vector<string> board;
    while(1) {
        string s;
        getline(cin, s);
        board.push_back(s);
        if(cin.eof()) break;
    }

    queue<array<int,2>> q;
    int n = sz(board), m = sz(board[0]);
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) {
            q.push({i, j});
        }
    }

    //{-1 idk, 0 blocked, 1 flow}
    map<char, array<int,4>> blocks = {
        {'#', {0,0,0,0}},
        {'.', {-1,-1,-1,-1}},
        {'|', {1,1,0,0}},
        {'-', {0,0,1,1}},
        {'F', {0,1,0,1}},
        {'7', {0,1,1,0}},
        {'L', {1,0,0,1}},
        {'J', {1,0,1,0}}
    };

    map<char, array<int,4>> check = {
        {'#', {0,0,0,0}},
        {'|', {0,0,1,1}},
        {'-', {1,1,0,0}},
        {'F', {0,1,0,1}},
        {'7', {0,1,1,0}},
        {'L', {1,0,0,1}},
        {'J', {1,0,1,0}}
    };

    auto get = [&](int x, int y, int dir) -> int {
        return blocks[board[x][y]][dir];
    };

    while(!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        if(board[x][y] != '.') continue;
        // cout << "try x : " << x << " y : " << y << endl;
        array<int,4> block = {}, need = {};
        for(int i = 0; i < 4; i++) {
            int ni = x + dx[i], nj = y + dy[i];
            if(ni < 0 || ni == n || nj < 0 || nj == m) {
                block[i] = 1;
            } else {
                int val = get(ni, nj, i);
                if(val != -1) {
                    if(val == 0) {
                        block[i] = 1;
                    } else {
                        need[i] = 1;
                    }
                }
            }
        }

        // cout << "block : " << block << " need : " << need << endl;

        if(accumulate(block.begin(), block.end(), 0) == 2) {
            for(auto [k, v] : check) {
                int cnt = 0;
                for(int i = 0; i < 4; i++) {
                    if(block[i] == v[i]) cnt++;
                }
                // cout << "k : " << k << " v : " << v << " cnt : " << cnt << endl;
                if(cnt == 4) {
                    board[x][y] = k;
                }
            }
        } else if(accumulate(need.begin(), need.end(), 0) == 2) {
            for(auto [k, v] : check) {
                int cnt = 0;
                for(int i = 0; i < 4; i++) {
                    if(need[i] != v[i]) cnt++;
                }
                // cout << "k : " << k << " v : " << v << " cnt : " << cnt << endl;
                if(cnt == 4) {
                    board[x][y] = k;
                }
            }
        }

        if(board[x][y] != '.') {
            for(int i = 0; i < 4; i++) {
                int ni = x + dx[i], nj = y + dy[i];
                if(!(ni < 0 || ni == n || nj < 0 || nj == m)) {
                    q.push({ni, nj});
                }
            }
        }
    }

    for(string x : board) cout << x << endl;

    map<char,int> time = {
        {'|', 2},
        {'-', 3},
        {'F', 5},
        {'7', 7},
        {'L', 11},
        {'J', 13}
    };

    ll res = 0;
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) {
            res += 1LL * time[board[i][j]] * (1 + i + j * 1000);
        }
    }

    cout << res << '\n';

    return 0;
}
