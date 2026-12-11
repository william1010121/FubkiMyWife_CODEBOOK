struct BIT2D { // 1-base [1..n]x[1..m] rect add/sum, ll
  int n, m; vector<vector<array<ll, 4>>> t;
  BIT2D(int n = 0, int m = 0) : n(n), m(m),
    t(n + 1, vector<array<ll, 4>>(m + 1)) {}
  void _add(int x, int y, ll v) {
    array<ll, 4> d = {v, v * x, v * y, v * x * y};
    for (int i = x; i <= n; i += i & -i)
      for (int j = y; j <= m; j += j & -j)
        for (int k = 0; k < 4; ++k) t[i][j][k] += d[k]; }
  ll _sum(int x, int y) const {
    array<ll, 4> s{};
    for (int i = x; i > 0; i -= i & -i)
      for (int j = y; j > 0; j -= j & -j)
        for (int k = 0; k < 4; ++k) s[k] += t[i][j][k];
    return ll(x + 1) * (y + 1) * s[0] - (y + 1) * s[1]
           - (x + 1) * s[2] + s[3]; }
  void add(int x1, int y1, int x2, int y2, ll v) {
    if (x1 > x2 || y1 > y2) return;
    _add(x1, y1, v), _add(x1, y2 + 1, -v);
    _add(x2 + 1, y1, -v), _add(x2 + 1, y2 + 1, v); }
  ll qry(int x1, int y1, int x2, int y2) const {
    if (x1 > x2 || y1 > y2) return 0;
    return _sum(x2, y2) - _sum(x1 - 1, y2)
           - _sum(x2, y1 - 1) + _sum(x1 - 1, y1 - 1); } };
