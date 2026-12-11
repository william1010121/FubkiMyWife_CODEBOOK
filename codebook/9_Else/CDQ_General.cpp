struct CdqItem { int id; bool up, qu; };
// v sorted by dim 0 (time/DP idx); D=1: 2D dyn / 3D DP,
// D=2: 3D dyn / 4D DP. coord(id, d) for 0 <= d < D; d==D
// uses 1D BIT/ZKW for last dim. In-order supports DP CDQ!
void cdq_kd(int D, vector<CdqItem> v, auto coord,
            auto upd, auto qry, auto undo) {
  auto rec = [&](auto &&self, int d,
                 span<CdqItem> s) -> void {
    if (SZ(s) < 2) return;
    if (d == D) {
      for (auto &e : s) {
        if (e.qu) qry(e.id);
        if (e.up) upd(e.id); }
      for (auto &e : s) if (e.up) undo(e.id);
      return; }
    int m = SZ(s) / 2;
    auto L = s.first(m), R = s.subspan(m);
    self(self, d, L); // in-order: L finishes before L->R
    vector<CdqItem> c; c.reserve(SZ(s));
    bool hu = 0, hq = 0;
    for (auto &e : L) if (e.up) c.pb({e.id, 1, 0}), hu=1;
    for (auto &e : R) if (e.qu) c.pb({e.id, 0, 1}), hq=1;
    if (hu && hq) {
      ranges::sort(c, {}, [&](const CdqItem &e) {
        return pair(coord(e.id, d), !e.up); });
      self(self, d + 1, c); }
    self(self, d, R); };
  rec(rec, 0, v); }
