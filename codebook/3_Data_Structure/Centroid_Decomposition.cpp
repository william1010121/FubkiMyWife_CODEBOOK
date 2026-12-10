struct Cent_Dec { // 1-base; build O(n log n)
  vector<pii> G[N];
  pll info[N]; // (sum dist, cnt)
  pll upinfo[N]; // same branch (for pa)
  int n, pa[N], layer[N], sz[N], done[N];
  ll dis[__lg(N) + 1][N];
  void init(int _n) { n = _n, layer[0] = -1;
    for (int i = 1; i <= n; ++i) G[i] = {},
      pa[i] = done[i] = 0, info[i] = upinfo[i] = {}; }
  void add_edge(int a, int b, int w) {
    G[a].pb({b, w}), G[b].pb({a, w}); }
  void get_cent(int u, int f, int &mx, int &c, int num) {
    int mxsz = 0; sz[u] = 1;
    for (auto [v, w] : G[u]) if (!done[v] && v != f)
      get_cent(v, u, mx, c, num),
      sz[u] += sz[v], mxsz = max(mxsz, sz[v]);
    if (mx > (mxsz = max(mxsz, num - sz[u])))
      mx = mxsz, c = u; }
  void dfs(int u, int f, ll d, int l) { dis[l][u] = d;
    for (auto [v, w] : G[u])
      if (!done[v] && v != f) dfs(v, u, d + w, l); }
  void cut(int u, int f, int num) {
    int mx = num + 1, c = 0; get_cent(u, f, mx, c, num);
    done[c] = 1, pa[c] = f, layer[c] = layer[f] + 1;
    dfs(c, f, 0, layer[c]); // dist before child cuts
    for (auto [v, w] : G[c]) if (!done[v])
      cut(v, c, sz[v] > sz[c] ? num - sz[c] : sz[v]);
    done[c] = 0; }
  void build() { cut(1, 0, n); }
  void modify(int u) { // mark one copy of u
    for (int a = u, ly = layer[a]; a; a = pa[a], --ly) {
      info[a].X += dis[ly][u], ++info[a].Y;
      if (pa[a])
        upinfo[a].X += dis[ly-1][u], ++upinfo[a].Y; } }
  ll query(int u) { ll rt = 0; // sum dist to marks
    for (int a = u, ly = layer[a]; a; a = pa[a], --ly) {
      rt += info[a].X + info[a].Y * dis[ly][u];
      if (pa[a])
        rt -= upinfo[a].X + upinfo[a].Y * dis[ly-1][u]; }
    return rt; } };
