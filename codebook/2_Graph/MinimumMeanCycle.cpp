ll road[N][N]; // absent = INF
struct MinimumMeanCycle {
  ll dp[N + 1][N]; int n;
  static bool less_frac(pll a, pll b) { // denoms > 0
    return (__int128)a.first * b.second <
           (__int128)b.first * a.second; }
  pll solve() {
    vector<vector<pair<int, ll>>> es(n);
    for (int u = 0; u < n; ++u) for (int v = 0; v < n; ++v)
      if (road[u][v] < INF)
        es[u].emplace_back(v, road[u][v]);
    fill_n(dp[0], n, 0); // any vertex may start
    for (int k = 1; k <= n; ++k) { fill_n(dp[k], n, INF);
      for (int u = 0; u < n; ++u)
        if (ll d = dp[k - 1][u]; d < INF)
          for (auto [v, w] : es[u])
            dp[k][v] = min(dp[k][v], d + w); }
    vector<pll> high(n); vector<int> act;
    for (int v = 0; v < n; ++v) if (dp[n][v] < INF)
      high[v] = {dp[n][v], n}, act.push_back(v);
    for (int k = 1; k < n; ++k) for (int v : act)
      if (dp[k][v] < INF)
        if (pll cur{dp[n][v] - dp[k][v], n - k};
            less_frac(high[v], cur)) high[v] = cur;
    pll ans = {-1, -1}; // (-1,-1) if acyclic
    for (int v : act)
      if (ans.second < 0 || less_frac(high[v], ans))
        ans = high[v];
    if (ans.second < 0) return ans;
    auto [p, q] = ans; ll g = gcd(p, q);
    return {p / g, q / g}; }
  void init(int _n) { n = _n; } };
