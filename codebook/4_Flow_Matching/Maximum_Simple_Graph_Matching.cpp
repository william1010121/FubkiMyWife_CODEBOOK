struct Matching { // Undirected, loopless; 0-base; free=n
  int n; queue<int> q; vector<vector<int>> G;
  vector<int> fa, s, vis, pre, match; // s: 0=S,1=T,-1
  int Find(int u){return u==fa[u]?u:fa[u]=Find(fa[u]);}
  int LCA(int x, int y) { static int tk = 0; ++tk;
    for (x = Find(x), y = Find(y);; swap(x, y)) if (x!=n) {
      if (vis[x] == tk) return x;
      vis[x] = tk, x = Find(pre[match[x]]); } }
  void Blossom(int x, int y, int l) {
    for (; Find(x) != l; x = pre[y]) {
      pre[x] = y, y = match[x];
      if (s[y] == 1) q.push(y), s[y] = 0;
      for (int z : {x, y}) if (fa[z] == z) fa[z] = l;
    } }
  bool Bfs(int r) { if (G[r].empty()) return 0;
    for (int u : G[r]) if (match[u] == n)
      return match[r] = u, match[u] = r, 1;
    iota(ALL(fa), 0), fill(ALL(s), -1);
    q = {}, q.push(r), s[r] = 0;
    for (; !q.empty(); q.pop()) {
      int x = q.front(); for (int u : G[x])
        if (s[u] < 0) {
          if (pre[u] = x, s[u] = 1, match[u] == n) {
            for (int a = u, b = x, t; b != n;
                 a = t, b = pre[a])
              t = match[b], match[b] = a, match[a] = b;
            return 1;
          } q.push(match[u]), s[match[u]] = 0;
        } else if (!s[u] && Find(u) != Find(x)) {
          int l = LCA(u, x);
          Blossom(x, u, l), Blossom(u, x, l); }
    } return 0; }
  Matching(int n) : n(n), G(n), fa(n + 1), s(n + 1),
    vis(n + 1), pre(n + 1, n), match(n + 1, n) {}
  void add_edge(int u, int v) { G[u].pb(v), G[v].pb(u); }
  int solve() { int ans = 0; // returns matched pairs
    for (int x = 0; x < n; ++x)
      if (match[x] == n) ans += Bfs(x);
    return ans; } };
