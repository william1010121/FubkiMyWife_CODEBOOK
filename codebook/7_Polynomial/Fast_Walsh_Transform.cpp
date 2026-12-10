// x=a[j], y=a[j+L/2]: OR y+=x*op; AND x+=y*op.
// XOR: (x,y)=(x+y,x-y); inverse divides both by 2.
void fwt(int *a, int n, int op) { // OR
  for (int L = 2; L <= n; L <<= 1)
    for (int i = 0; i < n; i += L)
      for (int j = i; j < i + L / 2; ++j)
        a[j + L / 2] += a[j] * op; }
const int N = 21; // 0<=L<=N; O(2^L L^2)
int f[N + 1][1 << N], g[N + 1][1 << N], h[N + 1][1 << N];
void subset_convolution(int *a, int *b, int *c, int L) {
  int n = 1 << L; // c[k]=sum_{i|j=k,i&j=0} a[i]*b[j]
  for (int i = 0; i <= L; ++i)
    fill_n(f[i],n,0), fill_n(g[i],n,0), fill_n(h[i],n,0);
  for (unsigned i = 0; i < n; ++i)
    f[popcount(i)][i] = a[i], g[popcount(i)][i] = b[i];
  for (int i = 0; i <= L; ++i)
    fwt(f[i], n, 1), fwt(g[i], n, 1);
  for (int i = 0; i <= L; ++i) {
    for (int j = 0; j <= i; ++j)
      for (int x = 0; x < n; ++x)
        h[i][x] += f[j][x] * g[i - j][x];
    fwt(h[i], n, -1); }
  for (unsigned i = 0; i < n; ++i) c[i]=h[popcount(i)][i];}
