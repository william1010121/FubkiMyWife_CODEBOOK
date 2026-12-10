int bitset_lcs(const vector<int> &a,
               const vector<int> &b) {
  if (a.empty() || b.empty()) return 0;
  int m = b.size(), W = (m + 63LL) >> 6;
  unordered_map<int, vector<uint64_t>> mask;
  for (int j = 0; j < m; ++j)
    mask.try_emplace(b[j], W).first->second[j >> 6] |=
      1ULL << (j & 63);
  vector<uint64_t> f(W);
  for (int v : a) if (auto it = mask.find(v);
                      it != mask.end()) {
    uint64_t carry = 1, borrow = 0;
    for (int i = 0; i < W; ++i) {
      auto x = f[i] | it->second[i],
           y = (f[i] << 1) | carry, rhs = y + borrow;
      carry = f[i] >> 63;
      borrow = (rhs < y) || (x < rhs);
      f[i] = x & ~(x - rhs); } } // Pad stays 0
  int ans = 0; for (auto w : f) ans += popcount(w);
  return ans; }
