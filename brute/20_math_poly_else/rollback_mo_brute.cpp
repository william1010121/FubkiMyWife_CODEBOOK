#include "../../codebook/1_Basic/Default_code.cpp"
#include "../../codebook/9_Else/Rollback_Mo.cpp"

namespace {
void test_historical_research(int n, const vector<ll> &a, const vector<MoQ> &qs) {
  auto vals = a;
  ranges::sort(vals);
  vals.erase(unique(ALL(vals)), vals.end());
  vector<int> cid(n);
  for (int i = 0; i < n; ++i)
    cid[i] = int(lower_bound(ALL(vals), a[i]) - vals.begin());

  vector<int> cnt(SZ(vals), 0);
  RollbackHist hist;
  ll cur = 0;
  vector<ll> got(SZ(qs), -1);

  auto add = [&](int i) {
    int c = cid[i];
    hist.set(cnt[c], cnt[c] + 1);
    cur = max(cur, a[i] * cnt[c]);
  };
  auto snap = [&] { return pair(cur, hist.mark()); };
  auto load = [&](pair<ll, int> s) { cur = s.X; hist.undo(s.Y); };
  auto answer = [&](int id) { got[id] = cur; };

  rollback_mo(n, qs, add, snap, load, answer);

  for (auto [l, r, id] : qs) {
    map<ll, int> mp;
    ll want = 0;
    for (int i = l; i <= r; ++i) want = max(want, a[i] * (++mp[a[i]]));
    assert(got[id] == want);
  }
  for (int c : cnt) assert(c == 0);
  assert(cur == 0 && hist.mark() == 0);
}

void test_max_equal_dist(int n, const vector<int> &a, const vector<MoQ> &qs) {
  int maxv = a.empty() ? 0 : *ranges::max_element(a);
  vector<int> mn(maxv + 1, n), mx(maxv + 1, -1);
  RollbackHist hist;
  int cur = 0;
  vector<int> got(SZ(qs), -1);

  auto add = [&](int i) {
    int v = a[i];
    if (i < mn[v]) hist.set(mn[v], i);
    if (i > mx[v]) hist.set(mx[v], i);
    cur = max(cur, mx[v] - mn[v]);
  };
  auto snap = [&] { return pair(cur, hist.mark()); };
  auto load = [&](pii s) { cur = s.X; hist.undo(s.Y); };
  auto answer = [&](int id) { got[id] = cur; };

  rollback_mo(n, qs, add, snap, load, answer);

  for (auto [l, r, id] : qs) {
    int want = 0;
    for (int i = l; i <= r; ++i)
      for (int j = i + 1; j <= r; ++j)
        if (a[i] == a[j]) want = max(want, j - i);
    assert(got[id] == want);
  }
  for (int x : mn) assert(x == n);
  for (int x : mx) assert(x == -1);
  assert(cur == 0 && hist.mark() == 0);
}
} // namespace

int main() {
  mt19937_64 rng(2026121107);
  // Empty / degenerate cases
  test_historical_research(0, {}, {});
  test_historical_research(1, {7}, {});
  test_historical_research(1, {7}, {{0, 0, 0}});
  test_historical_research(2, {5, 5}, {{0, 0, 0}, {1, 1, 1}, {0, 1, 2}});
  test_max_equal_dist(0, {}, {});
  test_max_equal_dist(1, {3}, {{0, 0, 0}});

  // All subintervals + duplicates for small n
  for (int n : {5, 12, 25}) {
    vector<ll> a(n);
    vector<int> b(n);
    for (int i = 0; i < n; ++i) {
      a[i] = ll(rng() % 6) + 1;
      b[i] = int(rng() % 5);
    }
    vector<MoQ> qs;
    for (int l = 0; l < n; ++l)
      for (int r = l; r < n; ++r) {
        qs.pb({l, r, SZ(qs)});
        if ((l + r) % 3 == 0) qs.pb({l, r, SZ(qs)});
      }
    ranges::shuffle(qs, rng);
    for (int i = 0; i < SZ(qs); ++i) qs[i].id = i;
    test_historical_research(n, a, qs);
    test_max_equal_dist(n, b, qs);
  }

  // Larger random tests
  for (int tc = 0; tc < 15; ++tc) {
    int n = 100 + int(rng() % 150);
    int q = 200 + int(rng() % 300);
    vector<ll> a(n);
    vector<int> b(n);
    for (int i = 0; i < n; ++i) {
      a[i] = ll(rng() % 30) + 1;
      b[i] = int(rng() % 20);
    }
    vector<MoQ> qs(q);
    for (int i = 0; i < q; ++i) {
      int l = int(rng() % n), r = int(rng() % n);
      if (l > r) swap(l, r);
      qs[i] = {l, r, i};
    }
    test_historical_research(n, a, qs);
    test_max_equal_dist(n, b, qs);
  }
  cout << "PASS Rollback_Mo: historical research & max equal distance\n";
}
