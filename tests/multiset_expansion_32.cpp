#include "daily/algorithm/FavoriteLabelHandAllocation.hpp"
#include "daily/algorithm/FixedWithdrawalShareThreshold.hpp"
#include "daily/algorithm/CheapestTaggedStockDispatch.hpp"
#include "daily/algorithm/DonationCapRanking.hpp"
#include "daily/algorithm/IndependentSecondBidMean.hpp"
#include "daily/algorithm/FixedFeeDeadlineRecruitment.hpp"
#include "daily/algorithm/RandomOrderCapacityPrefix.hpp"
#include "daily/algorithm/IndependentSetupPaybackDay.hpp"
#include "daily/algorithm/PriorityFallbackRoundDraft.hpp"
#include "daily/algorithm/BottleneckNoOverflowFill.hpp"
#include "daily/algorithm/PerPeriodPriceMenuInventory.hpp"
#include "daily/algorithm/RotatingDoublesStreaks.hpp"
#include <cassert>
#include <cmath>
#include <iostream>
#include <random>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
using W = uint32_t;
static U checks;
static void ck(bool t) {
    ++checks;
    assert(t);
}
static mt19937 gen(437213);
static unsigned R(unsigned b) { return gen() % b; }
int main() {
    for (unsigned tt = 0; tt < 350; ++tt) {
        unsigned n = 1 + R(4), k = R(1 + 8 / n);
        vector<W> w(n * k), f(n), h(k + 1);
        for (auto &v : w)
            v = R(4);
        for (auto &v : f)
            v = R(4);
        for (unsigned j = 1; j <= k; ++j)
            h[j] = h[j - 1] + R(6);
        sort(w.begin(), w.end());
        U best = 0;
        do {
            U t = 0;
            for (unsigned l = 0; l < n; ++l) {
                unsigned a = 0;
                for (unsigned j = 0; j < k; ++j)
                    a += w[l * k + j] == f[l];
                t += h[a];
            }
            best = max(best, t);
        } while (next_permutation(w.begin(), w.end()));
        ck(favorite_label_hand_allocation(w, f, h) == best);
    }
    for (unsigned n = 0; n <= 49; ++n)
        for (unsigned d = 2; d <= 10; ++d) {
            vector<unsigned> score(n + 1);
            for (unsigned k = 1; k <= n; ++k) {
                unsigned s = n;
                while (s) {
                    auto a = min(s, k);
                    score[k] += a;
                    s -= a;
                    s -= s / d;
                }
            }
            for (unsigned g = 0; g <= n + 1; ++g) {
                auto it = find_if(score.begin(), score.end(), [&](auto x) { return x >= g; });
                auto z = fixed_withdrawal_share_threshold(n, g, d);
                ck(it == score.end() ? !z : z == size_t(it - score.begin()));
            }
        }
    for (unsigned it = 0; it < 600; ++it) {
        unsigned n = R(13);
        vector<TaggedSaleItem> items(n);
        for (auto &x : items) {
            x.price = R(6);
            for (unsigned k = R(5); k; --k)
                x.tags.push_back(R(6));
        }
        vector<W> w(R(20));
        for (auto &k : w)
            k = R(7);
        auto z = cheapest_tagged_stock_dispatch(items, w);
        vector<bool> sold(n);
        for (unsigned i = 0; i < w.size(); ++i) {
            optional<size_t> best;
            for (unsigned j = 0; j < n; ++j)
                if (!sold[j] &&
                    find(items[j].tags.begin(), items[j].tags.end(), w[i]) != items[j].tags.end() &&
                    (!best || items[j].price < items[*best].price))
                    best = j;
            ck(z[i] == best);
            if (best)
                sold[*best] = true;
        }
    }
    for (unsigned it = 0; it < 650; ++it) {
        unsigned n = R(6), s = R(9);
        vector<pair<U, U>> p(n);
        for (auto &[x, y] : p) {
            x = R(10);
            y = x + R(7);
        }
        vector<unsigned> a(n);
        size_t best = n + 1;
        auto visit = [&](auto &&self, unsigned i, unsigned left) -> void {
            if (i == n) {
                size_t rank = 1;
                for (unsigned j = 0; j < n; ++j)
                    rank += p[j].first + a[j] > left && p[j].first + a[j] <= p[j].second;
                best = min(best, rank);
                return;
            }
            for (unsigned t = 0; t <= left; ++t) {
                a[i] = t;
                self(self, i + 1, left - t);
            }
        };
        visit(visit, 0, s);
        auto z = donation_cap_ranking(s, p);
        ck(z.rank == best);
        U own = s;
        for (auto [i, v] : z.transfers) {
            ck(i < n && own >= v);
            p[i].first += v;
            own -= v;
        }
        size_t rank = 1;
        for (auto [x, y] : p)
            rank += x <= y && x > own;
        ck(rank == best);
    }
    for (unsigned it = 0; it < 550; ++it) {
        unsigned n = 2 + R(4);
        vector<pair<W, W>> p(n);
        for (auto &[x, y] : p) {
            x = R(5);
            y = x + R(4);
        }
        vector<W> v(n);
        U sum = 0, count = 0;
        auto go = [&](auto &&self, unsigned i) -> void {
            if (i < n) {
                for (auto x = p[i].first; x <= p[i].second; ++x) {
                    v[i] = x;
                    self(self, i + 1);
                }
                return;
            }
            auto a = v;
            sort(a.begin(), a.end());
            sum += a[n - 2];
            ++count;
        };
        go(go, 0);
        ck(fabs(independent_second_bid_mean(p) - static_cast<long double>(sum) / count) < 1e-12L);
    }
    for (unsigned it = 0; it < 550; ++it) {
        unsigned n = R(7), m = R(5), b = R(11);
        vector<W> a(n);
        for (auto &v : a)
            v = R(6);
        vector<pair<W, W>> w(m);
        for (auto &[x, y] : w) {
            x = R(6);
            y = R(7);
        }
        vector<unsigned> load(m);
        unsigned best = n + 1;
        auto run = [&](auto &&self, unsigned i, unsigned fee) -> void {
            if (i == n) {
                best = min(best, load.empty() ? 0u : *max_element(load.begin(), load.end()));
                return;
            }
            for (unsigned j = 0; j < m; ++j)
                if (a[i] <= w[j].first) {
                    auto cost = fee + (load[j] ? 0 : w[j].second);
                    if (cost > b)
                        continue;
                    ++load[j];
                    self(self, i + 1, cost);
                    --load[j];
                }
        };
        run(run, 0, 0);
        auto z = fixed_fee_deadline_recruitment(a, w, b);
        ck(bool(z) == (best <= n));
        if (z) {
            ck(z->days == best && z->assigned.size() == n);
            unsigned cost = 0;
            for (unsigned j = 0; j < n; ++j) {
                auto t = z->assigned[j];
                ck(t < m && a[j] <= w[t].first);
                if (!load[t]++)
                    cost += w[t].second;
            }
            ck(cost <= b && cost == z->fee &&
               (load.empty() ? 0u : *max_element(load.begin(), load.end())) == best);
        }
    }
    for (unsigned it = 0; it < 180; ++it) {
        unsigned n = R(8), cap = R(12);
        vector<W> w(n);
        for (auto &x : w)
            x = R(6);
        vector<unsigned> v(n), freq(n + 1);
        iota(v.begin(), v.end(), 0u);
        unsigned perm = 0;
        do {
            unsigned sum = 0;
            freq[0]++;
            for (unsigned k = 0; k < n; ++k) {
                sum += w[v[k]];
                if (sum > cap)
                    break;
                freq[k + 1]++;
            }
            ++perm;
        } while (next_permutation(v.begin(), v.end()));
        auto z = random_order_capacity_prefix(w, cap);
        long double avg = 0;
        for (unsigned k = 0; k <= n; ++k) {
            auto x = static_cast<long double>(freq[k]) / perm;
            ck(fabs(z.tail[k] - x) < 1e-12L);
            if (k)
                avg += x;
        }
        ck(fabs(z.mean - avg) < 1e-10L);
    }
    for (unsigned it = 0; it < 550; ++it) {
        unsigned n = R(9), goal = R(25);
        vector<pair<W, W>> p(n);
        for (auto &[x, y] : p) {
            x = R(7);
            y = R(15);
        }
        optional<unsigned> best;
        for (unsigned d = 0; d <= 40 && !best; ++d)
            for (unsigned mask = 0; mask < (1u << n); ++mask) {
                int s = 0;
                for (unsigned i = 0; i < n; ++i)
                    if (mask >> i & 1)
                        s += int(d * p[i].first) - int(p[i].second);
                if (s >= int(goal)) {
                    best = d;
                    break;
                }
            }
        auto z = independent_setup_payback_day(p, goal);
        ck(bool(z) == bool(best));
        if (z) {
            ck(z->day == *best);
            int s = 0;
            for (auto j : z->lines)
                s += int(z->day * p.at(j).first) - int(p[j].second);
            ck(s >= int(goal));
        }
    }
    {
        vector<pair<W, W>> p{{4294967295u, 4294967295u}};
        auto z = independent_setup_payback_day(p, 1000000000000000000ULL);
        ck(z && z->day == (1000000000000000000ULL + 4294967294ULL) / 4294967295ULL + 1);
    }
    for (unsigned it = 0; it < 750; ++it) {
        unsigned n = 1 + R(5), k = R(4), m = n * k + R(5);
        vector<vector<size_t>> p(n), e(n);
        for (auto &v : p)
            for (unsigned j = m ? R(9) : 0; j; --j)
                v.push_back(R(m));
        set<size_t> free;
        for (unsigned j = 0; j < m; ++j)
            free.insert(j);
        for (unsigned l = 0; l < k; ++l)
            for (unsigned i = 0; i < n; ++i) {
                auto j = *free.begin();
                for (auto t : p[i])
                    if (free.count(t)) {
                        j = t;
                        break;
                    }
                free.erase(j);
                e[i].push_back(j);
            }
        ck(priority_fallback_round_draft(m, p, k) == e);
    }
    for (unsigned it = 0; it < 500; ++it) {
        unsigned n = R(8);
        vector<W> a(n), c(n), p(n);
        for (auto &v : a)
            v = R(8);
        for (auto &v : c)
            v = 1 + R(7);
        iota(p.begin(), p.end(), 0u);
        long double best = -1;
        do {
            long double m = 1;
            for (unsigned j = 0; j < n; ++j) {
                if (a[j] > c[p[j]]) {
                    m = -1;
                    break;
                }
                m = min(m, static_cast<long double>(a[j]) / c[p[j]]);
            }
            best = max(best, m);
        } while (next_permutation(p.begin(), p.end()));
        auto z = bottleneck_no_overflow_fill(a, c);
        ck(bool(z) == (best >= 0));
        if (z) {
            ck(fabs(static_cast<long double>(z->numerator) / z->denominator - best) < 1e-15L);
            set<size_t> used;
            long double m = 1;
            for (unsigned j = 0; j < n; ++j) {
                auto t = z->assignment.at(j);
                ck(used.insert(t).second && a[j] <= c.at(t));
                m = min(m, static_cast<long double>(a[j]) / c[t]);
            }
            ck(fabs(m - best) < 1e-15L);
        }
    }
    for (unsigned it = 0; it < 500; ++it) {
        unsigned w = R(6), s = R(9);
        vector<vector<pair<W, W>>> m(w);
        for (auto &v : m) {
            set<W> ps;
            while (ps.empty() || ps.size() < 3) {
                ps.insert(R(9));
                if (R(3) == 0)
                    break;
            }
            for (auto t : ps)
                v.emplace_back(t, R(6));
            shuffle(v.begin(), v.end(), gen);
        }
        U best = 0;
        vector<W> seq, bseq;
        bool have = false;
        auto run = [&](auto &&self, unsigned i, unsigned left, U revenue) -> void {
            if (i == w) {
                if (!have || revenue > best || (revenue == best && seq < bseq)) {
                    have = true;
                    best = revenue;
                    bseq = seq;
                }
                return;
            }
            for (auto [p, d] : m[i]) {
                auto x = min(d, left);
                seq.push_back(p);
                self(self, i + 1, left - x, revenue + U(x) * p);
                seq.pop_back();
            }
        };
        run(run, 0, s, 0);
        auto z = per_period_price_menu_inventory(s, m);
        ck(z.revenue == best);
        vector<W> price;
        for (unsigned i = 0; i < w; ++i)
            price.push_back(m[i].at(z.choice.at(i)).first);
        ck(price == bseq);
    }
    for (unsigned it = 0; it < 1500; ++it) {
        unsigned n = 5 + R(6);
        vector<unsigned> s(R(40));
        for (auto &x : s)
            x = R(2);
        array<array<size_t, 2>, 2> line{array<size_t, 2>{0, 2}, array<size_t, 2>{1, 3}};
        vector<size_t> arr(n);
        iota(arr.begin(), arr.end(), size_t{});
        vector<size_t> wait(n - 4);
        iota(wait.begin(), wait.end(), size_t{4});
        vector<pair<size_t, size_t>> played;
        for (size_t j = 0; j < s.size(); ++j) {
            auto t = s[j];
            auto a = line[t][0], b = line[t][1];
            if (arr[a] > arr[b])
                swap(a, b);
            played.emplace_back(a, b);
            swap(line[t][0], line[t][1]);
            auto &enemy = line[1 - t];
            wait.push_back(enemy[1]);
            enemy[1] = enemy[0];
            enemy[0] = wait[0];
            arr[wait[0]] = n + j;
            wait.erase(wait.begin());
        }
        size_t best = 0;
        vector<pair<size_t, size_t>> teams;
        for (size_t l = 0; l < s.size();) {
            auto r = l + 1;
            while (r < s.size() && s[l] == s[r])
                ++r;
            if (r - l > best) {
                teams.clear();
                best = r - l;
            }
            if (r - l == best)
                teams.push_back(played[l]);
            l = r;
        }
        auto z = rotating_doubles_streaks(n, s);
        ck(z.streak == best && z.teams == teams);
    }
    cout << checks << " independent multiset comparisons passed\n";
}
