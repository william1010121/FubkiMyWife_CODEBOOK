vector<int> cnt(m); RollbackHist hist; ll cur = 0;
auto add = [&](int i) { int c = cid[i];
  hist.set(cnt[c], cnt[c] + 1);
  cur = max(cur, a[i] * cnt[c]); }; // Historical Research
auto snap = [&]() -> pair<ll, int> {
  return {cur, hist.mark()}; };
auto load = [&](auto s) { cur = s.X; hist.undo(s.Y); };
rollback_mo(n, qs, add, snap, load,
  [&](int id) { ans[id] = cur; }); // qs: {l, r, id}
