struct Op { int x, y1, y2, sgn, qid; ll v; }; // D=1: 2D
vector<ll> bit(M + 1); vector<ll> ans(Q); // 1-base y
vector<CdqItem> items(SZ(ops)); // up:(x,y,v), qu:+-rect
for (int i = 0; i < SZ(ops); ++i)
  items[i] = {i, ops[i].qid < 0, ops[i].qid >= 0};
cdq_kd(1, items, [&](int id, int) { return ops[id].x; },
  [&](int id) { for (int i=ops[id].y1; i<=M; i+=i&-i)
    bit[i] += ops[id].v; },
  [&](int id) { auto &o = ops[id]; ll s = 0;
    for (int i=o.y2; i>0; i-=i&-i) s += bit[i];
    for (int i=o.y1-1; i>0; i-=i&-i) s -= bit[i];
    ans[o.qid] += o.sgn * s; },
  [&](int id) { for (int i=ops[id].y1; i<=M; i+=i&-i)
    bit[i] -= ops[id].v; });
// D=2: 3D LIS dp[i]=1+max{dp[j]: j<i, x<=, y<=, z<=}
vector<int> dp(n, 1); vector<int> mx(M + 1); // 1-base z
vector<CdqItem> v2(n);
for (int i = 0; i < n; ++i) v2[i] = {i, true, true};
cdq_kd(2, v2, [&](int i, int d) {return d ? y[i] : x[i];},
  [&](int i) { for (int p=z[i]; p<=M; p+=p&-p)
    mx[p] = max(mx[p], dp[i]); },
  [&](int i) { int b = 0;
    for (int p=z[i]; p>0; p-=p&-p) b = max(b, mx[p]);
    dp[i] = max(dp[i], b + 1); },
  [&](int i) { for (int p=z[i]; p<=M; p+=p&-p) mx[p]=0; });
