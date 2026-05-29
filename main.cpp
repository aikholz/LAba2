#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>

using namespace std;

struct Bill {
    int value;
    int count;
};

vector<vector<int>> allSets;
vector<int> current;
vector<Bill> wallet;

void searchSets(int idx, int remaining) {
    if (remaining == 0) {
        allSets.push_back(current);
        return;
    }
    if (idx >= wallet.size()) return;
    
    int maxTake = min(wallet[idx].count, remaining / wallet[idx].value);
    for (int take = 0; take <= maxTake; take++) {
        current[idx] = take;
        searchSets(idx + 1, remaining - take * wallet[idx].value);
    }
    current[idx] = 0;
}

int main() {
    ifstream inFile("input.json");
    if (!inFile.is_open()) {
        cerr << "error" << endl;
        return 1;
    }
    
    string text;
    string line;
    while (getline(inFile, line)) {
        text += line;
    }
    inFile.close();
    
    wallet.clear();
    
    for (size_t i = 0; i < text.size(); i++) {
        if (text[i] == '[') {
            i++;
            while (i < text.size() && (text[i] < '0' || text[i] > '9')) i++;
            
            int value = 0;
            while (i < text.size() && text[i] >= '0' && text[i] <= '9') {
                value = value * 10 + (text[i] - '0');
                i++;
            }
            
            while (i < text.size() && text[i] != ',') i++;
            i++;
            
            while (i < text.size() && (text[i] < '0' || text[i] > '9')) i++;
            
            int count = 0;
            while (i < text.size() && text[i] >= '0' && text[i] <= '9') {
                count = count * 10 + (text[i] - '0');
                i++;
            }
            
            wallet.push_back({value, count});
        }
    }
    
    int amount = 0;
    size_t amountPos = text.find("\"amount\"");
    if (amountPos != string::npos) {
        size_t colonPos = text.find(':', amountPos);
        if (colonPos != string::npos) {
            size_t numStart = colonPos + 1;
            while (numStart < text.size() && (text[numStart] < '0' || text[numStart] > '9')) numStart++;
            
            while (numStart < text.size() && text[numStart] >= '0' && text[numStart] <= '9') {
                amount = amount * 10 + (text[numStart] - '0');
                numStart++;
            }
        }
    }
    
    string strategy = "";
    size_t stratPos = text.find("\"strategy\"");
    if (stratPos != string::npos) {
        size_t colonPos = text.find(':', stratPos);
        if (colonPos != string::npos) {
            size_t quote1 = text.find('"', colonPos + 1);
            if (quote1 != string::npos) {
                size_t quote2 = text.find('"', quote1 + 1);
                if (quote2 != string::npos) {
                    strategy = text.substr(quote1 + 1, quote2 - quote1 - 1);
                }
            }
        }
    }
    
    if (wallet.empty()) {
        cerr << "error" << endl;
        return 1;
    }
    
    if (amount == 0) {
        cerr << "error" << endl;
        return 1;
    }
    
    if (strategy.empty()) {
        cerr << "error" << endl;
        return 1;
    }
    
    sort(wallet.begin(), wallet.end(), [](const Bill& a, const Bill& b) {
        return a.value < b.value;
    });
    
    allSets.clear();
    current.assign(wallet.size(), 0);
    searchSets(0, amount);
    
    vector<Bill> result;
    
    if (allSets.empty()) {
        result = {};
    }
    else if (strategy == "MAX") {
        int bestIdx = 0;
        int bestVal = -1;
        int bestCnt = -1;
        
        for (size_t s = 0; s < allSets.size(); s++) {
            int maxVal = -1;
            int maxCnt = -1;
            for (size_t i = 0; i < wallet.size(); i++) {
                if (allSets[s][i] > 0 && wallet[i].value > maxVal) {
                    maxVal = wallet[i].value;
                    maxCnt = allSets[s][i];
                }
            }
            
            if (maxVal > bestVal || (maxVal == bestVal && maxCnt > bestCnt)) {
                bestVal = maxVal;
                bestCnt = maxCnt;
                bestIdx = s;
            }
        }
        
        for (size_t i = 0; i < wallet.size(); i++) {
            if (allSets[bestIdx][i] > 0) {
                result.push_back({wallet[i].value, allSets[bestIdx][i]});
            }
        }
    }
    else if (strategy == "MIN") {
        int bestIdx = 0;
        int bestVal = INT_MAX;
        int bestCnt = -1;
        
        for (size_t s = 0; s < allSets.size(); s++) {
            int minVal = INT_MAX;
            int minCnt = -1;
            for (size_t i = 0; i < wallet.size(); i++) {
                if (allSets[s][i] > 0 && wallet[i].value < minVal) {
                    minVal = wallet[i].value;
                    minCnt = allSets[s][i];
                }
            }
            
            if (minVal < bestVal || (minVal == bestVal && minCnt > bestCnt)) {
                bestVal = minVal;
                bestCnt = minCnt;
                bestIdx = s;
            }
        }
        
        for (size_t i = 0; i < wallet.size(); i++) {
            if (allSets[bestIdx][i] > 0) {
                result.push_back({wallet[i].value, allSets[bestIdx][i]});
            }
        }
    }
    else if (strategy == "UNIFORM") {
        int bestIdx = 0;
        int bestDiff = INT_MAX;
        
        for (size_t s = 0; s < allSets.size(); s++) {
            int maxCnt = 0;
            int minCnt = INT_MAX;
            
            for (size_t i = 0; i < wallet.size(); i++) {
                int cnt = allSets[s][i];
                if (cnt > maxCnt) maxCnt = cnt;
                if (cnt < minCnt) minCnt = cnt;
            }
            
            int diff = maxCnt - minCnt;
            
            if (diff < bestDiff) {
                bestDiff = diff;
                bestIdx = s;
            }
        }
        
        for (size_t i = 0; i < wallet.size(); i++) {
            if (allSets[bestIdx][i] > 0) {
                result.push_back({wallet[i].value, allSets[bestIdx][i]});
            }
        }
    }
    
    ofstream outFile("output.json");
    if (!outFile.is_open()) {
        cerr << "error" << endl;
        return 1;
    }
    
    outFile << "[\n";
    outFile << "{\n";
    outFile << "  \"dispense\": [";
    
    sort(result.begin(), result.end(), [](const Bill& a, const Bill& b) {
        return a.value < b.value;
    });
    
    for (size_t i = 0; i < result.size(); i++) {
        if (i > 0) outFile << ", ";
        outFile << "[" << result[i].value << ", " << result[i].count << "]";
    }
    
    outFile << "]\n";
    outFile << "}\n";
    outFile << "]" << endl;
    outFile.close();
    
    cout << "create output.json" << endl;
    
    return 0;
}