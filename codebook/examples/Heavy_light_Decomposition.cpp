HLD hld(n); vector<ll> a(n); // ed: {u, v, w}, 0-base
for (auto [u, v, w] : ed) hld.add_edge(u, v);
hld.build(0); for (auto [u, v, w] : ed)
  a[hld.in[hld.dep[u] > hld.dep[v] ? u : v]] = w;
ZKW seg(a); ll psum = 0; // edge=true skips LCA
hld.path(u, v, true, [&](int l, int r) {
  psum += seg.qry(l, r); });
auto [sl, sr] = hld.subtree(u, true); seg.add(sl, sr, 5);
vector<int> ord; // non-commutative path u -> v
hld.path_dir(u, v, false, [&](int l, int r, bool up) {
  for (int i = up ? r - 1 : l; up ? i >= l : i < r;
       i += up ? -1 : 1) ord.pb(hld.rev[i]); });
