#include "../../codebook/1_Basic/Default_code.cpp"
#include "../../codebook/3_Data_Structure/ZKW_SegTree.cpp"
#include "../../codebook/3_Data_Structure/Heavy_light_Decomposition.cpp"

namespace {
struct Edge { int u, v; ll w; };

vector<int> naive_path(int n, const vector<vector<int>> &adj, int s, int t) {
  vector<int> par(n, -1), q = {s};
  par[s] = s;
  for (int i = 0; i < SZ(q); ++i) {
    int u = q[i];
    for (int v : adj[u])
      if (par[v] == -1) par[v] = u, q.pb(v);
  }
  vector<int> p;
  for (int cur = t; ; cur = par[cur]) {
    p.pb(cur);
    if (cur == s) break;
  }
  reverse(ALL(p));
  return p;
}

void check_tree(int n, const vector<Edge> &edges, const vector<ll> &vval,
                int root, mt19937_64 &rng) {
  HLD hld(n);
  vector<vector<int>> adj(n);
  for (auto [u, v, w] : edges) {
    hld.add_edge(u, v);
    adj[u].pb(v);
    adj[v].pb(u);
  }
  hld.build(root);
  if (n == 0) return;

  // Verify DFS order invariants and subtree intervals
  vector<int> seen(n, 0);
  for (int i = 0; i < n; ++i) {
    int u = hld.rev[i];
    assert(hld.in[u] == i);
    assert(0 <= hld.in[u] && hld.in[u] < hld.out[u] && hld.out[u] <= n);
    seen[u]++;
  }
  for (int u = 0; u < n; ++u) assert(seen[u] == 1);

  vector<ll> base_v(n), base_e(n, 0), ew_node(n, 0);
  for (int u = 0; u < n; ++u) base_v[hld.in[u]] = vval[u];
  for (auto [u, v, w] : edges) {
    int c = hld.dep[u] > hld.dep[v] ? u : v;
    ew_node[c] = w;
    base_e[hld.in[c]] = w;
  }
  ZKW seg_v(base_v), seg_e(base_e);

  // Pairwise LCA, vertex path, edge path, and directed path order
  if (n <= 25) {
    for (int u = 0; u < n; ++u) {
      for (int v = 0; v < n; ++v) {
        auto p = naive_path(n, adj, u, v);
        int want_lca = p[0];
        for (int x : p)
          if (hld.dep[x] < hld.dep[want_lca]) want_lca = x;
        assert(hld.lca(u, v) == want_lca);

        // Vertex sum
        ll want_v = 0, got_v = 0;
        for (int x : p) want_v += vval[x];
        hld.path(u, v, false, [&](int l, int r) { got_v += seg_v.qry(l, r); });
        assert(got_v == want_v);

        // Edge sum
        ll want_e = 0, got_e = 0;
        for (int x : p)
          if (x != want_lca) want_e += ew_node[x];
        hld.path(u, v, true, [&](int l, int r) { got_e += seg_e.qry(l, r); });
        assert(got_e == want_e);

        // Non-commutative directed vertex path
        vector<int> got_seq;
        hld.path_dir(u, v, false, [&](int l, int r, bool up) {
          if (up) {
            for (int pos = r - 1; pos >= l; --pos) got_seq.pb(hld.rev[pos]);
          } else {
            for (int pos = l; pos < r; ++pos) got_seq.pb(hld.rev[pos]);
          }
        });
        assert(got_seq == p);

        // Non-commutative directed edge path
        vector<int> want_eseq, got_eseq;
        int lca_idx = int(find(ALL(p), want_lca) - p.begin());
        for (int i = 0; i < lca_idx; ++i) want_eseq.pb(p[i]);
        for (int i = lca_idx + 1; i < SZ(p); ++i) want_eseq.pb(p[i]);
        hld.path_dir(u, v, true, [&](int l, int r, bool up) {
          if (up) {
            for (int pos = r - 1; pos >= l; --pos) got_eseq.pb(hld.rev[pos]);
          } else {
            for (int pos = l; pos < r; ++pos) got_eseq.pb(hld.rev[pos]);
          }
        });
        assert(got_eseq == want_eseq);
      }
    }
  }

  // Subtree vertex & edge queries + range updates
  vector<ll> cur_v = vval;
  for (int step = 0; step < 15; ++step) {
    int u = int(rng() % n);
    ll delta = ll(rng() % 41) - 20;
    auto [sl, sr] = hld.subtree(u, false);
    seg_v.add(sl, sr, delta);
    // Update cur_v in subtree of u
    vector<int> sub_nodes;
    auto dfs_sub = [&](auto &&self, int x) -> void {
      sub_nodes.pb(x);
      for (int y : hld.g[x]) self(self, y);
    };
    dfs_sub(dfs_sub, u);
    for (int x : sub_nodes) cur_v[x] += delta;

    ll got_sub_v = seg_v.qry(sl, sr), want_sub_v = 0;
    for (int x : sub_nodes) want_sub_v += cur_v[x];
    assert(got_sub_v == want_sub_v);

    auto [el, er] = hld.subtree(u, true);
    ll got_sub_e = seg_e.qry(el, er), want_sub_e = 0;
    for (int x : sub_nodes)
      if (x != u) want_sub_e += ew_node[x];
    assert(got_sub_e == want_sub_e);

    int q1 = int(rng() % n), q2 = int(rng() % n);
    auto p = naive_path(n, adj, q1, q2);
    ll want_pv = 0, got_pv = 0;
    for (int x : p) want_pv += cur_v[x];
    hld.path(q1, q2, false, [&](int l, int r) { got_pv += seg_v.qry(l, r); });
    assert(got_pv == want_pv);
  }
}
} // namespace

