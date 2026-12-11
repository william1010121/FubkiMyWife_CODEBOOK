struct SlopeTrick { // convex piecewise-linear f(x)
  ll min_f = 0, addL = 0, addR = 0;
  priority_queue<pll> L;
  priority_queue<pll, vector<pll>, greater<pll>> R;
  ll topL() const { return L.top().first + addL; }
  ll topR() const { return R.top().first + addR; }
  void pushL(ll x, ll c) { L.push({x - addL, c}); }
  void pushR(ll x, ll c) { R.push({x - addR, c}); }
  pll popL() { auto p = L.top(); L.pop();
    return {p.first + addL, p.second}; }
  pll popR() { auto p = R.top(); R.pop();
    return {p.first + addR, p.second}; }
  void add_const(ll c) { min_f += c; }
  void add_below(ll a, ll w = 1) { // += w*max(0,a-x)
    if (w <= 0) return;
    pushR(a, w);
    while (w > 0) { auto [r, c] = popR();
      ll t = min(w, c); min_f += t * (a - r);
      pushL(r, t); w -= t;
      if (c > t) pushR(r, c - t); } }
  void add_above(ll a, ll w = 1) { // += w*max(0,x-a)
    if (w <= 0) return;
    pushL(a, w);
    while (w > 0) { auto [l, c] = popL();
      ll t = min(w, c); min_f += t * (l - a);
      pushR(l, t); w -= t;
      if (c > t) pushL(l, c - t); } }
  void add_abs(ll a, ll w = 1) {
    add_below(a, w), add_above(a, w); }
  void prefix_min() { R = {}; } // min_{y<=x} f(y)
  void suffix_min() { L = {}; } // min_{y>=x} f(y)
  void slide_min(ll lo, ll hi) { // y in [x-hi, x-lo]
    addL += lo, addR += hi; } // requires lo <= hi
  void merge(SlopeTrick &o) { // f(x) += o(x)
    if (L.size() + R.size() < o.L.size() + o.R.size())
      swap(*this, o);
    min_f += o.min_f;
    while (!o.L.empty()) { auto [p, c] = o.popL();
      add_below(p, c); }
    while (!o.R.empty()) { auto [p, c] = o.popR();
      add_above(p, c); } }
  ll eval(ll x) const { // O(n log n), call at end
    ll res = min_f; auto a = L; auto b = R;
    while (!a.empty()) { auto [p, c] = a.top(); a.pop();
      res += max(0LL, p + addL - x) * c; }
    while (!b.empty()) { auto [p, c] = b.top(); b.pop();
      res += max(0LL, x - p - addR) * c; }
    return res; } };
