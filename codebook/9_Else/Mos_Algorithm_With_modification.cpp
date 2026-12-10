struct Query { int L, R, LBid, RBid, T, id;
  Query(int l, int r, int t, int blk = 1, int id = -1) :
    L(l), R(r), LBid(l/blk), RBid(r/blk), T(t), id(id) {}
  bool operator<(const Query &q) const {
    if (LBid != q.LBid) return LBid < q.LBid;
    if (RBid != q.RBid) return (LBid&1)^(RBid < q.RBid);
    return (LBid ^ RBid) & 1 ? T > q.T : T < q.T; } };
void solve(vector<Query> query, auto add_t, auto sub_t,
           auto add, auto sub, auto answer) {
  sort(query.begin(), query.end());
  for (int L = 0, R = -1, T = 0; const auto &q : query) {
    while (T < q.T) add_t(++T, L, R);
    while (T > q.T) sub_t(T--, L, R);
    while (R < q.R) add(++R); while (L > q.L) add(--L);
    while (R > q.R) sub(R--); while (L < q.L) sub(L++);
    answer(q); } }
