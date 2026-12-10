int pip(const vector<P> &ps, P p) {
  int c = 0, n = ps.size();
  for (int i = 0; i < n; ++i) {
    P a = ps[i], b = ps[(i + 1) % n], d = b - a;
    double t = d * d ? clamp((p-a)*d / (d*d), 0., 1.) : 0;
    if ((p - a - d * t).abs() < eps) return 1;
    if (a.y > b.y) swap(a, b);
    c += a.y <= p.y && p.y < b.y && ((b-a) ^ (p-a)) > 0;
  }
  return (c & 1) * 2;
}
