auto op = [&](pll f, pll g) -> pll { // g(f(x)), mod M
  return {g.X * f.X % M, (g.X * f.Y + g.Y) % M}; };
ZKWMonoid seg(a, op, pll{1, 0}); // a: vector<pll>
seg.set(p, {c, d}); auto [ka, kb] = seg.qry(l, r);
ll ans = (ka * x + kb) % M; // 0-base half-open [l, r)
