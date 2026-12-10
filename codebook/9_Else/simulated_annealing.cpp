auto simulated_annealing(auto cur, auto score, auto next_s,
  mt19937_64 &rng, int iters = 100000, // min score
  double temp = 100000.0, double cool = 0.99995) {
  using State = decltype(cur);
  State best = cur; double cs = score(cur), bs = cs;
  uniform_real_distribution<> unit(0.0, 1.0);
  for (int it = 0; it < iters; ++it, temp *= cool) {
    State cand = next_s(cur, rng); double ns = score(cand);
    if (ns < cs ||
        exp((cs - ns) / max(temp, 1e-15)) >= unit(rng))
      cur = cand, cs = ns;
    if (cs < bs) best = cur, bs = cs; }
  return State(best); } // Copy; move may be deleted
