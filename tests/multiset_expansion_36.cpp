#include "daily/algorithm/DoubleIntervalConsensusSplit.hpp"
#include "daily/algorithm/DistinctApprovalBallotEligibility.hpp"
#include "daily/algorithm/MissingMarkedUpPriceRank.hpp"
#include "daily/algorithm/LossyTwoAccountMaxFloor.hpp"
#include "daily/algorithm/MinimumColorContactRing.hpp"
#include "daily/algorithm/ExpeditedCyclicServiceQueue.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <list>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <random>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
using W = uint32_t;
static U checks;
static void ck(bool x) {
    ++checks;
    assert(x);
}
static mt19937 gen(412389);
static unsigned R(unsigned k) { return gen() % k; }
int main() {
    {

        for (int it = 0; it < 560; ++it) {
            unsigned n = 2 + R(8);
            vector<pair<int32_t, int32_t>> a(n);
            for (auto &[l, r] : a) {
                l = int(R(12)) - 6;
                r = l + R(8);
            }
            int best = 0;
            for (unsigned mask = 1; mask + 1 < (1u << n); ++mask) {
                int count = 0;
                for (int v = -6; v <= 12; ++v)
                    for (unsigned b = 0; b < 2; ++b) {
                        bool ok = true;
                        for (unsigned i = 0; i < n; ++i)
                            if ((mask >> i & 1) == b)
                                ok &= a[i].first <= v && v <= a[i].second;
                        count += ok;
                    }
                best = max(best, count);
            }
            ck(double_interval_consensus_split(a) == best);
        }
        ck(double_interval_consensus_split({{INT32_MIN, INT32_MAX}, {INT32_MIN, INT32_MAX}}) ==
           (1LL << 33));
    }
    {

        for (int it = 0; it < 500; ++it) {
            unsigned n = 1 + R(6), v = R(n + 1), p = R(n + 1), m = R(4);
            vector<W> a(n);
            for (auto &x : a)
                x = R(7);
            vector<bool> ok(n);
            auto scores = a;
            auto go = [&](auto &&self, unsigned j) -> void {
                if (j == m) {
                    for (unsigned i = 0; i < n; ++i)
                        ok[i] = ok[i] || unsigned(count_if(scores.begin(), scores.end(),
                                                           [&](auto x) { return x > scores[i]; })) < p;
                    return;
                }
                for (unsigned mask = 0; mask < (1u << n); ++mask)
                    if (unsigned(popcount(mask)) == v) {
                        for (unsigned i = 0; i < n; ++i)
                            scores[i] += mask >> i & 1;
                        self(self, j + 1);
                        for (unsigned i = 0; i < n; ++i)
                            scores[i] -= mask >> i & 1;
                    }
            };
            go(go, 0);
            ck(distinct_approval_ballot_eligibility(a, m, v, p) == ok);
        }
    }
    {

        for (unsigned d = 1; d <= 17; ++d)
            for (unsigned t = 1; t <= 14; ++t) {
                set<unsigned> have;
                for (unsigned i = 1; i <= 1400; ++i)
                    have.insert(i * (d + t) / d);
                unsigned k = 0;
                for (unsigned x = 1; k < 55; ++x)
                    if (!have.count(x))
                        ck(missing_marked_up_price_rank(d, t, ++k) == x);
            }
        bool ov = false;
        try {
            (void)missing_marked_up_price_rank(1, 1, UINT64_MAX);
        } catch (overflow_error const &) {
            ov = true;
        }
        ck(ov);
    }
    {

        for (int it = 0; it < 400; ++it) {
            unsigned n = 1 + R(4), a = 1 + R(3), b = a + R(3);
            vector<W> x(n);
            for (auto &v : x)
                v = R(6);
            set<vector<W>> seen{x};
            vector<vector<W>> q{x};
            unsigned best = 0;
            for (size_t k = 0; k < q.size(); ++k) {
                auto s = q[k];
                best = max(best, *min_element(s.begin(), s.end()));
                for (unsigned i = 0; i < n; ++i)
                    for (unsigned j = 0; j < n; ++j)
                        if (i != j && s[i] >= b) {
                            s[i] -= b;
                            s[j] += a;
                            if (seen.insert(s).second)
                                q.push_back(s);
                            s[i] += b;
                            s[j] -= a;
                        }
            }
            ck(lossy_two_account_max_floor(x, a, b) == best);
        }
    }
    {

        auto contacts = [](const vector<int> &s) {
            set<pair<int, int>> e;
            for (size_t i = 0; i < s.size(); ++i) {
                auto u = s[i], v = s[(i + 1) % s.size()];
                if (u != v)
                    e.insert(minmax(u, v));
            }
            return e.size();
        };
        for (int it = 0; it < 500; ++it) {
            vector<int> a(R(9));
            for (auto &v : a)
                v = R(6);
            sort(a.begin(), a.end());
            auto sorted = a;
            size_t best = 999;
            do {
                best = min(best, contacts(a));
            } while (next_permutation(a.begin(), a.end()));
            auto z = minimum_color_contact_ring(a);
            ck(z.first == best && contacts(z.second) == best);
            sort(z.second.begin(), z.second.end());
            ck(z.second == sorted);
        }
    }
    {

        for (int t = 0; t < 800; ++t) {
            unsigned n = 1 + R(38);
            vector<U> q(R(36)), line(n), out;
            iota(line.begin(), line.end(), 1);
            for (auto &x : q) {
                if (R(3)) {
                    x = 0;
                    out.push_back(line[0]);
                    line.push_back(line[0]);
                    line.erase(line.begin());
                } else {
                    x = 1 + R(n);
                    line.erase(find(line.begin(), line.end(), x));
                    line.insert(line.begin(), x);
                }
            }
            ck(expedited_cyclic_service_queue(n, q) == out);
        }
        ck(expedited_cyclic_service_queue(UINT64_MAX, vector<U>{UINT64_MAX, 0, 0}) ==
           vector<U>({UINT64_MAX, 1}));
    }
    cout << checks << " independent checks passed\n";
}
