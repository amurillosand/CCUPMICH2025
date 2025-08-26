#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

using lli = long long;

int main() {
  ios::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  lli n, k;
  cin >> n >> k;
  vector<vector<lli>> a(n, vector<lli>(3));
  for (lli i = 0; i < n; i++) {
    cin >> a[i][2] >> a[i][1] >> a[i][0];
  }

  vector<lli> sum(3, 0);
  lli ans = 0;
  lli r = 0;

  for (lli i = 0; i < n; i++) {
    r = max(r, i);
    while (r < n && max({ sum[0] + a[r][0] - k, sum[1] + a[r][1] - 2 * k, sum[2] + a[r][2] - 2 * k }) <= 0) {
      sum[0] += a[r][0];
      sum[1] += a[r][1];
      sum[2] += a[r][2];
      r++;
    }
    ans = max(ans, r - i);
    if (i < r) {
      sum[0] -= a[i][0];
      sum[1] -= a[i][1];
      sum[2] -= a[i][2];
    }
  }

  cout << ans << '\n';
  return 0;
}
