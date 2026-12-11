#include "../../codebook/1_Basic/Default_code.cpp"
#include "../../codebook/3_Data_Structure/ZKW_Monoid.cpp"
#include "../../codebook/3_Data_Structure/ZKW_DP_Block.cpp"
#include "../../codebook/3_Data_Structure/ZKW_Graph.cpp"

namespace {
constexpr ll MOD = 1000000007;

struct Mat {
  array<array<ll, 2>, 2> a{};
  bool operator==(const Mat &o) const = default;
};

Mat mat_id() {
  Mat m;
  m.a[0][0] = m.a[1][1] = 1;
  return m;
}

Mat mat_mul(const Mat &x, const Mat &y) {
  Mat z;
  for (int i = 0; i < 2; ++i)
    for (int k = 0; k < 2; ++k)
      for (int j = 0; j < 2; ++j)
        z.a[i][j] = (z.a[i][j] + x.a[i][k] * y.a[k][j]) % MOD;
  return z;
}

void test_zkw_monoid() {
  mt19937_64 rng(2026121101);
  auto rand_mat = [&] {
    Mat m;
    for (int i = 0; i < 2; ++i)
      for (int j = 0; j < 2; ++j)
        m.a[i][j] = ll(rng() % 1000);
    return m;
  };
  for (int n : {0, 1, 2, 3, 4, 5, 7, 8, 9, 15, 16, 17, 64}) {
    for (int trial = 0; trial < 10; ++trial) {
      vector<Mat> ref(n);
      for (auto &m : ref) m = rand_mat();
      ZKWMonoid seg = trial % 2
        ? ZKWMonoid(ref, mat_mul, mat_id())
        : [&] {
            ZKWMonoid s(n, mat_mul, mat_id());
            for (int i = 0; i < n; ++i) s.set(i, ref[i]);
            return s;
          }();
      for (int op = 0; op < 80; ++op) {
        int l = n ? int(rng() % (n + 1)) : 0;
        int r = n ? int(rng() % (n + 1)) : 0;
        if (op % 7 == 0 && l > r) swap(l, r); // also test l >= r
        if (op % 2 == 0 && n > 0) {
          int p = int(rng() % n);
          Mat v = rand_mat();
          ref[p] = v;
          seg.set(p, v);
        } else {
          Mat want = mat_id();
          for (int i = l; i < r; ++i) want = mat_mul(want, ref[i]);
          Mat got = seg.qry(l, r);
          assert(got == want);
        }
      }
    }
  }
}

void test_offline_dp_order() {
  // Non-commutative polynomial hash aggregation in strict left-to-right order
  mt19937_64 rng(2026121102);
  constexpr ll B = 1315423911ULL % MOD;
  for (int n : {1, 2, 3, 7, 8, 9, 16, 33, 64, 65}) {
    for (int tc = 0; tc < 8; ++tc) {
      vector<int> L(n), R(n);
      for (int i = 0; i < n; ++i) {
        if (i == 0 || rng() % 5 == 0) {
          L[i] = 1; R[i] = 0; // empty range
        } else {
          int a = int(rng() % i), b = int(rng() % i);
          if (a > b) swap(a, b);
          L[i] = a; R[i] = b + 1; // [L[i], R[i]) with R[i] <= i
        }
      }
      ZKWBlock zb(n);
      vector<vector<int>> ops(2 * zb.sz);
      for (int i = 0; i < n; ++i)
        zb.each(L[i], R[i], [&](int u) { ops[u].pb(i); });

      vector<ll> dp(n), pw(n + 1, 1);
      for (int i = 1; i <= n; ++i) pw[i] = pw[i - 1] * B % MOD;
      vector<ll> acc(n, 0);
      vector<int> cnt(n, 0);

      for (int i = 0; i < n; ++i) {
        dp[i] = (acc[i] * 3 + (i + 7)) % MOD;
        zb.climb(i, [&](int u, int st, int len) {
          if (ops[u].empty()) return;
          auto blk = span(dp).subspan(st, len);
          ll h = 0;
          for (ll v : blk) h = (h * B + v) % MOD;
          for (int q : ops[u]) {
            acc[q] = (acc[q] * pw[len] + h) % MOD;
            cnt[q] += len;
          }
        });
      }

      vector<ll> naive(n);
      for (int i = 0; i < n; ++i) {
        ll h = 0;
        for (int j = L[i]; j < R[i]; ++j) h = (h * B + naive[j]) % MOD;
        naive[i] = (h * 3 + (i + 7)) % MOD;
        assert(cnt[i] == max(0, R[i] - L[i]));
        assert(dp[i] == naive[i]);
      }
    }
  }
}

void test_online_static_to_dynamic() {
  mt19937_64 rng(2026121103);
  for (int n : {1, 2, 3, 7, 8, 9, 16, 33, 64, 65}) {
    vector<int> L(n), R(n);
    vector<ll> X(n);
    for (int i = 0; i < n; ++i) {
      if (i == 0 || rng() % 6 == 0) {
        L[i] = 1; R[i] = 0;
      } else {
        int a = int(rng() % i), b = int(rng() % i);
        if (a > b) swap(a, b);
        L[i] = a; R[i] = b + 1;
      }
      X[i] = ll(rng() % 50) - 10;
    }
    ZKWBlock zb(n);
    vector<vector<ll>> ds(2 * zb.sz);
    vector<ll> dp(n), naive(n);
    for (int i = 0; i < n; ++i) {
      int c = 0;
      zb.each(L[i], R[i], [&](int u) {
        c += int(upper_bound(ALL(ds[u]), X[i]) - ds[u].begin());
      });
      dp[i] = (c * 7 - i + 13) % 37;
      zb.climb(i, [&](int u, int st, int len) {
        auto blk = span(dp).subspan(st, len);
        ds[u].assign(ALL(blk));
        ranges::sort(ds[u]);
      });
    }
    for (int i = 0; i < n; ++i) {
      int c = 0;
      for (int j = L[i]; j < R[i]; ++j) c += (naive[j] <= X[i]);
      naive[i] = (c * 7 - i + 13) % 37;
      assert(dp[i] == naive[i]);
    }
  }
}

void test_graph_edges() {
  mt19937_64 rng(2026121104);
  for (int n : {0, 1, 2, 3, 5, 8, 9, 16, 25}) {
    ZKWGraph zg(n);
    vector<vector<char>> want(n, vector<char>(n, 0));
    for (int i = 0; i < n; ++i) {
      int k = int(rng() % 4);
      while (k--) {
        int l = int(rng() % (n + 1));
        int r = int(rng() % (n + 1));
        if (l > r) swap(l, r);
        zg.add_range(zg.sz + i, l, r);
        for (int j = l; j < r; ++j) want[i][j] = 1;
      }
    }
    for (int i = 0; i < n; ++i) {
      vector<char> vis(2 * zg.sz, 0);
      vector<int> q;
      for (int to : zg.g[zg.sz + i])
        if (!vis[to]) vis[to] = 1, q.pb(to);
      for (int h = 0; h < SZ(q); ++h) {
        int u = q[h];
        if (u >= zg.sz) continue;
        for (int v : zg.g[u])
          if (!vis[v]) vis[v] = 1, q.pb(v);
      }
      for (int j = 0; j < n; ++j)
        assert(vis[zg.sz + j] == want[i][j]);
    }
  }
}
} // namespace

int main() {
  test_zkw_monoid();
  test_offline_dp_order();
  test_online_static_to_dynamic();
  test_graph_edges();
  cout << "PASS ZKW_Monoid_DP: monoid, offline/online DP & graph edges\n";
}
