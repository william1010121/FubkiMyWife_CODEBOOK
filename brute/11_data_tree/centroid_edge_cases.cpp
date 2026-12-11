#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll, ll>;
using pii = pair<int, int>;
#define X first
#define Y second
#define pb push_back
#define N 128
#include "../../codebook/3_Data_Structure/Centroid_Decomposition.cpp"
#include "../../codebook/3_Data_Structure/Centroid_Decomp_Static.cpp"

namespace {

struct Edge {
  int u, v, w;
};

vector<vector<ll>> distances(int n, const vector<Edge> &edges) {
  vector<vector<pair<int, int>>> g(n + 1);
  for (auto e : edges)
    g[e.u].push_back({e.v, e.w}), g[e.v].push_back({e.u, e.w});
  vector<vector<ll>> d(n + 1, vector<ll>(n + 1));
  for (int s = 1; s <= n; ++s) {
    vector<int> parent(n + 1, -1), st = {s};
    parent[s] = 0;
    while (!st.empty()) {
      int u = st.back();
      st.pop_back();
      for (auto [v, w] : g[u])
        if (v != parent[u])
          parent[v] = u, d[s][v] = d[s][u] + w, st.push_back(v);
    }
  }
  return d;
}

[[noreturn]] void mismatch(const string &name, int mark_count, int u,
                           ll got, ll want) {
  cerr << "centroid mismatch case=" << name << " marks=" << mark_count
       << " query=" << u << " got=" << got << " want=" << want << '\n';
  exit(1);
}

void check(const string &name, Cent_Dec &cd, const vector<vector<ll>> &d,
           const vector<int> &marked) {
  int n = static_cast<int>(d.size()) - 1;
  for (int u = 1; u <= n; ++u) {
    ll want = 0;
    for (int v : marked) want += d[u][v];
    ll got = cd.query(u);
    if (got != want) mismatch(name, marked.size(), u, got, want);
  }
}

void run_case(const string &name, int n, const vector<Edge> &edges) {
  auto d = distances(n, edges);
  Cent_Dec cd;

  auto rebuild = [&] {
    cd.init(n);
    for (auto e : edges) cd.add_edge(e.u, e.v, e.w);
    cd.build();
    vector<int> component(n + 1);
    for (int u = 1; u <= n; ++u)
      for (int a = u; a; a = cd.pa[a]) ++component[a];
    for (int u = 1; u <= n; ++u) {
      assert(cd.done[u] == 0);
      assert(cd.layer[u] <= __lg(n));
      if (cd.pa[u]) assert(2 * component[u] <= component[cd.pa[u]]);
      for (int a = u; a; a = cd.pa[a]) {
        assert(cd.dis[cd.layer[a]][u] == d[a][u]);
        if (cd.pa[a]) assert(cd.layer[cd.pa[a]] + 1 == cd.layer[a]);
      }
    }
  };

  rebuild();
  vector<int> marked;
  check(name, cd, d, marked);

  // Mark every vertex once, then stress multiplicity and unusual update order.
  for (int u = 1; u <= n; ++u) {
    cd.modify(u), marked.push_back(u);
    check(name, cd, d, marked);
  }
  for (int q = 0; q < 4 * n + 9; ++q) {
    int u = 1 + (q * q + 7 * q + 3) % n;
    cd.modify(u), marked.push_back(u);
    check(name, cd, d, marked);
  }

  // init() must clear all accumulated information when an object is reused.
  rebuild();
  marked.clear();
  check(name + ":reinit", cd, d, marked);
  for (int q = 0; q < 3 * n + 1; ++q) {
    int u = n - (q * 5 + 1) % n;
    cd.modify(u), marked.push_back(u);
    check(name + ":reinit", cd, d, marked);
  }
}

vector<Edge> chain(int n) {
  vector<Edge> e;
  for (int v = 2; v <= n; ++v) e.push_back({v - 1, v, (7 * v) % 23});
  return e;
}

vector<Edge> star(int n) {
  vector<Edge> e;
  for (int v = 2; v <= n; ++v) e.push_back({1, v, (11 * v) % 29});
  return e;
}

}  // namespace

