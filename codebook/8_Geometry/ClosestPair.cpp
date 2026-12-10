double closest_pair(int l, int r) {
  if (l >= r) return 1e9;
  double d = dist(p[l], p[l + 1]);
  set<pair<double, int>> s; // (y, idx), x-window
  for (int i = l, j = l; i <= r; ++i) {
    while (j < i && p[i].x - p[j].x >= d)
      s.erase({p[j].y, j}), ++j;
    for (auto it = s.lower_bound({p[i].y - d, l});
         it != s.end() && it->first <= p[i].y + d; ++it)
      d = min(d, dist(p[i], p[it->second]));
    if (d == 0) return 0;
    if (i < r && p[i + 1].x - p[i].x < d)
      s.insert({p[i].y, i});
  }
  return d;
}
