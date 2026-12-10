template<class T> struct SparseTable { // [l,r], 0-base
  vector<vector<T>> st;
  SparseTable(const vector<T> &a) : st(1, a) {
    for (int k = 1, n = a.size(); (1 << k) <= n; ++k) {
      auto &c = st.emplace_back(n - (1 << k) + 1);
      for (int i = 0; i <= n - (1 << k); ++i)
        c[i] = max(st[k-1][i], st[k-1][i+(1<<k-1)]); } }
  T query(int l, int r) { int k = __lg(r - l + 1);
    return max(st[k][l], st[k][r - (1 << k) + 1]); } };
