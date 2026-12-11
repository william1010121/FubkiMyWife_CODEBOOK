#include "../../codebook/1_Basic/Default_code.cpp"
#include "../../codebook/3_Data_Structure/BIT2D.cpp"

namespace {
void run_case(int n, int m, int ops, ll max_v, mt19937_64 &rng) {
  BIT2D bit(n, m);
  vector<vector<ll>> grid(n + 1, vector<ll>(m + 1, 0));

  auto rnd = [&](int lo, int hi) {
    return lo + int(rng() % uint64_t(hi - lo + 1));
  };
  auto check_all = [&]() {
    for (int x1 = 1; x1 <= n; ++x1)
      for (int x2 = x1; x2 <= n; ++x2)
        for (int y1 = 1; y1 <= m; ++y1)
          for (int y2 = y1; y2 <= m; ++y2) {
            ll want = 0;
            for (int x = x1; x <= x2; ++x)
              for (int y = y1; y <= y2; ++y) want += grid[x][y];
            assert(bit.qry(x1, y1, x2, y2) == want);
          }
  };

  for (int op = 0; op < ops; ++op) {
    int x1 = rnd(1, n), x2 = rnd(1, n);
    int y1 = rnd(1, m), y2 = rnd(1, m);
    if (op % 9 == 0) {
      // Force empty rectangle (x1 > x2 or y1 > y2)
      if (op % 2 == 0 && x1 <= x2) swap(x1, x2);
      if (op % 2 == 1 && y1 <= y2) swap(y1, y2);
    } else if (op % 5 != 0) {
      if (x1 > x2) swap(x1, x2);
      if (y1 > y2) swap(y1, y2);
    }
    if (op % 2 == 0) {
      ll v = ll(rng() % uint64_t(2 * max_v + 1)) - max_v;
      bit.add(x1, y1, x2, y2, v);
      for (int x = x1; x <= x2; ++x)
        for (int y = y1; y <= y2; ++y) grid[x][y] += v;
    } else {
      ll want = 0;
      for (int x = x1; x <= x2; ++x)
        for (int y = y1; y <= y2; ++y) want += grid[x][y];
      assert(bit.qry(x1, y1, x2, y2) == want);
    }
  }
  if (n * m <= 60) check_all();
}
} // namespace

int main() {
  mt19937_64 rng(2026121101ULL);
  for (auto [n, m] : vector<pii>{{1, 1}, {1, 5}, {5, 1}, {12, 15}}) {
    for (int t = 0; t < 20; ++t) {
      run_case(n, m, 200, 1000, rng);
      run_case(n, m, 120, 1000000000LL, rng);
    }
  }

  // Explicit empty rectangle & large ll boundary checks
  BIT2D b(4, 4);
  b.add(3, 1, 2, 4, 1000000000LL); // x1 > x2: no-op
  b.add(1, 4, 4, 2, 1000000000LL); // y1 > y2: no-op
  assert(b.qry(1, 1, 4, 4) == 0);
  assert(b.qry(4, 1, 2, 4) == 0);
  assert(b.qry(1, 4, 4, 2) == 0);
  b.add(1, 1, 4, 4, 1000000000LL);
  assert(b.qry(1, 1, 4, 4) == 16000000000LL);
  b.add(2, 2, 3, 3, -500000000LL);
  assert(b.qry(1, 1, 4, 4) == 14000000000LL);
  assert(b.qry(2, 2, 3, 3) == 2000000000LL);

  cout << "PASS BIT2D: 1x1, 1x5, 5x1, 12x15, empty rects, 1e9 ll & random ops\n";
}
