struct C { P c; double r = 0; };
pair<double, double> chord(C a, C b, double d) {
  double x = (d < b.r / 2 ? sq(d) + (a.r - b.r)*(a.r + b.r)
    : sq(a.r) + (d - b.r) * (d + b.r)) / (2 * d);
  return {x, sqrt(max(0., (a.r - x) * (a.r + x)))}; }
vector<P> Intersect(C a, C b) {
  if (a.r > b.r) swap(a, b);
  double d = (a.c - b.c).abs();
  if (same(d, 0)) return {};
  P u = (b.c - a.c) / d;
  if (same(a.r + b.r, d)) return {a.c + u * a.r};
  if (same(d + a.r, b.r)) return {a.c - u * a.r};
  if (a.r + b.r <= d || d + a.r < b.r) return {};
  auto [x, y] = chord(a, b, d);
  P v = u * x, w = P(-u.y, u.x) * y;
  return {a.c + v + w, a.c + v - w}; }
double IntersectArea(C a, C b) {
  if (a.r > b.r) swap(a, b);
  double d = (a.c - b.c).abs();
  if (d >= a.r + b.r - eps) return 0;
  if (d + a.r <= b.r + eps) return sq(a.r) * acos(-1);
  auto [x, y] = chord(a, b, d); // Chord (x,+/-y)
  auto cap = [](double r, double t) { // Small-angle cap
    return sq(r) * (t < 1e-3 ? t*t*t * (2./3 - 2./15*t*t)
      : t - sin(2 * t) / 2); };
  return cap(a.r, atan2(y, x)) + cap(b.r, atan2(y, d-x)); }
vector<P> CircleCrossLine(P a, P b, P o, double r) {
  P u = b - a, v = a - o; double A = u * u;
  if (!A) return same(v.abs(), r) // 0-len seg
    ? vector<P>{a} : vector<P>{};
  double t0 = u.y * v.x, // Compensated cross
    z = fma(u.x, v.y, -t0) - fma(u.y, v.x, -t0);
  double mid = -(u * v) / A, d = sq(r) - sq(z) / A,
    tol = eps / sqrt(A);
  P p = P(-u.y, u.x) * (z / A);
  auto ok = [&](double t){ return -tol<=t && t<=1+tol; };
  vector<P> t; // Drop tol checks for inf line
  if (d >= -eps) {
    double rt = sqrt(max(0., d) / A);
    if (ok(mid - rt)) t.push_back(o + p - u * rt);
    if (rt > 0 && ok(mid + rt)) t.push_back(o + p + u*rt);
  } return t; }
// Unsigned disk cap OAB; last root exits from a
double AreaOfCircleTriangle(P a, P b, double r) {
  bool ina = a.abs() < r, inb = b.abs() < r;
  if (ina && inb) return abs(a ^ b) / 2;
  auto p = CircleCrossLine(a, b, P(), r);
  if (ina) return SectorArea(b, p.back(), r) +
    abs(a ^ p.back()) / 2;
  if (inb) return SectorArea(p[0], a, r) + abs(p[0]^b)/2;
  return p.size() == 2 ? SectorArea(a, p[0], r) +
    SectorArea(p[1], b, r) + abs(p[0] ^ p[1]) / 2 :
    SectorArea(a, b, r); }
double AreaOfCircleTriangle(const vector<P> &ps,double r) {
  double ans = 0;
  for (int i = 0; i < 3; ++i)
    if (double z = ps[i] ^ ps[(i + 1) % 3]) ans +=
      AreaOfCircleTriangle(ps[i], ps[(i+1)%3], r) *
      (z > 0 ? 1 : -1);
  return abs(ans); }
