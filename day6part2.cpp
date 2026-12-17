#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

template<typename T>
ostream& operator<<(ostream& os, const vector<T> v) {
    for(auto x : v) os << x << " ";
    return os;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    vector<vector<int>> adj(3000);
    while(1) {
        string s;
        getline(cin, s);
        vector<int> a;
        int p = 0;
        for(int i = 0; i < sz(s); i++) {
            if(s[i] == '-' || s[i] == ',') {
                a.push_back(stoi(s.substr(p, p - i)));
                p = i + 1;
            }
        }
        a.push_back(stoi(s.substr(p)));
        cout << "a : " << a << endl;
        for(int i = 1; i < sz(a); i++) {
            adj[a[0]].push_back(a[i]);
            adj[a[i]].push_back(a[0]);
        }

        if(cin.eof()) break;
    }

    int start = -1;

    for(int i = 0; i < 2000; i++) {
        if(sz(adj[i]) == 2) {
            start = i;
        }
    }

    int next = adj[start][0];

    vector<vector<int>> grid;

    int right = start, down = start;
    grid.push_back({start});

    int s = 1;

    vector<int> vis(3000);

    cout << "start : " << start << endl;
    vis[start] = 1;

    while(1) {
        grid.push_back({});
        int nxd = -1, nxr = -1;

        cout << "right : " << right << " down : " << down << endl;

        if(s == 1) {
            nxd = adj[right][0];
            nxr = adj[down][1];
        } else {
            for(int to : adj[right]) {
                if(vis[to] == 0) {
                    nxr = to;
                }
            }
            for(int to : adj[down]) {
                if(vis[to] == 0) {
                    nxd = to;
                }
            }
        }
        
        int t = nxr, tt = nxd;

        // cout << "nxr : " << nxr << " nxd : " << nxd << endl;

        if(nxd == -1) break;

        int p = 0;
        while(1) {
            grid[p].push_back(nxr);
            vis[nxr] = 1;
            // cout << "mark r : " << nxr << endl;
            int nx = -1;
            for(int to : adj[nxr]) {
                int c = 0;
                if(vis[to]) continue;
                for(int z : adj[to]) {
                    if(vis[z]) c++;
                }
                if(c == 2) {
                    nx = to;
                }
            }
            if(nx == -1) break;
            nxr = nx;
            p++;
        }

        while(1) {
            grid.back().push_back(nxd);
            vis[nxd] = 1;
            // cout << "mark d : " << nxd << endl;
            int nx = -1;
            for(int to : adj[nxd]) {
                if(vis[to]) continue;
                int c = 0;
                for(int z : adj[to]) {
                    if(vis[z]) c++;
                }
                if(c == 2) {
                    nx = to;
                }
            }
            if(nx == -1) break;
            nxd = nx;
            p++;
        }

        right = t;
        down = tt;
        s++;
    }

    for(auto x : grid) cout << x << endl;

    auto rotate = [&]() -> void {
        vector res = grid;
        for(int i = 0; i < sz(grid); i++) {
            for(int j = 0; j < sz(grid[i]); j++) {
                res[i][j] = grid[j][sz(grid) - i - 1];
            }
        }
        grid = res;
    };

    auto transpose = [&]() -> void {
        vector res = grid;
        for(int i = 0; i < sz(grid); i++) {
            for(int j = 0; j < sz(grid[i]); j++) {
                res[i][j] = grid[j][i];
            }
        }
        grid = res;
    };

    grid.pop_back();

    cout << "len : " << sz(grid) << " width : " << sz(grid[0]) << endl;

    for(int i = 0; i < 8; i++) {
        if(i == 4) transpose();
        int dx = INT_MAX, dy = INT_MAX;
        for(int j = 0; j < sz(grid); j++) {
            for(int k = 0; k < sz(grid[j]); k++) {
                if(grid[j][k] == 1) {
                    dx = 47 - j;
                    dy = 30 - k;
                }
            }
        }

        int ok = 1;
        for(int j = 0; j < sz(grid); j++) {
            for(int k = 0; k < sz(grid[j]); k++) {
                // cout << "j : " << j << " k : " << k << endl;
                if(grid[j][k] == 1) {
                    if(j + dx != 47) ok = 0;
                    if(k + dy != 30) ok = 0;
                }
                if(grid[j][k] == 2) {
                    if(j + dx != 29) ok = 0;
                    if(k + dy != 59) ok = 0;
                }
                if(grid[j][k] == 3) {
                    if(j + dx != 56) ok = 0;
                    if(k + dy != 35) ok = 0;
                }
            }
        }

        if(ok) {
            for(int j = 0; j < sz(grid); j++) {
                for(int k = 0; k < sz(grid[j]); k++) {
                    if(grid[j][k] == 2026) {
                        cout << j + dx << endl;
                        cout << k + dy << endl;
                        if(j + dx != 47) ok = 0;
                        if(k + dy != 30) ok = 0;
                    }
                }
            }
        }

        rotate();
    }

    return 0;
}
