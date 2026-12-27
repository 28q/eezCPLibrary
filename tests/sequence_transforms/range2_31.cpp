#include "daily/algorithm/EndRemovalProductTrace.hpp"
#include "daily/algorithm/IntervalMajorityActivationTimes.hpp"
#include "daily/algorithm/SubarraySumMinusPeak.hpp"
#include "daily/algorithm/EveryWindowMinimumLabel.hpp"
#include "daily/algorithm/KnockoutWinnerRuleIndex.hpp"
#include "daily/algorithm/CommonRemainderLongestRange.hpp"
#include "daily/algorithm/RepeatedPrefixDuplicateMaximumSum.hpp"
#include <cassert>
#include <deque>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <set>
#include <string>
using namespace eez::daily;
using I = std::int64_t;
using V = std::vector<int>;
using P = std::pair<int, int>;
static int champions(const std::string &s) {
  int n = int(s.size()) + 1, i = 0;
  std::vector<std::vector<int>> groups(n);
  for (int j = 0; j < n; ++j) {
    groups[j] = {j};
  }
  while (groups.size() > 1) {
    std::vector<std::vector<int>> next;
    for (int j = 0; j < (int)groups.size(); j += 2) {
      std::set<int> z;
      for (int x : groups[j]) {
        for (int y : groups[j + 1]) {
          if (s[i] != '1') {
            z.insert(std::min(x, y));
          }
          if (s[i] != '0') {
            z.insert(std::max(x, y));
          }
        }
      }
      ++i;
      next.emplace_back(z.begin(), z.end());
    }
    groups.swap(next);
  }
  return int(groups[0].size());
}
int main() {
  std::mt19937 rng(324814);
  int checks = 0;
  for (int t = 0; t < 1100; ++t) {
    int n = rng() % 20, m = 1 + rng() % 40;
    V a(n);
    for (int &i : a) {
      i = int(rng() % 41) - 20;
    }
    std::deque<int> q(a.begin(), a.end());
    std::string s;
    V out;
    while (!q.empty()) {
      I v = 1 % m;
      for (int y : q) {
        v = v * y % m;
      }
      out.push_back(int((v + m) % m));
      if (rng() % 2) {
        s += 'L';
        q.pop_front();
      } else {
        s += 'R';
        q.pop_back();
      }
    }
    assert(end_removal_product_trace(a, s, m) == out);
    ++checks;
  }
  for (int t = 0; t < 900; ++t) {
    int n = 1 + rng() % 10;
    V events(rng() % 15);
    for (int &v : events) {
      v = rng() % n;
    }
    std::vector<P> ranges;
    V ans;
    for (int l = 0; l <= n; ++l) {
      for (int r = l; r <= n; ++r) {
        V active(n);
        int res = -1;
        for (int i = 0; i < (int)events.size(); ++i) {
          active[events[i]] = 1;
          if (std::accumulate(active.begin() + l, active.begin() + r, 0) * 2 > r - l) {
            res = i + 1;
            break;
          }
        }
        ranges.emplace_back(l, r);
        ans.push_back(res);
        ++checks;
      }
    }
    assert(interval_majority_activation_times(n, events, ranges) == ans);
  }
  for (int t = 0; t < 1100; ++t) {
    int n = rng() % 18;
    V a(n);
    for (int &v : a) {
      v = int(rng() % 21) - 10;
    }
    I best = 0;
    for (int l = 0; l < n; ++l) {
      I s = 0;
      int m = INT32_MIN;
      for (int r = l; r < n; ++r) {
        s += a[r];
        m = std::max(m, a[r]);
        best = std::max(best, s - m);
      }
    }
    auto p = subarray_sum_minus_peak(a);
    if (n) {
      assert(p && p->score == best && p->l >= 0 && p->l < p->r && p->r <= n);
      I z = std::accumulate(a.begin() + p->l, a.begin() + p->r, I(0));
      assert(z - *std::max_element(a.begin() + p->l, a.begin() + p->r) == best);
    } else {
      assert(!p);
    }
    ++checks;
  }
  for (int t = 0; t < 700; ++t) {
    int n = rng() % 13;
    V a(n);
    for (int &i : a) {
      i = int(rng() % 8) - 3;
    }
    std::set<int> vals(a.begin(), a.end());
    std::vector<std::optional<int>> exp;
    for (int k = 1; k <= n; ++k) {
      std::optional<int> best;
      for (int x : vals) {
        bool ok = true;
        for (int j = 0; j + k <= n; ++j) {
          if (std::find(a.begin() + j, a.begin() + j + k, x) == a.begin() + j + k) {
            ok = false;
          }
        }
        if (ok) {
          best = x;
          break;
        }
      }
      exp.push_back(best);
    }
    assert(every_window_minimum_label(a) == exp);
    ++checks;
  }
  for (int t = 0; t < 215; ++t) {
    int n = 1 << (rng() % 5);
    std::string s(n - 1, '?');
    auto next = [&]() { return std::string("01?")[rng() % 3]; };
    for (char &c : s) {
      c = next();
    }
    KnockoutWinnerRuleIndex idx(s);
    for (int k = 0; k < 15; ++k) {
      assert(idx.count() == champions(s));
      ++checks;
      if (n > 1) {
        int j = rng() % (n - 1);
        s[j] = next();
        idx.set(j, s[j]);
      }
    }
  }
  KnockoutWinnerRuleIndex idx("0110?11");
  std::vector<std::pair<int, char>> changes{{5, '1'}, {6, '?'}, {7, '?'},
                                            {1, '?'}, {5, '?'}, {1, '1'}};
  V sample;
  for (auto [i, c] : changes) {
    idx.set(i - 1, c);
    sample.push_back(idx.count());
  }
  assert((sample == V{1, 2, 3, 3, 5, 4}));
  for (int t = 0; t < 930; ++t) {
    int n = rng() % 14;
    V a(n);
    for (int &i : a) {
      i = int(rng() % 17) - 8;
    }
    auto p = common_remainder_longest_range(a);
    int lo = 0, len = 0;
    for (int l = 0; l < n; ++l) {
      for (int r = l + 1; r <= n; ++r) {
        bool ok = false;
        for (int m = 2; m <= 17; ++m) {
          bool all = true;
          for (int i = l + 1; i < r; ++i) {
            if ((a[i] - a[l]) % m) {
              all = false;
            }
          }
          if (all) {
            ok = true;
            break;
          }
        }
        if (ok && r - l > len) {
          len = r - l;
          lo = l;
        }
      }
    }
    assert(p.l == lo && p.r == lo + len && p.modulus >= 2);
    for (int i = p.l + 1; i < p.r; ++i) {
      assert((I(a[i]) - a[p.l]) % p.modulus == 0);
    }
    ++checks;
  }
  assert(common_remainder_longest_range({INT32_MIN, INT32_MAX}).modulus == 4294967295LL);
  for (int t = 0; t < 940; ++t) {
    int n = rng() % 16;
    V a(n);
    for (int &i : a) {
      i = rng() % 9;
    }
    V v = a;
    I expected = 0;
    for (int i = 0; i <= n; ++i) {
      I s = std::accumulate(v.begin(), v.end(), I(0));
      if (!s) {
        break;
      }
      expected += s;
      V w;
      for (int j = 0; j < n; ++j) {
        std::map<int, int> freq;
        for (int k = 0; k <= j; ++k) {
          ++freq[v[k]];
        }
        int largest = 0;
        for (auto [x, c] : freq) {
          if (c >= 2) {
            largest = std::max(largest, x);
          }
        }
        w.push_back(largest);
      }
      v.swap(w);
    }
    assert(repeated_prefix_duplicate_maximum_sum(a) == expected);
    ++checks;
  }
  std::cout << checks << " independent checks\n";
}
