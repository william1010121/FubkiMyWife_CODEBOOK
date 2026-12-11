Mobius mb(M); vector<ll> cnt(M + 1); // 1-base [1..M]
for (int x : a) ++cnt[x];
mb.to_mult(cnt); // cnt[d] = # elements divisible by d
vector<ll> f(M + 1); // 1) pairs with gcd == d
for (int d = 1; d <= M; ++d)
  f[d] = cnt[d] * (cnt[d] - 1) / 2;
mb.from_mult(f); // f[1]: coprime pairs; sum h(d)*f[d]
// 2) non-empty subseq with gcd==1: f[d] = pw2[cnt[d]]-1
// 3) sum_{i=1..N, j=1..M} h(gcd(i, j)) in O(sqrt N):
auto p1 = mb.build_gcd<ll>([](int g) { return g == 1; });
ll cop = mb.sum_gcd(N, M, p1);       // gcd(i,j) == 1
ll eqk = mb.sum_gcd(N/k, M/k, p1);   // gcd(i,j) == k
auto p2 = mb.build_gcd<ll>([](int g) { return g; });
ll gsum = mb.sum_gcd(N, M, p2);      // sum gcd(i,j)
// 4) 2D rect [l1,r1]x[l2,r2]: 4-term inclusion-exclusion
ll rsum = mb.sum_gcd(r1, r2, p2) - mb.sum_gcd(l1-1, r2, p2)
  - mb.sum_gcd(r1, l2-1, p2) + mb.sum_gcd(l1-1, l2-1, p2);
// 5) to_div: #divisors of x in a; from_div: min-period
vector<ll> prm = pwK; // pwK[i] = K^i (1..M)
mb.from_div(prm);     // prm[n] = #len-n primitive strs
