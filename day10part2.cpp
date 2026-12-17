#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

int dx[4]{1, -1, 0, 0}, dy[4]{0, 0, 1, -1};

// int dx[8]{-1, -1, -1, 0, 0, 1, 1, 1}, dy[8]{-1, 0, 1, -1, 1, -1, 0, 1};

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

template<typename T>
std::ostream& operator<<(std::ostream& os, set<T> s) {
    for(auto &x: s) os << x << " ";
    return os;
}

template <typename T, typename D>
std::ostream& operator<<(std::ostream& os, const pair<T,D> &p) {
    os << '(' << p.first << ", " << p.second << ") ";
    return os;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    vector<string> board;
    ll res = 1;

    auto work = [&]() -> ll {
        int n = sz(board), m = sz(board[0]);
        vector<vector<int>> vis(n, vector<int>(m, -1));
        ll ans = 0;
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {
                if(board[i][j] == '@') {
                    queue<array<int,3>> q;
                    q.push({i, j, 0});
                    // cout << "start i : " << i << " j : "<< j << endl;
                    while(!q.empty()) {
                        auto [i, j, dis] = q.front();
                        q.pop();
                        // cout << "try i : " << i << " j : " << j << " d : " << dis << endl;
                        if(board[i][j] == '#') continue;
                        if(vis[i][j] != -1) continue;
                        vis[i][j] = dis;
                        if(board[i][j] == 'S') {
                            ans += dis;
                            break;
                        }
                        // cout << "survive" << endl;
                        for(int k = 0; k < 4; k++) {
                            int ni = i + dx[k], nj = j + dy[k];
                            if(0 <= ni && ni < n && 0 <= nj && nj < m) {
                                // cout << "push?" << endl;
                                q.push({ni, nj, dis + 1});
                            }
                        }
                    }
                }
            }
        }
        cout << "b" << endl;
        for(auto x : board) cout << x << endl;
        cout << "ans : " << ans << endl;
        return ans;
    };

    auto _work = [&]() -> pair<vector<array<int,2>>, vector<array<int,2>>> {
        int n = sz(board), m = sz(board[0]);
        vector<vector<int>> vis(n, vector<int>(m, -1));
        ll ans = 0;
        vector<array<int,2>> starts, targs;
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {
                if(board[i][j] == '@') {
                    queue<array<int,3>> q;
                    q.push({i, j, 0});
                    starts.push_back({i, j});
                    // cout << "start i : " << i << " j : "<< j << endl;
                    while(!q.empty()) {
                        auto [i, j, dis] = q.front();
                        q.pop();
                        // cout << "try i : " << i << " j : " << j << " d : " << dis << endl;
                        if(board[i][j] == '#') continue;
                        if(vis[i][j] != -1) continue;
                        vis[i][j] = dis;
                        if(board[i][j] == 'S') {
                            // ans += dis;
                            targs.push_back({i, j});
                            break;
                        }
                        // cout << "survive" << endl;
                        for(int k = 0; k < 4; k++) {
                            int ni = i + dx[k], nj = j + dy[k];
                            if(0 <= ni && ni < n && 0 <= nj && nj < m) {
                                // cout << "push?" << endl;
                                q.push({ni, nj, dis + 1});
                            }
                        }
                    }
                }
            }
        }
        return {starts, targs};
    };

    auto work2 = [&]() -> ll {
        int n = sz(board), m = sz(board[0]);
        ll ans = 0;
        cout << "solving b" << endl;
        for(auto x : board) cout << x << endl;
        map<vector<array<int,2>>, int> dp;
        queue<pair<vector<array<int,2>>, int>> q;
        auto pushq = [&](vector<array<int,2>> pos, int step) -> void {
            if(dp.count(pos) == 0) {
                dp[pos] = step;
                q.push({pos, step});
            }
        };
        // set<array<int,2>> start, targ;
        // for(int i = 0; i < n; i++) {
        //     for(int j = 0; j < m; j++) {
        //         if(board[i][j] == '@') {
        //             start.insert({i, j});
        //         }
        //         if(board[i][j] == 'S') {
        //             targ.insert({i, j});
        //         }
        //     }
        // }
        auto [_start, _targ] = _work();
        auto start = _start, targ = _targ;
        q.push({start, 0});
        while(!q.empty()) {
            auto [poss, dis] = q.front();
            q.pop();
            if(poss == targ) return dis;
            // cout << "vis poss : " << poss << " dis : " << dis << endl;
            for(int i = 0; i < 4; i++) {
                vector<array<int,2>> ns;
                for(auto [x, y] : poss) {
                    // cout << "x : " << x << " y : " << y << endl;
                    int nx = x + dx[i], ny = y + dy[i];
                    // cout << "insert x : " << nx << " y : " << ny << endl;
                    if(!(0 <= nx && nx < n && 0 <= ny && ny < m && board[nx][ny] != '#')) {
                        nx = x;
                        ny = y;
                    } else {
                        nx += dx[i];
                        ny += dy[i];
                    }
                    ns.push_back({nx, ny});
                }
                // cout << "try ns : " << ns << endl;
                pushq(ns, dis + 2);
            }
        }
        // cout << "targ : " << targ << endl;
        // cout << "b" << endl;
        // for(auto x : board) cout << x << endl;
        // cout << "ans : " << ans << endl;
        // return dp[targ];
        assert(0);
    };

    while(1) {
        string s;
        getline(cin, s);
        if(s.empty()) {
            res *= work2();
            board.clear();
        } else {
            board.push_back(s);
        }
        if(cin.eof()) break;
    }

    cout << res << endl;

    return 0;
}

/*
31

#########################################################################
#@..#.#@....#@..#.#@..#.#@#...#@....#@....#@....#@....#@....#@..#.#@....#
#.#.#.#.#.#.#.###.#.###.#.###.#.#.###.###.#.###.#.###.#.###.#.###.#####.#
#.#...#.#.#.#.#...#.....#...#.#.#.#.#.#.#.#.#.#.#...#.#.#.#.#...#.#...#.#
#.#####.#.#.#.#.#######.###.#.#.###.#.#.#.#.#.###.#.#.###.#.#.#.#.#.###.#
#....S#.#.#S#....S#....S#....S#....S#...#S#....S#.#.#S#....S#.#..S#....S#
#########################################################################

<= 26

27

78

469

30619134 * 26 = too high
30619134 * 20 = too low
30619134 * 23 = too low
30619134 * 24 = not right ...
30619134 * 25! ? 
*/