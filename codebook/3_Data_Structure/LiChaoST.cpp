struct L { ll m, k, id; // max query; id != -1
  L(ll a=0, ll b=0, ll c=-1) : m(a), k(b), id(c) {}
  ll at(ll x) { return m * x + k; } };
struct LiChao { int n; vector<L> nodes; // [0,n) O(lg n)
  LiChao(int n_) : n(max(n_, 0)), nodes(n * 4) {}
  void insert(int l, int r, int rt, L ln) {
    int m = (l + r) >> 1; L &o = nodes[rt];
    if (o.id == -1) return void(o = ln);
    if (o.at(m) < ln.at(m)) swap(o, ln);
    if (r - l == 1 || o.m == ln.m) return;
    if (ln.m < o.m) { // can win only left
      if (ln.at(l) > o.at(l)) insert(l, m, rt << 1, ln);
    } else if (ln.at(r - 1) > o.at(r - 1))
      insert(m, r, rt << 1 | 1, ln); }
  void insert(L ln) { if (n) insert(0, n, 1, ln); }
  ll query(ll x) { ll ret = -INF;
    for (int l = 0, r = n, rt = 1, m;
         l < r && nodes[rt].id != -1;
         rt = rt << 1 | (x >= m), (x < m ? r : l) = m) {
      ret = max(ret, nodes[rt].at(x));
      if (r - l == 1) break;
      m = (l + r) >> 1;
    } return ret; } };
