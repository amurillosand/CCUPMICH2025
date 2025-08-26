#include <bits/stdc++.h>
using namespace std;

using ll = long long;

constexpr ll MOD = 1e9 + 7;
constexpr int MXN = 1000005;

vector<ll> primes;
vector<bool> criba;
vector<ll> diffPrimes;
vector<int> rep;

ll gcd(ll a, ll b) {
  return b ? gcd(b, a % b) : a;
}

ll lcm(ll a, ll b) {
  return (!a || !b) ? 0 : a * b / gcd(a, b);
}

ll powm(ll a, ll b) {
  ll res = 1;
  while (b) {
    if (b & 1) res = (res * a) % MOD;
    a = (a * a) % MOD;
    b /= 2;
  }
  return res;
}

ll invm(ll a) {
  return powm(a, MOD - 2);
}

void countDivisores(ll x) {
  vector<ll> v;
  for (auto p : primes) {
    if (p * p > x) break;
    if (x % p == 0) {
      v.push_back(p);
      while (x % p == 0) x /= p;
    }
  }
  if (x > 1) v.push_back(x);
  int z = v.size();
  for (int i = 0; i < (1 << z); ++i) {
    ll cur = 1;
    for (int j = 0; j < z; ++j)
      if (i & (1 << j)) cur *= v[j];
    ++rep[cur];
  }
}

ll countPairs(ll x) {
  return (x * (x - 1LL)) / 2LL;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0);

  criba.assign(MXN, true);
  criba[0] = criba[1] = false;
  for (int i = 2; i * i < MXN; ++i) {
    if (!criba[i]) continue;
    for (int j = i * i; j < MXN; j += i)
      criba[j] = false;
  }
  for (int i = 2; i < MXN; ++i)
    if (criba[i]) primes.push_back(i);

  diffPrimes.assign(MXN, 0);
  for (auto p : primes) {
    for (ll i = p; i < MXN; i += p) {
      ++diffPrimes[i];
    }
  }

  rep.assign(MXN, 0);

  ll n; cin >> n;
  vector<ll> v(n);
  for (auto& x : v) cin >> x;
  fill(rep.begin(), rep.end(), 0);
  for (auto x : v) countDivisores(x);
  ll ans = 0;
  for (int i = 2; i < MXN; ++i) {
    if (rep[i]) {
      if (diffPrimes[i] % 2) ans += countPairs(rep[i]);
      else ans -= countPairs(rep[i]);
    }
  }
  ans = countPairs(n) - ans;
  cout << ans << '\n';

  return 0;
}
