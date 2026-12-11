struct ZKWGraph { // leaf i is sz + i; 2*sz nodes total
  int sz; vector<vector<int>> g;
  ZKWGraph(int n) : sz(bit_ceil(max(n, 1) + 0u)),
    g(2 * sz) {
    for (int u = 1; u < sz; ++u)
      g[u] = {u << 1, u << 1 | 1}; }
  void add_range(int u, int l, int r) { // u -> [l, r)
    for (l += sz, r += sz; l < r; l >>= 1, r >>= 1) {
      if (l & 1) g[u].pb(l++);
      if (r & 1) g[u].pb(--r); } } };
