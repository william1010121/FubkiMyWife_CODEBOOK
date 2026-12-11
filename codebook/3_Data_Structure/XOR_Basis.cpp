struct XorBasis { // B=64; 0-base pos, -1 = empty
  static constexpr int B = 64;
  uint64_t b[B]{}; int p[B];
  XorBasis() { fill_n(p, B, -1); }
  void ins(uint64_t x, int pos = 0) { // keep max pos
    for (int i = B - 1; i >= 0 && x; --i) {
      if (!(x >> i & 1)) continue;
      if (!b[i]) return void((b[i] = x, p[i] = pos));
      if (p[i] < pos) swap(b[i], x), swap(p[i], pos);
      x ^= b[i]; } }
  uint64_t max_xor(int l = 0, uint64_t ans = 0) const {
    for (int i = B - 1; i >= 0; --i)
      if (p[i] >= l) ans = max(ans, ans ^ b[i]);
    return ans; }
  bool can(uint64_t x, int l = 0) const {
    for (int i = B - 1; i >= 0 && x; --i)
      if ((x >> i & 1) && p[i] >= l) x ^= b[i];
    return x == 0; }
};
