struct fraction { ll n, d;
  fraction(ll a = 0, ll b = 1): n(a), d(b) {
    ll g = d == 1 ? 1 : gcd(n, d); n /= g, d /= g;
    if (d < 0) n = -n, d = -d; }
  using F = fraction;
  F operator-() const { return {-n, d}; }
  F operator+(F b) const { return {n*b.d+b.n*d, d*b.d}; }
  F operator-(F b) const { return {n*b.d-b.n*d, d*b.d}; }
  F operator*(F b) const { return {n*b.n, d*b.d}; }
  F operator/(F b) const { return {n*b.d, d*b.n}; }
  bool operator==(const F&) const = default;
  void print() { cout<<n; if (d!=1) cout << "/" << d; }};
