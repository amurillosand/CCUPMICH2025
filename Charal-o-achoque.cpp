#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

const int MAX_N = 1505;

string inputString, goodChars;
int badPrefix[MAX_N];
int strLength, maxBad;

struct Trie {
  vector< map<char, int> > trie;

  Trie() {
    newNode();
  }

  int newNode() {
    trie.push_back(map<char, int>());
    return trie.size() - 1;
  }

  int insert(const string& s, int left, int right, int node = 0) {
    int added = 0;
    for (int i = left; i <= right; ++i) {
      if (!trie[node].count(s[i])) {
        added++;
        trie[node][s[i]] = newNode();
      }
      node = trie[node][s[i]];
    }
    return added;
  }
};

bool isGoodChar(char c) {
  return goodChars[c - 'a'] == '1';
}

int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  cin >> inputString >> goodChars >> maxBad;
  strLength = inputString.size();
  inputString = "$" + inputString;

  for (int i = 1; i <= strLength; ++i) {
    badPrefix[i] = badPrefix[i - 1] + (!isGoodChar(inputString[i]));
  }

  int left = 1, right = 1;
  int answer = 0;
  Trie trie;
  while (left <= strLength) {
    while (right + 1 <= strLength && badPrefix[right + 1] - badPrefix[left - 1] <= maxBad) {
      right++;
    }
    answer += trie.insert(inputString, left, right);
    left++;
  }

  cout << answer << '\n';
  return 0;
}
