static Cent_Dec cd; cd.init(n); // 1-base dynamic mark
for (auto [u, v, w] : ed) cd.add_edge(u, v, w);
cd.build(); cd.modify(u); ll dsum = cd.query(u);
// Dynamic +dv & sum(val[v] : dist(u,v)<=K), unweighted:
vector<int> m1(n + 1); vector<int> m2(n + 1);
for (int i = 1; i <= n; ++i)
  for (int a=i, l=cd.layer[a]; a; a=cd.pa[a], --l) {
    m1[a] = max(m1[a], (int)cd.dis[l][i]);
    if (cd.pa[a])
      m2[a] = max(m2[a], (int)cd.dis[l - 1][i]); }
vector<vector<ll>> b1(n + 1);
vector<vector<ll>> b2(n + 1);
for (int a = 1; a <= n; ++a)
  b1[a] = vector<ll>(m1[a] + 2),
  b2[a] = vector<ll>(m2[a] + 2);
for (int a=u, l=cd.layer[a]; a; a=cd.pa[a], --l) { // +dv
  for (int i=(int)cd.dis[l][u]+1; i<SZ(b1[a]); i+=i&-i)
    b1[a][i] += dv;
  if (cd.pa[a]) { int d = (int)cd.dis[l - 1][u] + 1;
    for (int i = d; i < SZ(b2[a]); i += i & -i)
      b2[a][i] += dv; } }
ll ans = 0; // query sum of dist(u, v) <= K
for (int a=u, l=cd.layer[a]; a; a=cd.pa[a], --l) {
  int d = K - (int)cd.dis[l][u] + 1;
  for (int i=min(d, SZ(b1[a])-1); i>0; i-=i&-i)
    ans += b1[a][i];
  if (cd.pa[a]) { d = K - (int)cd.dis[l - 1][u] + 1;
    for (int i=min(d, SZ(b2[a])-1); i>0; i-=i&-i)
      ans -= b2[a][i]; } }
