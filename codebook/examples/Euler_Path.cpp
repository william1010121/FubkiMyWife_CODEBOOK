Euler e(n, true); // false: undirected
e.add_edge(u, v);
auto p = e.solve(s); // walk from s; {} if none
auto c = e.circuit(); // auto-start circuit; {} if none
// path start: out-in=1 (dir) or odd deg (undir)
