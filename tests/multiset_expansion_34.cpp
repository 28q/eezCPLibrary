#include "daily/algorithm/PartnerMicLineReplay.hpp"
#include "daily/algorithm/GeneratedDurationContestScore.hpp"
#include "daily/algorithm/CashLimitedWholeShareTrading.hpp"
#include "daily/algorithm/BatchedFifoStackTranscript.hpp"
#include "daily/algorithm/HomogeneousDistrictBooths.hpp"
#include "daily/algorithm/UncountedBallotMajority.hpp"
#include "daily/algorithm/DyadicSheetAssemblySeams.hpp"
#include "daily/algorithm/WeightPricedBuyerLots.hpp"
#include "daily/algorithm/PairedRackLiftingThreshold.hpp"
#include "daily/algorithm/CallerStepCircleElimination.hpp"
#include "daily/algorithm/StationCapacityReportCheck.hpp"
#include "daily/algorithm/GracePeriodMachineReuse.hpp"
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
static mt19937 gen(412387);
static unsigned R(unsigned k) { return gen() % k; }
int main() {
    {

        for (int t = 0; t < 400; ++t) {
            unsigned n = 1 + R(8), mic = 0;
            vector<unsigned> v(2 * n), said;
            iota(v.begin(), v.end(), 0u);
            string s;
            for (unsigned k = R(90); k; --k) {
                size_t i = find(v.begin(), v.end(), mic) - v.begin();
                char c = "PFBCR"[R(5)];
                if ((!i && c == 'F') || (i + 1 == v.size() && c == 'B'))
                    c = 'P';
                s += c;
                if (c == 'P')
                    said.push_back(mic ^ 1);
                else if (c == 'F')
                    mic = v[i - 1];
                else if (c == 'B')
                    mic = v[i + 1];
                else {
                    auto old = mic;
                    mic = v[(i + 1) % v.size()];
                    v.erase(v.begin() + i);
                    if (c == 'R')
                        v.push_back(old);
                    else
                        v.insert(find(v.begin(), v.end(), old ^ 1) + 1, old);
                }
            }
            ck(partner_mic_line_replay(n, s) == make_pair(said, v));
        }
    }
    {

        for (int it = 0; it < 1100; ++it) {
            unsigned n = R(100), T = R(100), a = R(12), b = R(10), c = 1 + R(15), t = 1 + R(c),
                     mod = 1 + R(100), x = t;
            vector<unsigned> v;
            for (unsigned i = 0; i < n; ++i) {
                v.push_back(x);
                x = 1 + (a * x + b) % c;
            }
            sort(v.begin(), v.end());
            unsigned k = 0, e = 0, s = 0;
            for (auto y : v) {
                if (e + y > T)
                    break;
                ++k;
                e += y;
                s += e;
            }
            auto z = generated_duration_contest_score(n, T, a, b, c, t, mod);
            ck(z.first == k && z.second == s % mod);
        }
        ck(generated_duration_contest_score(UINT64_MAX, UINT64_MAX, 0, 0, 1, 1, 2).second == 0);
    }
    {

        for (int it = 0; it < 700; ++it) {
            unsigned cap = R(6), s = R(18);
            vector<W> p(R(8));
            for (auto &x : p)
                x = 1 + R(8);
            map<int, int> d{{0, int(s)}};
            for (auto x : p) {
                map<int, int> e;
                for (auto [h, c] : d)
                    for (int j = 0; j <= int(cap); ++j) {
                        int t = c + (h - j) * int(x);
                        if (t >= 0)
                            e[j] = max(e[j], t);
                    }
                d.swap(e);
            }
            ck(cash_limited_whole_share_trading(p, s, cap) == unsigned(d.at(0)));
        }
    }
    {

        for (int t = 0; t < 650; ++t) {
            vector<pair<bool, U>> q;
            unsigned stock = 0;
            bool ok = true;
            for (unsigned j = R(18); j; --j) {
                bool d = R(2);
                unsigned v = d ? R(6) : R(stock + 2);
                q.emplace_back(d, v);
                if (d)
                    stock += v;
                else if (v > stock)
                    ok = false;
                else
                    stock -= v;
            }
            auto z = batched_fifo_stack_transcript(q);
            ck(bool(z) == ok);
            if (!z)
                continue;
            vector<unsigned> in, out;
            deque<unsigned> ref;
            unsigned id = 0;
            vector<U> cnt(q.size());
            for (auto [i, a, k] : *z) {
                if (a != 1)
                    cnt[i] += k;
                while (k--) {
                    if (!a) {
                        in.push_back(id);
                        ref.push_back(id++);
                    } else if (a == 1) {
                        ck(!in.empty());
                        out.push_back(in.back());
                        in.pop_back();
                    } else {
                        ck(!out.empty() && out.back() == ref.front());
                        out.pop_back();
                        ref.pop_front();
                    }
                }
            }
            for (unsigned i = 0; i < q.size(); ++i)
                ck(cnt[i] == q[i].second);
        }
    }
    {

        for (int t = 0; t < 600; ++t) {
            unsigned n = 1 + R(5), b = R(12);
            vector<W> a(n);
            for (auto &x : a)
                x = R(12);
            auto z = homogeneous_district_booths(a, b);
            if (b < n) {
                ck(!z);
                continue;
            }
            unsigned best = 99;
            auto rec = [&](auto &&f, unsigned i, unsigned left, unsigned hi) -> void {
                if (i == n) {
                    if (!left)
                        best = min(best, hi);
                    return;
                }
                for (unsigned j = 1; j <= left; ++j)
                    f(f, i + 1, left - j, max(hi, (a[i] + j - 1) / j));
            };
            rec(rec, 0, b, 0);
            ck(z == best);
        }
    }
    {

        for (unsigned n = 0; n <= 10; ++n)
            for (unsigned a = 0; a <= n; ++a)
                for (unsigned b = 0; a + b <= n; ++b) {
                    unsigned cnt = 0, all = 1u << (n - a - b);
                    for (unsigned m = 0; m < all; ++m)
                        cnt += a + popcount(m) > n / 2;
                    for (unsigned p = 0; p <= 100; p += 10) {
                        auto z = uncounted_ballot_majority(n, a, b, p);
                        ck(z[0] == cnt && z[1] == all && z[2] == (100 * cnt > all * p));
                    }
                }
    }
    {

        for (int t = 0; t < 500; ++t) {
            unsigned n = R(5);
            vector<U> a(n);
            vector<long double> s(n);
            for (unsigned i = 0; i < n; ++i) {
                a[i] = R(6);
                s[i] = R(8);
            }
            long double best = 1e30L;
            auto rec = [&](auto &&f, int i, U made, long double cost) -> void {
                if (i < 0) {
                    if (made)
                        best = min(best, cost);
                    return;
                }
                for (U x = 0; x <= (made + a[i]) / 2; ++x)
                    f(f, i - 1, x, cost + s[i] * x);
            };
            rec(rec, int(n) - 1, 0, 0);
            auto z = dyadic_sheet_assembly_seams(a, s);
            ck(bool(z) == (best < 1e30L));
            if (z)
                ck(z->first == best);
        }
    }
    {

        for (int t = 0; t < 400; ++t) {
            unsigned n = R(8), m = R(5);
            vector<W> a(n);
            for (auto &v : a)
                v = R(9);
            vector<pair<W, W>> p(m);
            for (auto &[c, d] : p) {
                c = R(4);
                d = R(7);
            }
            U best = 0;
            vector<unsigned> use(m);
            auto f = [&](auto &&self, unsigned i, U s) -> void {
                if (i == n) {
                    best = max(s, best);
                    return;
                }
                self(self, i + 1, s);
                for (unsigned j = 0; j < m; ++j)
                    if (use[j] < p[j].first) {
                        ++use[j];
                        self(self, i + 1, s + U(a[i]) * p[j].second);
                        --use[j];
                    }
            };
            f(f, 0, 0);
            auto z = weight_priced_buyer_lots(a, p);
            ck(z.first == best);
            U s = 0;
            for (unsigned i = 0; i < n; ++i)
                if (z.second[i]) {
                    auto j = *z.second[i];
                    ck(++use.at(j) <= p.at(j).first);
                    s += U(a[i]) * p[j].second;
                }
            ck(s == best);
        }
    }
    {

        for (int t = 0; t < 400; ++t) {
            unsigned n = 1 + R(7), rows = 1 + R(4);
            vector<W> v;
            for (unsigned i = 1; i <= n; ++i) {
                v.push_back(i);
                v.push_back(i);
            }
            shuffle(v.begin(), v.end(), gen);
            vector<vector<W>> r(rows);
            for (auto x : v)
                r[R(rows)].push_back(x);
            unsigned best = n;
            for (unsigned mask = 0; mask < 1u << n; ++mask) {
                unsigned mx = 0;
                bool ok = true;
                for (auto &a : r) {
                    vector<W> b;
                    for (auto x : a)
                        if (mask >> (x - 1) & 1)
                            mx = max(mx, x);
                        else
                            b.push_back(x);
                    if (b.size() % 2)
                        ok = false;
                    for (size_t j = 1; j < b.size(); j += 2)
                        ok = ok && b[j] == b[j - 1];
                }
                if (ok)
                    best = min(best, mx);
            }
            ck(paired_rack_lifting_threshold(r) == best);
        }
    }
    {

        for (int it = 0; it < 700; ++it) {
            unsigned n = 1 + R(18), s = R(n);
            vector<U> a(n);
            for (auto &x : a)
                x = R(2) ? 1 + R(40) : UINT64_MAX - R(9);
            vector<size_t> v(n), z;
            iota(v.begin(), v.end(), size_t{});
            rotate(v.begin(), v.begin() + s, v.end());
            while (v.size() > 1) {
                auto k = (a[v[0]] - 1) % v.size();
                rotate(v.begin(), v.begin() + k, v.end());
                z.push_back(v.front());
                v.erase(v.begin());
            }
            z.push_back(v[0]);
            ck(caller_step_circle_elimination(a, s) == z);
        }
    }
    {

        for (int t = 0; t < 900; ++t) {
            unsigned cap = R(7);
            vector<array<U, 3>> r(R(9));
            for (auto &v : r)
                v = {R(5), R(5), R(3)};
            optional<size_t> ans;
            int load = 0;
            for (unsigned i = 0; i < r.size(); ++i) {
                auto [l, b, w] = r[i];
                load -= int(l);
                bool ok = load >= 0;
                load += int(b);
                if (!ok || load > int(cap) || (w && load != int(cap)) ||
                    (i + 1 == r.size() && (w || load))) {
                    ans = i;
                    break;
                }
            }
            ck(station_capacity_report_check(cap, r) == ans);
        }
    }
    {

        for (int t = 0; t < 400; ++t) {
            unsigned n = R(8), g = R(6);
            vector<pair<W, W>> v(n);
            for (auto &[a, d] : v) {
                a = R(11);
                d = 1 + R(6);
            }
            unsigned best = 0;
            auto f = [&](auto &&self, unsigned i, unsigned mask, unsigned h) -> void {
                if (i == n) {
                    best = max(best, h);
                    return;
                }
                self(self, i + 1, mask, h);
                for (unsigned j = 0; j < n; ++j)
                    if (!(mask >> j & 1)) {
                        auto e = v[j].first + v[j].second;
                        if (e <= v[i].first && v[i].first <= e + g)
                            self(self, i + 1, mask | (1u << j), h + 1);
                    }
            };
            f(f, 0, 0, 0);
            ck(grace_period_machine_reuse(v, g) == best);
        }
    }
    cout << checks << " independent checks passed\n";
}
