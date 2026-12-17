#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    vector<string> grid;
    string line;
    while(cin >> line) {
        grid.emplace_back(line);
    }
    int ans = 0;
    for(int i = 0; i < grid.size(); ++i) {
        for(int j = 0; j < grid[i].size(); ++j) {
            if(grid[i][j] != '#') continue;
            for(int k = i; k < grid.size(); ++k) {
                for(int l = j; l < grid[k].size(); ++l) {
                    if(grid[k][l] != '#') continue;
                    int dx = k - i, dy = l - j;
                    if(dx == 0 || dy == 0 || dx != dy) continue;
                    int x1 = i + dx, y1 = j;
                    int x2 = i, y2 = j + dy;
                    bool bottomLeft = x1 < grid.size() && y1 < grid[x1].size() && grid[x1][y1] == '#';
                    bool topRight = x2 < grid.size() && y2 < grid[x2].size() && grid[x2][y2] == '#';
                    ans += bottomLeft && topRight;
                }
            }
        }
    }
    cout << ans << endl;
}
