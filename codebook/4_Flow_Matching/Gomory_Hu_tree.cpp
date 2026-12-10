MaxFlow Dinic; // 0-base; 0<=n=Dinic.n<=MAXN; caps>=0
int g[MAXN], gh_w[MAXN]; // n-1 flows; INF>0, int fits
void GomoryHu(int n) {
  fill_n(g, n, 0), fill_n(gh_w, n, 0);
  for (int i = 1; i < n; ++i) {
    Dinic.reset();
    int p = g[i], cut = gh_w[i] = Dinic.maxflow(i, p);
    for (int j = i + 1; j < n; ++j)
      if (g[j] == p && ~Dinic.dis[j]) g[j] = i;
    if (p && ~Dinic.dis[g[p]])
      g[i]=g[p], g[p]=i, gh_w[i]=gh_w[p], gh_w[p]=cut;
  } }
