#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdio>
#include <map>
#include <string>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    vector<string> code;
    map<string, char> dict = {
        {"....*", '@'},
        {"...*.", ' '},
        {"...**", '.'},
        {"..*..", ','},
        {"..*.*", ':'},
        {"..**.", 'a'},
        {"..***", 'b'},
        {".*...", 'c'},
        {".*..*", 'd'},
        {".*.*.", 'e'},
        {".*.**", 'f'},
        {".**..", 'g'},
        {".**.*", 'h'},
        {".***.", 'i'},
        {".****", 'j'},
        {"*....", 'k'},
        {"*...*", 'l'},
        {"*..*.", 'm'},
        {"*..**", 'n'},
        {"*.*..", 'o'},
        {"*.*.*", 'p'},
        {"*.**.", 'q'},
        {"*.***", 'r'},
        {"**...", 's'},
        {"**..*", 't'},
        {"**.*.", 'u'},
        {"**.**", 'v'},
        {"***..", 'w'},
        {"***.*", 'x'},
        {"****.", 'y'},
        {"*****", 'z'},
    };

    string rowString;
    if (!getline(cin, rowString)) return 0;

    int d = rowString.length();
    int z = (d - 1) / 5;

    for (int i = 0; i < 5 * z; i++){ 
        string temp;
        if (!getline(cin, temp)) break; 

        if (temp.empty()) continue;

        string temp2 = "";
        string temp3 = "";

        if (temp.length() > 0) temp.erase(0, 1);

        for (int k = 0; k < z; k++){
            string sym = "";
            for (int j = 0; j < 5; j++){
                int index = (k * 5) + j;
                if (index < temp.length()){
                    sym += temp[index];
                }
            }
            code.push_back(sym);
        }
    }

    string result;
    bool t = false;

    for (int i = 0; i < (int)code.size(); i++){
        auto it = dict.find(code[i]);
        if (it != dict.end()){
            if (it->first == "....*"){
                t = true;
            }
            else{
                if (t){
                    result += (char)toupper(it->second);
                    t = false;
                }
                else{
                    result += it->second;
                }
            }
        }
    }
    cout << result << endl;
    return 0;
}