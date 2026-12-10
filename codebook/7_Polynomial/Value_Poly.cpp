struct Poly { // mint, 1<=n<=P; deg(f)<n=SZ(poly)
  mint base; vector<mint> poly; // f(base+i)=poly[i]
  Poly(mint b = 0, mint x = 0): base(b), poly(1, x) {}
  mint get_val(const mint &x) { // O(n) time/space
    int n = SZ(poly); mint t = x - base, rt = 0, suf = 1;
    if (t.v < n) return poly[t.v];
    vector<mint> pre(n, 1);
    for (int i=1; i<n; ++i) pre[i] = pre[i-1]*(t-(i-1));
    for (int i = n - 1; i >= 0; --i) {
      rt += (poly[i] * ifac[i]) * // ifac[i]=1/i!
        (inegfac[n-1-i] * pre[i])*suf; // (-1)^i/i!
      suf *= t - i; }
    return rt; }
  void raise() { // g(x)=sum_{k=base}^x f(k), n<P
    if (SZ(poly) == 1 && poly[0] == 0) return;
    poly.pb(get_val(base + SZ(poly)));
    for (int i=1; i<SZ(poly); ++i) poly[i] += poly[i-1];
  } };
