#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n = 2016;
    map<int,int> m;
    for(int i = 0; i < n; i++) {
        int x; cin >> x;
        m[x]++;
    }

    vector<array<int,2>> a;

    for(auto [val, cnt] : m) {
        a.push_back({val, cnt});
    }
    
    sort(a.begin(), a.end(), [&](const auto &lhs, const auto &rhs) -> bool {
        return lhs[1] < rhs[1];
    });

    ll res = 1;
    for(int i = 0; i < 3; i++) res *= a[i][0];

    cout << res << '\n';

    return 0;
}
