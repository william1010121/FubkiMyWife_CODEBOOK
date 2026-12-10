ll floor_sum(ll n, ll m, ll a, ll b) {
  ll s = 0; __int128 y = (__int128)n * (n - 1) / 2;
  if (a >= m) s += y * (a / m), a %= m;
  if (b >= m) s += n * (b / m), b %= m;
  y = (__int128)a * n + b;
  return s + (y<m ? 0 : floor_sum(y/m, a, m, y%m)); }
