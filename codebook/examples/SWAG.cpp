SWAG q([](ll a, ll b) { return gcd(a, b); }, 0LL);
int ans = n + 1; // shortest subarray with gcd == 1
for (int l = 0, r = 0; r < n; ++r) {
  q.push(a[r]);
  while (!q.empty() && q.query() == 1)
    ans = min(ans, r - l + 1), q.pop(), ++l; }
