template<class T, class Op> struct SWAG {
  Op op; T id, rp; vector<T> l, r; // l: suffix, r: raw
  SWAG(Op op, T id) : op(op), id(id), rp(id) {}
  bool empty() const { return l.empty() && r.empty(); }
  int size() const { return SZ(l) + SZ(r); }
  void push(const T &x) { r.pb(x); rp = op(rp, x); }
  void pop() {
    if (l.empty()) {
      for (; !r.empty(); r.pop_back()) {
        T &x = r.back();
        l.pb(l.empty() ? x : op(x, l.back())); }
      rp = id; }
    l.pop_back(); }
  T query() const {
    if (l.empty()) return rp;
    return r.empty() ? l.back() : op(l.back(), rp); }
};
