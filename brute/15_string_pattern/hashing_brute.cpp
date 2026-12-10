#include "pattern_brute_common.hpp"

using namespace std;
using namespace string_pattern_brute;

#define SZ(a) ((int)(a).size())
#include "../../codebook/5_String/Hashing.cpp"
#undef SZ

using u64 = unsigned long long;

static u64 ref_hash(const string &s, int l, int r, u64 B) {
  __uint128_t ans = 0, bm = B % Hash::M;
  for (int i = l; i < r; ++i)
    ans = (ans * bm + (uint8_t)s[i]) % Hash::M;
  return (u64)ans;
}

static void check_string(const string &s, u64 B, long long &cases,
                         bool check_neq = true) {
  Hash h(s, B);
  int n = (int)s.size();
  expect(h.get(0, 0) == 0, "empty prefix hash", shown(s));
  for (int l = 0; l <= n; ++l) {
    for (int r = l; r <= n; ++r) {
      u64 got = h.get(l, r);
      u64 want = ref_hash(s, l, r, B);
      expect(got < Hash::M, "hash in [0, M)", shown(s));
      expect(got == want, "get(l, r) matches exact mod M", shown(s));
      ++cases;
    }
  }
  if (!check_neq || n > 32) return;
  bool no_nul = (s.find('\0') == string::npos);
  unordered_map<string, u64> seen;
  unordered_map<u64, string> rev;
  map<pair<u64, int>, string> rev_len;
  for (int l = 0; l <= n; ++l) {
    for (int r = l; r <= n; ++r) {
      string sub = s.substr(l, r - l);
      u64 got = h.get(l, r);
      auto it = seen.find(sub);
      if (it != seen.end()) {
        expect(got == it->second, "equal substr equal hash", shown(s));
      } else {
        seen.emplace(sub, got);
        if (no_nul) {
          auto rit = rev.find(got);
          expect(rit == rev.end() || rit->second == sub,
                 "unequal substr distinct hash", shown(s));
          rev.emplace(got, sub);
        }
        auto rlit = rev_len.find({got, r - l});
        expect(rlit == rev_len.end() || rlit->second == sub,
               "unequal same-len substr distinct hash", shown(s));
        rev_len.emplace(make_pair(got, r - l), sub);
      }
    }
  }
}

static void check_pair(const string &s, const string &t, u64 B,
                       long long &cases) {
  Hash hs(s, B), ht(t, B);
  int n = (int)s.size(), m = (int)t.size();
  for (int l1 = 0; l1 <= n; ++l1) {
    for (int r1 = l1; r1 <= n; ++r1) {
      for (int l2 = 0; l2 <= m; ++l2) {
        for (int r2 = l2; r2 <= m; ++r2) {
          int len1 = r1 - l1, len2 = r2 - l2;
          bool same = s.substr(l1, len1) == t.substr(l2, len2);
          u64 h1 = hs.get(l1, r1), h2 = ht.get(l2, r2);
          if (same)
            expect(h1 == h2, "cross-string equal substr", shown(s));
          else if (B % Hash::M >= 256 && B % Hash::M < Hash::M - 1 &&
                   len1 == len2)
            expect(h1 != h2, "cross-string unequal substr", shown(s));
          ++cases;
        }
      }
    }
  }
}

int main() {
  long long cases = 0;
  const vector<u64> bases = {
      256ULL,
      257ULL,
      911382323ULL,
      1000000007ULL,
      Hash::M - 1,
      Hash::M,
      Hash::M + 1,
      Hash::M + 256,
      Hash::M + 13331,
      2ULL * Hash::M + 131,
      (1ULL << 62) + 998244353ULL,
      (1ULL << 63) + 1234567ULL,
      ~0ULL - 8ULL,
      ~0ULL,
  };

  for (u64 B : bases) {
    bool check_neq = (B % Hash::M >= 256 && B % Hash::M < Hash::M - 1);
    check_string("", B, cases, check_neq);
    for (int c = 0; c < 256; ++c) {
      check_string(string(1, char(c)), B, cases, check_neq);
    }
    check_string("aaaaaaaaaaaa", B, cases, check_neq);
    check_string("abababababab", B, cases, check_neq);
    check_string("abcabcabcabc", B, cases, check_neq);
    check_string("abacabadabacaba", B, cases, check_neq);
    check_string(string({char(0), char(128), char(255), char(0), char(-1),
                         char(-128), char(127), char(255)}),
                 B, cases, check_neq);
  }

  for (const string &w : words("ab", 7))
    check_string(w, 1315423911ULL, cases, true);

  const string byte_alpha({char(0), char(128), char(255)});
  for (const string &w : words(byte_alpha, 5))
    check_string(w, Hash::M + 911382323ULL, cases, true);

  const vector<string> pair_tests = {
      "",
      "a",
      "aa",
      "aba",
      "ababab",
      string({char(0), 'a', char(255)}),
      string({char(128), char(255), char(0), 'a'}),
  };
  for (const string &s : pair_tests)
    for (const string &t : pair_tests)
      for (u64 B : {256ULL, 911382323ULL, Hash::M + 257ULL, ~0ULL})
        check_pair(s, t, B, cases);

  mt19937_64 rng(0x4841534832303236ULL);
  for (int tc = 0; tc < 200; ++tc) {
    int n = (int)(rng() % 45);
    string s(n, '\0');
    for (char &c : s) c = char(rng() % 256);
    u64 B = rng();
    check_string(s, B, cases,
                 B % Hash::M >= 256 && B % Hash::M < Hash::M - 1);
  }

  // Long periodic & all-byte stress
  string periodic;
  for (int i = 0; i < 60; ++i) periodic += "abacaba";
  check_string(periodic, 998244353ULL, cases, true);
  check_string(periodic, ~0ULL, cases, false);

  cout << "PASS Hashing exhaustive_cases=" << cases
       << " oracle=exact_uint128_mod_2p61m1_and_substr_eq\n";
}
