#include <bits/stdc++.h>
using namespace std;

using lli = long long int;

const lli INF = 1e18;
const int LOG = 19;

struct SparseTable {
  vector<vector<lli>> sp;
  int n;

  SparseTable(int n) : n(n) {
    sp = vector<vector<lli>>(n + 1, vector<lli>(LOG, 0));
  }

  SparseTable(int n, vector<lli>& a) : n(n) {
    sp = vector<vector<lli>>(n + 1, vector<lli>(LOG, 0));
    for (lli i = 0; i < n; i++) sp[i][0] = a[i];
  }

  void build() {
    for (int b = 1; b < LOG; b++) {
      for (int i = 0; i < n - (1 << b) + 1; i++) {
        sp[i][b] = min(sp[i][b - 1], sp[i + (1 << (b - 1))][b - 1]);
      }
    }
  }

  lli query(int l, int r) {
    int lg = log2(r - l + 1);
    return min(sp[l][lg], sp[r - (1 << lg) + 1][lg]);
  }
};

int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  lli n;
  cin >> n;

  vector<lli> a(n);
  for (lli i = 0; i < n; i++) {
    cin >> a[i];
  }

  SparseTable st(n);
  for (lli i = 0; i < n; i++) {
    st.sp[i][0] = a[i] - i * 2ll;
  }

  st.build();

  vector<lli> dp1(n + 1, 0), dp2(n + 1, 0);

  for (lli i = n - 1; i >= 0; i--) {
    lli left = i + 1, right = n - 1;

    while (left <= right) {
      lli mid = (left + right) / 2;
      if (st.query(i + 1, mid) + i * 2ll > 0) {
        left = mid + 1;
      } else {
        right = mid - 1;
      }
    }

    dp1[i] = left - i;
    lli ls = (right - i);

    if (left < n && a[left] > ls) {
      dp1[i] += dp2[left];
    }

    left = i + 1;
    right = n - 1;

    while (left <= right) {
      lli mid = (left + right) / 2;
      if (st.query(i + 1, mid) + i * 2ll - a[i] * 2ll > 0) {
        left = mid + 1;
      } else {
        right = mid - 1;
      }
    }

    dp2[i] = left - i;
    ls = (right - i + a[i]);

    if (left < n && a[left] > ls) {
      dp2[i] += dp2[left];
    }
  }

  cout << accumulate(dp1.begin(), dp1.end(), 0ll) << '\n';

  return 0;
}
