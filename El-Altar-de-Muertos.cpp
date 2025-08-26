#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

using lli = long long int;

int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  lli n;
  cin >> n;

  vector<lli> numbers(n);
  for (lli i = 0; i < n; ++i) {
    cin >> numbers[i];
  }

  cout << accumulate(numbers.begin(), numbers.end(), 0ll) << '\n';
}
