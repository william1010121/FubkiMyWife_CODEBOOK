ZKWBlock zb(n); vector<ll> dp(n); // count dp[j] <= x
vector<vector<ll>> ds(2 * zb.sz); // offline: ops[u]
for (int i = 0; i < n; ++i) { ll cnt = 0;
  zb.each(L[i], R[i], [&](int u) {
    cnt += ranges::upper_bound(ds[u], x) - ds[u].begin();
  }); dp[i] = cnt;
  zb.climb(i, [&](int u, int st, int len) {
    auto b = span(dp).subspan(st, len);
    ds[u] = {ALL(b)}; ranges::sort(ds[u]); }); }
