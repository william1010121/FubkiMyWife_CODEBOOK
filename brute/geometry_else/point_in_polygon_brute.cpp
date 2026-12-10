#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define SZ(a) ((int)a.size())
const double eps = 1e-9;
int sign(double x) { return fabs(x) < eps ? 0 : (x > 0 ? 1 : -1); }

#include "../../codebook/8_Geometry/_basic.cpp"
#include "../../codebook/8_Geometry/PointInPolygon.cpp"

static void require(bool ok, const string &msg) {
  if (!ok) { cerr << "FAIL " << msg << '\n'; exit(1); }
}

using IP = pair<ll, ll>;
static __int128 cross128(IP a, IP b, IP c) {
  return (__int128)(b.first - a.first) * (c.second - a.second) -
         (__int128)(b.second - a.second) * (c.first - a.first);
}

static int oracle_pip(const vector<IP> &poly, IP p) {
  int n = (int)poly.size(), wn = 0;
  for (int i = 0; i < n; ++i) {
    IP a = poly[i], b = poly[(i + 1) % n];
    if (cross128(a, b, p) == 0 &&
        min(a.first, b.first) <= p.first &&
        p.first <= max(a.first, b.first) &&
        min(a.second, b.second) <= p.second &&
        p.second <= max(a.second, b.second))
      return 1;
    if (a.second <= p.second) {
      if (b.second > p.second && cross128(a, b, p) > 0) ++wn;
    } else {
      if (b.second <= p.second && cross128(a, b, p) < 0) --wn;
    }
  }
  return wn != 0 ? 2 : 0;
}

static void check_polygon(const vector<IP> &ipoly, const string &tag) {
  // Scale by 2 so all edge midpoints are exact integers too.
  vector<IP> doubled;
  doubled.reserve(ipoly.size());
  ll minx = LLONG_MAX, maxx = LLONG_MIN, miny = LLONG_MAX, maxy = LLONG_MIN;
  for (auto [x, y] : ipoly) {
    doubled.push_back({2 * x, 2 * y});
    minx = min(minx, 2 * x); maxx = max(maxx, 2 * x);
    miny = min(miny, 2 * y); maxy = max(maxy, 2 * y);
  }
  for (int rev = 0; rev < 2; ++rev) {
    vector<IP> cur = doubled;
    if (rev) reverse(cur.begin(), cur.end());
    vector<P> fp;
    fp.reserve(cur.size());
    for (auto [x, y] : cur) fp.push_back({(double)x, (double)y});

    auto test_pt = [&](IP q) {
      int want = oracle_pip(cur, q);
      int got = pip(fp, P((double)q.first, (double)q.second));
      if (got != want) {
        cerr << "FAIL " << tag << " rev=" << rev
             << " q=(" << q.first << "," << q.second
             << ") got=" << got << " want=" << want << '\n';
        exit(1);
      }
    };

    for (size_t i = 0; i < cur.size(); ++i) {
      IP a = cur[i], b = cur[(i + 1) % cur.size()];
      test_pt(a);
      test_pt({(a.first + b.first) / 2, (a.second + b.second) / 2});
      for (ll dx : {-2LL, -1LL, 0LL, 1LL, 2LL})
        for (ll dy : {-2LL, -1LL, 0LL, 1LL, 2LL})
          test_pt({a.first + dx, a.second + dy});
    }
    if ((maxx - minx) <= 44 && (maxy - miny) <= 44) {
      for (ll x = minx - 2; x <= maxx + 2; ++x)
        for (ll y = miny - 2; y <= maxy + 2; ++y)
          test_pt({x, y});
    }
  }
}

