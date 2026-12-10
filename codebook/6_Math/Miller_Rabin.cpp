bool Miller_Rabin(ll a, ll n) { // witness a>=0; needs mul
  if (n < 2) return 0; if ((a %= n) == 0) return 1;
  if (n % 2 == 0) return n == 2;
  ll d = n - 1, x = a; int s = countr_zero(0ULL + d);
  for (d >>= s+1; d; d >>= 1) // d>>s odd; x=a consumes 1st
    a = mul(a, a, n), x = d & 1 ? mul(x, a, n) : x;
  if (x == 1 || x == n - 1) return 1;
  while (--s) if ((x = mul(x, x, n)) == n - 1) return 1;
  return 0; }
