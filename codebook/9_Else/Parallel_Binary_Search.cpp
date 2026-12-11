template<class V, class T> // T needs `bool go_left;`
void pbs(V vl, V vr, span<T> cur, auto has_q,
         auto split, auto undo, auto finish) {
  if (vl > vr || cur.empty() || !has_q(cur)) return;
  if (vl == vr) { finish(vl, cur); return; }
  V mid = midpoint(vl, vr); // floor -> vl, overflow-safe
  split(vl, mid, cur); // mark go_left in order + update DS
  // NEVER mutate DS inside stable_partition's predicate!
  auto sp = ranges::stable_partition(cur, &T::go_left);
  int k = int(sp.begin() - cur.begin());
  auto L = cur.first(k), R = cur.subspan(k);
  undo(L); // rollback DS updates from L before recursing
  pbs(vl, mid, L, has_q, split, undo, finish);
  pbs(mid + 1, vr, R, has_q, split, undo, finish); }
