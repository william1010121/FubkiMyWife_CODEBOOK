Point TriangleCircumCenter(Point a, Point b, Point c) {
  Point u = b - a, v = c - a, w = c - b;
  double x = u.x*u.x + u.y*u.y, y = v.x*v.x + v.y*v.y,
    z = w.x * w.x + w.y * w.y;
  if (z < min(x, y)) // Anchor on shortest side
    a = b, u = u * -1, v = w, y = z;
  double d = 2 * Cross(u, v);
  return a + Point((v.y*x - u.y*y)/d, (u.x*y - v.x*x)/d);
}
Point TriangleMassCenter(Point a, Point b, Point c) {
  return (a + b + c) / 3.0; }
Point TriangleOrthoCenter(Point a, Point b, Point c) {
  return (a + b + c) - TriangleCircumCenter(a, b, c) * 2; }
Point TriangleInnerCenter(Point a, Point b, Point c) {
  double la = len(b - c), lb = len(a - c), lc = len(a - b);
  return (a * la + b * lb + c * lc) / (la + lb + lc);
}
