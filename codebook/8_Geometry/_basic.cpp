bool same(double a, double b) { return abs(a - b) < eps; }
struct P {
  double x = 0, y = 0;
  P operator+(P b) const { return {x + b.x, y + b.y}; }
  P operator-(P b) const { return {x - b.x, y - b.y}; }
  P operator*(double b) const { return {x * b, y * b}; }
  P operator/(double b) const { return {x / b, y / b}; }
  double operator*(P b) const { return x * b.x + y * b.y; }
  double operator^(P b) const { return x * b.y - y * b.x; }
  double abs() const { return hypot(x, y); }
  P unit() const { return *this / abs(); }
  P rot(double o) const { double c = cos(o), s = sin(o);
    return {c * x - s * y, s * x + c * y}; }
  double angle() const { return atan2(y, x); }
};
struct L { // ax + by + c = 0
  double a = 0, b = 0, c = 0, o = 0; P pa, pb;
  L() = default;
  L(P pa, P pb) : a(pa.y - pb.y), b(pb.x - pa.x),
    c(pa ^ pb), o(atan2(-a, b)), pa(pa), pb(pb) {}
  double get_ratio(P p) { P d = pb - pa;
    return (p - pa) * d / (d * d); }
  P project(P p) { return pa + (pb - pa) * get_ratio(p); }
  P reflect(P p) { return project(p) * 2 - p; }
  bool inside(P p) { return same(a * p.x + b * p.y, -c) &&
    min(pa.x, pb.x) <= p.x && p.x <= max(pa.x, pb.x) &&
    min(pa.y, pb.y) <= p.y && p.y <= max(pa.y, pb.y); }
};
bool SegmentIntersect(P a, P b, P c, P d) {
  if (max(a.x,b.x)<min(c.x,d.x)||max(c.x,d.x)<min(a.x,b.x)
   || max(a.y,b.y)<min(c.y,d.y)||max(c.y,d.y)<min(a.y,b.y))
    return false;
  return sign((c-a)^(d-a)) * sign((c-b)^(d-b)) <= 0 &&
         sign((a-c)^(b-c)) * sign((a-d)^(b-d)) <= 0;
}
bool parallel(L x, L y) { return same(x.a*y.b, x.b*y.a); }
P Intersect(L x, L y) {
  return P(-x.b*y.c + x.c*y.b, x.a*y.c - x.c*y.a) /
    (-x.a * y.b + x.b * y.a);
}
