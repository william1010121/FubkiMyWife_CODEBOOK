struct node { int data, sz = 1, priority = rand();
  node *l = 0, *r = 0;
  void up() { sz = 1 + (l ? l->sz : 0) + (r ? r->sz : 0); }
  void down() {} }; // Lazy: down in kth/Rank/erase too
int sz(node *a) { return a ? a->sz : 0; }
node *merge(node *a, node *b) { // a keys <= b keys
  if (!a || !b) return a ? a : b;
  if (a->priority < b->priority)
    return a->down(), a->r = merge(a->r, b), a->up(), a;
  return b->down(), b->l = merge(a, b->l), b->up(), b; }
void split(node *o, node *&a, node *&b, int k) { //<=k|>k
  if (!o) return a = b = 0, void();
  o->down();
  if (o->data <= k) a = o, split(o->r, a->r, b, k);
  else b = o, split(o->l, a, b->l, k);
  o->up(); }
void split2(node *o, node *&a, node *&b, int k) {
  if (sz(o) <= k) return a = o, b = 0, void(); // first k
  o->down();
  if (sz(o->l) < k)
    a = o, split2(o->r, a->r, b, k - sz(o->l) - 1);
  else b = o, split2(o->l, a, b->l, k);
  o->up(); }
node *kth(node *o, int k) { // 1 <= k <= size
  int s = sz(o->l) + 1; if (k == s) return o;
  return k < s ? kth(o->l, k) : kth(o->r, k - s); }
int Rank(node *o, int k) { // count keys < k
  return !o ? 0 : o->data < k
    ? sz(o->l) + 1 + Rank(o->r, k) : Rank(o->l, k); }
bool erase(node *&o, int k) { // erase one copy
  if (!o) return 0;
  if (o->data == k) return o->down(),
    delete exchange(o, merge(o->l, o->r)), 1;
  return erase(k < o->data ? o->l : o->r, k)
    ? o->up(), 1 : 0; }
void insert_node(node *&o, node *p) { // fresh node
  if (!o || p->priority < o->priority)
    return split(o, p->l, p->r, p->data), (o = p)->up();
  o->down(), insert_node(p->data<o->data ? o->l : o->r, p);
  o->up(); }
void insert(node *&o, int k) {
  insert_node(o, new node(k)); }
void interval(node *&o, int l, int r) { // start l, len r
  node *a, *b, *c;
  split2(o, a, b, l - 1), split2(b, b, c, r);
  o = merge(a, merge(b, c)); } // modify b before merge
