struct MinCostMaxFlow { // 0-base, 0<=n<=N, INF>0
  struct Edge { int from, to, rev; ll cap, flow, cost;
  } *past[N];
  vector<Edge> G[N]; bool inq[N]; int n, s, t;
  ll dis[N], up[N], pot[N];
  bool BellmanFord() {
    fill_n(dis, n, INF), fill_n(inq, n, 0); queue<int> q;
    dis[s] = 0, up[s] = LLONG_MAX, past[s] = 0, inq[s] = 1;
    for (q.push(s); !q.empty();) {
      int u = q.front(); q.pop(), inq[u] = 0;
      for (auto &e : G[u])
        if (e.cap > e.flow && dis[e.to] > dis[u]+e.cost) {
          dis[e.to] = dis[u] + e.cost, past[e.to] = &e;
          up[e.to] = min(up[u], e.cap - e.flow);
          if (!inq[e.to]) q.push(e.to), inq[e.to] = 1; }
    } return dis[t] != INF; }
  bool Dijkstra() {
    fill_n(dis, n, INF); using P = pair<ll, int>;
    priority_queue<P, vector<P>, greater<>> q;
    dis[s] = 0, up[s] = LLONG_MAX, past[s] = 0;
    for (q.push({0, s}); !q.empty();) {
      auto [d, u] = q.top(); q.pop();
      if (d != dis[u]) continue;
      for (auto &e : G[u]) if (e.cap > e.flow)
        if (ll nd = d + e.cost + pot[u] - pot[e.to];
            nd < dis[e.to]) {
          dis[e.to] = nd, past[e.to] = &e;
          up[e.to] = min(up[u], e.cap - e.flow);
          q.push({nd, e.to}); }
    } return dis[t] != INF; }
  void solve(int _s, int _t, ll &flow, ll &cost,
      bool neg = true) {
    s = _s, t = _t, flow = cost = 0; // added flow/cost
    if (s == t) return; // zero-length flow
    fill_n(pot, n, 0); // rebuild pot each call
    if (!neg) for (int u = 0; u < n; ++u)
      for (auto &e : G[u])
        neg |= e.cap > e.flow && e.cost < 0;
    if (neg ? !BellmanFord() : !Dijkstra()) return;
    do { // reuse 1st SP
      flow += up[t];
      cost += up[t] * (dis[t] + pot[t] - pot[s]);
      for (int i = 0; i < n; ++i)
        if (dis[i] != INF) pot[i] += dis[i];
      for (int i = t; past[i]; i = past[i]->from)
        past[i]->flow += up[t],
        G[past[i]->to][past[i]->rev].flow -= up[t];
    } while (Dijkstra()); }
  void init(int _n) { n = _n, fill_n(pot, n, 0);
    for (int i = 0; i < n; ++i) G[i].clear(); }
  void add_edge(ll a, ll b, ll cap, ll cost) {
    G[a].pb({int(a), int(b), SZ(G[b]) + (a == b),
             cap, 0, cost});
    G[b].pb({int(b), int(a), SZ(G[a])-1, 0, 0, -cost});
  } };
