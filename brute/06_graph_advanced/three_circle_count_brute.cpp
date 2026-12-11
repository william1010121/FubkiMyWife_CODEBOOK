#include "../../codebook/1_Basic/Default_code.cpp"
#include "../../codebook/2_Graph/Three_Circle_Count.cpp"

static pair<ll, ll> oracle_c3_c4_small(int n, const vector<pii> &ed) {
  vector<vector<int>> adj(n, vector<int>(n, 0));
  for (auto [u, v] : ed) adj[u][v] = adj[v][u] = 1;
  ll c3 = 0, c4 = 0;
  for (int i = 0; i < n; ++i)
    for (int j = i + 1; j < n; ++j) if (adj[i][j])
      for (int k = j + 1; k < n; ++k)
        c3 += (adj[i][k] && adj[j][k]);
  for (int a = 0; a < n; ++a)
    for (int b = a + 1; b < n; ++b)
      for (int c = b + 1; c < n; ++c)
        for (int d = c + 1; d < n; ++d) {
          c4 += (adj[a][b] && adj[b][c] && adj[c][d] && adj[d][a]);
          c4 += (adj[a][b] && adj[b][d] && adj[d][c] && adj[c][a]);
          c4 += (adj[a][c] && adj[c][b] && adj[b][d] && adj[d][a]);
        }
  return {c3, c4};
}

static pair<ll, ll> oracle_c3_c4_fast(int n, const vector<pii> &ed) {
  vector<vector<int>> adj(n, vector<int>(n, 0));
  for (auto [u, v] : ed) adj[u][v] = adj[v][u] = 1;
  ll c3 = 0, c4 = 0;
  for (int i = 0; i < n; ++i)
    for (int j = i + 1; j < n; ++j) if (adj[i][j])
      for (int k = j + 1; k < n; ++k)
        c3 += (adj[i][k] && adj[j][k]);
  for (int a = 0; a < n; ++a)
    for (int b = a + 1; b < n; ++b) {
      ll common = 0;
      for (int c = 0; c < n; ++c)
        if (adj[a][c] && adj[b][c]) ++common;
      c4 += common * (common - 1) / 2;
    }
  return {c3, c4 / 2};
}

int main() {
  assert((count_c3_c4(0, {}) == pair<ll, ll>{0, 0}));
  assert((count_c3_c4(1, {}) == pair<ll, ll>{0, 0}));
  assert((count_c3_c4(2, {{0, 1}}) == pair<ll, ll>{0, 0}));
  assert((count_c3_c4(4, {{0, 1}, {1, 2}, {2, 3}, {3, 0}}) == pair<ll, ll>{0, 1}));
  assert((count_c3_c4(4, {{0, 1}, {1, 2}, {2, 3}, {3, 0}, {0, 2}}) == pair<ll, ll>{2, 1}));
  {
    vector<pii> k4;
    for (int i = 0; i < 4; ++i)
      for (int j = i + 1; j < 4; ++j) k4.pb({i, j});
    assert((count_c3_c4(4, k4) == pair<ll, ll>{4, 3}));
  }
  {
    vector<pii> k33;
    for (int i = 0; i < 3; ++i)
      for (int j = 3; j < 6; ++j) k33.pb({i, j});
    assert((count_c3_c4(6, k33) == pair<ll, ll>{0, 9}));
  }
  {
    vector<pii> k5;
    for (int i = 0; i < 5; ++i)
      for (int j = i + 1; j < 5; ++j) k5.pb({i, j});
    assert((count_c3_c4(5, k5) == pair<ll, ll>{10, 15}));
  }
  for (int n = 3; n <= 6; ++n) {
    vector<pii> all;
    for (int i = 0; i < n; ++i)
      for (int j = i + 1; j < n; ++j) all.pb({i, j});
    int E = SZ(all);
    for (int msk = 0; msk < (1 << E); ++msk) {
      if (n == 6 && msk % 19 != 0) continue; // keep fast
      vector<pii> ed;
      for (int i = 0; i < E; ++i) if (msk >> i & 1) ed.pb(all[i]);
      auto small = oracle_c3_c4_small(n, ed);
      auto fast = oracle_c3_c4_fast(n, ed);
      assert(small == fast);
      assert(count_c3_c4(n, ed) == small);
    }
  }
  mt19937 rng(20261211);
  for (int tc = 0; tc < 400; ++tc) {
    int n = 1 + int(rng() % 45);
    vector<pii> ed;
    for (int i = 0; i < n; ++i)
      for (int j = i + 1; j < n; ++j)
        if (int(rng() % 100) < (tc % 5 + 1) * 18) ed.pb({i, j});
    assert(count_c3_c4(n, ed) == oracle_c3_c4_fast(n, ed));
  }
  { // Star K_{1, 50000} -> 0, 0
    vector<pii> star; star.reserve(50000);
    for (int i = 1; i <= 50000; ++i) star.pb({0, i});
    assert((count_c3_c4(50001, star) == pair<ll, ll>{0, 0}));
  }
  { // K_{2, 20000} -> 0 triangles, C(20000, 2) 4-cycles
    vector<pii> k2n; k2n.reserve(40000);
    for (int i = 2; i < 20002; ++i) k2n.pb({0, i}), k2n.pb({1, i});
    assert((count_c3_c4(20002, k2n) == pair<ll, ll>{0, 20000LL * 19999 / 2}));
  }
  {
    int n = 20000;
    vector<pii> ed; ed.reserve(100000);
    for (int i = 0; i < 100000; ++i) {
      int u = i % n, v = (i * 131 + 1 + i / n) % n;
      if (u != v && u < v) ed.pb({u, v});
    }
    sort(ALL(ed)); ed.erase(unique(ALL(ed)), ed.end());
    auto [c3, c4] = count_c3_c4(n, ed);
    assert(c3 >= 0 && c4 >= 0);
  }
  cout << "PASS Three_Circle_Count (C3 & C4): exhaustive, random, K_{2,20000} & 1e5-edge stress\n";
}
