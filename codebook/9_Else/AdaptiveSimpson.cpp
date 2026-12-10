template<class Func, class d = double> struct Simpson {
  using pdd = pair<d, d>; Func f; // {x,f(x)}
  pdd mix(pdd l, pdd r, optional<d> fm = {}) {
    d h = (r.first - l.first) / 2;
    d v = fm ? *fm : f(l.first + h);
    return {v, h / 3 * (l.second + 4 * v + r.second)}; }
  d eval(pdd l, pdd r, d fm, d eps) { // fm=f(mid)
    pdd m(midpoint(l.first, r.first), fm);
    d s = mix(l, r, fm).second;
    auto [flm, sl] = mix(l, m); auto [fmr, sr] = mix(m, r);
    d delta = sl + sr - s;
    return abs(delta) <= 15 * eps ? sl + sr + delta / 15 :
      eval(l, m, flm, eps/2) + eval(m, r, fmr, eps/2); }
  d eval(d l, d r, d eps) {
    return eval({l, f(l)}, {r, f(r)},
                f(midpoint(l, r)), eps); }
  d eval2(d l, d r, d eps, int k=997) { // pre-split peaks
    d h = (r - l) / k, s = 0; pdd a(l, f(l));
    for (int i = 0; i < k; ++i) {
      d x = i+1 == k ? r : l + h*(i+1); pdd b(x, f(x));
      s += eval(a, b, f(midpoint(a.first, x)), eps / k);
      a = b; }
    return s; } };
auto make_simpson(auto f) { return Simpson{f}; }
