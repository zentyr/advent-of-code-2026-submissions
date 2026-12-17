#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string s; cin >> s;
    string t = "oygbvr";
    sort(s.rbegin(), s.rend(), [&](const auto &lhs, const auto &rhs) -> bool {
        return t.find(lhs) < t.find(rhs);
    });
    
    cout << s << endl;

    int cur = 0;
    for(char c : s) {
        cur++;
        while(t[cur % 6] != c) cur++;
    }


    cout << cur << '\n';

    return 0;
}
