bool read(__int128 &val) { // EOF/ovf: unchanged
  int c, prv = 0; bool ovf = 0;
  while ((c = getchar_unlocked()) != EOF && !isdigit(c))
    prv = c; // skips junk; adjacent sign
  if (c == EOF) return 0; bool neg = prv == '-';
  __uint128_t x = 0, lim = ((__uint128_t)1 << 127) - !neg;
  do { unsigned d = c - '0';
    if (x > (lim - d) / 10) ovf = 1; else x = x * 10 + d;
  } while (isdigit(c = getchar_unlocked())); // eats delim
  return ovf ? 0 : (val = (__int128)(neg ? -x : x), 1);
}
__int128 read() { __int128 x = 0; return read(x), x; }
void print_unsigned(__uint128_t x) { // 64-bit fast path
  auto q = x >> 64 ? x / 10 : (uint64_t)x / 10;
  if (q) print_unsigned(q); putchar_unlocked(x-q*10+'0');
}
void print(__int128 x) { if (x < 0) putchar_unlocked('-');
  print_unsigned(x < 0 ? -(__uint128_t)x : x); }
bool cmp(__int128 x, __int128 y) { return x > y; }
