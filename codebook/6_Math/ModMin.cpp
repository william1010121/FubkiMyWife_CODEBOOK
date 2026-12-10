ll mod_min(ll a, ll m, ll l, ll r) { // min k: l<=ak%m<=r
  if (!a) return l ? -1 : 0; ll k = (l + a - 1) / a;
  if (k * a <= r) return k;
  ll c = m % a, d = k*a - l; // d: gap to next a-mult
  ll y = mod_min(c, a, d-r+l, d);
  return y<0 ? -1 : (l + y*c + a - 1)/a + y*(m/a); }
