pair<double, double> max_tri_quad(const vector<P> &h) {
  int n = SZ(h); double tri = 0, quad = 0; // CCW hull
  for (int i = 0; i + 2 < n; ++i) {
    int p = i + 1, q = i + 2;
    for (int j = i + 1; j + 1 < n; ++j) {
      P e = h[j] - h[i];
      if (q <= j) q = j + 1;
      while (q + 1 < n && (e ^ (h[q + 1] - h[q])) > 0) ++q;
      tri = max(tri, e ^ (h[q] - h[i]));
      if (j == i + 1) continue;
      while (p + 1 < j && ((h[p + 1] - h[p]) ^ e) > 0) ++p;
      quad = max(quad, e ^ (h[q] - h[p])); } }
  return {tri / 2, quad / 2}; }
