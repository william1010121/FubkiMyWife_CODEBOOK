#include "../../codebook/1_Basic/Default_code.cpp"
#include "../../codebook/9_Else/Parallel_Binary_Search.cpp"

namespace {
struct Bit {
  int n;
  vector<int> t;
  Bit(int n) : n(n), t(n + 1, 0) {}
  void add(int i, int v) { for (; i <= n; i += i & -i) t[i] += v; }
  int sum(int i) const {
    int s = 0;
    for (; i > 0; i -= i & -i) s += t[i];
    return s;
  }
  int qry(int l, int r) const { return sum(r) - sum(l - 1); }
};

struct Op {
  int id, l, r, k, pos, val, d;
  bool go_left;
};

void test_dynamic_kth(int n, const vector<int> &init,
                      const vector<tuple<int, int, int, int>> &cmds) {
  // cmd: (1, l, r, k) query [l, r] 1-based k-th; (2, pos, new_val, 0) point set
  vector<int> a = init;
  vector<Op> ops;
  int qcnt = 0;
  for (int i = 1; i <= n; ++i)
    ops.pb({-1, 0, 0, 0, i, a[i], +1, false});

  vector<int> cur = init;
  vector<int> want;
  for (auto [tp, x, y, z] : cmds) {
    if (tp == 1) {
      ops.pb({qcnt++, x, y, z, 0, 0, 0, false});
      vector<int> sub(cur.begin() + x, cur.begin() + y + 1);
      ranges::sort(sub);
      want.pb(sub[z - 1]);
    } else {
      ops.pb({-1, 0, 0, 0, x, cur[x], -1, false});
      cur[x] = y;
      ops.pb({-1, 0, 0, 0, x, y, +1, false});
    }
  }

  Bit bit(n);
  vector<int> got(qcnt, 0);
  auto has_q = [](span<Op> s) {
    return ranges::any_of(s, [](const Op &o) { return o.id >= 0; });
  };
  auto split = [&](int, int mid, span<Op> s) {
    for (auto &o : s) {
      if (o.id < 0) {
        o.go_left = (o.val <= mid);
        if (o.go_left) bit.add(o.pos, o.d);
      } else {
        int c = bit.qry(o.l, o.r);
        o.go_left = (c >= o.k);
        if (!o.go_left) o.k -= c;
      }
    }
  };
  auto undo = [&](span<Op> L) {
    for (const auto &o : L)
      if (o.id < 0) bit.add(o.pos, -o.d);
  };
  auto finish = [&](int v, span<Op> s) {
    for (const auto &o : s)
      if (o.id >= 0) got[o.id] = v;
  };

  pbs(INT_MIN, INT_MAX, span(ops), has_q, split, undo, finish);
  assert(got == want);
  for (int i = 1; i <= n; ++i) assert(bit.qry(i, i) == 0);
}

void test_ll_extremes() {
  struct Q64 { ll val; int id; bool go_left; };
  vector<ll> targets = {LLONG_MIN, LLONG_MIN + 1, -1, 0, 1, LLONG_MAX - 1, LLONG_MAX};
  vector<Q64> qs;
  for (int i = 0; i < SZ(targets); ++i) qs.pb({targets[i], i, false});
  vector<ll> got(SZ(targets), 0);
  pbs(LLONG_MIN, LLONG_MAX, span(qs),
      [](span<Q64>) { return true; },
      [](ll, ll mid, span<Q64> s) {
        for (auto &q : s) q.go_left = (q.val <= mid);
      },
      [](span<Q64>) {},
      [&](ll v, span<Q64> s) {
        for (auto &q : s) got[q.id] = v;
      });
  assert(got == targets);

  // Empty span / vl > vr / no queries must safely no-op
  vector<Q64> empty_q;
  pbs(0LL, 10LL, span(empty_q), [](span<Q64>) { return true; },
      [](ll, ll, span<Q64>) { assert(false); },
      [](span<Q64>) {}, [](ll, span<Q64>) {});
  pbs(10LL, 5LL, span(qs), [](span<Q64>) { return true; },
      [](ll, ll, span<Q64>) { assert(false); },
      [](span<Q64>) {}, [](ll, span<Q64>) {});
}
} // namespace

int main() {
  mt19937_64 rng(2026121108);
  test_ll_extremes();

  // Extreme INT_MIN / INT_MAX values & empty query set
  test_dynamic_kth(1, {0, INT_MIN}, {{1, 1, 1, 1}, {2, 1, INT_MAX, 0}, {1, 1, 1, 1}});
  test_dynamic_kth(4, {0, INT_MIN, INT_MAX, 0, -1},
                   {{1, 1, 4, 1}, {1, 1, 4, 4}, {2, 2, INT_MIN + 1, 0}, {1, 1, 4, 2}});
  test_dynamic_kth(3, {0, 1, 2, 3}, {{2, 1, 9, 0}}); // 0 queries

  const vector<int> pool = {INT_MIN, INT_MIN + 1, -100, -1, 0, 1, 100, INT_MAX - 1, INT_MAX};
  for (int tc = 0; tc < 25; ++tc) {
    int n = 1 + int(rng() % 40);
    int m = 10 + int(rng() % 80);
    vector<int> init(n + 1);
    for (int i = 1; i <= n; ++i)
      init[i] = (tc % 2 == 0) ? pool[rng() % pool.size()] : int(ll(rng() % 41) - 20);
    vector<tuple<int, int, int, int>> cmds;
    for (int i = 0; i < m; ++i) {
      if (rng() % 3 == 0) {
        int pos = 1 + int(rng() % n);
        int nv = (tc % 2 == 0) ? pool[rng() % pool.size()] : int(ll(rng() % 41) - 20);
        cmds.pb({2, pos, nv, 0});
      } else {
        int l = 1 + int(rng() % n), r = 1 + int(rng() % n);
        if (l > r) swap(l, r);
        int k = 1 + int(rng() % (r - l + 1));
        cmds.pb({1, l, r, k});
      }
    }
    test_dynamic_kth(n, init, cmds);
  }
  cout << "PASS Parallel_Binary_Search: INT_MIN..INT_MAX, LLONG_MIN..LLONG_MAX & stress\n";
}
