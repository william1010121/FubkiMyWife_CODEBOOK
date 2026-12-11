template<class T, class Op> struct ZKWMonoid { // [l, r)
  int n, sz; Op op; T id; vector<T> t;
  ZKWMonoid(int n, Op op, T id) : n(n),
    sz(bit_ceil(max(n, 1) + 0u)), op(op), id(id),
    t(2 * sz, id) {}
  ZKWMonoid(const vector<T> &a, Op op, T id)
      : ZKWMonoid(SZ(a), op, id) {
    copy(ALL(a), t.begin() + sz);
    for (int i = sz - 1; i > 0; --i)
      t[i] = op(t[i << 1], t[i << 1 | 1]); }
  void set(int p, T v) {
    for (t[p += sz] = v; p >>= 1;)
      t[p] = op(t[p << 1], t[p << 1 | 1]); }
  T qry(int l, int r) const { // non-commutative OK
    T rl = id, rr = id;
    for (l += sz, r += sz; l < r; l >>= 1, r >>= 1) {
      if (l & 1) rl = op(rl, t[l++]);
      if (r & 1) rr = op(t[--r], rr);
    } return op(rl, rr); } };
