#include <algorithm>
#include <iostream>
#include <string>

using namespace std;

const string waypoints = "roygbv";

int distance(const string& instr) {
    string _instr = "r" + instr;
    int distance = 0;
    for(int i = 0; i < _instr.size() - 1; ++i) {
        int p1 = waypoints.find(_instr[i]);
        int p2 = waypoints.find(_instr[i + 1]);
        if(p1 < p2) {
            distance += p2 - p1;
        } else {
            distance += waypoints.size() - (p1 - p2);
        }
    }
    return distance;
}

int main() {
    string input;
    cin >> input;
    vector<int> counts (26, 0);
    for(char ch : input) {
        counts[ch-'a']++;
    }
    int max_distance = 0;
    string order = waypoints;
    do {
        string instr = "";
        for(char ch : order) {
            for(int i = 0; i < counts[ch-'a']; ++i) {
                instr += ch;
            }
        }
        max_distance = max(max_distance, distance(instr));
    } while (next_permutation(order.begin(), order.end()));
    cout << max_distance << endl;
}
