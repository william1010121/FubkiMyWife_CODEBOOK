string mcp(string s) {
  int n = SZ(s), i = 0, j = 1; s += s;
  while (i < n && j < n) { int k = 0;
    while (k < n && s[i + k] == s[j + k]) ++k;
    if (uint8_t(s[i+k]) <= uint8_t(s[j+k])) j += k + 1;
    else i += k + 1; if (i == j) ++j;
  } return s.substr(min(i, j), n); }
