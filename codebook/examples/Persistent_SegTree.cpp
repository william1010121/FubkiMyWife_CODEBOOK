PST pst(m, n * 22); vector<int> rt(n + 1); // a[i] in [0,m)
for (int i = 0; i < n; ++i)
  rt[i + 1] = pst.upd(rt[i], a[i]);
int val = pst.kth(rt[l], rt[r], k); // kth on [l, r)
int c = pst.qry(rt[r], B) - pst.qry(rt[l], B); // < B
// distinct [l,r): store last[i], qry(rt[r],l)-qry(rt[l],l)
