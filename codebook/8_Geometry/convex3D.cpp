double absvol(P a, P b, P c, P d) {
  return abs(((b - a) ^ (c - a)) * (d - a)) / 6; }
struct convex3D { // outward f[0..m); deg: m=0
  static const int maxn = 1010;
  struct T { int a, b, c; bool res = 1; };
  int n, m; P p[maxn]; T f[maxn * 8]; int id[maxn][maxn];
  bool on(T t, P q) { return
    ((p[t.c] - p[t.b]) ^ (p[t.a] - p[t.b])) * (q - p[t.a])
    > eps; }
  void add(T t) {
    id[t.a][t.b] = id[t.b][t.c] = id[t.c][t.a] = m;
    f[m++] = t; }
  void meow(int q, int a, int b) {
    if (int g = id[a][b]; f[g].res)
      on(f[g], p[q]) ? dfs(q, g) : add({b, a, q}); }
  void dfs(int p, int i) { f[i].res = 0;
    meow(p, f[i].b, f[i].a); meow(p, f[i].c, f[i].b);
    meow(p, f[i].a, f[i].c); }
  void operator()() {
    if (n < 4) return;
    auto pick = [&](int k, auto ok) {
      for (int i = k; i < n; ++i)
        if (ok(p[i])) return swap(p[k], p[i]), 1;
      return 0;
    };
    if (!pick(1, [&](P q) { return abs(p[0]-q) > eps; }) ||
        !pick(2, [&](P q) {
          return abs((p[0] - q) ^ (p[1] - q)) > eps; }) ||
        !pick(3, [&](P q) { return abs(((p[1] - p[0]) ^
          (p[2] - p[0])) * (q - p[0])) > eps; })) return;
    for (int i = 0; i < 4; ++i) {
      T t{(i+1)%4, (i+2)%4, (i+3)%4};
      if (on(t, p[i])) swap(t.b, t.c);
      add(t);
    }
    for (int i = 4; i < n; ++i)
      for (int j = 0; j < m; ++j) if (on(f[j], p[i])) {
        dfs(i, j); int mm = m; m = 0;
        for (int k=0; k<mm; ++k) if (f[k].res) add(f[k]);
        break;
      }
  }
  bool same(int i, int j) {
    for (int k : {f[j].a, f[j].b, f[j].c}) if (absvol(
        p[f[i].a], p[f[i].b], p[f[i].c], p[k]) > eps)
      return 0;
    return 1;
  }
  int faces() {
    int r = 0; vector<int> seen(m), q;
    for (int i = 0; i < m; ++i) if (!seen[i]) {
      ++r; seen[i] = 1; q = {i};
      for (int j = 0; j < (int)q.size(); ++j) {
        T t = f[q[j]];
        for(int k:{id[t.b][t.a],id[t.c][t.b],id[t.a][t.c]})
          if (!seen[k] && same(i, k))
            seen[k] = 1, q.push_back(k);
      }
    } return r;
  }
} tb;
