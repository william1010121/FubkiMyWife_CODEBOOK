struct HLD { // 0-base, edge=true skips LCA (deeper node)
  int n, tim = 0; vector<vector<int>> g;
  vector<int> sz, dep, par, top, in, out, rev;
  HLD(int n = 0) : n(n), g(n), sz(n), dep(n), par(n, -1),
    top(n), in(n), out(n), rev(n) {}
  void add_edge(int u, int v) { g[u].pb(v), g[v].pb(u); }
  void build(int root = 0) {
    if (!n) return;
    auto dfs_sz = [&](auto &&self, int u, int p) -> void {
      par[u] = p, sz[u] = 1;
      if (p != -1) erase(g[u], p);
      for (int &v : g[u]) {
        dep[v] = dep[u] + 1, self(self, v, u);
        sz[u] += sz[v];
        if (sz[v] > sz[g[u][0]]) swap(v, g[u][0]); } };
    auto dfs_hld = [&](auto &&self, int u) -> void {
      in[u] = tim++, rev[in[u]] = u;
      for (int v : g[u])
        top[v] = v == g[u][0] ? top[u] : v, self(self, v);
      out[u] = tim; };
    tim = 0, dep[root] = 0, top[root] = root;
    dfs_sz(dfs_sz, root, -1), dfs_hld(dfs_hld, root); }
  int lca(int u, int v) const {
    while (top[u] != top[v]) {
      if (dep[top[u]] < dep[top[v]]) swap(u, v);
      u = par[top[u]]; }
    return dep[u] < dep[v] ? u : v; }
  void path(int u, int v, bool edge, auto &&f) const {
    while (top[u] != top[v]) {
      if (dep[top[u]] < dep[top[v]]) swap(u, v);
      f(in[top[u]], in[u] + 1), u = par[top[u]]; }
    if (dep[u] > dep[v]) swap(u, v);
    if (in[u] + edge <= in[v])
      f(in[u] + edge, in[v] + 1); }
  void path_dir(int u, int v, bool edge, auto &&f) const {
    vector<pii> dn; // emits [l, r) + up-flag along u -> v
    while (top[u] != top[v]) {
      if (dep[top[u]] > dep[top[v]])
        f(in[top[u]], in[u] + 1, true), u = par[top[u]];
      else dn.pb({in[top[v]], in[v] + 1}), v = par[top[v]];
    }
    if (dep[u] > dep[v]) f(in[v] + edge, in[u] + 1, true);
    else if (in[u] + edge <= in[v])
      dn.pb({in[u] + edge, in[v] + 1});
    for (auto [l, r] : dn | views::reverse)
      f(l, r, false); }
  pii subtree(int u, bool edge = false) const {
    return {in[u] + edge, out[u]}; } };
