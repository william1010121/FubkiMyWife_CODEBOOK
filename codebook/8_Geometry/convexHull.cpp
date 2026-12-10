bool operator<(P a,P b){return tie(a.x,a.y)<tie(b.x,b.y);}
bool operator>(P a, P b) { return b < a; }
double crx(P a, P b, P c) { return (b - a) ^ (c - a); }
vector<P> convex(vector<P> ps) { // CCW, drops collinear
  if (SZ(ps) < 2) return ps;
  sort(ALL(ps));
  if (!(ps[0] < ps.back())) return {ps[0]};
  vector<P> p; p.reserve(ps.size() + 1);
  auto add = [&](P q, int t) {
    while (SZ(p) > t && crx(p[SZ(p)-2], q, p.back()) >= 0)
      p.pop_back();
    p.pb(q); };
  for (P q : ps) add(q, 1);
  for (int i = SZ(ps) - 2, t = SZ(p); i >= 0; --i)
    add(ps[i], t);
  p.pop_back(); return p; }
int sgn(double x) {return same(x,0) ? 0 : x > 0 ? 1 : -1;}
P isLL(P p1, P p2, P q1, P q2) { // Nonparallel lines
  double a = crx(q1, q2, p1), b = -crx(q1, q2, p2);
  return (p1 * b + p2 * a) / (a + b); }
struct CH {
  int n; vector<P> p, u, d;
  CH() = default;
  CH(vector<P> ps) : n(SZ(ps)), p(move(ps)) {
    rotate(p.begin(), min_element(ALL(p)), p.end());
    auto t = max_element(ALL(p));
    d = {p.begin(), next(t)}; u = {t, p.end()}; u.pb(p[0]);
  }
  int find(vector<P> &v, P d) { // Peak of chain
    int l = 0, r = SZ(v);
    while (l + 1 < r) { int m = (l + r) / 2;
      (v[m - 1] * d >= v[m] * d ? r : l) = m; }
    return l; }
  int findFarest(P v) {
    return v.y > 0 || (v.y == 0 && v.x > 0) ?
      (SZ(d) - 1 + find(u, v)) % n : find(d, v); }
  P get(int l, int r, P a, P b) {
    int s = sgn(crx(a, b, p[l % n]));
    while (l + 1 < r) { int m = (l + r) >> 1;
      (sgn(crx(a, b, p[m % n])) == s ? l : r) = m; }
    return isLL(a, b, p[l % n], p[(l + 1) % n]); }
  vector<P> getLineIntersect(P a, P b) { P v = b - a;
    int x = findFarest({-v.y, v.x}),
        y = findFarest({v.y, -v.x});
    if (x > y) swap(x, y);
    if (sgn(crx(a, b, p[x])) * sgn(crx(a, b, p[y])) < 0)
      return {get(x, y, a, b), get(y, x + n, a, b)};
    return {}; } // tangent case falls here
  void update_tangent(P q, int i, int &a, int &b) {
    if (sgn(crx(q, p[a], p[i])) > 0) a = i;
    if (sgn(crx(q, p[b], p[i])) < 0) b = i; }
  void bs(int l, int r, P q, int &a, int &b) {
    if (l == r) return;
    update_tangent(q, l % n, a, b);
    int s = sgn(crx(q, p[l % n], p[(l + 1) % n]));
    while (l + 1 < r) { int m = (l + r) >> 1;
      (sgn(crx(q, p[m%n], p[(m+1)%n])) == s ? l : r) = m; }
    update_tangent(q, r % n, a, b); }
  bool contain(P q) {
    if (q.x < d[0].x || q.x > d.back().x) return 0;
    auto ck = [&](auto &v, auto cmp, int s) {
      auto it = lower_bound(ALL(v), q.x, cmp);
      return it->x == q.x ? s * it->y <= s * q.y
        : crx(*prev(it), *it, q) >= -eps; };
    return ck(d, [](P a, double x) { return a.x < x; }, 1)
      && ck(u, [](P a, double x) {return a.x > x;}, -1); }
  bool get_tangent(P q, int &a, int &b) { // b -> a
    if (contain(q)) return 0; else a = b = 0;
    int i = lower_bound(ALL(d), q) - d.begin(), k=SZ(d)-1;
    bs(0, i, q, a, b); bs(i, SZ(d), q, a, b);
    i = lower_bound(ALL(u), q, greater<P>()) - u.begin();
    bs(k, k + i, q, a, b); bs(k + i, k + SZ(u), q, a, b);
    return 1; }
};
