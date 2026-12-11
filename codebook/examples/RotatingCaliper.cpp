vector<P> h = convex(pts); // CCW strictly convex, n >= 3
double diam = 0, wid = 1e18, area = 1e18, peri = 1e18;
rotating_calipers(h, [&](int i, int j, int r, int l) {
  P a = h[i], b = h[(i + 1) % SZ(h)], e = b - a;
  double L = e.abs(), H = (e ^ (h[j] - a)) / L;
  double W = (e * (h[r] - h[l])) / L;
  diam = max({diam, (a - h[j]).abs(), (b - h[j]).abs()});
  diam = max(diam, (h[r] - h[l]).abs()); // 1. diameter
  wid = min(wid, H);                     // 2. min width
  area = min(area, W * H);               // 3. min-area box
  peri = min(peri, 2 * (W + H)); });     // 4. min-peri box
