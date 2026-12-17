#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

int dx[4]{1, -1, 0, 0}, dy[4]{0, 0, 1, -1};

// int dx[8]{-1, -1, -1, 0, 0, 1, 1, 1}, dy[8]{-1, 0, 1, -1, 1, -1, 0, 1};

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

    while(1) {
        string s;
        getline(cin, s);
        if(s.empty()) {
            res *= work();
            board.clear();
        } else {
            board.push_back(s);
        }
        if(cin.eof()) break;
    }

    cout << res << endl;

    return 0;
}
