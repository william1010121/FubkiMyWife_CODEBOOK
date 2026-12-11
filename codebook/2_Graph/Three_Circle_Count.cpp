pair<ll, ll> count_c3_c4(int n, const vector<pii> &ed) {
  vector<vector<int>> G(n), D(n); // 0-base simple undir
  for (auto [u, v] : ed) G[u].pb(v), G[v].pb(u);
  auto gt = [&](int u, int v) {
    return pair(SZ(G[u]), u) > pair(SZ(G[v]), v); };
  for (auto [u, v] : ed)
    gt(u, v) ? D[u].pb(v) : D[v].pb(u);
  vector<int> cnt(n); ll c3 = 0, c4 = 0; // O(m sqrt m)
  for (int u = 0; u < n; ++u) { // 3-cycle: u->v->w & u->w
    for (int v : D[u]) cnt[v] = 1;
    for (int v : D[u]) for (int w : D[v]) c3 += cnt[w];
    for (int v : D[u]) cnt[v] = 0;
  }
  for (int u = 0; u < n; ++u) { // 4-cycle: u is max rank
    for (int v : D[u]) for (int w : G[v])
      if (gt(u, w)) c4 += cnt[w]++;
    for (int v : D[u]) for (int w : G[v]) cnt[w] = 0;
  } return {c3, c4}; }
