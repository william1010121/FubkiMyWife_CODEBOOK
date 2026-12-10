struct Seg { // 1D [0,n) add/sum; query no alloc
  struct Node { int sum = 0, lazy = 0; Node *l=0,*r=0; };
  int n; Node *root = 0; Seg(int n = 0) : n(n) {}
  void update(Node *&o, int l, int r, int ql, int qr,
              int v) {
    if (!v || ql >= qr || qr <= l || r <= ql) return;
    if (!o) o = new Node();
    o->sum += v * (min(r, qr) - max(l, ql));
    if (ql <= l && r <= qr) return void(o->lazy += v);
    int m = l + (r - l) / 2; // children excl. lazy
    if (ql < m) update(o->l, l, m, ql, qr, v);
    if (qr > m) update(o->r, m, r, ql, qr, v); }
  int query(Node *o, int l, int r, int ql, int qr) {
    if (!o || ql >= qr || qr <= l || r <= ql) return 0;
    if (ql <= l && r <= qr) return o->sum;
    int m = l + (r - l) / 2; // children excl. lazy
    return o->lazy * (min(r, qr) - max(l, ql)) +
      query(o->l,l,m,ql,qr) + query(o->r,m,r,ql,qr); }
  void update(int l,int r,int v){update(root,0,n,l,r,v);}
  int query(int l,int r){return query(root,0,n,l,r);} };
struct Seg2D { // [0,n)x[0,m) rect add/sum
  struct Node { Seg sum, lazy; Node *l = 0, *r = 0;
    Node(int m) : sum(m), lazy(m) {} };
  int n, m; Node *root = 0;
  Seg2D(int n, int m) : n(n), m(m) {}
  void update(Node *&o, int l, int r,
              int xl, int xr, int yl, int yr, int v) {
    if (!v||xl>=xr||yl>=yr||xr<=l||r<=xl) return;
    if (!o) o = new Node(m);
    o->sum.update(yl, yr, // sum: intersecting x
                  v * (min(r, xr) - max(l, xl)));
    if (xl <= l && r <= xr)
      return o->lazy.update(yl, yr, v); // lazy: full x
    int md = l + (r - l) / 2; // children excl. lazy
    if (xl < md) update(o->l, l, md, xl, xr, yl, yr, v);
    if (xr > md) update(o->r, md, r, xl, xr, yl, yr, v); }
  int query(Node *o, int l, int r,
            int xl, int xr, int yl, int yr) {
    if (!o||xl>=xr||yl>=yr||xr<=l||r<=xl) return 0;
    if (xl <= l && r <= xr) return o->sum.query(yl, yr);
    int md = l + (r - l) / 2; // children excl. lazy
    return o->lazy.query(yl, yr) * (min(r, xr)-max(l, xl))
      + query(o->l, l, md, xl, xr, yl, yr)
      + query(o->r, md, r, xl, xr, yl, yr); }
  void update(int xl, int xr, int yl, int yr, int v) {
    update(root, 0, n, xl, xr, yl, yr, v); }
  int query(int xl, int xr, int yl, int yr) {
    return query(root, 0, n, xl, xr, yl, yr); } };
