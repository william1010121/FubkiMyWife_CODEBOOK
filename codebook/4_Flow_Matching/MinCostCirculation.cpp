struct MinCostCirculation { // 0-base; 0<=n<=N; solve once
  struct Edge { int from, to, rev;
    ll cap, fcap, flow, cost; }; // fcap: target cap
  Edge *past[N]; vector<Edge> G[N];
  ll dis[N]; bool inq[N]; int n;
  void BellmanFord(int s) {
    fill_n(dis, n, INF), fill_n(inq, n, 0); queue<int> q;
    dis[s] = 0, past[s] = 0, q.push(s), inq[s] = 1;
    while (!q.empty()) {
      int u = q.front(); q.pop(), inq[u] = 0;
      for (auto &e : G[u])
        if (e.cap > e.flow && dis[e.to] > dis[u]+e.cost) {
          dis[e.to] = dis[u] + e.cost, past[e.to] = &e;
          if (!inq[e.to]) q.push(e.to), inq[e.to] = 1; }
    } }
  void try_edge(Edge &cur) {
    if (cur.cap > cur.flow) return void(++cur.cap);
    if (cur.from == cur.to) // empty return
      dis[cur.from] = 0, past[cur.from] = 0;
    else BellmanFord(cur.to);
    if (dis[cur.from] != INF &&
        dis[cur.from] + cur.cost < 0) {
      ++cur.flow, --G[cur.to][cur.rev].flow;
      for (int i = cur.from; past[i]; i = past[i]->from) {
        auto p = past[i];
        ++p->flow, --G[p->to][p->rev].flow; }
    } ++cur.cap; }
  void solve(int mxlg) { // max cap top bit; 0 if all 0
    for (int b = mxlg; b >= 0; --b) {
      for (int i = 0; i < n; ++i)
        for (auto &e : G[i]) e.cap *= 2, e.flow *= 2;
      for (int i = 0; i < n; ++i) for (auto &e : G[i])
        if (e.fcap >> b & 1) try_edge(e); } }
  void init(int _n) { n = _n;
    for (int i = 0; i < n; ++i) G[i].clear(); }
  void add_edge(ll a, ll b, ll cap, ll cost) {
    G[a].pb({int(a), int(b), SZ(G[b]) + (a == b),
             0, cap, 0, cost});
    G[b].pb({int(b), int(a), SZ(G[a])-1, 0, 0, 0, -cost});
  } } mcmf;
