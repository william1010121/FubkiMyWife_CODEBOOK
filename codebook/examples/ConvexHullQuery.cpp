CH ch(hull); // hull: CCW strictly convex, SZ(hull) >= 3
bool in = ch.contain(q); // true if inside or on boundary
int far = ch.findFarest(dir); // argmax_i (hull[i] * dir)
auto seg = ch.getLineIntersect(a, b); // {} if no 2 pts
int tl, tr; // tangent vertex indices (b -> a CCW arc)
bool ok = ch.get_tangent(q, tl, tr); // false if inside
