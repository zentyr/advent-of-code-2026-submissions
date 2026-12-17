#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

int solve(string s) {

    int res = INT_MAX;
    string z = "roygbv";

    cout << "s : " << s << endl;

    auto dfs = [&](auto self, string t) -> void {
        if(!t.empty()) {
            int ok = 1;
            for(int i = 0; i < sz(s); i++) {
                if(s[i] != '?' && t[i % sz(t)] != s[i]) {
                    if(i < sz(t)) {
                        return;
                    }
                    ok = 0;
                    break;
                }
            }
            if(ok) {
                res = min(res, sz(t));
                return;
            }
        }

        for(int i = 0; i < 6; i++) {
            t.push_back(z[i]);
            self(self, t);
            t.pop_back();
        }
    };

    dfs(dfs, "");

    return res;

}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    ll sum = 0;

    while(1) {
        string s;
        getline(cin, s);
        sum += solve(s);
        if(cin.eof()) break;
    }

    cout << sum << '\n';

    return 0;
}
