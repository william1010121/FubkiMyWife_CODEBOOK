vector<L> tangent(C a, C b) {
  if (a.r < b.r) swap(a, b);
  vector<L> z; double d = (a.c - b.c).abs();
  if (same(d, 0) || d + b.r < a.r) return z;
  P u = (b.c - a.c) / d; z.reserve(4);
  for (double s : {1., -1.}) { // External first.
    if (s == 1 ? same(d + b.r, a.r) : same(d, a.r + b.r)) {
      P i = u * a.r;
      z.emplace_back(a.c + i, a.c + i + P(i.y, -i.x));
      if (s == 1) break;
    } else if (s == 1 || d > a.r + b.r) {
      double h = (a.r - s * b.r) / d,
        t = sqrt(max(0., 1 - h * h));
      for (double k : {t, -t}) {
        P v = u * h + P(-u.y, u.x) * k;
        z.emplace_back(a.c + v * a.r, b.c + v * (s * b.r));
      }
    }
  } return z;
}
vector<L> tangent(C c, P p) {
  vector<L> z; double d = (p - c.c).abs();
  if (d > 0 && same(d, c.r))
    z.emplace_back(p, p + (p - c.c).rot(pi / 2));
  else if (d > c.r) {
    double h = c.r / d, t = sqrt(max(0., (1 - h)*(1 + h)));
    P u = (p - c.c) / d; z.reserve(2);
    for (double k : {t, -t})
      z.emplace_back(c.c+(u*h + P(-u.y, u.x)*k)*c.r, p);
  } return z;
}
