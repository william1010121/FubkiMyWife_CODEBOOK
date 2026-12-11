#include <bits/stdc++.h>
using namespace std;
#include "../../codebook/3_Data_Structure/Dynamic_2D_Segment_Tree.cpp"

int main() {
  mt19937 rng(2026121109);
  int n = 6, m = 7;
  Seg2D seg(n, m);
  vector<vector<int>> ref(n, vector<int>(m, 0));
  for (int step = 0; step < 80; ++step) {
    int xl = rng() % (n + 1), xr = rng() % (n + 1);
    int yl = rng() % (m + 1), yr = rng() % (m + 1);
    if (xl > xr) swap(xl, xr);
    if (yl > yr) swap(yl, yr);
    int v = int(rng() % 11) - 5;
    seg.update(xl, xr, yl, yr, v);
    for (int x = xl; x < xr; ++x)
      for (int y = yl; y < yr; ++y) ref[x][y] += v;
    for (int q = 0; q < 15; ++q) {
      int a = rng() % (n + 1), b = rng() % (n + 1);
      int c = rng() % (m + 1), d = rng() % (m + 1);
      if (a > b) swap(a, b);
      if (c > d) swap(c, d);
      int want = 0;
      for (int x = a; x < b; ++x)
        for (int y = c; y < d; ++y) want += ref[x][y];
      assert(seg.query(a, b, c, d) == want);
    }
  }
  cout << "PASS Dynamic_2D_Segment_Tree fast\n";
}
