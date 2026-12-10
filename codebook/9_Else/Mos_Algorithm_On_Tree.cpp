struct Query { int L, R, LBid, lca, id;
  Query(int u, int v, int blk, const vector<int> &in,
        const vector<int> &out, auto get_lca, int id=-1)
    : id(id) { if (in[u] > in[v]) swap(u, v);
    int c = get_lca(u, v); lca = c == u ? -1 : c;
    L = c == u ? in[u] : out[u], R=in[v], LBid=L/blk;}
  bool operator<(const Query &q) const {
    return LBid != q.LBid ? LBid < q.LBid
         : (LBid & 1 ? R > q.R : R < q.R); } };
void solve(vector<Query> query, const vector<int> &ord,
           auto flip, auto answer) {
  sort(query.begin(), query.end());
  for (int L = 0, R = -1; const auto &q : query) {
    while (R < q.R) flip(ord[++R]);
    while (L > q.L) flip(ord[--L]);
    while (R > q.R) flip(ord[R--]);
    while (L < q.L) flip(ord[L++]);
    if (q.lca != -1) flip(q.lca); answer(q);
    if (q.lca != -1) flip(q.lca); } }
