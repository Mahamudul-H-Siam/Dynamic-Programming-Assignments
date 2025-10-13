#include <iostream>
#include <string>
using namespace std;

bool isInDict(string dict[], int dictSize, string word) {
    for (int i = 0; i < dictSize; i++) {
        if (dict[i] == word) return true;
    }
    return false;
}

void wordBreakDP(string dict[], int dictSize, string word) {
    int n = word.size();
    bool dp[100] = {false};

    dp[0] = true; 

    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) {
            if (dp[j] && isInDict(dict, dictSize, word.substr(j, i - j))) {
                dp[i] = true;
                break;
            }
        }
    }

    if (dp[n]) {
        cout << "The word can be segmented using the dictionary." << endl;
    } else {
        cout << "The word cannot be segmented using the dictionary." << endl;
    }
}

int main() {
    string dict[] = { "this", "th", "is", "famous", "Word", "break", "b", "r", "e", "a", "k", "br", "bre", "brea", "ak", "problem" };
    int dictSize = 16;

    string word = "Wordbreakproblem";

    wordBreakDP(dict, dictSize, word);

    return 0;
}
