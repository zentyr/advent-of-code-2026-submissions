#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    vector<string> input;
    string line;
    while(cin >> line) {
        input.emplace_back(line);
    }
    int ans = 0;
    for(const auto& barcode : input) {
        int i;
        for(i = 1; i <= barcode.size(); ++i) {
            bool ok = true;
            string code = barcode.substr(0, i);
            for(int j = 0; j < barcode.size(); ++j) {
                if(code[j % i] == '?') {
                    code[j % i] = barcode[j];
                }
                ok = barcode[j] == '?' || barcode[j] == code[j % i];
                if(!ok) break;
            }
            if(ok) break;
        }
        ans += i;
    }
    cout << ans << endl;
}
