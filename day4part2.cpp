#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

int solve(string s) {

    // int res = INT_MAX;
    // string z = "roygbv";

    // cout << "s : " << s << endl;

    // auto dfs = [&](auto self, string t) -> void {
    //     if(!t.empty()) {
    //         int ok = 1;
    //         for(int i = 0; i < sz(s); i++) {
    //             if(s[i] != '?' && t[i % sz(t)] != s[i]) {
    //                 if(i < sz(t)) {
    //                     return;
    //                 }
    //                 ok = 0;
    //                 break;
    //             }
    //         }
    //         if(ok) {
    //             res = min(res, sz(t));
    //             return;
    //         }
    //     }

    //     for(int i = 0; i < 6; i++) {
    //         t.push_back(z[i]);
    //         self(self, t);
    //         t.pop_back();
    //     }
    // };

    // dfs(dfs, "");

    int n = sz(s);

    for(int len = 1; len < n; len++) {
        int ok = 1;
        for(int i = 0; i < len; i++) {
            char cur = '?';
            for(int j = 0; i + j * len < n; j++) {
                int idx = i + j * len;
                if(s[idx] != '?') {
                    if(cur == '?') {
                        cur = s[idx];
                    } else if(cur != s[idx]) {
                        ok = 0;
                        break;
                    }
                }
            }
        }
        if(ok) return len;
    }

    return 67;

    // return res;

}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    ll sum = 0;
    string t;

    while(1) {
        string s;
        getline(cin, s);
        if(cin.eof()) break;
        t.append(s);
    }

    sum += solve(t);

    cout << sum << '\n';

    return 0;
}
