vector<ll> mod_leq(ll a, ll b, ll n) {
  if ((a %= n) < 0) a += n; if ((b %= n) < 0) b += n;
  auto [u, v] = exgcd(a, n);
  ll g = (__int128)a * u + (__int128)n * v, step = n / g;
  if (b % g) return {};
  ll x = ((__int128)u * (b / g) % step + step) % step;
  vector<ll> rt(g);
  for (ll i = 0; i < g; ++i) rt[i] = x + i * step;
  return rt; }
