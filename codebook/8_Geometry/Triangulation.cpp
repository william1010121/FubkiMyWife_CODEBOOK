namespace delaunay {
struct Point { ll x = 0, y = 0;
  Point operator-(Point b) const { return {x-b.x, y-b.y}; }
  ll operator^(Point b) const { return x*b.y - y*b.x; }
  ll Norm() const { return x * x + y * y; }
  auto operator<=>(const Point&) const = default; };
const Point kA(LLONG_MAX, LLONG_MAX); // Sentinel
ll _cr(Point o, Point a, Point b) { return (a-o) ^ (b-o); }
bool InCircle(Point p, Point a, Point b, Point c) {
  a = a - p, b = b - p, c = c - p;
  auto n = [](Point u) { return __int128(u.Norm()); };
  __int128 x = n(a)*(b^c) + n(b)*(c^a) + n(c)*(a^b);
  ll s = (b - a) ^ (c - a);
  return s > 0 ? x > 0 : s < 0 && x < 0; }
struct Quad { bool mark = 0; Point p; Quad *o=0, *rot=0;
  Quad(Point p = kA) : p(p) {}
  Point F() { return r()->p; }
  Quad* r() { return rot->rot; }
  Quad* prev() { return rot->o->rot; }
  Quad* next() { return r()->prev(); } };
deque<array<Quad, 4>> edges; // Stable ptrs
Quad* MakeEdge(Point s, Point t) {
  auto &q = edges.emplace_back(array<Quad,4>{s,{},t,{}});
  for (int i = 0; i < 4; ++i)
    q[i].o = &q[-i & 3], q[i].rot = &q[(i + 1) & 3];
  return &q[0]; }
void Splice(Quad* a, Quad* b) {
  swap(a->o->rot->o, b->o->rot->o), swap(a->o, b->o); }
Quad* Connect(Quad* a, Quad* b) {
  Quad* q = MakeEdge(a->F(), b->p);
  return Splice(q, a->next()), Splice(q->r(), b), q; }
void Kill(Quad* e) {
  Splice(e, e->prev()), Splice(e->r(), e->r()->prev()); }
pair<Quad*, Quad*> Dfs(const auto& s, int l, int r) {
  if (r - l <= 3) { Quad* a = MakeEdge(s[l], s[l + 1]);
    if (r - l == 2) return {a, a->r()};
    Quad* b = MakeEdge(s[l+1], s[l+2]); Splice(a->r(), b);
    ll side = _cr(s[l], s[l + 1], s[l + 2]);
    Quad* c = side ? Connect(b, a) : 0;
    return {side<0 ? c->r() : a, side<0 ? c : b->r()}; }
  int m = (l + r) / 2;
  auto [ra, a] = Dfs(s, l, m); auto [b, rb] = Dfs(s, m, r);
  while ((_cr(b->p,a->F(),a->p) < 0 && (a = a->next())) ||
         (_cr(a->p,b->F(),b->p) > 0 && (b = b->r()->o)));
  Quad* base = Connect(b->r(), a);
  auto Valid = [&](Quad* e) {
    return _cr(e->F(), base->F(), base->p) > 0; };
  if (a->p == ra->p) ra = base->r();
  if (b->p == rb->p) rb = base;
  while (1) { Quad *lc = base->r()->o, *rc;
    auto del = [&](Quad* &c, auto nxt) {
      for (Quad* t; Valid(c) && InCircle(nxt(c)->F(),
          base->F(), base->p, c->F()); Kill(c), c = t)
        t = nxt(c); };
    del(lc, [](Quad* e) { return e->o; });
    del(rc = base->prev(), [](Quad* e){return e->prev();});
    bool lv = Valid(lc), rv = Valid(rc);
    if (!lv && !rv) break;
    base = !lv || (rv && InCircle(rc->F(), rc->p,
      lc->F(), lc->p)) ? Connect(rc, base->r())
                       : Connect(base->r(), lc->r());
  } return {ra, rb}; }
vector<array<Point,3>> Triangulate(vector<Point> pts) {
  if (SZ(pts) < 3 || ranges::all_of(pts | views::drop(2),
      [&](Point p){return !_cr(pts[0], pts[1], p);}))
    return {};
  sort(ALL(pts)); size_t start = edges.size();
  Quad* e = Dfs(pts, 0, SZ(pts)).first;
  vector<Quad*> q = {e}; q.reserve(6 * pts.size());
  vector<array<Point,3>> res; res.reserve(2*pts.size());
  while (_cr(e->o->F(), e->F(), e->p) < 0) e = e->o;
  auto Add = [&]() { Quad* c = e;
    do c->mark = 1, q.pb(c->r()), c = c->next();
    while (c != e); }; Add(); // Mark outer face first
  for (int i = 0; i < SZ(q); ++i) if (!(e = q[i])->mark)
    res.pb({e->p, e->F(), e->next()->F()}), Add();
  return edges.resize(start), res; } // CCW triangles
}
