#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define SZ(a) ((int)(a).size())
#define pb push_back

#include "../../codebook/3_Data_Structure/SWAG.cpp"

namespace {

template <class T, class Op>
T brute_fold(const deque<T> &dq, Op op, const T &id) {
  T res = id;
  for (const auto &v : dq) res = op(res, v);
  return res;
}

void test_matrix_monoid() {
  constexpr ll MOD = 1000000007;
  struct Mat {
    array<array<ll, 2>, 2> a{};
    bool operator==(const Mat &o) const = default;
  };
  const Mat id = {{{{{1, 0}}, {{0, 1}}}}};
  auto mul = [](const Mat &x, const Mat &y) {
    Mat z;
    for (int i = 0; i < 2; ++i)
      for (int k = 0; k < 2; ++k)
        for (int j = 0; j < 2; ++j)
          z.a[i][j] = (z.a[i][j] + x.a[i][k] * y.a[k][j]) % MOD;
    return z;
  };

  mt19937_64 rng(2026121111ULL);
  auto rand_mat = [&] {
    Mat m;
    for (int i = 0; i < 2; ++i)
      for (int j = 0; j < 2; ++j)
        m.a[i][j] = ll(rng() % MOD);
    return m;
  };

  SWAG<Mat, decltype(mul)> q(mul, id);
  deque<Mat> dq;
  assert(q.empty() && q.size() == 0 && q.query() == id);

  for (int step = 0; step < 5000; ++step) {
    // Periodically drain completely to empty to stress l-rebuild & refill.
    if (step % 400 == 350) {
      while (!dq.empty()) {
        q.pop();
        dq.pop_front();
        assert(q.empty() == dq.empty());
        assert(q.size() == SZ(dq));
        assert(q.query() == brute_fold(dq, mul, id));
      }
      assert(q.query() == id);
      continue;
    }

    int act = int(rng() % 10);
    if (dq.empty() || act < 5) {
      Mat m = rand_mat();
      q.push(m);
      dq.push_back(m);
    } else if (act < 9) {
      q.pop();
      dq.pop_front();
    } else {
      // Pure query step before modifying.
    }
    assert(q.empty() == dq.empty());
    assert(q.size() == SZ(dq));
    assert(q.query() == brute_fold(dq, mul, id));
  }
}

void test_affine_order() {
  constexpr ll MOD = 998244353;
  struct Aff {
    ll a, b;
    bool operator==(const Aff &o) const = default;
    ll eval(ll x) const { return (a * x + b) % MOD; }
  };
  // Left-to-right composition: apply L first, then R => R(L(x))
  auto compose = [](const Aff &L, const Aff &R) -> Aff {
    return {L.a * R.a % MOD, (R.a * L.b + R.b) % MOD};
  };
  const Aff id{1, 0};

  mt19937_64 rng(2026121112ULL);
  SWAG<Aff, decltype(compose)> q(compose, id);
  deque<Aff> dq;
  assert(q.empty() && q.size() == 0 && q.query() == id);

  for (int step = 0; step < 4000; ++step) {
    if (dq.empty() || rng() % 10 < 5) {
      Aff f{ll(rng() % MOD), ll(rng() % MOD)};
      q.push(f);
      dq.push_back(f);
    } else {
      q.pop();
      dq.pop_front();
    }
    assert(q.empty() == dq.empty());
    assert(q.size() == SZ(dq));
    Aff got = q.query();
    Aff want = brute_fold(dq, compose, id);
    assert(got == want);
    ll x = ll(rng() % MOD);
    ll vx = x;
    for (const auto &f : dq) vx = f.eval(vx);
    assert(got.eval(x) == vx);
  }
}

void test_gcd_two_pointer() {
  auto gcd_op = [](ll a, ll b) { return std::gcd(a, b); };
  SWAG<ll, decltype(gcd_op)> empty_q(gcd_op, 0LL);
  assert(empty_q.empty() && empty_q.size() == 0 && empty_q.query() == 0LL);

  mt19937_64 rng(2026121113ULL);
  for (int tc = 0; tc < 300; ++tc) {
    int n = 1 + int(rng() % 50);
    vector<ll> a(n);
    for (int i = 0; i < n; ++i) {
      int k = int(rng() % 8);
      if (k == 0) a[i] = 0;
      else if (k == 1) a[i] = 1;
      else a[i] = ll(2 + rng() % 30) * (1 + rng() % 5);
    }

    SWAG<ll, decltype(gcd_op)> q(gcd_op, 0LL);
    int ans = n + 1;
    for (int l = 0, r = 0; r < n; ++r) {
      q.push(a[r]);
      while (!q.empty() && q.query() == 1) {
        ans = min(ans, r - l + 1);
        q.pop();
        ++l;
      }
    }
    while (!q.empty()) q.pop();
    assert(q.empty() && q.query() == 0LL);

    int brute = n + 1;
    for (int l = 0; l < n; ++l) {
      ll g = 0;
      for (int r = l; r < n; ++r) {
        g = std::gcd(g, a[r]);
        if (g == 1) {
          brute = min(brute, r - l + 1);
          break;
        }
      }
    }
    assert(ans == brute);
  }
}

} // namespace

int main() {
  test_matrix_monoid();
  test_affine_order();
  test_gcd_two_pointer();
  cout << "PASS SWAG: 2x2 matrix, affine composition order & two-pointer gcd\n";
  return 0;
}
