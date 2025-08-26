#include <bits/stdc++.h>
using namespace std;

using lli = long long;
const int N = 150005, M = 305;

int n, m, d, a[M];
lli b[M], t[M], dp[2][N];

int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);


  cin >> n >> m >> d;
  for (int i = 0; i < m; ++i) {
    cin >> a[i] >> b[i] >> t[i];
    a[i]--; // Convert to 0-indexed
  }

  // Initialize the dp for first event
  for (int i = 0; i < n; ++i)
    dp[0][i] = b[0] - abs(a[0] - i);

  for (int i = 1; i < m; ++i) {
    int cur = i & 1, prev = cur ^ 1;
    deque<int> dq;
    int reach = min((lli)n, (t[i] - t[i - 1]) * 1LL * d);
    int l = 0, r = 0;

    for (int j = 0; j < n; ++j) {
      while (r < n && r <= j + reach) {
        while (!dq.empty() && dp[prev][dq.back()] <= dp[prev][r])
          dq.pop_back();
        dq.push_back(r++);
      }
      while (!dq.empty() && dq.front() < j - reach)
        dq.pop_front();
      dp[cur][j] = dp[prev][dq.front()] + b[i] - abs(a[i] - j);
    }
  }

  lli res = *max_element(dp[(m - 1) & 1], dp[(m - 1) & 1] + n);
  cout << res << '\n';

  return 0;
}