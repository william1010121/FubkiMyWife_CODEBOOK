pair<ll, vector<int>> tsp(const vector<vector<ll>> &d,
                          bool cycle = true) {
  int n = SZ(d), F = (1 << n) - 1;
  if (n == 1) return {0, {0}};
  vector<ll> dp(size_t(n) << n, INF); // dp[s*n+v]
  for (int v = 0; v < (cycle ? 1 : n); ++v) // cycle: 0..0
    dp[(1 << v) * n + v] = 0;
  for (int s = 1; s <= F; ++s)
    for (int v = 0; v < n; ++v) if (dp[s*n+v] < INF)
      for (int u = 0; u < n; ++u)
        if (!(s >> u & 1) && d[v][u] < INF) {
          ll &t = dp[(s | 1 << u) * n + u];
          t = min(t, dp[s*n+v] + d[v][u]); }
  auto end = [&](int v) {
    return dp[F*n+v] < INF && (!cycle || d[v][0] < INF)
           ? dp[F*n+v] + (cycle ? d[v][0] : 0) : INF; };
  int v = ranges::min(views::iota(0, n), {}, end);
  ll best = end(v); if (best >= INF) return {INF, {}};
  vector<int> ord = {v};
  for (int s = F, t; (t = s ^ 1 << v); s = t) {
    for (int u = 0; u < n; ++u)
      if ((t >> u & 1) && dp[t*n+u] < INF &&
          d[u][v] < INF &&
          dp[t*n+u] + d[u][v] == dp[s*n+v]) { v=u; break; }
    ord.pb(v); }
  ranges::reverse(ord); return {best, ord}; }
