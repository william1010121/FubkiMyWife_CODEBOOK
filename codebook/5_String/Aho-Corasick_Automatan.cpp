struct AC_Automatan {
  int nx[len][sigma], fl[len], cnt[len], ord[len], top;
  int rnx[len][sigma]; // complete transitions
  int newnode() {
    fill_n(nx[top], sigma, -1), fill_n(rnx[top], sigma, 0);
    fl[top]=cnt[top]=ord[top]=0; return top++; }
  void init() { top = 1, newnode(); } // root = 1
  int input(const string &s) { // empty pat: cnt[1]=1
    int x = 1; for (char c : s) {
      int &v = nx[x][c - 'A']; if (v < 0) v = newnode();
      x = v; } return x; }
  void make_fl() {
    ord[0] = 1; for (int h = 0, t = 1; h < t; ++h) {
      int r = ord[h]; for (int i = 0; i < sigma; ++i) {
        int v = nx[r][i], f = r == 1 ? 1 : rnx[fl[r]][i];
        rnx[r][i] = v < 0 ? f : v;
        if (v >= 0) fl[v] = f, ord[t++] = v; } } }
  void solve() { // propagate visits once after scan
    for (int i = top - 2; i > 0; --i)
      cnt[fl[ord[i]]] += cnt[ord[i]]; } } ac;
