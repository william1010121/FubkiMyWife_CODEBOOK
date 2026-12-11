#include "../../codebook/1_Basic/Default_code.cpp"
#include "../../codebook/3_Data_Structure/ZKW_SegTree.cpp"

int main() {
  mt19937_64 rng(20261211);
  for (int n : {0, 1, 2, 3, 4, 5, 7, 8, 9, 15, 16, 17, 63, 64, 100}) {
    for (int trial = 0; trial < 20; ++trial) {
      vector<ll> init(n);
      for (ll &x : init) x = ll(rng() % 201) - 100;
      ZKW seg = trial % 2 ? ZKW(init) : [&] {
        ZKW s(n);
        for (int i = 0; i < n; ++i) s.add(i, i + 1, init[i]);
        return s;
      }();
      vector<ll> ref = init;
      for (int op = 0; op < 120; ++op) {
        int l = n ? int(rng() % (n + 1)) : 0;
        int r = n ? int(rng() % (n + 1)) : 0;
        if (op % 7 == 0 && l > r) swap(l, r); // also test empty l>=r
        if (op % 2 == 0) {
          ll v = ll(rng() % 201) - 100;
          seg.add(l, r, v);
          for (int i = l; i < r; ++i) ref[i] += v;
        } else {
          ll got = seg.qry(l, r), want = 0;
          for (int i = l; i < r; ++i) want += ref[i];
          assert(got == want);
        }
      }
      assert(seg.qry(0, n) == accumulate(ALL(ref), 0LL));
    }
  }
  ZKW big(100000);
  for (int i = 0; i < 50000; ++i) {
    int l = int(rng() % 100000), r = int(rng() % 100001);
    if (l > r) swap(l, r);
    big.add(l, r, i % 17 - 8);
    if (i % 10 == 0) (void)big.qry(0, r);
  }
  cout << "PASS ZKW_SegTree: exhaustive sizes, empty ranges, random ops & 1e5 stress\n";
}
