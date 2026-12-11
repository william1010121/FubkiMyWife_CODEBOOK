struct Mobius { // 1-base [1..L], sieve O(L)
  int L; vector<int> pr, mu; vector<char> np;
  Mobius(int L = 0) : L(L), mu(L + 1), np(L + 1) {
    if (L < 1) return;
    mu[1] = 1;
    for (int i = 2; i <= L; ++i) {
      if (!np[i]) pr.pb(i), mu[i] = -1;
      for (int q : pr) {
        if (1LL * i * q > L) break;
        np[i * q] = 1;
        if (i % q == 0) { mu[i * q] = 0; break; }
        mu[i * q] = -mu[i]; } } }
  // F[d] = sum_{d|x} f[x]  (count multiples of d)
  template<class T> void to_mult(vector<T> &f) const {
    for (int q : pr)
      for (int i = L / q; i >= 1; --i) f[i] += f[i * q]; }
  // f[d] = exact gcd==d from mult[d] (all div by d)
  template<class T> void from_mult(vector<T> &f) const {
    for (int q : pr)
      for (int i = 1; 1LL * i * q <= L; ++i)
        f[i] -= f[i * q]; }
  // F[n] = sum_{d|n} f[d]  (f * 1)
  template<class T> void to_div(vector<T> &f) const {
    for (int q : pr)
      for (int i = 1; 1LL * i * q <= L; ++i)
        f[i * q] += f[i]; }
  // f = F * mu  (invert divisor sum; build h * mu)
  template<class T> void from_div(vector<T> &f) const {
    for (int q : pr)
      for (int i = L / q; i >= 1; --i) f[i * q] -= f[i]; }
  // Precompute pref of (h * mu) for sum h(gcd(i,j))
  template<class T> vector<T> build_gcd(auto &&h) const {
    vector<T> p(L + 1);
    for (int i = 1; i <= L; ++i) p[i] = h(i);
    from_div(p);
    for (int i = 1; i <= L; ++i) p[i] += p[i - 1];
    return p; }
  // Query sum_{i=1..N, j=1..M} h(gcd(i,j)), min(N,M)<=L
  template<class T> T sum_gcd(ll N, ll M,
      const vector<T> &p) const {
    T ans = 0; ll H = min(N, M);
    for (ll l = 1, r; l <= H; l = r + 1) {
      ll q1 = N / l, q2 = M / l;
      r = min({H, N / q1, M / q2});
      ans += (p[r] - p[l - 1]) * T(q1) * T(q2); }
    return ans; } };
