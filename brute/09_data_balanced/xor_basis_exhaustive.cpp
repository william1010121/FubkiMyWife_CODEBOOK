#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;

#include "../../codebook/3_Data_Structure/XOR_Basis.cpp"

[[noreturn]] static void fail(const string &message) {
  cerr << "xor_basis_exhaustive: " << message << '\n';
  exit(1);
}

#define CHECK(condition)                                                       \
  do {                                                                         \
    if (!(condition))                                                          \
      fail(string(__FILE__) + ":" + to_string(__LINE__) + ": " #condition); \
  } while (false)

using BasisState = array<ull, 64>;

static XorBasis xb;

static void clear_basis() { xb = XorBasis(); }

static BasisState state() {
  BasisState result{};
  copy(begin(xb.b), end(xb.b), result.begin());
  return result;
}

static bool represented(ull x) {
  for (int i = 63; i >= 0; --i)
    if ((x >> i & 1ULL) != 0) x ^= xb.b[i];
  return x == 0;
}

// A deliberately simple oracle for small-dimensional spans.  It stores every
// reachable XOR value, so it does not duplicate the implementation's Gaussian
// elimination logic.
struct SpanOracle {
  vector<ull> values{0};
  unordered_set<ull> present{0};

  bool contains(ull x) const {
    return present.find(x) != present.end();
  }

  void insert(ull x) {
    if (contains(x)) return;
    const size_t old_size = values.size();
    values.reserve(old_size * 2);
    present.reserve(old_size * 4);
    for (size_t i = 0; i < old_size; ++i) {
      ull y = values[i] ^ x;
      values.push_back(y);
      present.insert(y);
    }
  }
};

static void check_invariants(const SpanOracle &oracle) {
  int rank = 0;
  for (int i = 0; i < 64; ++i) {
    if (xb.b[i] == 0) continue;
    ++rank;
    CHECK((xb.b[i] >> i & 1ULL) != 0);
    if (i < 63) CHECK((xb.b[i] >> (i + 1)) == 0);
    CHECK(oracle.contains(xb.b[i]));
  }
  CHECK((size_t(1) << rank) == oracle.values.size());

  // Every oracle value must be representable by the template, and no value
  // outside that oracle span may be accepted.
  for (ull x : oracle.values) {
    CHECK(represented(x));
    CHECK(xb.can(x));
  }
}

static void run_sequence(const vector<ull> &sequence, bool audit_each_step = true) {
  clear_basis();
  SpanOracle oracle;
  check_invariants(oracle);
  for (ull x : sequence) {
    const BasisState before = state();
    const bool dependent = oracle.contains(x);
    const size_t old_size = oracle.values.size();
    xb.ins(x);
    oracle.insert(x);
    if (dependent) {
      // With default pos=0, p[i] < pos is never true for existing pivots, so
      // a dependent value is discarded and must not alter any pivot vector.
      CHECK(state() == before);
      CHECK(oracle.values.size() == old_size);
    } else {
      CHECK(oracle.values.size() == old_size * 2);
    }
    CHECK(xb.can(x) == represented(x));
    CHECK(xb.can(x));
    if (audit_each_step) check_invariants(oracle);
  }
  check_invariants(oracle);
}

static void enumerate_sequences(vector<ull> &sequence, int at, ull value_count) {
  if (at == (int)sequence.size()) {
    run_sequence(sequence);
    return;
  }
  for (ull x = 0; x < value_count; ++x) {
    sequence[at] = x;
    enumerate_sequences(sequence, at + 1, value_count);
  }
}

static void deterministic_edges() {
  run_sequence({0, 0, 0, numeric_limits<ull>::max(),
                numeric_limits<ull>::max(), 1, 1});

  // Exercise every bit, especially the sign-bit position when ull is passed
  // through expressions that would be dangerous for a signed integer.
  clear_basis();
  for (int i = 0; i < 64; ++i) {
    xb.ins(1ULL << i);
    CHECK(xb.b[i] == (1ULL << i));
    CHECK(xb.can(1ULL << i));
  }
  for (int i = 0; i < 64; ++i) CHECK(xb.b[i] == (1ULL << i));

  const BasisState full = state();
  const array<ull, 8> dependent = {
      0ULL, numeric_limits<ull>::max(), 1ULL << 63,
      (1ULL << 63) | 7ULL, 0x0123456789abcdefULL,
      0xfedcba9876543210ULL, 0xaaaaaaaaaaaaaaaaULL,
      0x5555555555555555ULL};
  for (ull x : dependent) {
    xb.ins(x);
    CHECK(state() == full);
    CHECK(xb.can(x));
  }

  // A descending sequence of pivots catches accidental low-to-high
  // elimination and verifies that lower bits are retained correctly.
  vector<ull> descending;
  for (int i = 63; i >= 0; --i)
    descending.push_back((1ULL << i) | (i == 0 ? 0ULL : (1ULL << (i - 1))));
  clear_basis();
  for (ull x : descending) xb.ins(x);
  for (int i = 0; i < 64; ++i) CHECK(xb.b[i] != 0);
  CHECK(xb.max_xor() == numeric_limits<ull>::max());
}

static void exhaustive_small_widths() {
  // All ordered insertion histories for these small domains.  This includes
  // zero, duplicates, dependent combinations, and every possible span.
  vector<ull> sequence(4);
  enumerate_sequences(sequence, 0, 8);
  sequence.resize(3);
  enumerate_sequences(sequence, 0, 16);
}

static void randomized_histories() {
  mt19937_64 rng(0x584f525f42415349ULL);
  for (int tc = 0; tc < 400; ++tc) {
    const int width = 1 + rng() % 18;
    const int shift = rng() % (65 - width);
    const ull mask = (1ULL << width) - 1;
    const int length = rng() % 13;
    vector<ull> sequence;
    sequence.reserve(length);
    for (int i = 0; i < length; ++i) {
      ull x = (rng() & mask) << shift;
      if (i % 7 == 0) x = 0;
      if (i % 11 == 0) x = mask << shift;
      sequence.push_back(x);
    }
    run_sequence(sequence, false);
  }
}

static void dense_full_rank() {
  mt19937_64 rng(0xB4515);
  for (int tc = 0; tc < 100; ++tc) {
    vector<ull> vectors;
    for (int i = 0; i < 64; ++i)
      vectors.push_back((1ULL << i) | (rng() & ((1ULL << i) - 1)));
    shuffle(vectors.begin(), vectors.end(), rng);
    clear_basis();
    for (int i = 0; i < 64; ++i) {
      xb.ins(vectors[i]);
      int rank = count_if(begin(xb.b), end(xb.b),
                          [](ull x) { return x != 0; });
      CHECK(rank == i + 1);
    }
    const BasisState full = state();
    for (int i = 0; i < 100; ++i) {
      ull x = rng();
      CHECK(represented(x));
      CHECK(xb.can(x));
      xb.ins(x);
      CHECK(state() == full);
    }
  }
}

static void parity_hyperplanes() {
  mt19937_64 rng(0xB458);
  for (int pivot = 0; pivot < 64; ++pivot) {
    // These 63 independent rows span exactly the even-parity subspace.
    vector<ull> rows;
    for (int i = 0; i < 64; ++i) if (i != pivot)
      rows.push_back((1ULL << i) | (1ULL << pivot));
    shuffle(rows.begin(), rows.end(), rng);
    clear_basis();
    for (ull x : rows) xb.ins(x);
    CHECK(count_if(begin(xb.b), end(xb.b),
                   [](ull x) { return x != 0; }) == 63);
    const BasisState before = state();
    for (int i = 0; i < 200; ++i) {
      ull x = rng();
      if (__builtin_parityll(x)) x ^= 1ULL << pivot;
      CHECK(represented(x));
      CHECK(xb.can(x));
      CHECK(!represented(x ^ (1ULL << pivot)));
      CHECK(!xb.can(x ^ (1ULL << pivot)));
      xb.ins(x);
      CHECK(state() == before);
    }
    xb.ins(1ULL << pivot); // Odd parity adds exactly the missing dimension.
    CHECK(count_if(begin(xb.b), end(xb.b),
                   [](ull x) { return x != 0; }) == 64);
    const BasisState full = state();
    for (int i = 0; i < 200; ++i) {
      ull x = rng();
      CHECK(represented(x));
      CHECK(xb.can(x));
      xb.ins(x);
      CHECK(state() == full);
    }
  }
}

static void prefix_range_tests() {
  mt19937_64 rng(0x505245464958ULL);

  // 1. Exact subset-XOR oracle on 300 random arrays (length 1..25, widths 4..10).
  for (int tc = 0; tc < 300; ++tc) {
    const int n = 1 + int(rng() % 25);
    const int width = 4 + int(rng() % 7); // 4..10 bits
    const ull mask = (1ULL << width) - 1;
    vector<ull> a(n);
    for (int i = 0; i < n; ++i) {
      if (i > 0 && rng() % 6 == 0) a[i] = a[rng() % i];
      else if (rng() % 9 == 0) a[i] = 0;
      else a[i] = rng() & mask;
    }

    vector<XorBasis> pre(n + 1);
    for (int i = 0; i < n; ++i) {
      pre[i + 1] = pre[i];
      pre[i + 1].ins(a[i], i);
    }

    for (int l = 0; l < n; ++l) {
      CHECK(pre[l].max_xor(l) == 0ULL);
      CHECK(pre[l].can(0ULL, l));
      CHECK(!pre[l].can(1ULL, l));

      SpanOracle oracle;
      for (int r = l; r < n; ++r) {
        oracle.insert(a[r]);
        ull expected_max = 0;
        for (ull v : oracle.values) expected_max = max(expected_max, v);
        CHECK(pre[r + 1].max_xor(l) == expected_max);

        if (width <= 6) {
          for (ull x = 0; x <= mask; ++x)
            CHECK(pre[r + 1].can(x, l) == oracle.contains(x));
        } else {
          for (ull v : oracle.values)
            CHECK(pre[r + 1].can(v, l));
          for (int q = 0; q < 24; ++q) {
            ull x = rng() & mask;
            CHECK(pre[r + 1].can(x, l) == oracle.contains(x));
            ull y = oracle.values[rng() % oracle.values.size()] ^ (1ULL << (rng() % width));
            CHECK(pre[r + 1].can(y, l) == oracle.contains(y));
          }
        }
        CHECK(!pre[r + 1].can(1ULL << 63, l));
      }
    }
  }

  // 2. 100 random 64-bit arrays (with duplicates and 0s) vs fresh XorBasis on a[l..r].
  for (int tc = 0; tc < 100; ++tc) {
    const int n = 1 + int(rng() % 25);
    vector<ull> a(n);
    for (int i = 0; i < n; ++i) {
      int kind = int(rng() % 10);
      if (kind == 0) a[i] = 0;
      else if (kind == 1 && i > 0) a[i] = a[rng() % i];
      else if (kind == 2) a[i] = (1ULL << (rng() % 64));
      else a[i] = rng();
    }

    vector<XorBasis> pre(n + 1);
    for (int i = 0; i < n; ++i) {
      pre[i + 1] = pre[i];
      pre[i + 1].ins(a[i], i);
    }

    for (int l = 0; l < n; ++l) {
      XorBasis fresh;
      for (int r = l; r < n; ++r) {
        fresh.ins(a[r]);
        const ull got_max = pre[r + 1].max_xor(l);
        const ull want_max = fresh.max_xor();
        CHECK(got_max == want_max);
        CHECK(pre[r + 1].can(0ULL, l));
        CHECK(pre[r + 1].can(got_max, l));
        CHECK(pre[r + 1].can(a[l], l));
        CHECK(pre[r + 1].can(a[r], l));
        CHECK(pre[r + 1].can(a[l] ^ a[r], l));

        for (int q = 0; q < 16; ++q) {
          ull x = rng();
          CHECK(pre[r + 1].can(x, l) == fresh.can(x));
          ull y = a[l + rng() % (r - l + 1)] ^ (1ULL << (rng() % 64));
          CHECK(pre[r + 1].can(y, l) == fresh.can(y));
        }
      }
    }
  }
}

int main() {
  parity_hyperplanes();
  dense_full_rank();
  deterministic_edges();
  exhaustive_small_widths();
  randomized_histories();
  prefix_range_tests();
  cout << "PASS XOR_Basis: exhaustive + 64-bit + prefix range [l,r]\n";
  return 0;
}
