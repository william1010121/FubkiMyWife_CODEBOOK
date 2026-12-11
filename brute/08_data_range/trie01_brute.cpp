#include "../../codebook/1_Basic/Default_code.cpp"
#include "../../codebook/3_Data_Structure/Trie01.cpp"

namespace {
template<int B>
void run_trie_suite(mt19937_64 &rng, uint64_t mask) {
  Trie01<B> tr(1024);
  vector<uint64_t> active;
  assert(tr.max_xor(0) == 0);
  assert(tr.max_xor(mask) == 0);

  auto oracle = [&](uint64_t q) {
    uint64_t best = 0;
    for (uint64_t v : active) best = max(best, v ^ q);
    return best;
  };

  // Edge values: 0, all-ones, MSB only, duplicates
  vector<uint64_t> edge_vals = {0, mask, 1ULL << (B - 1), 1ULL, 0, mask};
  for (uint64_t v : edge_vals) {
    tr.add(v, 1);
    active.pb(v);
    for (uint64_t q : edge_vals) assert(tr.max_xor(q) == oracle(q));
  }
  // Delete one duplicate of 0 and mask, verify remaining duplicate stays
  for (uint64_t v : {0ULL, mask}) {
    tr.add(v, -1);
    active.erase(find(ALL(active), v));
    for (uint64_t q : edge_vals) assert(tr.max_xor(q) == oracle(q));
  }
  // Delete all remaining elements
  while (!active.empty()) {
    uint64_t v = active.back();
    active.pop_back();
    tr.add(v, -1);
    assert(tr.max_xor(v) == oracle(v));
  }
  assert(tr.max_xor(mask) == 0);

  // clear() reuse + random insert/erase/query
  tr.clear();
  for (int tc = 0; tc < 3; ++tc) {
    tr.clear();
    active.clear();
    for (int step = 0; step < 300; ++step) {
      int op = int(rng() % 3);
      if (op == 0 || active.empty()) {
        uint64_t x = rng() & mask;
        tr.add(x, 1);
        active.pb(x);
      } else if (op == 1) {
        size_t idx = rng() % active.size();
        uint64_t x = active[idx];
        active.erase(active.begin() + idx);
        tr.add(x, -1);
      } else {
        uint64_t q = rng() & mask;
        assert(tr.max_xor(q) == oracle(q));
      }
      if (step % 25 == 0) {
        uint64_t q = rng() & mask;
        assert(tr.max_xor(q) == oracle(q));
      }
    }
  }
}
} // namespace

int main() {
  mt19937_64 rng(2026121105);
  run_trie_suite<30>(rng, (1ULL << 30) - 1);
  run_trie_suite<64>(rng, ~0ULL);
  cout << "PASS Trie01: 30-bit & 64-bit insert/erase/clear/max_xor\n";
}
