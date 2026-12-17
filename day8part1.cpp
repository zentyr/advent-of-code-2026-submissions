#include <bits/stdc++.h>
typedef __int128_t ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

istream& operator>>(istream &is, ll &x) {
    long long y; is >> y;
    x = y;
    return is;
}
// modified from https://codeforces.com/blog/entry/75044?#comment-1106835
ostream &operator<<(ostream &os, ll x) {
    if (x == 0) return os << '0';
    if (x < 0) os << '-', x = -x;
    string s;
    while (x) s += char(x%10) + '0', x /= 10;
    reverse(s.begin(), s.end());
    return os << s;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string _, s;
    ll start, length;
    cin >> _ >> s >> _ >> _ >> start >> _ >> _ >> length;   

    auto get = [&](auto self, ll idx) -> char {
        if(idx < sz(s)) return s[idx];
        ll lo = 0, hi = 1e18;
        while(lo != hi) {
            ll m = (lo + hi + 1) / 2;
            ll add = m * (m + 1) / 2;
            if(idx < sz(s) + add) {
                hi = m - 1;
            } else {
                lo = m;
            }
        }
        ll step = lo + 1;
        ll nx = step - 1 + (step - 1 - (idx - (sz(s) + lo * (lo + 1) / 2)));
        // cout << "idx : " << idx << " step : " << step << " nx : " << nx << endl;
        return self(self, nx);
    };

    // for(int i = 0; i < 100; i++) {
    //     cout << get(get, i);
    //     cout.flush();
    // }

    // cout << endl;

    cout << "seed : " << s << endl;
    cout << "start : " << ((long long) start) << endl;
    cout << "len : " << ((long long) length) << endl;

    for(int i = 0; i < length; i++) {
        cout << get(get, start - 1 + i);
    }

    cout << endl;

    return 0;
}
