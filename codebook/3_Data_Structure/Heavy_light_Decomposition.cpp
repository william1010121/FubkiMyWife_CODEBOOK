struct Heavy_light_Decomposition { // 1-base, root 1
  int n, ulink[N], deep[N], mxson[N], w[N], pa[N];
  int t, pl[N], val[N]; // val: vertex data
  Seg seg; vector<int> G[N]; // needs Seg
  void init(int _n) { n = _n, w[0] = 0;
    for (int i = 1; i <= n; ++i) G[i]={}, mxson[i] = 0; }
  void add_edge(int a, int b) { G[a].pb(b), G[b].pb(a); }
  void dfs(int u, int f, int d) {
    w[u] = 1, pa[u] = f, deep[u] = d;
    for (int i : G[u]) if (i != f) {
      dfs(i, u, d + 1), w[u] += w[i];
      if (w[i] > w[mxson[u]]) mxson[u] = i; } }
  void cut(int u, int link, bool ins = 1) {
    pl[u] = t++, ulink[u] = link; // 0-base pos
    if (ins) seg.update(pl[u], pl[u] + 1, val[u]);
    if (!mxson[u]) return;
    cut(mxson[u], link, ins);
    for (int i : G[u])
      if (i != pa[u] && i != mxson[u]) cut(i, i, ins); }
  void build() {
    t = 0, seg = Seg(n), dfs(1, 1, 1), cut(1, 1, 0);
    vector<int> a(n);
    for (int u = 1; u <= n; ++u) a[pl[u]] = val[u];
    auto make = [&](auto &f, int l, int r) -> Seg::Node* {
      if (r - l == 1)
        return a[l] ? new Seg::Node{a[l], a[l]} : 0;
      int m = l + (r - l) / 2;
      auto x = f(f, l, m), y = f(f, m, r);
      return x || y ? new Seg::Node{
        (x?x->sum:0) + (y?y->sum:0), 0, x, y} : 0;
    }; seg.root = make(make, 0, n); }
  int query(int a, int b) {
    int ta = ulink[a], tb = ulink[b], res = 0;
    for (; ta != tb; tb = ulink[b = pa[tb]]) {
      if (deep[ta] > deep[tb]) swap(ta, tb), swap(a, b);
      res += seg.query(pl[tb], pl[b] + 1); }
    if (pl[a] > pl[b]) swap(a, b);
    return res + seg.query(pl[a], pl[b] + 1); } };
