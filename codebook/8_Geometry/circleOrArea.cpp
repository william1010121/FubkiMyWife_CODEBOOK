double CircleUnionArea(vector<C> c) {
  if (!c.empty())
    for (P o = c[0].c; auto &v : c) v.c = v.c - o;
  sort(ALL(c), [](C a, C b) { return a.r > b.r; });
  int n = c.size(); while (n && c[n - 1].r == 0) --n;
  double a = 0;
  for (int i = 0; i < n; ++i) {
    double w = 0;
    vector<pair<double, double>> s{{2 * pi, 2 * pi}};
    for (int j = 0; j < n; ++j) if (i != j) {
      C &x = c[i], &y = c[j];
      if (max(abs(x.c.x-y.c.x), abs(x.c.y-y.c.y))
          > x.r + y.r + eps) continue;
      double d = (x.c - y.c).abs();
      if (same(x.r + y.r, d)) continue;
      if (d <= abs(x.r - y.r) + eps) {
        if (x.r < y.r) { s.clear(); break; }
      } else if (d < x.r + y.r - eps) {
        double o = acos(clamp(
          (sq(x.r)+sq(d)-sq(y.r)) / (2*x.r*d), -1., 1.));
        double z = (y.c - x.c).angle();
        if (z < 0) z += 2 * pi;
        double l = z - o, r = z + o;
        if (l < 0) l += 2*pi; if (r > 2*pi) r -= 2*pi;
        if (l > r)
          s.emplace_back(l, 2 * pi), s.emplace_back(0, r);
        else s.emplace_back(l, r);
      }
    }
    sort(ALL(s));
    auto F = [&](double t) { return c[i].r * (c[i].r * t +
      c[i].c.x * sin(t) - c[i].c.y * cos(t)); };
    for (auto [l, r] : s) {
      if (l > w) a += F(l) - F(w);
      w = max(w, r);
    }
  }
  return a * 0.5;
}
