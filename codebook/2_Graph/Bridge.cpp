struct ECC {
  int n, dft = 0, ecnt = 0, necc = 0;
  vector<int> low, dfn, bln, is_bridge, stk; // bln: ECC id
  vector<vector<pii>> G;
  void dfs(int u, int f) {
    dfn[u] = low[u] = ++dft, stk.pb(u);
    for (auto [v, e] : G[u])
      if (!dfn[v]) dfs(v, e), low[u] = min(low[u], low[v]);
      else if (e != f) low[u] = min(low[u], dfn[v]);
    if (low[u] == dfn[u]) {
      if (f >= 0) is_bridge[f] = 1;
      for (int x = -1; x != u; stk.pop_back())
        bln[x = stk.back()] = necc;
      ++necc; } }
  ECC(int n): n(n), low(n), dfn(n), bln(n), G(n) {}
  void add_edge(int u, int v) {
    G[u].pb({v, ecnt}), G[v].pb({u, ecnt++}); }
  void solve() { is_bridge.resize(ecnt); // edges first
    for (int i = 0; i < n; ++i) if (!dfn[i]) dfs(i, -1); }
};
