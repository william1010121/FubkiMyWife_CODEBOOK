struct ZKW { // 0-base [l,r), range add/sum, O(log n)
  int n, lg; vector<ll> t, lz;
  ZKW(int m = 0) : n(bit_ceil(max(m, 1) + 0u)),
    lg(countr_zero(n + 0u)), t(2 * n), lz(n) {}
  ZKW(const vector<ll> &a) : ZKW(SZ(a)) {
    copy(ALL(a), t.begin() + n);
    for (int i = n - 1; i; --i) t[i] = t[i*2] + t[i*2+1];
  }
  void apply(int p, ll v, int k) {
    t[p] += v * k; if (p < n) lz[p] += v; }
  void push(int p) {
    for (int s = lg, q; s; --s) if (lz[q = p >> s])
      apply(q*2, lz[q], 1 << (s-1)),
      apply(q*2+1, lz[q], 1 << (s-1)), lz[q] = 0; }
  void pull(int p) {
    for (int k = 2; p > 1; k <<= 1)
      p >>= 1, t[p] = t[p*2] + t[p*2+1] + lz[p] * k; }
  void add(int l, int r, ll v) {
    if (l >= r) return;
    l += n, r += n, push(l), push(r - 1);
    for (int L = l, R = r, k = 1; L < R;
         L >>= 1, R >>= 1, k <<= 1) {
      if (L & 1) apply(L++, v, k);
      if (R & 1) apply(--R, v, k);
    } pull(l), pull(r - 1); }
  ll qry(int l, int r) {
    if (l >= r) return 0;
    l += n, r += n, push(l), push(r - 1); ll res = 0;
    for (; l < r; l >>= 1, r >>= 1) {
      if (l & 1) res += t[l++];
      if (r & 1) res += t[--r];
    } return res; } };
