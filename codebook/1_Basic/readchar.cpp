inline int readchar() {
  static char b[65536], *p = b, *e = b;
  return p == e && (p = b, e = b + fread_unlocked(b, 1,
    sizeof b, stdin)) == p ? EOF : (unsigned char)*p++;
}
