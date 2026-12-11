struct ZKWBlock { // bit_ceil DP blocks (static -> dyn)
  int sz;
  ZKWBlock(int n) : sz(bit_ceil(max(n, 1) + 0u)) {}
  void each(int l, int r, auto &&f) const { // [l, r)
    for (l += sz, r += sz; l < r; l >>= 1, r >>= 1) {
      if (l & 1) f(l++);
      if (r & 1) f(--r); } }
  void climb(int i, auto &&f) const { // [L, L + len)
    for (int u = sz + i, len = 1; ; u >>= 1, len <<= 1) {
      f(u, i - len + 1, len); // span(dp).subspan(L, len)
      if (!(u & 1) || u == 1) break; } } }; // || u == 1!
