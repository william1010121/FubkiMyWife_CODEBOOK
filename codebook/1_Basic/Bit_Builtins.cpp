#ifndef BIT_BUILTINS_NO_MAIN
int main() {
  unsigned x = 0b00101100u; // 44 (bits 2,3,5)
  assert(__builtin_popcount(x) == 3 && popcount(x) == 3);
  assert(__builtin_ctz(x) == 2 && countr_zero(x) == 2);
  assert(countr_zero(0u) == 32); // __builtin_ctz(0) is UB
  assert(__builtin_clz(x) == 26 && countl_zero(x) == 26);
  assert(__builtin_ffs(x) == 3); // 1-base lsb (0 -> 0)
  assert(__builtin_parity(x) == 1); // popcount & 1
  assert(__lg(x) == 5 && bit_width(x) == 6); // floor(log2)
  assert((x & -x) == 0b00000100u); // lowbit
  assert((x & (x - 1)) == 0b00101000u); // clear lowbit
  assert(bit_floor(x) == 32u && bit_ceil(x) == 64u);
  assert(!has_single_bit(x) && has_single_bit(32u));
  unsigned m = 0b00001111u;
  assert(countr_one(m) == 4 && rotl(m, 2) == 0b00111100u);
  uint64_t y = 0b10100000ULL << 32; // bits 37, 39
  assert(__builtin_popcountll(y) == 2 && popcount(y) == 2);
  assert(__builtin_ctzll(y)==37 && __builtin_clzll(y)==24);
  unsigned s = 0b0111u, t = s & -s, r = s + t; // Gosper
  assert(((((r ^ s) >> 2) / t) | r) == 0b1011u);
  // Submasks: for (int s = m; s; s = (s - 1) & m) {}
}
#endif
