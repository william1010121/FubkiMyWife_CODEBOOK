#include <bits/stdc++.h>
using namespace std;

namespace rotating_template {
const double eps = 1e-9;
int sign(double x) { return fabs(x) < eps ? 0 : (x > 0 ? 1 : -1); }
#define ALL(v) v.begin(), v.end()
#define SZ(a) ((int)a.size())
#define pb push_back
#include "../../codebook/8_Geometry/_basic.cpp"
#include "../../codebook/8_Geometry/convexHull.cpp"
#include "../../codebook/8_Geometry/RotatingCaliper.cpp"
#undef ALL
#undef SZ
#undef pb
}  // namespace rotating_template

namespace diameter_template {
struct Point {
  double x, y;
  Point operator-(const Point &other) const { return {x - other.x, y - other.y}; }
};
double Cross(const Point &a, const Point &b) { return a.x * b.y - a.y * b.x; }
double dis(const Point &a, const Point &b) { return hypot(a.x - b.x, a.y - b.y); }
#include "../../codebook/8_Geometry/diameterOfConvex.cpp"
}  // namespace diameter_template

static void require(bool condition, const string &message) {
  if (!condition) {
    cerr << "FAIL " << message << '\n';
    exit(1);
  }
}

static bool close_val(double a, double b, double tol = 1e-9) {
  return fabs(a - b) <= tol * max(1.0, max(fabs(a), fabs(b)));
}

using IPoint = pair<int, int>;

static long long cross(const IPoint &o, const IPoint &a, const IPoint &b) {
  return 1LL * (a.first - o.first) * (b.second - o.second) -
         1LL * (a.second - o.second) * (b.first - o.first);
}

static vector<IPoint> brute_hull(vector<IPoint> points) {
  sort(points.begin(), points.end());
  points.erase(unique(points.begin(), points.end()), points.end());
  if (points.size() <= 1) return points;
  vector<IPoint> hull;
  for (const auto &point : points) {
    while (hull.size() >= 2 &&
           cross(hull[hull.size() - 2], hull.back(), point) <= 0) {
      hull.pop_back();
    }
    hull.push_back(point);
  }
  size_t lower_size = hull.size();
  for (int i = static_cast<int>(points.size()) - 2; i >= 0; --i) {
    while (hull.size() > lower_size &&
           cross(hull[hull.size() - 2], hull.back(), points[i]) <= 0) {
      hull.pop_back();
    }
    hull.push_back(points[i]);
  }
  hull.pop_back();
  return hull;
}

static void check_calipers_on_hull(const vector<rotating_template::P> &h,
                                   const string &label) {
  using rotating_template::P;
  int n = static_cast<int>(h.size());
  require(n >= 3, label + " requires n >= 3");

  double brute_diam = 0, brute_wid = 1e18, brute_area = 1e18, brute_peri = 1e18;
  for (int i = 0; i < n; ++i) {
    for (int j = i + 1; j < n; ++j) {
      brute_diam = max(brute_diam, (h[i] - h[j]).abs());
    }
    P a = h[i], b = h[(i + 1) % n], e = b - a;
    double L = e.abs();
    double max_h = 0, max_dot = -1e100, min_dot = 1e100;
    for (int k = 0; k < n; ++k) {
      max_h = max(max_h, (e ^ (h[k] - a)) / L);
      double d = e * h[k];
      max_dot = max(max_dot, d);
      min_dot = min(min_dot, d);
    }
    double W = (max_dot - min_dot) / L;
    brute_wid = min(brute_wid, max_h);
    brute_area = min(brute_area, W * max_h);
    brute_peri = min(brute_peri, 2.0 * (W + max_h));
  }

  double diam = 0, wid = 1e18, area = 1e18, peri = 1e18;
  int calls = 0;
  rotating_template::rotating_calipers(h, [&](int i, int j, int r, int l) {
    ++calls;
    P a = h[i], b = h[(i + 1) % n], e = b - a;
    double L = e.abs(), H = (e ^ (h[j] - a)) / L;
    double W = (e * (h[r] - h[l])) / L;
    diam = max(diam, max((a - h[j]).abs(), (b - h[j]).abs()));
    diam = max(diam, (h[r] - h[l]).abs());
    wid = min(wid, H);
    area = min(area, W * H);
    peri = min(peri, 2.0 * (W + H));
  });

  require(calls == n, label + " call count");
  require(close_val(diam, brute_diam), label + " diameter");
  require(close_val(wid, brute_wid), label + " width");
  require(close_val(area, brute_area), label + " area");
  require(close_val(peri, brute_peri), label + " perimeter");
}

