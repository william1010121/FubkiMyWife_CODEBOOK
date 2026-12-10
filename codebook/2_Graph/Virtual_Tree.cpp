vector<int> vG[N]; int top, st[N]; // needs LCA, dfn, dep
void insert(int u) { // top=-1 first; unique dfn order
  if (top == -1) { st[++top] = u; return; }
  int p = LCA(st[top], u);
  while (top >= 1 && dep[st[top - 1]] >= dep[p])
    vG[st[top - 1]].pb(st[top]), --top;
  if (st[top] != p) vG[p].pb(st[top]), st[top] = p;
  st[++top] = u; }
void reset(int u) { // clear vG before next build
  for (int i : vG[u]) reset(i); vG[u].clear(); }
int build(vector<int> &v) {
  if (v.empty()) return -1; top = -1;
  ranges::sort(v, {}, [&](int x) { return dfn[x]; });
  v.erase(unique(ALL(v)), v.end());
  for (int i : v) insert(i);
  while (top > 0) vG[st[top - 1]].pb(st[top]), --top;
  return st[0]; }
void solve(vector<int> &v) {
  if (int root = build(v); root != -1) { // -1 if empty
    // do something
    reset(root); } }
