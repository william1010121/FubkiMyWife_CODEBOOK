struct SAT { // true: i, false: i+n
  int n; vector<bool> istrue; SCC scc;
  SAT(int n): n(n), istrue(2 * n), scc(2 * n) {}
  int rv(int a) { return a >= n ? a - n : a + n; }
  void add_clause(int a, int b) { // Literals [0,2n)
    scc.add_edge(rv(a), b), scc.add_edge(rv(b), a); }
  bool solve() { scc.solve(); // istrue valid only on true
    for (int i = 0; i < n; ++i)
      if (scc.bln[i] == scc.bln[i + n]) return false;
      else istrue[i] = scc.bln[i] < scc.bln[i + n],
        istrue[i + n] = !istrue[i];
    return true; } };