int main() {
  // 1. Codebook example (CCW & CW)
  {
    vector<P> ps = {{0, 0}, {4, 0}, {4, 4}, {2, 1}, {0, 4}};
    require(pip(ps, {1, 1}) == 2, "example inside");
    require(pip(ps, {3, 2.5}) == 1, "example boundary");
    require(pip(ps, {2, 3}) == 0, "example notch");
    reverse(ps.begin(), ps.end());
    require(pip(ps, {1, 1}) == 2, "example cw inside");
    require(pip(ps, {3, 2.5}) == 1, "example cw boundary");
    require(pip(ps, {2, 3}) == 0, "example cw notch");
  }

  // 2. Regression: nearly-horizontal edge and large-coordinate boundary
  {
    vector<P> nh = {{0, 0}, {10, 5e-10}, {10, 10}, {0, 10}};
    require(pip(nh, {-5, 2e-10}) == 0, "nearly-horizontal outside left");
    require(pip(nh, {5, 2e-8}) == 2, "nearly-horizontal inside");
    require(pip(nh, {5, 2.5e-10}) == 1, "nearly-horizontal boundary");

    double B = 1e8;
    vector<P> big = {{B, B}, {B + 3, B + 7}, {B - 4, B + 10}};
    require(pip(big, {B + 1.5, B + 3.5}) == 1, "large-coord midpoint");
    require(pip(big, {B + 3, B + 7}) == 1, "large-coord vertex");
    require(pip(big, {B, B + 5}) == 2, "large-coord inside");
    require(pip(big, {B + 5, B + 5}) == 0, "large-coord outside");
  }

  // 3. Convex polygons (triangle, square, octagon)
  check_polygon({{0, 0}, {5, 1}, {2, 6}}, "triangle");
  check_polygon({{0, 0}, {4, 0}, {4, 4}, {0, 4}}, "square");
  check_polygon({{2, 0}, {5, 0}, {7, 2}, {7, 5}, {5, 7}, {2, 7}, {0, 5}, {0, 2}}, "octagon");

  // 4. Concave, collinear edges, horizontal edges, ray-through-vertices
  check_polygon({{0, 0}, {6, 0}, {6, 2}, {2, 2}, {2, 6}, {0, 6}}, "L-shape");
  check_polygon({{0, 0}, {8, 0}, {8, 6}, {6, 6}, {6, 2}, {2, 2}, {2, 6}, {0, 6}}, "U-shape");
  // Collinear consecutive edges on horizontal, vertical, and diagonal sides
  check_polygon({
    {0, 0}, {2, 0}, {5, 0}, {6, 0},
    {6, 2}, {6, 5}, {6, 6},
    {3, 3}, {0, 6}, {0, 3}
  }, "collinear-edges");
  // Local extrema & crossings at y=4 and horizontal edges at y=2, y=4
  check_polygon({
    {0, 0}, {10, 0}, {10, 8}, {8, 4}, {6, 8}, {5, 4}, {4, 4}, {2, 8}, {0, 4}
  }, "ray-through-vertices");
  // Comb polygon with teeth at identical heights
  check_polygon({
    {0, 0}, {10, 0}, {10, 6}, {9, 6}, {9, 2}, {8, 2}, {8, 6}, {7, 6},
    {7, 2}, {6, 2}, {6, 6}, {5, 6}, {5, 2}, {4, 2}, {4, 6}, {3, 6},
    {3, 2}, {2, 2}, {2, 6}, {0, 6}
  }, "comb");
  // 5-pointed star (non-self-intersecting)
  check_polygon({
    {0, 8}, {2, 2}, {8, 2}, {3, -1}, {5, -7},
    {0, -3}, {-5, -7}, {-3, -1}, {-8, 2}, {-2, 2}
  }, "star-5");
  // Spiral concave polygon
  check_polygon({
    {0, 0}, {10, 0}, {10, 10}, {2, 10}, {2, 4}, {6, 4}, {6, 6}, {4, 6},
    {4, 8}, {8, 8}, {8, 2}, {0, 2}
  }, "spiral");

  // 5. Random simple star-shaped polygons (CCW & CW, integer grid + midpoints)
  mt19937 rng(20261210);
  for (int tc = 0; tc < 1200; ++tc) {
    int n = 3 + (int)(rng() % 18);
    vector<double> ang(n);
    for (int i = 0; i < n; ++i)
      ang[i] = (2.0 * acos(-1.0) * i) / n +
               uniform_real_distribution<double>(-0.2 / n, 0.2 / n)(rng);
    vector<IP> poly;
    for (int i = 0; i < n; ++i) {
      int rad = 2 + (int)(rng() % 9);
      IP pt = {llround(rad * cos(ang[i])), llround(rad * sin(ang[i]))};
      if (poly.empty() || pt != poly.back()) poly.push_back(pt);
    }
    while (poly.size() >= 2 && poly.back() == poly.front()) poly.pop_back();
    if (poly.size() < 3) continue;
    // Reject degenerate polygons where cross product from origin isn't strictly positive
    bool ok = true;
    for (size_t i = 0; i < poly.size(); ++i) {
      IP a = poly[i], b = poly[(i + 1) % poly.size()];
      if (cross128({0, 0}, a, b) <= 0) { ok = false; break; }
    }
    if (!ok) continue;
    check_polygon(poly, "random-" + to_string(tc));
  }

  cout << "PASS point_in_polygon_brute\n";
  return 0;
}
