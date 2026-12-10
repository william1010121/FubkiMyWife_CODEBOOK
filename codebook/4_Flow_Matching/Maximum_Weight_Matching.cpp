struct WeightGraph { // 1-base, undirected, w>0; O(n^3)
  struct edge { int u, v, w; };
  int n, nx; vector<vector<edge>> g;
  vector<int> lab, slk, match, st, pa, S, vis; // S:-1/0/1
  vector<vector<int>> flo, flo_from; queue<int> q;
  WeightGraph(int n) : n(n), nx(n * 2),
    g(nx + 1, vector<edge>(nx + 1)), lab(nx + 1),
    slk(nx + 1), flo(nx + 1),
    flo_from(nx + 1, vector(n + 1, 0)) {
    match = st = pa = S = vis = slk; }
  int E(edge e){return lab[e.u]+lab[e.v]-g[e.u][e.v].w*2;}
  void upd(int u, int x, int &s) {
    if (!s || E(g[u][x]) < E(g[s][x])) s = u; }
  void set_slk(int x) { slk[x] = 0;
    for (int u = 1; u <= n; ++u) if (g[u][x].w > 0 &&
      st[u] != x && !S[st[u]]) upd(u, x, slk[x]); }
  void q_push(int x) {
    if (x <= n) q.push(x);
    else for (int y : flo[x]) q_push(y); }
  void set_st(int x, int b) { st[x] = b;
    if (x > n) for (int y : flo[x]) set_st(y, b); }
  vector<int> split_flo(vector<int> &f, int xr) {
    auto it = ranges::find(f, xr);
    if (auto p = it - f.begin(); p & 1)
      reverse(1 + ALL(f)), it = f.end() - p;
    vector z(f.begin(), it);
    return f.erase(f.begin(), it), z; }
  void set_match(int u, int v) {
    if (match[u] = g[u][v].v; u <= n) return;
    int xr = flo_from[u][g[u][v].u];
    auto &f = flo[u], z = split_flo(f, xr);
    for (int i = 0; i < SZ(z); ++i)
      set_match(z[i], z[i ^ 1]);
    set_match(xr, v), f.insert(f.end(), ALL(z)); }
  void augment(int u, int v) {
    for (int w; w = st[match[u]], set_match(u, v), w;)
      set_match(v = w, u = st[pa[w]]); }
  int lca(int u, int v) { static int t = 0;
    for (++t; u || v; swap(u, v)) if (u) {
      if (vis[u] == t) return u;
      vis[u] = t; if ((u = st[match[u]])) u = st[pa[u]];
    } return 0; }
  void add_blossom(int u, int o, int v) {
    int b = find(n + 1 + ALL(st), 0) - begin(st);
    lab[b] = S[b] = 0, match[b] = match[o];
    auto &f = flo[b]; f = {o};
    for (int t : {u, v}) { reverse(1 + ALL(f));
      for (int x = t, y; x != o; x = st[pa[y]])
        f.pb(x), f.pb(y = st[match[x]]), q_push(y); }
    set_st(b, b), fill(ALL(flo_from[b]), 0);
    for (int x = 1; x <= nx; ++x) g[b][x].w=g[x][b].w=0;
    for (int xs : f) {
      for (int x = 1; x <= nx; ++x) if (g[xs][x].w > 0 &&
        (!g[b][x].w || E(g[xs][x]) < E(g[b][x])))
        g[b][x] = g[xs][x], g[x][b] = g[x][xs];
      for (int x = 1; x <= n; ++x)
        if (flo_from[xs][x]) flo_from[b][x] = xs;
    } set_slk(b); }
  void expand_blossom(int b) {
    for (int x : flo[b]) set_st(x, x);
    int xr = flo_from[b][g[b][pa[b]].u], xs = -1;
    for (int x : split_flo(flo[b], xr))
      if (xs < 0) xs = x;
      else pa[xs] = g[x][xs].u, S[xs] = 1, S[x] = 0,
        slk[xs] = 0, set_slk(x), q_push(x), xs = -1;
    for (int x : flo[b])
      if (x == xr) S[x] = 1, pa[x] = pa[b];
      else S[x] = -1, set_slk(x);
    st[b] = 0; }
  bool on_found(const edge &e) {
    if (int u = st[e.u], v = st[e.v]; S[v] < 0) {
      int nu = st[match[v]]; pa[v] = e.u, S[v] = 1;
      slk[v] = slk[nu] = S[nu] = 0, q_push(nu);
    } else if (!S[v]) {
      if (int o = lca(u, v)) add_blossom(u, o, v);
      else return augment(u, v), augment(v, u), 1;
    } return 0; }
  bool matching() {
    fill(ALL(S), -1), fill(ALL(slk), 0); q = {};
    for (int x = 1; x <= nx; ++x)
      if (st[x]==x && !match[x]) pa[x]=S[x]=0, q_push(x);
    if (q.empty()) return 0;
    for (;;) {
      while (!q.empty()) { int u = q.front(); q.pop();
        if (S[st[u]] == 1) continue;
        for (int v = 1; v <= n; ++v)
          if (g[u][v].w > 0 && st[u] != st[v]) {
            if (E(g[u][v])) upd(u, st[v], slk[st[v]]);
            else if (on_found(g[u][v])) return 1; }
      } int d = 0x3f3f3f3f;
      for (int x = 1; x <= nx; ++x) if (st[x] == x) {
        if (x > n && S[x] == 1) d = min(d, lab[x] / 2);
        if (int s = slk[x]; s && S[x] <= 0)
          d = min(d, E(g[s][x]) / (S[x] + 2)); }
      for (int u = 1; u <= n; ++u)
        if (S[st[u]] == 1) lab[u] += d;
        else if (!S[st[u]]) {
          if (lab[u] <= d) return 0; lab[u] -= d; }
      for (int b = n + 1; b <= nx; ++b)
        if (st[b] == b && S[b] >= 0)
          lab[b] += d * (2 - 4 * S[b]);
      for (int x = 1; x <= nx; ++x)
        if (int s = slk[x]; st[x] == x && s && st[s] != x
            && !E(g[s][x]) && on_found(g[s][x])) return 1;
      for (int b = n + 1; b <= nx; ++b)
        if (st[b] == b && S[b] == 1 && !lab[b])
          expand_blossom(b); } }
  pair<ll, int> solve() { // Rebuild; returns {wt, cnt}
    int mx = 0, cnt = 0; ll ans = 0;
    fill(ALL(match), 0), fill(ALL(st), 0); // Reset
    for (int u = 0; u <= n; ++u)
      st[u] = flo_from[u][u] = u;
    for (int u = 1; u <= n; ++u)
      for (int v = 1; v < u; ++v) mx=max(mx, g[u][v].w);
    fill(ALL(lab), mx); // Tight seeds; n/2 opt
    for (int u = 1; u <= n; ++u) if (mx && !match[u])
      for (int v = u + 1; v <= n; ++v)
        if (!match[v] && g[u][v].w == mx) {
          match[u] = v, match[v] = u, ++cnt; break; }
    while (cnt < n / 2 && matching()) ++cnt;
    for (int u = 1; u <= n; ++u)
      if (int v = match[u]; v && v < u) ans += g[u][v].w;
    return {ans, cnt}; }
  void add_edge(int u, int v, int w) { w = max(w, 0);
    g[u][v] = {u, v, w}, g[v][u] = {v, u, w}; } };
