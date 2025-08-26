#include <iostream>
#include <set>
#include <map>
using namespace std;

int main() {
  ios::sync_with_stdio(0);
  cin.tie(0);

  long long n, m;
  cin >> n >> m;
  set<long long> c1, c2;
  map<char, long long> cnt;
  for (long long i = 0; i < n; i++) {
    for (long long j = 0; j < m; j++) {
      char c;
      cin >> c;
      cnt[c]++;
      if (c == '.') continue;
      c1.insert(i);
      c2.insert(j);
    }
  }
  cout << cnt['C'] << ' ' << cnt['F'] << ' ' << cnt['V'] << '\n';
  cout << n - c1.size() << '\n';
  cout << m - c2.size() << '\n';
  cout << (5 * cnt['C']) + (3 * cnt['F']) + (2 * cnt['V']) << '\n';

  return 0;
}