static void test_rotating_calipers() {
  using rotating_template::P;
  using rotating_template::convex;

  const double pi = acos(-1.0);
  auto regular_ngon = [&](int m, double rot) {
    vector<P> pts;
    for (int i = 0; i < m; ++i) {
      double ang = rot + 2.0 * pi * i / m;
      pts.push_back({10.0 * cos(ang), 10.0 * sin(ang)});
    }
    return pts;
  };

  vector<pair<string, vector<P>>> fixed = {
      {"right triangle", {{0, 0}, {3, 0}, {0, 4}}},
      {"sharp needle triangle", {{0, 0}, {100, 0}, {1, 1}}},
      {"obtuse triangle", {{0, 0}, {1, 0}, {-10, 1}}},
      {"axis-aligned rectangle", {{0, 0}, {5, 0}, {5, 2}, {0, 2}}},
      {"rotated square", {P{0, 0}.rot(0.7), P{4, 0}.rot(0.7), P{4, 4}.rot(0.7), P{0, 4}.rot(0.7)}},
      {"parallelogram", {{0, 0}, {6, 0}, {8, 3}, {2, 3}}},
      {"regular 7-gon", regular_ngon(7, 0.31)},
      {"regular 8-gon", regular_ngon(8, 0.19)},
  };
  for (const auto &[name, pts] : fixed) {
    auto h = convex(pts);
    check_calipers_on_hull(h, name);
  }

  mt19937 rng(712367);
  for (int test = 0; test < 2000; ++test) {
    int n_pts = 3 + rng() % 33;  // 3 <= n <= 35
    vector<P> pts;
    if (test % 2 == 0) {
      set<IPoint> uniq;
      while (static_cast<int>(uniq.size()) < n_pts + 10 && uniq.size() < 40) {
        uniq.emplace(static_cast<int>(rng() % 41) - 20,
                     static_cast<int>(rng() % 41) - 20);
      }
      for (auto [x, y] : uniq) pts.push_back({static_cast<double>(x), static_cast<double>(y)});
    } else {
      double angle = (rng() % 10000) * (2.0 * pi / 10000.0);
      for (int i = 0; i < n_pts; ++i) {
        double a = (rng() % 100000) * (2.0 * pi / 100000.0);
        double rad = 5.0 + (rng() % 1000) * 0.01;
        pts.push_back(P{rad * cos(a), rad * sin(a)}.rot(angle));
      }
    }
    auto h = convex(pts);
    if (h.size() < 3) continue;
    check_calipers_on_hull(h, "random hull #" + to_string(test));
  }
}

static vector<diameter_template::Point> convex_hull_for_diameter(vector<IPoint> points) {
  vector<IPoint> hull = brute_hull(std::move(points));
  vector<diameter_template::Point> result;
  for (auto [x, y] : hull) result.push_back({static_cast<double>(x), static_cast<double>(y)});
  return result;
}

static void test_diameter() {
  mt19937 rng(998244353);
  for (int test = 0; test < 3000; ++test) {
    set<IPoint> unique_points;
    int count = 3 + rng() % 30;
    while (static_cast<int>(unique_points.size()) < count) {
      unique_points.emplace(static_cast<int>(rng() % 61) - 30,
                            static_cast<int>(rng() % 61) - 30);
    }
    auto points = convex_hull_for_diameter(
        vector<IPoint>(unique_points.begin(), unique_points.end()));
    if (points.size() < 3) continue;

    int n = static_cast<int>(points.size());
    vector<int> hull_indices(n + 1);
    iota(hull_indices.begin(), hull_indices.begin() + n, 0);
    vector<array<int, 2>> opposite(2 * n + 5);
    int opposite_count = 0;
    double got = diameter_template::Diameter(
        points.data(), hull_indices.data(), n,
        reinterpret_cast<int (*)[2]>(opposite.data()), opposite_count);
    double want = 0;
    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j < n; ++j) {
        want = max(want, diameter_template::dis(points[i], points[j]));
      }
    }
    require(abs(got - want) < 1e-9, "convex diameter random");
    require(opposite_count == n, "one antipodal record per hull edge");
  }
}

int main() {
  test_rotating_calipers();
  test_diameter();
  cout << "geometry calipers PASS\n";
}
