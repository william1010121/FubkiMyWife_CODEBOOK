void getMu() { // Sieve mu; uncomment // for phi/lpf/d/sig
  mu[1] = 1;
  // phi[1]=1;
  // lpf[1]=1;
  // d[1]=1;
  // sig[1]=1;
  for (int i = 2; i <= n; ++i) {
    if (!flg[i]) { p[++tot] = i, mu[i] = -1;
      // phi[i]=i-1;
      // lpf[i]=i;
      // d[i]=2, e[i]=1;
      // sig[i]=pw[i]=i+1;
    }
    for (int j = 1; j <= tot && 1LL*i*p[j] <= n; ++j) {
      int q = p[j], x = i * q; flg[x] = 1;
      bool bk = (i % q == 0);
      mu[x] = bk ? 0 : -mu[i];
      // phi[x] = phi[i] * (bk ? q : q - 1);
      // lpf[x] = q;
      // e[x] = bk ? e[i] + 1 : 1;
      // d[x] = bk ? d[i]/(e[i]+1)*(e[x]+1) : d[i]*2;
      // pw[x] = bk ? pw[i]*q + 1 : q + 1;
      // sig[x] = bk ? sig[i]/pw[i]*pw[x] : sig[i]*(q+1);
      if (bk) break;
    } } }
long long euler_phi(long long x) { // O(sqrt x)
  long long res = x;
  for (long long d = 2; d * d <= x; ++d) if (x % d == 0) {
    while (x % d == 0) x /= d;
    res -= res / d; }
  return x > 1 ? res - res / x : res; }
