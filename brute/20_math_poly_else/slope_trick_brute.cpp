#include "../../codebook/1_Basic/Default_code.cpp"
#include "../../codebook/9_Else/Slope_Trick.cpp"

namespace {

constexpr ll INF64 = (ll)4e18;

void test_random_ops(mt19937_64 &rng) {
  const int LO = -300, HI = 300, W = HI - LO + 1;
  const int QLO = -40, QHI = 40;
  for (int tc = 0; tc < 250; ++tc) {
    SlopeTrick st;
    vector<ll> f(W, 0);
    int steps = 1 + (int)(rng() % 25);
    for (int step = 0; step < steps; ++step) {
      int tp = (int)(rng() % 7);
      if (tp == 0) {
        ll c = (ll)(rng() % 21) - 10;
        st.add_const(c);
        for (int i = 0; i < W; ++i) f[i] += c;
      } else if (tp == 1) {
        ll a = (ll)(rng() % 25) - 12;
        ll w = (ll)(rng() % 6);
        st.add_below(a, w);
        for (int i = 0; i < W; ++i) {
          ll x = LO + i;
          f[i] += w * max(0LL, a - x);
        }
      } else if (tp == 2) {
        ll a = (ll)(rng() % 25) - 12;
        ll w = (ll)(rng() % 6);
        st.add_above(a, w);
        for (int i = 0; i < W; ++i) {
          ll x = LO + i;
          f[i] += w * max(0LL, x - a);
        }
      } else if (tp == 3) {
        ll a = (ll)(rng() % 25) - 12;
        ll w = (ll)(rng() % 6);
        st.add_abs(a, w);
        for (int i = 0; i < W; ++i) {
          ll x = LO + i;
          f[i] += w * llabs(x - a);
        }
      } else if (tp == 4) {
        st.prefix_min();
        for (int i = 1; i < W; ++i) f[i] = min(f[i], f[i - 1]);
      } else if (tp == 5) {
        st.suffix_min();
        for (int i = W - 2; i >= 0; --i) f[i] = min(f[i], f[i + 1]);
      } else {
        ll lo = (ll)(rng() % 7) - 3;
        ll hi = lo + (ll)(rng() % 6);
        st.slide_min(lo, hi);
        vector<ll> nf(W, INF64);
        for (int i = 0; i < W; ++i) {
          ll x = LO + i;
          for (ll y = x - hi; y <= x - lo; ++y) {
            if (y >= LO && y <= HI)
              nf[i] = min(nf[i], f[y - LO]);
          }
        }
        f.swap(nf);
      }
      ll brute_min = *min_element(f.begin(), f.end());
      assert(st.min_f == brute_min);
      for (int x = QLO; x <= QHI; ++x)
        assert(st.eval(x) == f[x - LO]);
    }
  }
}

void test_tree_merge(mt19937_64 &rng) {
  const int LO = -80, HI = 80, W = HI - LO + 1;
  for (int tc = 0; tc < 200; ++tc) {
    int n = 1 + (int)(rng() % 18);
    vector<vector<int>> g(n);
    for (int v = 1; v < n; ++v) {
      int p = (int)(rng() % v);
      g[p].pb(v), g[v].pb(p);
    }
    vector<ll> a(n), w(n);
    for (int i = 0; i < n; ++i) {
      a[i] = (ll)(rng() % 21) - 10;
      w[i] = 1 + (ll)(rng() % 5);
    }

    // Mode 0: b[child] >= b[par] (suffix_min + merge)
    // Mode 1: b[child] - b[par] in [lo, hi] (slide_min + merge)
    int mode = tc % 2;
    ll dlo = -2, dhi = 3;

    vector<SlopeTrick> st(n);
    auto dfs_st = [&](auto &&self, int u, int p) -> void {
      for (int v : g[u]) if (v != p) {
        self(self, v, u);
        if (mode == 0) st[v].suffix_min();
        else st[v].slide_min(-dhi, -dlo);
        st[u].merge(st[v]);
      }
      st[u].add_abs(a[u], w[u]);
    };
    dfs_st(dfs_st, 0, -1);

    vector<vector<ll>> dp(n, vector<ll>(W, 0));
    auto dfs_bf = [&](auto &&self, int u, int p) -> void {
      for (int i = 0; i < W; ++i) {
        ll x = LO + i;
        dp[u][i] = w[u] * llabs(x - a[u]);
      }
      for (int v : g[u]) if (v != p) {
        self(self, v, u);
        for (int i = 0; i < W; ++i) {
          ll x = LO + i, best = INF64;
          ll ylo = (mode == 0) ? x : x + dlo;
          ll yhi = (mode == 0) ? HI : x + dhi;
          for (ll y = max((ll)LO, ylo); y <= min((ll)HI, yhi); ++y)
            best = min(best, dp[v][y - LO]);
          dp[u][i] += best;
        }
      }
    };
    dfs_bf(dfs_bf, 0, -1);

    ll brute_min = *min_element(dp[0].begin(), dp[0].end());
    assert(st[0].min_f == brute_min);
    for (int x = -15; x <= 15; ++x)
      assert(st[0].eval(x) == dp[0][x - LO]);
  }
}

void test_large_weighted() {
  int n = 50000;
  mt19937_64 rng(20261211ULL);
  SlopeTrick st;
  vector<ll> a(n), w(n);
  for (int i = 0; i < n; ++i) {
    a[i] = (ll)(rng() % 200000001ULL) - 100000000LL;
    w[i] = 1 + (ll)(rng() % 100000ULL);
    st.prefix_min();
    st.add_abs(a[i], w[i]);
  }
  assert(st.min_f > 0);
  // Check convexity: eval at topL == min_f
  if (!st.L.empty()) {
    ll opt = st.topL();
    assert(st.eval(opt) == st.min_f);
    assert(st.eval(opt - 1) >= st.min_f);
    assert(st.eval(opt + 1) >= st.min_f);
  }
}

}  // namespace

int main() {
  mt19937_64 rng(0x5109EULL);
  test_random_ops(rng);
  test_tree_merge(rng);
  test_large_weighted();
  cout << "slope trick brute: PASS\n";
}
