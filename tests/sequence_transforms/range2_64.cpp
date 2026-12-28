#include "daily/algorithm/AlternatingAlphabetWordProfile.hpp"
#include <cassert>
#include <numeric>
#include <random>
#include <set>
#include <map>
#include <iostream>
#include <functional>
using namespace eez::daily;
using V = std::vector<int>;
using U = std::vector<std::uint32_t>;
using I = std::int64_t;
#include "daily/algorithm/LakeDrainCompletion.hpp"
#include "daily/algorithm/RainDryLakeAssignment.hpp"
int main() {
  constexpr int M = 1000000007;
  int checks = 0, compat = 0, samples = 0;
  for (int d = 0; d <= 6; ++d) {
    for (int n = 0; n <= 8; ++n) {
      V v(d);
      int count = 0;
      std::function<void(V &)> rec = [&](V &seq) {
        if (int(seq.size()) == n) {
          ++count;
          if (n) {
            ++v[seq.back()];
          }
          return;
        }
        for (int x = 0; x < d; ++x) {
          if (!seq.empty() && x == seq.back()) {
            continue;
          }
          if (seq.size() >= 2 && ((seq[seq.size() - 2] < seq.back()) == (seq.back() < x))) {
            continue;
          }
          seq.push_back(x);
          rec(seq);
          seq.pop_back();
        }
      };
      V seq;
      rec(seq);
      auto p = alternating_alphabet_word_profile(n, d);
      assert(p.total == count && p.ending == v);
      ++checks;
    }
  }
  for (int d = 3; d <= 15; ++d) {
    V up(d, 1), down(d, 1);
    for (int n = 2; n <= 2800; ++n) {
      V a(d), b(d);
      for (int j = 0; j < d; ++j) {
        for (int k = 0; k < d; ++k) {
          if (k < j) {
            a[j] = (a[j] + down[k]) % M;
          }
          if (k > j) {
            b[j] = (b[j] + up[k]) % M;
          }
        }
      }
      up.swap(a);
      down.swap(b);
      if (n < 25 || n % 83 == 0) {
        auto p = alternating_alphabet_word_profile(n, d);
        int total = 0;
        for (int j = 0; j < d; ++j) {
          int expected = (up[j] + down[j]) % M;
          assert(p.ending[j] == expected);
          total = (total + expected) % M;
        }
        assert(p.total == total);
        ++checks;
      }
    }
  }
  for (int n = 0; n <= 7; ++n) {
    int count = 1;
    for (int i = 0; i < n; ++i) {
      count *= 4;
    }
    for (int s = 0; s < count; ++s) {
      V old(n), calendar(n), initial(3), final(3);
      int bits = s;
      for (int i = 0; i < n; ++i) {
        old[i] = bits % 4;
        bits /= 4;
        calendar[i] = old[i] - 1;
        if (old[i]) {
          final[old[i] - 1] = 1;
        }
      }
      auto spec = rain_dry_lake_assignment(old),
           gen = lake_drain_completion(initial, final, calendar);
      assert(bool(spec) == bool(gen));
      if (gen) {
        auto state = initial;
        for (int i = 0; i < n; ++i) {
          if (calendar[i] >= 0) {
            assert(!state[calendar[i]]);
            state[calendar[i]] = 1;
          } else if ((*gen)[i] >= 0) {
            state[(*gen)[i]] = 0;
          }
        }
        assert(state == final);
      }
      ++compat;
    }
  }
  auto sample = [&](bool b) {
    assert(b);
    ++samples;
  };
  sample(alternating_alphabet_word_profile(3, 2).total == 2);
  sample(alternating_alphabet_word_profile(3, 3).total == 10);
  assert(alternating_alphabet_word_profile(std::numeric_limits<std::uint64_t>::max(), 2).total ==
         2);
  ++checks;
  std::cout << checks << " independent checks, " << compat << " compatibility cases, " << samples
            << " official cases\n";
}
