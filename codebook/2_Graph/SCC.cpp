struct SCC { // reverse topo IDs; bln[i]: scc id
  int n, dft = 0, nscc = 0;
  vector<int> low, dfn, bln, instack, stk;
  vector<vector<int>> G;
  void dfs(int u) {
    low[u] = dfn[u] = ++dft, instack[u] = 1, stk.pb(u);
    for (int v : G[u])
      if (!dfn[v]) dfs(v), low[u] = min(low[u], low[v]);
      else if (instack[v]) low[u] = min(low[u], dfn[v]);
    if (low[u] == dfn[u]) {
      for (int x = -1; x != u; stk.pop_back())
        instack[x = stk.back()] = 0, bln[x] = nscc;
      ++nscc; } }
  SCC(int n): n(n), low(n), dfn(n), bln(n), instack(n),
    G(n) {}
  void add_edge(int u, int v) { G[u].pb(v); }
  void solve() { // add edges first; IDs [0,n)
    for (int i = 0; i < n; ++i) if (!dfn[i]) dfs(i); }
};
