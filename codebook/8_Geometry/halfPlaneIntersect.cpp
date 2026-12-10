bool jizz(L a, L b, L c) {
  return ((a.pb - a.pa)^(Intersect(b, c) - a.pa)) < -eps;}
bool cmp(const L &a, const L &b) { return a.o == b.o ?
  a.c/hypot(a.a, a.b) < b.c/hypot(b.a, b.b) : a.o < b.o; }
vector<P> HPI(vector<L> &ls) {
  sort(ALL(ls), cmp); deque<L> dq;
  for (L l : ls) {
    if (!dq.empty() && l.o == dq.back().o) continue;
    while (dq.size()>1 && jizz(l, dq.back(), dq.end()[-2]))
      dq.pop_back();
    while (dq.size() > 1 && jizz(l, dq[0], dq[1]))
      dq.pop_front();
    dq.push_back(l);
  }
  while (dq.size()>1 && jizz(dq[0],dq.back(),dq.end()[-2]))
    dq.pop_back();
  while (dq.size()>1 && jizz(dq.back(), dq[0], dq[1]))
    dq.pop_front();
  if (dq.size() < 3) return {};
  vector<P> rt(dq.size());
  for (int i = 0; i < (int)dq.size(); ++i)
    rt[i] = Intersect(dq[i], dq[(i + 1) % dq.size()]);
  return rt;
}
