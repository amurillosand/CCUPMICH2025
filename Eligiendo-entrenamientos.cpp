#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

long long eval(long long a, long long x, long long y) {
  return (a + x) * (a + y);
}

int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);


  int n, q;
  cin >> n >> q;
  vector<pair<long long, long long>> arr(n);

  for (int i = 0; i < n; i++) {
    cin >> arr[i].first;
    arr[i].second = i + 1;
  }

  sort(arr.begin(), arr.end());

  for (int i = 0; i < q; i++) {
    long long x, y;
    cin >> x >> y;
    long long left = 0;
    long long right = n - 1;

    while (left < right) {
      if (right == left + 1) {
        if (eval(arr[right].first, x, y) < eval(arr[left].first, x, y)) {
          left = right;
          break;
        }
        else break;
      }
      if (right == left + 2) {
        if (eval(arr[right].first, x, y) < eval(arr[left].first, x, y) && eval(arr[right].first, x, y) < eval(arr[left + 1].first, x, y)) {
          left = right;
          break;
        }
        else {
          if (eval(arr[left + 1].first, x, y) < eval(arr[left].first, x, y)) {
            left = left + 1;
            break;
          }
          else break;
        }
      }
      long long t1 = (right - left + 1) / 3 + left;
      long long t2 = ((right - left + 1) / 3) * 2 + left;
      long long eval_t1 = eval(arr[t1].first, x, y);
      long long eval_t2 = eval(arr[t2].first, x, y);

      if (eval_t1 < eval_t2) {
        right = t2;
      }
      else {
        left = t1;
      }
    }
    cout << arr[left].second << " ";
  }
  cout << '\n';

  return 0;
}
