pt center(const pt &a, const pt &b, const pt &c) {
  pt u = b - a, v = c - a; double d = u ^ v,
    c1 = norm2(u) * 0.5 / d, c2 = norm2(v) * 0.5 / d;
  return a + pt(c1 * v.y - c2 * u.y, c2 * u.x - c1 * v.x);
}
circle min_enclosing(vector<pt> &p) {
  static mt19937 rng(712367821);
  ranges::shuffle(p, rng);
  double r = 0; pt c;
  for (int i = 0; i < SZ(p); ++i)
    if (norm2(c - p[i]) > r * (1 + 1e-12)) {
      c = p[i], r = 0;
      for (int j = 0; j < i; ++j)
        if (norm2(c - p[j]) > r * (1 + 1e-12)) {
          c = (p[i] + p[j]) / 2, r = norm2(p[j] - c);
          for (int k = 0; k < j; ++k)
            if (norm2(c - p[k]) > r * (1 + 1e-12))
              c = center(p[i], p[j], p[k]),
              r = norm2(p[k] - c);
        }
    }
  return circle(c, sqrt(r));
}
