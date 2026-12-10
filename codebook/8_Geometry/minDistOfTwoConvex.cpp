double TwoConvexHullMinDist(Point P[], Point Q[],
    int n, int m) {
  auto cross = [](Point a, Point b, Point c) { return
    (b.x - a.x)*(c.y - a.y) - (b.y - a.y)*(c.x - a.x); };
  auto prep = [&](Point p[], int k, int s) {
    vector<Point> a(p, p + k);
    for (auto &v : a) v.x *= s, v.y *= s;
    double area = 0;
    for (int i = 1; i + 1 < k; ++i)
      area += cross(a[0], a[i], a[i + 1]);
    if (area < 0) reverse(ALL(a));
    auto lt = [](Point u, Point v) {
      return tie(u.y, u.x) < tie(v.y, v.x); };
    if (!area) { auto [l, r] = minmax_element(ALL(a), lt);
      a = {*l, *r}; } // Collinear: seg
    rotate(a.begin(), min_element(ALL(a), lt), a.end());
    a.push_back(a[0]); return a; // Close polygon
  };
  auto a = prep(P, n, 1), b = prep(Q, m, -1);
  n = a.size() - 1, m = b.size() - 1;
  auto sum = [&](int i, int j) {
    return Point{a[i].x + b[j].x, a[i].y + b[j].y}; };
  auto half = [](Point p){return p.y<0||(!p.y && p.x<0);};
  double ans = INFINITY, area = 0; bool in = 1;
  for (int i = 0, j = 0; i < n || j < m;) {
    Point p = sum(i, j), u = a[min(i + 1, n)],
      v = b[min(j + 1, m)];
    u.x -= a[i].x, u.y -= a[i].y,
      v.x -= b[j].x, v.y -= b[j].y;
    double z = cross({}, u, v);
    bool az = !u.x && !u.y, bz = !v.x && !v.y;
    if (!az && !bz && half(u) != half(v))
      z = half(v) - half(u); // Opposite edges
    bool x = i < n && (j == m || az || (!bz && z >= 0)),
      y = j < m && (i == n || bz || (!az && z <= 0));
    i += x, j += y; Point q = sum(i, j);
    in &= cross(p, q, {}) >= -1e-10;
    area += cross({}, p, q);
    double dx = q.x-p.x, dy = q.y-p.y, z2 = dx*dx + dy*dy;
    double t = z2 ? clamp(-(p.x*dx+p.y*dy)/z2, 0., 1.) : 0;
    ans = min(ans, hypot(p.x + t * dx, p.y + t * dy));
  } // Minkowski diff
  return in && area > 0 ? 0 : ans;
}
