#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

vector<int> dijkstra(int s, const vector<vector<pair<int, int>>>& adj) {
  int n = adj.size() - 1;
  vector<int> dist(n + 1, INF);
  vector<bool> marked(n + 1, false);
  dist[s] = 0;
  priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
  pq.push({ 0, s });
  while (!pq.empty()) {
    int u = pq.top().second;
    pq.pop();
    if (marked[u]) continue;
    marked[u] = true;
    for (const auto& e : adj[u]) {
      int v = e.first, w = e.second;
      if (dist[u] + w < dist[v]) {
        dist[v] = dist[u] + w;
        pq.push({ dist[v], v });
      }
    }
  }
  dist[s] = INF;
  return dist;
}

int main() {
  ios::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  int n, m, k;
  cin >> n >> m >> k;

  vector<vector<pair<int, int>>> adj(n + 1);
  for (int i = 0; i < m; i++) {
    int v, u, w;
    cin >> v >> u >> w;
    adj[v].push_back({ u, w });
    adj[u].push_back({ v, w });
  }

  vector<int> sources(k);
  for (int i = 0; i < k; i++) cin >> sources[i];
  sort(sources.begin(), sources.end());

  unordered_map<int, vector<int>> D;
  D[1] = dijkstra(1, adj);
  for (int i : sources) D[i] = dijkstra(i, adj);

  int v = sources.front(), d = D[1][v];
  for (int i : sources) {
    if (D[1][i] < d) {
      d = D[1][i];
      v = i;
    }
  }
  int ans = INF;
  for (int u : sources) {
    if (v == u) continue;
    ans = min(ans, D[v][u] + D[u][1]);
  }
  cout << ans + D[1][v] << "\n";
  return 0;
}
