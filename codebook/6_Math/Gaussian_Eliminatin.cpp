void GAS(vector<vector<double>> &a) {
  int n = a.size(), r = 0;
  for (int c = 0; c < n && r < n; ++c) { int p = r;
    for (int j = r + 1; j < n; ++j)
      if (fabs(a[j][c]) > fabs(a[p][c])) p = j;
    if (fabs(a[p][c]) < 1e-12) continue; swap(a[p],a[r]);
    for (double d = a[r][c]; double &x : a[r]) x /= d;
    for (int j = 0; j < n; ++j) if (j != r) {
      double m = a[j][c]; if (fabs(m) < 1e-12) continue;
      for (int k = 0; k < (int)a[j].size(); ++k)
        a[j][k] -= m * a[r][k]; } ++r; } }
