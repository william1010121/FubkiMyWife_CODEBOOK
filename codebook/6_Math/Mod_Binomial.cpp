struct ModBinomial { ModArithmetic mod; // prime p, N<p
  vector<ll> fac, ifac;
  ll m2(ll x, ll y) const { return mod.m < (1LL << 31) ?
    x * y % mod.m : (ll)((__int128)x * y % mod.m); }
  ModBinomial(int N, ll p): mod(p), fac(N+1), ifac(N+1) {
    assert(p >= 2 && N >= 0 && N < p); fac[0] = 1;
    for (int i = 1; i <= N; ++i) fac[i] = m2(fac[i-1], i);
    ifac[N] = mod.pow(fac[N], p - 2);
    for (int i = N; i; --i) ifac[i - 1] = m2(ifac[i], i); }
  ll C(int n, int k) const {
    if (n < 0 || k < 0 || k > n) return 0;
    assert(n < (int)fac.size());
    return m2(m2(fac[n], ifac[k]), ifac[n - k]); }
  ll lucas(ll n, ll k) const { // Lucas: N=p-1; O(log_p n)
    if (n < 0 || k < 0 || k > n) return 0;
    assert((ll)fac.size() == mod.m); ll r = 1;
    for (; r && (n || k); n /= mod.m, k /= mod.m)
      r = r * C(n % mod.m, k % mod.m) % mod.m; // p<2^31
    return r; } };
