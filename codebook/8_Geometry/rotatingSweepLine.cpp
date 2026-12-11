vector<int> rotatingSweepLine(const vector<pii> &ps,
    auto &&f) { // f(a, b, p, id): a,b at id[p],id[p+1]
  int n = ps.size(); vector<int> id(n), pos(n);
  struct E { int a, b; ll x, y; };
  vector<E> line; line.reserve(1LL * n * (n - 1) / 2);
  for (int i = 0; i < n; ++i)
    for (int j = i + 1; j < n; ++j) {
      ll x = ll(ps[i].X)-ps[j].X, y = ll(ps[i].Y)-ps[j].Y;
      if (x < 0 || (!x && y < 0)) x = -x, y = -y;
      line.push_back({i, j, x, y}); }
  ranges::sort(line, [](E a, E b) {
    return (__int128)a.y * b.x < (__int128)b.y * a.x; });
  iota(ALL(id), 0);
  ranges::sort(id,[&](int a,int b){return ps[a] < ps[b];});
  for (int i = 0; i < n; ++i) pos[id[i]] = i;
  for (auto e : line) {
    f(e.a, e.b, min(pos[e.a], pos[e.b]), id);
    swap(id[pos[e.a]], id[pos[e.b]]);
    swap(pos[e.a], pos[e.b]); }
  return id; }
vector<int> rotatingSweepLineOrder(const vector<pii> &ps) {
  return rotatingSweepLine(ps, [](int,int,int,auto&){}); }
void rotatingSweepLine(vector<pii> &ps) {
  rotatingSweepLineOrder(ps); }
