template<int B = 30> struct Trie01 { // max XOR, 0..2^B-1
  struct Node { array<int, 2> ch{}; int cnt = 0; };
  vector<Node> t;
  Trie01(int cap = 0) : t(1) { t.reserve(cap + 1); }
  void clear() { t.assign(1, {}); }
  void add(uint64_t x, int d = 1) { // d = +1/-1
    int u = 0; t[0].cnt += d;
    for (int b = B - 1; b >= 0; --b) {
      int k = int((x >> b) & 1);
      if (!t[u].ch[k]) { // never hold &to across pb({})
        t[u].ch[k] = SZ(t); t.pb({}); }
      u = t[u].ch[k]; t[u].cnt += d; } }
  uint64_t max_xor(uint64_t x) const { // min: w = k
    if (!t[0].cnt) return 0;
    int u = 0; uint64_t ans = 0;
    for (int b = B - 1; b >= 0; --b) {
      int k = int((x >> b) & 1), w = k ^ 1;
      if (int v = t[u].ch[w]; v && t[v].cnt > 0)
        ans |= 1ULL << b, u = v;
      else u = t[u].ch[k];
    } return ans; } };
