#include "../../codebook/1_Basic/Default_code.cpp"
#include "../../codebook/6_Math/Mobius_Inversion.cpp"

static int naive_mu(int x) {
  int cnt = 0;
  for (int p = 2; 1LL * p * p <= x; ++p) {
    if (x % p == 0) {
      x /= p;
      if (x % p == 0) return 0;
      ++cnt;
    }
  }
  if (x > 1) ++cnt;
  return (cnt & 1) ? -1 : 1;
}

static void check_mu(int L) {
  Mobius mb(L);
  assert((int)mb.mu.size() == L + 1);
  if (L >= 1) assert(mb.mu[1] == 1);
  for (int x = 1; x <= L; ++x) {
    assert(mb.mu[x] == naive_mu(x));
  }
  if (L >= 1) {
    vector<int> dsum(L + 1, 0);
    for (int d = 1; d <= L; ++d)
      for (int m = d; m <= L; m += d) dsum[m] += mb.mu[d];
    for (int x = 1; x <= L; ++x) assert(dsum[x] == (x == 1));
  }
}

static void check_transforms(mt19937_64 &rng) {
  for (int L : {1, 2, 3, 12, 60, 120}) {
    Mobius mb(L);
    for (int trial = 0; trial < 25; ++trial) {
      vector<ll> orig(L + 1);
      for (int i = 1; i <= L; ++i)
        orig[i] = (ll)(rng() % 201) - 100;

      // to_mult vs naive + round-trip with from_mult
      vector<ll> a = orig;
      mb.to_mult(a);
      for (int d = 1; d <= L; ++d) {
        ll want = 0;
        for (int m = d; m <= L; m += d) want += orig[m];
        assert(a[d] == want);
      }
      mb.from_mult(a);
      assert(a == orig);

      // to_div vs naive + round-trip with from_div + explicit F * mu
      vector<ll> b = orig;
      mb.to_div(b);
      for (int n = 1; n <= L; ++n) {
        ll want = 0;
        for (int d = 1; d <= n; ++d)
          if (n % d == 0) want += orig[d];
        assert(b[n] == want);
      }
      vector<ll> b_copy = b;
      mb.from_div(b_copy);
      assert(b_copy == orig);

      // Direct check: from_div(orig) equals (orig * mu)
      vector<ll> conv = orig;
      mb.from_div(conv);
      for (int n = 1; n <= L; ++n) {
        ll want = 0;
        for (int d = 1; d <= n; ++d)
          if (n % d == 0) want += orig[d] * mb.mu[n / d];
        assert(conv[n] == want);
      }
    }
  }
}

static void check_array_gcd_apps(mt19937_64 &rng) {
  for (int trial = 0; trial < 200; ++trial) {
    int M = 1 + (int)(rng() % 50);
    int n = (int)(rng() % 17); // up to 16 for O(2^n) check
    vector<int> a(n);
    for (int i = 0; i < n; ++i) a[i] = 1 + (int)(rng() % M);

    Mobius mb(M);
    vector<ll> cnt(M + 1, 0);
    for (int x : a) ++cnt[x];
    mb.to_mult(cnt);

    // 1) Exact pair count with gcd == d
    vector<ll> f_pairs(M + 1, 0);
    for (int d = 1; d <= M; ++d)
      f_pairs[d] = cnt[d] * (cnt[d] - 1) / 2;
    mb.from_mult(f_pairs);

    vector<ll> naive_pairs(M + 1, 0);
    for (int i = 0; i < n; ++i)
      for (int j = i + 1; j < n; ++j)
        ++naive_pairs[std::gcd(a[i], a[j])];
    for (int d = 1; d <= M; ++d) assert(f_pairs[d] == naive_pairs[d]);

    // 2) Exact non-empty subsequence count with gcd == d (and gcd == 1)
    vector<ll> pw2(n + 1, 1);
    for (int i = 1; i <= n; ++i) pw2[i] = pw2[i - 1] * 2;
    vector<ll> f_sub(M + 1, 0);
    for (int d = 1; d <= M; ++d) f_sub[d] = pw2[cnt[d]] - 1;
    mb.from_mult(f_sub);

    vector<ll> naive_sub(M + 1, 0);
    for (int mask = 1; mask < (1 << n); ++mask) {
      int g = 0;
      for (int i = 0; i < n; ++i)
        if ((mask >> i) & 1) g = std::gcd(g, a[i]);
      ++naive_sub[g];
    }
    for (int d = 1; d <= M; ++d) assert(f_sub[d] == naive_sub[d]);
  }
}

static void check_sum_gcd(mt19937_64 &rng) {
  int L = 80;
  Mobius mb(L);

  vector<ll> rand_h(L + 1);
  for (int i = 1; i <= L; ++i) rand_h[i] = (ll)(rng() % 2001) - 1000;

  auto h_eq1 = [](int g) -> ll { return g == 1; };
  auto h_id = [](int g) -> ll { return g; };
  auto h_sq = [](int g) -> ll { return 1LL * g * g; };
  auto h_eq3 = [](int g) -> ll { return g == 3; };
  auto h_rnd = [&](int g) -> ll { return rand_h[g]; };

  auto p_eq1 = mb.build_gcd<ll>(h_eq1);
  auto p_id = mb.build_gcd<ll>(h_id);
  auto p_sq = mb.build_gcd<ll>(h_sq);
  auto p_eq3 = mb.build_gcd<ll>(h_eq3);
  auto p_rnd = mb.build_gcd<ll>(h_rnd);

  vector<pair<ll, ll>> cases = {
      {0, 0},   {0, 5},   {5, 0},   {1, 1},   {1, 17},  {17, 1},
      {L, L},   {L, L + 50}, {L + 50, L}, {12, 30}, {30, 12}, {47, 79},
      {79, 47}, {80, 200}, {200, 80}
  };
  for (int t = 0; t < 40; ++t) {
    ll N = (ll)(rng() % (L + 40));
    ll M = (ll)(rng() % (L + 40));
    if (min(N, M) <= L) cases.push_back({N, M});
  }

  for (auto [N, M] : cases) {
    ll w_eq1 = 0, w_id = 0, w_sq = 0, w_eq3 = 0, w_rnd = 0;
    for (ll i = 1; i <= N; ++i) {
      for (ll j = 1; j <= M; ++j) {
        int g = (int)std::gcd(i, j);
        w_eq1 += h_eq1(g);
        w_id += h_id(g);
        w_sq += h_sq(g);
        w_eq3 += h_eq3(g);
        w_rnd += h_rnd(g);
      }
    }
    assert(mb.sum_gcd(N, M, p_eq1) == w_eq1);
    assert(mb.sum_gcd(N, M, p_id) == w_id);
    assert(mb.sum_gcd(N, M, p_sq) == w_sq);
    assert(mb.sum_gcd(N, M, p_eq3) == w_eq3);
    assert(mb.sum_gcd(N, M, p_rnd) == w_rnd);
    // Also verify gcd(i, j) == 3 via sum_gcd(N/3, M/3, p_eq1)
    assert(mb.sum_gcd(N / 3, M / 3, p_eq1) == w_eq3);
  }
}

int main() {
  mt19937_64 rng(20261211ULL);
  check_mu(0);
  check_mu(1);
  check_mu(2);
  check_mu(100);
  check_mu(100000);
  check_transforms(rng);
  check_array_gcd_apps(rng);
  check_sum_gcd(rng);
  cout << "PASS\n";
  return 0;
}
