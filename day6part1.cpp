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

    vector<set<int>> vv(3000);

    auto visit_dfs = [&](int start) -> void {
        cout << "start : " << start << endl;
        vector<int> vis(3000);
        queue<array<int,2>> q;
        q.push({start, 0});
        while(sz(q)) {
            auto [node, time] = q.front();
            q.pop();
            if(vis[node]) continue;
            vis[node] = 1;
            vv[node].insert(time);
            for(int to : adj[node]) q.push({to, time + 1});
        }
    };

    for(int i = 0; i < 2000; i++) {
        if(sz(adj[i]) == 2) {
            visit_dfs(i);
        }
    }

    for(int i = 0; i < 3000; i++) {
        if(sz(vv[i]) == 1) {
            cout << i << endl;
        }
    }



    return 0;
}
