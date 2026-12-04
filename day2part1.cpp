#include <iostream>
#include <string>

using namespace std;

const string waypoints = "roygbv";

int main() {
    string input;
    cin >> input;
    input = "r" + input;
    int distance = 0;
    for(int i = 0; i < input.size() - 1; ++i) {
        int p1 = waypoints.find(input[i]);
        int p2 = waypoints.find(input[i + 1]);
        if(p1 < p2) {
            distance += p2 - p1;
        } else {
            distance += waypoints.size() - (p1 - p2);
        }
    }
    cout << distance << endl;
}
