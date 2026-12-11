static exSAM ex; ex.init();
for (auto &s : strs) ex.insert(s); // trie, 'a'..'z'
ex.build(); ex.solve(); // cnt = total occ per state
ll dist = 0; // 1) # distinct substrings across all strs
for (int u = 1; u < ex.tot; ++u)
  dist += ex.len[u] - ex.len[ex.link[u]];
int u = 0; // 2) total occurrences of pattern t
for (char ch : t) if (!(u = ex.next[u][ch - 'a'])) break;
int occ = u ? ex.cnt[u] : 0;
vector<int> vis(ex.tot, -1); vector<int> sc(ex.tot); // 3)
for (int i = 0; i < SZ(strs); ++i) { int p = 0;
  for (char ch : strs[i]) { p = ex.next[p][ch - 'a'];
    for (int x = p; x > 0 && vis[x] != i; x = ex.link[x])
      vis[x] = i, ++sc[x]; } } // LCS of all strs:
int lcs = 0;
for (int i = 1; i < ex.tot; ++i)
  if (sc[i] == SZ(strs)) lcs = max(lcs, ex.len[i]);
