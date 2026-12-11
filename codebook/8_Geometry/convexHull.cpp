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
