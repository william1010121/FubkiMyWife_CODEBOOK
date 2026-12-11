ll mn = 4e18, mx = 0; // min & max 2*area triangle
rotatingSweepLine(ps, [&](int a, int b, int p, auto &id) {
  ll dx = (ll)ps[b].X-ps[a].X, dy = (ll)ps[b].Y-ps[a].Y;
  for (int k : {p - 1, p + 2, 0, SZ(id) - 1})
    if (0 <= k && k < SZ(id) && k != p && k != p + 1) {
      int c = id[k];
      ll s = abs(dx*(ps[c].Y-ps[a].Y)
               - dy*(ps[c].X-ps[a].X));
      mn = min(mn, s), mx = max(mx, s); } });