int main() {
  mt19937_64 rng(2026121106);
  // n = 0, 1, 2
  check_tree(0, {}, {}, 0, rng);
  check_tree(1, {}, {42}, 0, rng);
  check_tree(2, {{0, 1, 7}}, {10, -3}, 0, rng);
  check_tree(2, {{0, 1, 7}}, {10, -3}, 1, rng);

  // All labeled trees n = 2..6 via Prufer codes
  for (int n = 2; n <= 6; ++n) {
    int count = 1;
    for (int i = 0; i < n - 2; ++i) count *= n;
    for (int code = 0; code < count; ++code) {
      int digits = code;
      vector<int> seq(n - 2), deg(n, 1);
      for (int &u : seq) u = digits % n, digits /= n, ++deg[u];
      vector<Edge> edges;
      for (int u : seq) {
        int leaf = 0;
        while (deg[leaf] != 1) ++leaf;
        edges.pb({leaf, u, (leaf * 3 + u + code) % 19 - 9});
        --deg[leaf], --deg[u];
      }
      vector<int> ends;
      for (int u = 0; u < n; ++u)
        if (deg[u] == 1) ends.pb(u);
      edges.pb({ends[0], ends[1], code % 11 - 5});
      vector<ll> vval(n);
      for (int u = 0; u < n; ++u) vval[u] = ((u + code) % 5 - 2) * 100LL;
      check_tree(n, edges, vval, code % n, rng);
    }
  }

  // Random larger trees, chains, stars
  for (int tc = 0; tc < 80; ++tc) {
    int n = 10 + int(rng() % 70);
    vector<Edge> edges;
    for (int i = 1; i < n; ++i) {
      int p = (tc % 3 == 0) ? i - 1 : (tc % 3 == 1 ? 0 : int(rng() % i));
      edges.pb({p, i, ll(rng() % 2001) - 1000});
    }
    vector<ll> vval(n);
    for (ll &x : vval) x = ll(rng() % 2001) - 1000;
    check_tree(n, edges, vval, int(rng() % n), rng);
  }
  cout << "PASS HLD: 0-base vertex/edge path, path_dir, lca, subtree\n";
}
