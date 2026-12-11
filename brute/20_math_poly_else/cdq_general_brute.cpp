#include "../../codebook/1_Basic/Default_code.cpp"
#include "../../codebook/9_Else/CDQ_General.cpp"

namespace {
// Task (a): D=1, 2D dynamic point-add + rectangle-sum
void test_2d_dynamic(mt19937_64 &rng) {
  for (int trial = 0; trial < 200; ++trial) {
    int n_ops = int(rng() % 80) + 1;
    int X = int(rng() % 12) + 1;
    int Y = int(rng() % 12) + 1;

    struct Op { int x, y1, y2, sgn, qid; ll v; };
    vector<Op> ops;
    vector<vector<ll>> grid(X + 1, vector<ll>(Y + 1, 0));
    vector<ll> want;
    int qcnt = 0;

    for (int t = 0; t < n_ops; ++t) {
      if (rng() % 2 == 0) {
        int x = int(rng() % X) + 1;
        int y = int(rng() % Y) + 1;
        ll v = ll(rng() % 201) - 100;
        ops.pb({x, y, y, 0, -1, v});
        grid[x][y] += v;
      } else {
        int x1 = int(rng() % X) + 1, x2 = int(rng() % X) + 1;
        int y1 = int(rng() % Y) + 1, y2 = int(rng() % Y) + 1;
        if (x1 > x2) swap(x1, x2);
        if (y1 > y2) swap(y1, y2);
        ll s = 0;
        for (int x = x1; x <= x2; ++x)
          for (int y = y1; y <= y2; ++y) s += grid[x][y];
        int id = qcnt++;
        want.pb(s);
        ops.pb({x2, y1, y2, +1, id, 0});
        if (x1 > 1) ops.pb({x1 - 1, y1, y2, -1, id, 0});
      }
    }

    vector<ll> bit(Y + 1, 0);
    vector<ll> ans(qcnt, 0);
    vector<CdqItem> items(SZ(ops));
    for (int i = 0; i < SZ(ops); ++i)
      items[i] = {i, ops[i].qid < 0, ops[i].qid >= 0};
    cdq_kd(1, items, [&](int id, int) { return ops[id].x; },
      [&](int id) {
        for (int i = ops[id].y1; i <= Y; i += i & -i) bit[i] += ops[id].v;
      },
      [&](int id) {
        auto &o = ops[id];
        ll s = 0;
        for (int i = o.y2; i > 0; i -= i & -i) s += bit[i];
        for (int i = o.y1 - 1; i > 0; i -= i & -i) s -= bit[i];
        ans[o.qid] += o.sgn * s;
      },
      [&](int id) {
        for (int i = ops[id].y1; i <= Y; i += i & -i) bit[i] -= ops[id].v;
      });
    assert(ans == want);
    for (ll x : bit) assert(x == 0);
  }
}

// Task (b): D=2, 3D LIS DP: dp[i] = 1 + max_{j<i, xj<=xi, yj<=yi, zj<=zi} dp[j]
void test_3d_lis_dp(mt19937_64 &rng) {
  for (int trial = 0; trial < 250; ++trial) {
    int n = int(rng() % 55);
    int V = int(rng() % 6) + 1;
    vector<array<int, 3>> p(n);
    for (int i = 0; i < n; ++i)
      for (int d = 0; d < 3; ++d) p[i][d] = int(rng() % V) + 1;

    vector<int> want(n, 1);
    for (int i = 0; i < n; ++i)
      for (int j = 0; j < i; ++j)
        if (p[j][0] <= p[i][0] && p[j][1] <= p[i][1] && p[j][2] <= p[i][2])
          want[i] = max(want[i], want[j] + 1);

    vector<int> dp(n, 1), bit(V + 1, 0);
    vector<CdqItem> items(n);
    for (int i = 0; i < n; ++i) items[i] = {i, true, true};
    cdq_kd(2, items, [&](int id, int d) { return p[id][d]; },
      [&](int id) {
        for (int i = p[id][2]; i <= V; i += i & -i) bit[i] = max(bit[i], dp[id]);
      },
      [&](int id) {
        int mx = 0;
        for (int i = p[id][2]; i > 0; i -= i & -i) mx = max(mx, bit[i]);
        dp[id] = max(dp[id], 1 + mx);
      },
      [&](int id) {
        for (int i = p[id][2]; i <= V; i += i & -i) bit[i] = 0;
      });
    assert(dp == want);
    for (int x : bit) assert(x == 0);
  }
}

// Task (c): D=2, 3D dynamic point-add + 3D prefix box sum (time, x, y, z)
void test_3d_dynamic_prefix(mt19937_64 &rng) {
  for (int trial = 0; trial < 180; ++trial) {
    int n_ops = int(rng() % 70) + 1;
    int X = int(rng() % 6) + 1;
    int Y = int(rng() % 6) + 1;
    int Z = int(rng() % 6) + 1;

    struct Op { int c[3]; int qid; ll v; };
    vector<Op> ops;
    vector<vector<vector<ll>>> cube(
      X + 1, vector<vector<ll>>(Y + 1, vector<ll>(Z + 1, 0)));
    vector<ll> want;
    int qcnt = 0;

    for (int t = 0; t < n_ops; ++t) {
      if (rng() % 2 == 0) {
        int x = int(rng() % X) + 1;
        int y = int(rng() % Y) + 1;
        int z = int(rng() % Z) + 1;
        ll v = ll(rng() % 2001) - 1000;
        ops.pb({{x, y, z}, -1, v});
        cube[x][y][z] += v;
      } else {
        int x = int(rng() % X) + 1;
        int y = int(rng() % Y) + 1;
        int z = int(rng() % Z) + 1;
        ll s = 0;
        for (int a = 1; a <= x; ++a)
          for (int b = 1; b <= y; ++b)
            for (int c = 1; c <= z; ++c) s += cube[a][b][c];
        ops.pb({{x, y, z}, qcnt++, 0});
        want.pb(s);
      }
    }

    vector<ll> bit(Z + 1, 0);
    vector<ll> ans(qcnt, 0);
    vector<CdqItem> items(SZ(ops));
    for (int i = 0; i < SZ(ops); ++i)
      items[i] = {i, ops[i].qid < 0, ops[i].qid >= 0};
    cdq_kd(2, items, [&](int id, int d) { return ops[id].c[d]; },
      [&](int id) {
        for (int i = ops[id].c[2]; i <= Z; i += i & -i) bit[i] += ops[id].v;
      },
      [&](int id) {
        ll s = 0;
        for (int i = ops[id].c[2]; i > 0; i -= i & -i) s += bit[i];
        ans[ops[id].qid] += s;
      },
      [&](int id) {
        for (int i = ops[id].c[2]; i <= Z; i += i & -i) bit[i] -= ops[id].v;
      });
    assert(ans == want);
    for (ll x : bit) assert(x == 0);
  }
}
} // namespace

int main() {
  mt19937_64 rng(2026121102ULL);
  test_2d_dynamic(rng);
  test_3d_lis_dp(rng);
  test_3d_dynamic_prefix(rng);
  cout << "PASS CDQ_General: D=1 2D dynamic, D=2 3D LIS DP (in-order), D=2 3D prefix sum\n";
}
