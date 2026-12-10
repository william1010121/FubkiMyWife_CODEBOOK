#include <bits/stdc++.h>
using namespace std;
#define MAXN 128
#include "../../../codebook/3_Data_Structure/Sparse_table.cpp"

int main() {
  mt19937 rng(16);
  for (int tc = 0; tc < 1000; ++tc) {
    int n = 1 + rng() % 100;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) a[i] = (int)(rng() % 201) - 100;
    SparseTable<int> st(a);
    for (int q = 0; q < 300; ++q) {
      int l = rng() % n, r = rng() % n;
      if (l > r) swap(l, r);
      int want = *max_element(a.begin() + l, a.begin() + r + 1);
      int got = st.query(l, r);
      if (got != want) {
        cerr << "sparse mismatch tc=" << tc << " n=" << n << " l=" << l
             << " r=" << r << " got=" << got << " want=" << want << '\n';
        return 1;
      }
    }
  }
}
