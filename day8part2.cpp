#include <iostream>
#include <string>

#define OFFSET 100000000000000LL

using namespace std;

long long get_triangular_number(long long x) {
    long long lo = 1, hi = ceil(sqrt(2 * x));
    while(lo <= hi) {
        long long mid = (lo + hi) / 2;
        long long sum = (mid * (mid + 1)) / 2;
        if(sum >= x) {
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return lo;
}

char get_char(const string& seed, long long pos) {
    if(pos <= seed.size()) return seed[pos - 1];
    long long n = get_triangular_number(pos - seed.size());
    long long sum = (n * (n + 1)) / 2;
    long long last = ((n - 1) * n) / 2;
    long long diff = pos - seed.size() - last;
    return get_char(seed, 2 * n - diff);
}

int main() {
    string seed;
    long long start;
    int length;
    cin.ignore(6); cin >> seed;
    cin.ignore(16); cin >> start;
    cin.ignore(17); cin >> length;
    start += OFFSET;
    for(int i = 0; i < length; ++i) {
        cout << get_char(seed, start + i);
    }
    cout << endl;
}
