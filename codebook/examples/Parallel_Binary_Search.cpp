struct Op { int id, l, r, k, p, v, d; bool go_left; };
vector<int> bit(n + 1); vector<int> ans(q); // dynamic kth
auto has_q = [](span<Op> s) {
  return ranges::any_of(s, [](auto &o) {return o.id>=0;});
};
auto split = [&](int, int mid, span<Op> s) {
  for (auto &o : s) if (o.id < 0) {
    if ((o.go_left = o.v <= mid))
      for (int i=o.p; i<=n; i+=i&-i) bit[i] += o.d;
  } else { int c = 0;
    for (int i = o.r; i > 0; i -= i & -i) c += bit[i];
    for (int i=o.l-1; i>0; i-=i&-i) c -= bit[i];
    if (!(o.go_left = c >= o.k)) o.k -= c; } };
auto undo = [&](span<Op> L) {
  for (auto &o : L) if (o.id < 0)
    for (int i=o.p; i<=n; i+=i&-i) bit[i] -= o.d; };
auto fin = [&](int v, span<Op> s) {
  for (auto &o : s) if (o.id >= 0) ans[o.id] = v; };
pbs(INT_MIN, INT_MAX, span<Op>(ops), has_q, split, undo,
    fin);
