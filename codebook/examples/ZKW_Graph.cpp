ZKWGraph zg(n); // leaf i = zg.sz + i; graph has 2*sz
for (int i = 0; i < n; ++i)
  zg.add_range(zg.sz + i, L[i], R[i]); // i -> [L, R)
int V = 2 * zg.sz; SCC scc(V);
scc.G = zg.g; scc.solve(); // reuse ZKWGraph adj list
