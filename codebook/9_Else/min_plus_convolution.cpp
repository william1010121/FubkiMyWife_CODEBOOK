template<class T> vector<T> min_plus_convolution(
  const vector<T> &a, const vector<T> &b) { // a convex
  int n = a.size(), m = b.size();
  if (!n || !m) return {};
  vector<T> c(n + m - 1);
  auto dc = [&](auto &&f, int l, int r, int jl, int jr)
      -> void {
    int mid = midpoint(l, r), from = max(jl, mid - n + 1);
    T best = a[mid - from] + b[from];
    for (int j = from + 1; j <= min(jr, mid); ++j)
      if (T v = a[mid - j] + b[j]; v < best)
        best = v, from = j;
    c[mid] = best; // Leftmost argmin monotone
    if (l < mid) f(f, l, mid - 1, jl, from);
    if (mid < r) f(f, mid + 1, r, from, jr); };
  dc(dc, 0, n + m - 2, 0, m - 1); return c; }
