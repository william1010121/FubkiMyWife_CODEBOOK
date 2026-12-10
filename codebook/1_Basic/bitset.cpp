#ifndef BITSET_NO_MAIN
int main() {
  bitset<4> bit;
  bit.all(), bit.any(), bit.none(); // all/any/none
  bit.count(), bit.to_string('0', '1'); // count / digits
  bit.reset(), bit.set(); // all 0 / all 1
  bitset<8> b{0}, c{42}; hash<bitset<8>> h; h(b), h(c);
}
#endif
