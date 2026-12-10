struct BCC { // multi-edges OK; ignore loops
  int n, dft = 0, ecnt = 0, nbcc = 0;
  vector<int> low, dfn, bln, stk, is_ap, cir;
  vector<vector<pii>> G; vector<vector<int>> bcc, nG;
  void make_bcc(int u) {
    auto &b = bcc.emplace_back();
    for (int x = -1; x != u; stk.pop_back())
      x = stk.back(), bln[x] = nbcc, b.pb(x);
    ++nbcc; }
  void dfs(int u, int pe) {
    int ch = 0; low[u] = dfn[u] = ++dft, stk.pb(u);
    for (auto [v, e] : G[u]) if (!dfn[v]) {
      dfs(v, e), ++ch, low[u] = min(low[u], low[v]);
      if (dfn[u] <= low[v])
        is_ap[u] = 1, bln[u] = nbcc,
        make_bcc(v), bcc.back().pb(u);
    } else if (e != pe && dfn[v] < dfn[u])
      low[u] = min(low[u], dfn[v]);
    if (pe < 0 && ch < 2) is_ap[u] = 0;
    if (pe < 0 && !ch) make_bcc(u); }
  BCC(int n): n(n), low(n), dfn(n), bln(n), is_ap(n),
    G(n) {}
  void add_edge(int u, int v) {
    G[u].pb({v, ecnt}), G[v].pb({u, ecnt++}); }
  void solve() { // edges first; IDs [0,n)
    for (int i = 0; i < n; ++i) if (!dfn[i]) dfs(i, -1); }
  void block_cut_tree() { // call once after solve
    int base = nbcc; cir.assign(base, 1);
    for (int i = 0; i < n; ++i)
      if (is_ap[i]) bln[i] = nbcc++;
    nG.assign(nbcc, {}); // <=max(n,2n-2) nodes; bln[i]: id
    for (int i = 0; i < base; ++i) for (int j : bcc[i])
      if (is_ap[j]) nG[i].pb(bln[j]), nG[bln[j]].pb(i); }
};
