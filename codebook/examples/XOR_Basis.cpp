vector<XorBasis> pre(n + 1); // prefix XOR basis
for (int i = 0; i < n; ++i)
  pre[i + 1] = pre[i], pre[i + 1].ins(a[i], i);
uint64_t mx = pre[r + 1].max_xor(l); // max XOR on [l, r]
bool ok = pre[r + 1].can(x, l); // x in span(a[l..r])
