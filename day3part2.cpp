#include <iostream>
#include <string>

using namespace std;

bool has(const vector<string>& grid, int x, int y, char ch) {
    return x < grid.size() && y < grid[x].size() && grid[x][y] == ch;
}

int main() {
    vector<string> grid;
    string line;
    while(cin >> line) {
        grid.emplace_back(line);
    }
    int ans = 0;
    for(int i = 0; i < grid.size(); ++i) {
        for(int j = 0; j < grid.size(); ++j) {
            for(int k = 0; i + k < grid.size() && j + k < grid[i + k].size(); ++k) {
                for(int l = 0; l < k; ++l) {
                    if(grid[i][j + l] == '#') {
                        int x2 = i + (k - l), y2 = j;
                        int x3 = i + l, y3 = j + k;
                        int x4 = i + k, y4 = j + (k - l);
                        ans += has(grid, x2, y2, '#') && has(grid, x3, y3, '#') && has(grid, x4, y4, '#');
                    }
                }
            }
        }
    }
    cout << ans << endl;
}
