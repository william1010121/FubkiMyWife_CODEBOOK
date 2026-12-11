void centroid_decomp(const auto &g, auto &&solve) {
  int n = (int)g.size();
  vector<int> sz(n); vector<char> d(n);
  auto to = [](auto e) { // int or pair<int, W>
    if constexpr (requires { e.first; }) return e.first;
    else return e; };
  auto gsz = [&](auto &&self, int u, int p) -> int {
    sz[u] = 1;
    for (auto e : g[u]) if (int v = to(e); v != p && !d[v])
      sz[u] += self(self, v, u);
    return sz[u]; };
  auto cen = [&](auto &&self, int u, int p,
                 int tot) -> int {
    for (auto e : g[u]) if (int v = to(e); v != p && !d[v])
      if (sz[v] * 2 > tot) return self(self, v, u, tot);
    return u; };
  auto run = [&](auto &&self, int s) -> void {
    int c = cen(cen, s, -1, gsz(gsz, s, -1)); d[c] = 1;
    auto dfs = [&](auto &&go, int u, int p,
                   auto &f) -> void {
      for (auto e : g[u])
        if (int v = to(e); v != p && !d[v] && f(v, u, e))
          go(go, v, u, f); };
    solve(c, [&](auto e, auto &&f) {
      auto step = [&](int v, int p, auto ed) {
        if constexpr (is_void_v<decltype(f(v, p, ed))>)
          return f(v, p, ed), true;
        else return f(v, p, ed); };
      if (int v = to(e); !d[v] && step(v, c, e))
        dfs(dfs, v, c, step); });
    for (auto e : g[c]) if (int v = to(e); !d[v])
      self(self, v); };
  if (n) run(run, 0); }
