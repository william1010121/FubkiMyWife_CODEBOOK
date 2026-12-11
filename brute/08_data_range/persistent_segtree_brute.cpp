#include <bits/stdc++.h>
using namespace std;

#define SZ(a) ((int)(a).size())
#define pb push_back

#include "../../codebook/3_Data_Structure/Persistent_SegTree.cpp"

namespace {
void test_singleton_domain() {
  PST pst(1, 8);
  vector<int> rt(4, 0);
  rt[1] = pst.upd(rt[0], 0, 1);
  rt[2] = pst.upd(rt[1], 0, 1);
  rt[3] = pst.upd(rt[2], 0, 1);
  for (int l = 0; l < 3; ++l) {
    for (int r = l + 1; r <= 3; ++r) {
      for (int k = 1; k <= r - l; ++k) {
        assert(pst.kth(rt[l], rt[r], k) == 0);
      }
      assert(pst.qry(rt[r], -1) - pst.qry(rt[l], -1) == 0);
      assert(pst.qry(rt[r], 0) - pst.qry(rt[l], 0) == 0);
      assert(pst.qry(rt[r], 1) - pst.qry(rt[l], 1) == r - l);
      assert(pst.qry(rt[r], 2) - pst.qry(rt[l], 2) == r - l);
    }
  }
  // Empty version qry checks
  for (int x : {-1, 0, 1, 2}) assert(pst.qry(0, x) == 0);
}

void test_random_kth_and_qry(mt19937_64 &rng) {
  for (int tc = 0; tc < 200; ++tc) {
    int n = int(rng() % 30) + 1;
    int m = int(rng() % 25) + 1;
    vector<int> a(n);
    for (int &x : a) x = int(rng() % m);

    PST pst(m, n * 10);
    vector<int> rt(n + 1, 0);
    for (int i = 0; i < n; ++i) {
      rt[i + 1] = pst.upd(rt[i], a[i]);
    }

    for (int l = 0; l < n; ++l) {
      for (int r = l + 1; r <= n; ++r) {
        vector<int> sub(a.begin() + l, a.begin() + r);
        sort(sub.begin(), sub.end());
        for (int k = 1; k <= r - l; ++k) {
          assert(pst.kth(rt[l], rt[r], k) == sub[k - 1]);
        }
        for (int x = -1; x <= m + 1; ++x) {
          int brute_cnt = int(lower_bound(sub.begin(), sub.end(), x) - sub.begin());
          int got = pst.qry(rt[r], x) - pst.qry(rt[l], x);
          assert(got == brute_cnt);
        }
      }
    }
  }
}

void test_distinct_count(mt19937_64 &rng) {
  for (int tc = 0; tc < 100; ++tc) {
    int n = int(rng() % 30) + 1;
    int alpha = int(rng() % 12) + 1;
    vector<int> a(n);
    for (int &x : a) x = int(rng() % alpha);

    // Store last[i] + 1 in [0, n + 1): never seen -> 0, seen at idx j -> j + 1.
    // For [l, r), elements with last[i] < l correspond to stored value < l + 1.
    PST pst(n + 1, n * 10);
    vector<int> rt(n + 1, 0), last(alpha, -1);
    for (int i = 0; i < n; ++i) {
      int prev_pos = last[a[i]];
      rt[i + 1] = pst.upd(rt[i], prev_pos + 1);
      last[a[i]] = i;
    }

    for (int l = 0; l < n; ++l) {
      for (int r = l + 1; r <= n; ++r) {
        set<int> s(a.begin() + l, a.begin() + r);
        int got = pst.qry(rt[r], l + 1) - pst.qry(rt[l], l + 1);
        assert(got == SZ(s));
      }
    }
  }
}

void test_decrement_and_branching(mt19937_64 &rng) {
  for (int tc = 0; tc < 50; ++tc) {
    int m = int(rng() % 20) + 2;
    int ops = 40;
    PST pst(m, ops * 10);
    vector<vector<int>> freq(1, vector<int>(m, 0));
    vector<int> rt(1, 0);

    for (int step = 0; step < ops; ++step) {
      int base = int(rng() % SZ(rt));
      vector<int> cur = freq[base];
      int p = int(rng() % m);
      int delta = 1;
      if (cur[p] > 0 && (rng() % 3 == 0)) delta = -1;
      cur[p] += delta;
      int new_rt = pst.upd(rt[base], p, delta);
      rt.pb(new_rt);
      freq.pb(cur);
    }

    // Re-verify ALL historical versions remained intact after branching & decrements
    for (int v = 0; v < SZ(rt); ++v) {
      int total = 0;
      for (int c : freq[v]) total += c;
      int pref = 0;
      for (int x = -1; x <= m + 1; ++x) {
        assert(pst.qry(rt[v], x) == pref);
        if (0 <= x && x < m) pref += freq[v][x];
      }
      int cur_k = 0;
      for (int val = 0; val < m; ++val) {
        for (int rep = 0; rep < freq[v][val]; ++rep) {
          ++cur_k;
          assert(pst.kth(0, rt[v], cur_k) == val);
        }
      }
      assert(cur_k == total);
    }
  }
}
} // namespace

int main() {
  mt19937_64 rng(20261211ULL);
  test_singleton_domain();
  test_random_kth_and_qry(rng);
  test_distinct_count(rng);
  test_decrement_and_branching(rng);
  cout << "PASS Persistent_SegTree: singleton, random kth/qry, distinct, decrement & branching\n";
  return 0;
}
