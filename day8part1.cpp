#include <iostream>
#include <string>

using namespace std;

int main() {
    string seed;
    int start;
    int length;
    cin.ignore(6); cin >> seed;
    cin.ignore(16); cin >> start;
    cin.ignore(17); cin >> length;
    int step = 0;
    while(seed.size() < start + length) {
        string piece = seed.substr(step, step + 1);
        reverse(piece.begin(), piece.end());
        seed += piece;
        step += 1;
    }
    string password = seed.substr(start - 1, length);
    cout << password << endl;
}
