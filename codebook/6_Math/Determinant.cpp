struct Matrix { // 0<=n=m<=MAXN, entries in [0,P)
  int n, m; ll M[MAXN][MAXN];
  int row_swap(int i, int j) { if (i == j) return 0;
    swap_ranges(M[i], M[i] + m, M[j]); return 1; }
  ll det() { ll rt = 1 % P; // Composite P OK
    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j < n; ++j) while (M[j][i]) {
        if (ll q = M[i][i] / M[j][i])
          for (int k = i; k < m; ++k) M[i][k] =
            P <= INT_MAX ? (M[j][k]*(P-q)+M[i][k])%P :
            ((__int128)M[j][k]*(P-q) + M[i][k]) % P;
        swap_ranges(M[i]+i,M[i]+m,M[j]+i), // prefix cols 0
          rt = rt ? P - rt : 0; }
      if (!M[i][i]) return 0;
      rt = (__int128)rt * M[i][i] % P; }
    return rt; } };
