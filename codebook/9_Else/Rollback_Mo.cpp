struct MoQ { int l, r, id; }; // 0-base inclusive [l, r]
struct RollbackHist { // keep backing vectors fixed-size!
  vector<pair<int*, int>> h;
  int mark() const { return SZ(h); }
  void set(int &x, int v) { h.pb({&x, x}); x = v; }
  void undo(int t) {
    while (SZ(h) > t)
      *h.back().X = h.back().Y, h.pop_back(); } };
void rollback_mo(int n, const vector<MoQ> &qs, auto add,
    auto snap, auto load, auto answer) {
  if (n <= 0 || qs.empty()) return;
  int B = max(1, int(n / sqrt(max(1, SZ(qs)))));
  vector<vector<MoQ>> blk((n + B - 1) / B);
  for (auto q : qs) blk[q.l / B].pb(q);
  for (int b = 0; b < SZ(blk); ++b) {
    if (blk[b].empty()) continue;
    ranges::sort(blk[b], {}, &MoQ::r); // NO zig-zag!
    int brd = min(n, (b + 1) * B), r = brd - 1;
    auto b0 = snap();
    for (auto [ql, qr, id] : blk[b]) {
      if (qr < brd) {
        auto s = snap();
        for (int i = ql; i <= qr; ++i) add(i);
        answer(id), load(s); continue; }
      while (r < qr) add(++r);
      auto s = snap();
      for (int i = brd - 1; i >= ql; --i) add(i);
      answer(id), load(s);
    } load(b0); } }
