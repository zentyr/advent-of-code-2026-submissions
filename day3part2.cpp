#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n = 141;

    vector<string> a(n);
    for(auto &x : a) cin >> x;

    int m = sz(a[0]);
    int res = 0;

    cout << "n : " << n << " m : " << m << endl;

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            for(int dx = -n; dx <= n; dx++) {
                for(int dy = -n; dy <= n; dy++) {
                    if(dx == 0 && dy == 0) continue;
                    int ok = 1;
                    int x = dx, y = dy, ci = i, cj = j;
                    for(int k = 0; k < 4; k++) {
                        if(0 <= ci && ci < n && 0 <= cj && cj < n && a[ci][cj] == '#') {

                        } else {
                            ok = 0;
                        }
                        ci += x;
                        cj += y;
                        swap(x, y);
                        x *= -1;
                    }

                    // if(ok) {
                    //     cout << "i : " << i << " j : " << j << endl;
                    //     cout << "dx : " << dx << " dy : " << dy << endl;
                    // }
                    res += ok;
                }
            }
        }
    }

    cout << res / 4 << '\n';

    return 0;
}
