vector<string> all_lcs(const string &s, const string &t) {
  if (s == t) return {s}; // sorted distinct LCS
  int n = s.size(), m = t.size();
  vector<vector<int>> dp(n + 1, vector<int>(m + 1));
  for (int i = n - 1; i >= 0; --i)
    for (int j = m - 1; j >= 0; --j)
      dp[i][j] = s[i] == t[j] ? 1 + dp[i + 1][j + 1]
        : max(dp[i + 1][j], dp[i][j + 1]);
  if (!dp[0][0]) return {""};
  vector<vector<string>> memo(size_t(n + 1) * (m + 1));
  auto go = [&](auto &&f, int i, int j) -> auto & {
    auto &ret = memo[size_t(i) * (m + 1) + j];
    if (!ret.empty()) return ret; // Empty LCS: {""}
    if (!dp[i][j]) return ret.push_back(""), ret;
    if (s[i] == t[j])
      for (const auto &x : f(f, i + 1, j + 1))
        ret.push_back(s[i] + x);
    else if (int d = dp[i + 1][j] - dp[i][j + 1])
      ret = f(f, i + (d > 0), j + (d < 0));
    else ranges::set_union(f(f, i + 1, j),
      f(f, i, j + 1), back_inserter(ret));
    return ret; };
  return move(go(go, 0, 0)); }
