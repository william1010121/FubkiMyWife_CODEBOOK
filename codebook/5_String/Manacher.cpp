int z[MAXN]; // ctr i: z[2i+1]/2; gap: z[2i+2]/2
void Manacher(const string &tmp) { // aba, abba -> rad 2
  string s(2 * SZ(tmp) + 1, '%');
  for (int i = 0; i < SZ(tmp); ++i) s[2 * i + 1] = tmp[i];
  for (int i = 0, l = 0, r = 0; i < SZ(s); ++i) {
    z[i] = r > i ? min(z[2 * l - i], r - i) : 1;
    while (i - z[i] >= 0 && i + z[i] < SZ(s) &&
      s[i + z[i]] == s[i - z[i]]) ++z[i];
    if (z[i] + i > r) r = z[i] + i, l = i; } }
