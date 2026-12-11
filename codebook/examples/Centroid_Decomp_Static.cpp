vector<int> cnt(k + 1); vector<int> dep(n); // 0-base
cnt[0] = 1; ll pairs = 0; // g: vector<vector<int>>
centroid_decomp(g, [&](int c, auto dfs) { // dist == k
  vector<int> sub; vector<int> all_d; dep[c] = 0;
  for (int v : g[c]) { sub.clear();
    dfs(v, [&](int u, int p, int) { // false prunes
      if ((dep[u] = dep[p] + 1) > k) return false;
      sub.pb(dep[u]); return true; });
    for (int x : sub) pairs += cnt[k - x];
    for (int x : sub) ++cnt[x], all_d.pb(x); }
  for (int x : all_d) cnt[x] = 0; });
// weighted wg: vector<vector<pair<int, ll>>> (void OK)
vector<ll> dist(n);
centroid_decomp(wg, [&](int c, auto dfs) { dist[c] = 0;
  for (auto e : wg[c]) dfs(e, [&](int u, int p, auto ed) {
    dist[u] = dist[p] + ed.Y; }); });