int main() {
  {
    Cent_Dec cd;
    for (int n : {N - 1, 1, 7, N - 1, 2}) {
      cd.init(n);
      auto e = n == 7 ? star(n) : chain(n);
      for (auto edge : e) cd.add_edge(edge.u, edge.v, edge.w);
      cd.build();
      auto d = distances(n, e);
      check("resize-empty", cd, d, {});
      for (int u = n; u >= 1; --u) cd.modify(u);
      vector<int> marked(n);
      iota(marked.begin(), marked.end(), 1);
      check("resize-marked", cd, d, marked);
    }
  }
  run_case("singleton", 1, {});
  run_case("two-vertex-zero-edge", 2, {{1, 2, 0}});
  run_case("chain", 63, chain(63));
  run_case("star", 63, star(63));
  run_case("capacity-chain", N - 1, chain(N - 1));
  run_case("capacity-star", N - 1, star(N - 1));
  run_case("signed-path", 5,
           {{1, 2, -7}, {2, 3, 0}, {3, 4, 7}, {4, 5, -11}});
  run_case("wide-signed-weights", 5,
           {{1, 2, INT_MAX}, {2, 3, INT_MAX},
            {3, 4, INT_MIN}, {4, 5, INT_MIN}});

  {
    // Even path: two possible centroids, labels unrelated to traversal.
    int n = N - 2;
    vector<Edge> e;
    auto label = [&](int i) { return (5 * i + 17) % n + 1; };
    for (int i = 1; i < n; ++i)
      e.push_back({label(i - 1), label(i),
                   i & 1 ? INT_MIN : INT_MAX});
    reverse(e.begin(), e.end());
    run_case("even-relabeled-signed-path", n, e);

    // Repeated marks make count*distance far exceed int; ll still fits.
    Cent_Dec cd;
    cd.init(n);
    for (auto &edge : e) {
      edge.w = INT_MAX;
      cd.add_edge(edge.u, edge.v, edge.w);
    }
    cd.build();
    auto d = distances(n, e);
    const int marked = label(0), copies = 200000;
    for (int q = 1; q <= copies; ++q) {
      cd.modify(marked);
      if (q == 1 || q == copies || q % 10000 == 0)
        for (int u = 1; u <= n; ++u)
          assert(cd.query(u) == q * d[u][marked]);
    }
    assert(cd.query(marked) == 0);
  }

  vector<Edge> balanced;
  for (int v = 2; v <= 63; ++v)
    balanced.push_back({v / 2, v, (v * 13) % 31});
  run_case("balanced", 63, balanced);

  // All labeled trees through n=6 via independent Pruefer decoding.
  for (int n = 2; n <= 6; ++n) {
    int count = 1;
    for (int i = 0; i < n - 2; ++i) count *= n;
    for (int code = 0; code < count; ++code) {
      int digits = code;
      vector<int> sequence(n - 2), degree(n + 1, 1);
      for (int &u : sequence) u = 1 + digits % n, digits /= n;
      for (int u : sequence) ++degree[u];
      vector<Edge> edges;
      for (int u : sequence) {
        int leaf = 1;
        while (degree[leaf] != 1) ++leaf;
        edges.push_back({leaf, u, (leaf + u + code) % 7 - 3});
        --degree[leaf], --degree[u];
      }
      vector<int> ends;
      for (int u = 1; u <= n; ++u) if (degree[u] == 1) ends.push_back(u);
      edges.push_back({ends[0], ends[1], code % 5 - 2});
      if (code & 1) reverse(edges.begin(), edges.end());
      run_case("exhaustive-labeled-" + to_string(n) + "-" +
               to_string(code), n, edges);
    }
  }

  mt19937 rng(0x11C0DE);
  for (int tc = 0; tc < 140; ++tc) {
    int n = 2 + rng() % 48;
    vector<Edge> e;
    for (int v = 2; v <= n; ++v) {
      int p = 1 + rng() % (v - 1);
      int w = rng() % 41;  // zero-weight edges are intentional.
      e.push_back({p, v, w});
    }
    run_case("random-" + to_string(tc), n, e);
  }

  // Test static 0-base centroid_decomp: exact distance-K pair counting
  auto check_static = [&](int n, const vector<vector<int>> &g) {
    vector<ll> naive(n + 1, 0);
    for (int s = 0; s < n; ++s) {
      vector<int> dist(n, -1), q = {s};
      dist[s] = 0;
      for (int i = 0; i < (int)q.size(); ++i) {
        int u = q[i];
        if (u > s) ++naive[dist[u]];
        for (int v : g[u])
          if (dist[v] == -1) dist[v] = dist[u] + 1, q.push_back(v);
      }
    }
    vector<ll> got(n + 1, 0), got_prune(n + 1, 0);
    vector<int> cnt(n + 1, 0), dep(n, 0), sub, all_d;
    cnt[0] = 1;
    // Void visitor test (visits full subtree)
    centroid_decomp(g, [&](int cen, auto dfs) {
      all_d.clear();
      dep[cen] = 0;
      for (int v : g[cen]) {
        sub.clear();
        dfs(v, [&](int u, int p, int) {
          dep[u] = dep[p] + 1;
          sub.push_back(dep[u]);
        });
        for (int d : sub) {
          for (int K = d; K <= n; ++K) got[K] += cnt[K - d];
        }
        for (int d : sub) ++cnt[d], all_d.push_back(d);
      }
      for (int d : all_d) cnt[d] = 0;
    });
    for (int K = 1; K <= n; ++K) assert(got[K] == naive[K]);

    // Bool-pruning visitor test (prunes when dep > lim)
    for (int lim : {1, 2, max(1, n / 2)}) {
      fill(got_prune.begin(), got_prune.end(), 0);
      centroid_decomp(g, [&](int cen, auto dfs) {
        all_d.clear();
        dep[cen] = 0;
        for (int v : g[cen]) {
          sub.clear();
          dfs(v, [&](int u, int p, int) {
            if ((dep[u] = dep[p] + 1) > lim) return false;
            sub.push_back(dep[u]);
            return true;
          });
          for (int d : sub) {
            for (int K = d; K <= n; ++K) got_prune[K] += cnt[K - d];
          }
          for (int d : sub) ++cnt[d], all_d.push_back(d);
        }
        for (int d : all_d) cnt[d] = 0;
      });
      for (int K = 1; K <= min(n, lim); ++K) assert(got_prune[K] == naive[K]);
    }
  };
  auto check_static_weighted = [&](int n,
                                   const vector<vector<pair<int, ll>>> &wg,
                                   ll K) {
    ll naive = 0;
    for (int s = 0; s < n; ++s) {
      vector<ll> dist(n, 0);
      vector<int> vis(n, 0), q = {s};
      vis[s] = 1;
      for (int i = 0; i < (int)q.size(); ++i) {
        int u = q[i];
        if (u > s && dist[u] <= K) ++naive;
        for (auto [v, w] : wg[u])
          if (!vis[v]) vis[v] = 1, dist[v] = dist[u] + w, q.push_back(v);
      }
    }
    auto count_le = [&](vector<ll> &a) -> ll {
      sort(a.begin(), a.end());
      ll res = 0;
      for (int l = 0, r = (int)a.size() - 1; l < r; ++l) {
        while (l < r && a[l] + a[r] > K) --r;
        res += r - l;
      }
      return res;
    };
    ll got = 0;
    vector<ll> dist(n);
    centroid_decomp(wg, [&](int cen, auto dfs) {
      vector<ll> all = {0};
      dist[cen] = 0;
      for (auto e : wg[cen]) {
        vector<ll> sub;
        dfs(e, [&](int u, int p, auto ed) {
          dist[u] = dist[p] + ed.second;
          sub.push_back(dist[u]);
        });
        got -= count_le(sub);
        all.insert(all.end(), sub.begin(), sub.end());
      }
      got += count_le(all);
    });
    assert(got == naive);
  };
  check_static(0, {});
  check_static(1, {{}});
  check_static(2, {{1}, {0}});
  for (int n = 2; n <= 6; ++n) {
    int count = 1;
    for (int i = 0; i < n - 2; ++i) count *= n;
    for (int code = 0; code < count; ++code) {
      int digits = code;
      vector<int> seq(n - 2), deg(n, 1);
      for (int &u : seq) u = digits % n, digits /= n, ++deg[u];
      vector<vector<int>> g(n);
      for (int u : seq) {
        int leaf = 0;
        while (deg[leaf] != 1) ++leaf;
        g[leaf].push_back(u); g[u].push_back(leaf);
        --deg[leaf], --deg[u];
      }
      vector<int> ends;
      for (int u = 0; u < n; ++u) if (deg[u] == 1) ends.push_back(u);
      g[ends[0]].push_back(ends[1]); g[ends[1]].push_back(ends[0]);
      check_static(n, g);
    }
  }
  for (int tc = 0; tc < 60; ++tc) {
    int n = 5 + rng() % 45;
    vector<vector<int>> g(n);
    for (int v = 1; v < n; ++v) {
      int p = (tc % 3 == 0) ? v - 1 : (tc % 3 == 1 ? 0 : rng() % v);
      g[p].push_back(v); g[v].push_back(p);
    }
    check_static(n, g);
  }
  check_static_weighted(0, {}, 5);
  check_static_weighted(1, {{}}, 0);
  check_static_weighted(2, {{{1, 3}}, {{0, 3}}}, 3);
  check_static_weighted(2, {{{1, 4}}, {{0, 4}}}, 3);
  for (int tc = 0; tc < 80; ++tc) {
    int n = 3 + rng() % 45;
    vector<vector<pair<int, ll>>> wg(n);
    for (int v = 1; v < n; ++v) {
      int p = (tc % 4 == 0) ? v - 1 : (tc % 4 == 1 ? 0 : rng() % v);
      ll w = (tc % 5 == 0) ? (ll)(rng() % 21) - 10 : (ll)(rng() % 10);
      wg[p].push_back({v, w}); wg[v].push_back({p, w});
    }
    check_static_weighted(n, wg, (ll)(rng() % 25) - 5);
  }
  cout << "centroid edge cases: PASS\n";
}
