struct PST { // values [0, m); node 0 = empty tree
  struct N { int l = 0, r = 0, s = 0; };
  int m; vector<N> t; // reserve n * (bit_width(m) + 2)
  PST(int m, int cap = 0) : m(m), t(1) { t.reserve(cap); }
  int upd(int o, int l, int r, int p, int v) {
    int u = SZ(t); N cur = t[o]; t.pb(cur); t[u].s += v;
    if (r - l == 1) return u;
    int mid = (l + r) >> 1, c;
    if (p < mid) c = upd(t[o].l, l, mid, p, v), t[u].l = c;
    else c = upd(t[o].r, mid, r, p, v), t[u].r = c;
    return u; }
  int upd(int o, int p, int v = 1) {
    return upd(o, 0, m, p, v); }
  int kth(int u, int v, int k) const { // 1-based on v - u
    int l = 0, r = m;
    while (r - l > 1) {
      int md = (l + r) >> 1, c = t[t[v].l].s - t[t[u].l].s;
      if (k <= c) u = t[u].l, v = t[v].l, r = md;
      else k -= c, u = t[u].r, v = t[v].r, l = md; }
    return l; }
  int qry(int o, int x) const { // count of values < x
    int l = 0, r = m, res = 0;
    while (o && r - l > 1) {
      int md = (l + r) >> 1;
      if (x <= md) o = t[o].l, r = md;
      else res += t[t[o].l].s, o = t[o].r, l = md; }
    return x >= r ? res + t[o].s : res; }
};
