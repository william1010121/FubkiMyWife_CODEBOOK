vector<uint64_t> a = {3, 10, 5, 25, 2, 8};
Trie01 tr(SZ(a) * 30); // Trie01<64> for 64-bit uint64_t
for (auto x : a) tr.add(x, 1);
uint64_t best = 0; // max pair XOR = 28 (5 ^ 25)
for (auto x : a) best = max(best, tr.max_xor(x));
tr.add(a[0], -1); best = tr.max_xor(q); tr.clear();
