int cyc_tsearch(int n, auto pred) {
  if (n == 1) return 0;
  int l = 0, r = n, rv = pred(1, 0);
  while (r - l > 1) {
    int m = midpoint(l, r);
    if (pred(0, m) ? rv : pred(m, (m + 1) % n)) r = m;
    else l = m; }
  return pred(l, r % n) ? l : r % n; }
