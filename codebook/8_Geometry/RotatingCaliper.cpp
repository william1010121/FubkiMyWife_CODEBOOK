void rotating_calipers(const vector<P> &h, auto &&f) {
  int n = SZ(h); // CCW strictly convex hull, n >= 3
  if (n < 3) return;
  for (int i = 0, j = 1, r = 1, l = 0; i < n; ++i) {
    P e = h[(i + 1) % n] - h[i];
    while ((e ^ (h[(j + 1) % n] - h[j])) > 0)
      j = (j + 1) % n;
    while ((e * (h[(r + 1) % n] - h[r])) > 0)
      r = (r + 1) % n;
    if (i == 0) l = j;
    while ((e * (h[(l + 1) % n] - h[l])) < 0)
      l = (l + 1) % n;
    f(i, j, r, l); } }
