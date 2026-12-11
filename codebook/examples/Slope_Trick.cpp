SlopeTrick st; // 1) weighted non-decreasing: b[i]>=b[i-1]
for (int i = 0; i < n; ++i)
  st.prefix_min(), st.add_abs(a[i], w[i]);
ll ans1 = st.min_f, at_x = st.eval(X);
SlopeTrick s2; // 2) diff b[i]-b[i-1] in [lo, hi]
for (int i = 0; i < n; ++i) {
  if (i) s2.slide_min(lo[i], hi[i]);
  s2.add_abs(a[i]); }
ll ans2 = s2.min_f;
// 3) tree DP b[child] >= b[par]: suffix_min + merge
vector<SlopeTrick> dp(n);
// in DFS(u): dp[v].suffix_min(), dp[u].merge(dp[v]);
// then dp[u].add_abs(a[u], w[u]); ans = dp[0].min_f;
