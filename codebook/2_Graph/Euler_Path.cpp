struct Euler { // circuit iff front()==back()
  int n, m = 0; bool dir; vector<vector<pii>> G;
  Euler(int n, bool dir) : n(n), dir(dir), G(n) {}
  void add_edge(int u, int v) {
    G[u].pb({v, m}); if (!dir) G[v].pb({u, m}); ++m; }
  vector<int> solve(int s) { // vertex seq (m+1), or {}
    vector<int> D(n), it(n), used(m), path, st = {s};
    ++D[s]; // path may start at s
    while (!st.empty()) {
      int u = st.back(); auto &e = G[u];
      while (it[u] < SZ(e) && used[e[it[u]].Y]) ++it[u];
      if (it[u] == SZ(e)) {
        path.pb(u), st.pop_back(); continue; }
      auto [v, id] = e[it[u]++];
      used[id] = 1, --D[u], ++D[v], st.pb(v); }
    if (ranges::min(D) < 0 || SZ(path) != m + 1) return {};
    ranges::reverse(path); return path; }
  vector<int> circuit() { // auto-pick start; {} if none
    if (!n) return {}; int s = 0;
    for (int i = 0; i < n; ++i) if (!G[i].empty()) s = i;
    auto p = solve(s);
    if (p.empty() || p[0] != p.back()) return {};
    return p; } };
