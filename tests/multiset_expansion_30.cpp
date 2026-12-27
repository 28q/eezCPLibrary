#include "daily/algorithm/AdjacentGearRatioSpread.hpp"
#include "daily/algorithm/ThreeVendorCompatibilityPackage.hpp"
#include "daily/algorithm/ReciprocalExchangePartners.hpp"
#include "daily/algorithm/RepeatedEightCoinVend.hpp"
#include "daily/algorithm/TwoKindConsistentBallots.hpp"
#include "daily/algorithm/RedundantSubjectStaffing.hpp"
#include "daily/algorithm/TwoLabLotAllocation.hpp"
#include "daily/algorithm/KnockoutWalkoverRounds.hpp"
#include "daily/algorithm/AtLeastPackagePriceTable.hpp"
#include "daily/algorithm/DelayedSupplyBatchCommitments.hpp"
#include "daily/algorithm/SpareChopstickTripleCost.hpp"
#include "daily/algorithm/AlternatingColorFloorTower.hpp"
#include <bit>
#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
static U checks;
static void ck(bool x) {
    ++checks;
    assert(x);
}
static mt19937 gen(534291);
static unsigned rnd(unsigned m) { return gen() % m; }
int main() {
    for (unsigned it = 0; it < 300; ++it) {
        vector<unsigned> a(rnd(6)), b(rnd(6));
        for (auto &x : a)
            x = 1 + rnd(30);
        for (auto &x : b)
            x = 1 + rnd(30);
        set<long double> values;
        for (auto x : a)
            for (auto y : b)
                values.insert((long double)y / x);
        auto z = adjacent_gear_ratio_spread(a, b);
        ck(bool(z) == (values.size() >= 2));
        if (z) {
            long double best = 0;
            for (auto x : values)
                for (auto y : values)
                    if (x < y &&
                        none_of(values.begin(), values.end(), [&](auto w) { return x < w && w < y; }))
                        best = max(best, y / x);
            ck(abs((long double)z->first / z->second - best) < 1e-13L && gcd(z->first, z->second) == 1);
        }
    }
    for (unsigned it = 0; it < 200; ++it) {
        array<vector<uint32_t>, 3> p;
        array<vector<vector<uint8_t>>, 3> ok;
        array<unsigned, 3> n{rnd(4), rnd(4), rnd(4)};
        unsigned tot = 0;
        for (unsigned t = 0; t < 3; ++t) {
            p[t].resize(n[t]);
            ok[t].resize(n[t], vector<uint8_t>(n[(t + 1) % 3]));
            for (auto &v : p[t])
                v = rnd(15);
            for (auto &r : ok[t])
                for (auto &x : r)
                    x = rnd(2);
            tot += n[t];
        }
        optional<pair<U, array<size_t, 3>>> best;
        for (unsigned mask = 0; mask < (1u << tot); ++mask)
            if (popcount(mask) == 3) {
                array<size_t, 3> sel{};
                unsigned offset = 0;
                bool works = true;
                for (unsigned t = 0; t < 3; ++t) {
                    unsigned c = 0;
                    for (unsigned i = 0; i < n[t]; ++i)
                        if (mask >> (offset + i) & 1) {
                            sel[t] = i;
                            ++c;
                        }
                    works &= c == 1;
                    offset += n[t];
                }
                if (!works)
                    continue;
                U v = 0;
                for (unsigned t = 0; t < 3; ++t) {
                    works &= ok[t][sel[t]][sel[(t + 1) % 3]];
                    v += p[t][sel[t]];
                }
                if (works && (!best || pair{v, sel} < *best))
                    best = pair{v, sel};
            }
        auto z = three_vendor_compatibility_package(p, ok);
        ck(bool(z) == bool(best));
        if (z)
            ck(z->companies == best->second && z->price == best->first);
    }
    for (unsigned it = 0; it < 400; ++it) {
        unsigned n = rnd(10);
        vector<pair<uint32_t, uint32_t>> a(n);
        for (auto &[x, y] : a) {
            x = rnd(4);
            y = rnd(4);
        }
        auto rec = [&](auto &&self, unsigned m) -> bool {
            if (!m)
                return true;
            auto i = countr_zero(m);
            for (unsigned j = i + 1; j < n; ++j)
                if ((m >> j & 1) && a[i].first == a[j].second && a[i].second == a[j].first &&
                    self(self, m ^ (1u << i) ^ (1u << j)))
                    return true;
            return false;
        };
        auto z = reciprocal_exchange_partners(a);
        ck(bool(z) == rec(rec, (1u << n) - 1));
        if (z)
            for (unsigned i = 0; i < n; ++i) {
                auto j = (*z)[i];
                ck(i != j && (*z)[j] == i && a[i].first == a[j].second && a[i].second == a[j].first);
            }
    }
    using State = array<unsigned, 3>;
    for (unsigned it = 0; it < 120; ++it) {
        unsigned items = rnd(5);
        State initial{rnd(14), rnd(5), rnd(3)};
        map<State, unsigned> states{{initial, 0}};
        for (unsigned t = 0; t < items; ++t) {
            map<State, unsigned> next;
            for (auto [s, v] : states)
                for (unsigned i = 0; i <= s[0]; ++i)
                    for (unsigned j = 0; j <= s[1]; ++j)
                        for (unsigned k = 0; k <= s[2]; ++k) {
                            unsigned paid = i + 5 * j + 10 * k;
                            if (paid < 8)
                                continue;
                            unsigned last = k ? 10 : j ? 5 : 1;
                            if (paid >= 8 + last)
                                continue;
                            unsigned back = paid - 8;
                            State e{s[0] - i + (back % 5), s[1] - j + (back % 10) / 5, s[2] - k + back / 10};
                            unsigned cost = v + i + j + k;
                            auto it2 = next.find(e);
                            if (it2 == next.end() || cost < it2->second)
                                next[e] = cost;
                        }
            states.swap(next);
        }
        auto z = repeated_eight_coin_vend(items, initial[0], initial[1], initial[2]);
        ck(bool(z) == !states.empty());
        if (z) {
            unsigned best = 999999;
            for (auto kv : states)
                best = min(best, kv.second);
            ck(*z == best);
        }
    }
    for (unsigned it = 0; it < 300; ++it) {
        unsigned n = rnd(13), c = 1 + rnd(4), d = 1 + rnd(4);
        vector<KeepRejectBallot> a;
        for (unsigned i = 0; i < n; ++i) {
            bool b = rnd(2);
            a.push_back({b, rnd(b ? c : d), rnd(b ? d : c)});
        }
        unsigned best = 0;
        for (unsigned m = 0; m < (1u << (c + d)); ++m) {
            unsigned yes = 0;
            for (auto v : a) {
                unsigned k = v.keep + (v.keep_first ? 0 : c), r = v.discard + (v.keep_first ? c : 0);
                yes += (m >> k & 1) && !(m >> r & 1);
            }
            best = max(best, yes);
        }
        auto z = two_kind_consistent_ballots(a);
        ck(z.size() == best && set<size_t>(z.begin(), z.end()).size() == z.size());
        for (auto i : z)
            for (auto j : z)
                if (a[i].keep_first != a[j].keep_first)
                    ck(a[i].keep != a[j].discard && a[j].keep != a[i].discard);
    }
    for (unsigned it = 0; it < 300; ++it) {
        unsigned n = rnd(10), s = rnd(5);
        vector<unsigned> d(s);
        for (auto &x : d)
            x = rnd(4);
        vector<StaffSkillOffer> a(n);
        for (auto &v : a) {
            v.wage = rnd(16);
            v.skills = rnd(1u << s);
            v.required = !rnd(4);
        }
        optional<U> best;
        for (unsigned m = 0; m < (1u << n); ++m) {
            U cost = 0;
            vector<unsigned> cover(s);
            bool ok = true;
            for (unsigned i = 0; i < n; ++i)
                if (m >> i & 1) {
                    cost += a[i].wage;
                    for (unsigned j = 0; j < s; ++j)
                        cover[j] += a[i].skills >> j & 1;
                } else if (a[i].required)
                    ok = false;
            for (unsigned j = 0; j < s; ++j)
                ok &= cover[j] >= d[j];
            if (ok && (!best || cost < *best))
                best = cost;
        }
        ck(redundant_subject_staffing(d, a) == best);
    }
    for (unsigned it = 0; it < 250; ++it) {
        unsigned n = rnd(6), want = rnd(16);
        vector<LaboratoryLot> a(n);
        for (auto &v : a) {
            auto m = 1 + rnd(5);
            v.first.resize(m);
            v.second.resize(m);
            for (auto &x : v.first)
                x = rnd(15);
            for (auto &x : v.second)
                x = rnd(15);
        }
        optional<U> best;
        auto dfs = [&](auto &&self, unsigned i, unsigned sum, U cost) -> void {
            if (i == n) {
                if (sum == want && (!best || cost < *best))
                    best = cost;
                return;
            }
            auto &v = a[i];
            for (unsigned j = 0; j < v.first.size(); ++j)
                self(self, i + 1, sum + j, cost + v.first[j] + v.second[v.first.size() - 1 - j]);
        };
        dfs(dfs, 0, 0, 0);
        auto z = two_lab_lot_allocation(a, want);
        ck(bool(z) == bool(best));
        if (z) {
            U sum = 0, price = 0;
            for (unsigned i = 0; i < n; ++i) {
                auto j = z->first_counts[i];
                sum += j;
                price += a[i].first.at(j) + a[i].second.at(a[i].first.size() - 1 - j);
            }
            ck(price == *best && price == z->price && sum == want);
        }
    }
    for (unsigned h = 0; h <= 4; ++h) {
        unsigned n = 1u << h;
        for (unsigned t = 0; t < (h <= 3 ? (1u << n) : 600u); ++t) {
            unsigned mask = h <= 3 ? t : rnd(1u << n);
            vector<unsigned> gone;
            for (unsigned i = 0; i < n; ++i)
                if (mask >> i & 1)
                    gone.push_back(i);
            auto z = knockout_walkover_rounds(h, gone);
            unsigned total = 0;
            for (unsigned j = 0; j < h; ++j) {
                unsigned k = 1u << j, c = 0;
                for (unsigned l = 0; l < n; l += 2 * k) {
                    bool a = false, b = false;
                    for (unsigned i = 0; i < k; ++i) {
                        a |= !(mask >> (l + i) & 1);
                        b |= !(mask >> (l + k + i) & 1);
                    }
                    c += a != b;
                }
                ck(z.rounds[j] == c);
                total += c;
            }
            ck(z.total == total);
        }
    }
    for (unsigned it = 0; it < 240; ++it) {
        unsigned n = rnd(5), lim = rnd(20);
        vector<pair<uint32_t, uint32_t>> a(n);
        unsigned mx = 1;
        for (auto &[s, p] : a) {
            s = 1 + rnd(6);
            p = rnd(10);
            mx = max(mx, s);
        }
        vector<unsigned> d(lim + mx, 99999);
        d[0] = 0;
        for (unsigned s = 0; s < d.size(); ++s)
            for (auto [q, p] : a)
                if (s + q < d.size())
                    d[s + q] = min(d[s + q], d[s] + p);
        auto z = at_least_package_price_table(a, lim);
        for (unsigned i = 0; i <= lim; ++i) {
            auto best = *min_element(d.begin() + i, d.end());
            ck(bool(z[i]) == (best != 99999));
            if (z[i])
                ck(*z[i] == best);
        }
    }
    for (unsigned it = 0; it < 200; ++it) {
        unsigned init = rnd(8);
        vector<pair<uint32_t, uint32_t>> a(rnd(20));
        vector<int> tokens(init);
        for (auto &[r, d] : a) {
            r = rnd(8);
            d = rnd(14);
        }
        auto z = delayed_supply_batch_commitments(init, a);
        for (unsigned i = 0; i < a.size(); ++i) {
            bool yes = tokens.size() >= a[i].second;
            if (yes)
                for (unsigned j = 0; j < a[i].second; ++j)
                    tokens.pop_back();
            for (unsigned j = 0; j < a[i].first; ++j)
                tokens.push_back(i);
            ck(z[i].filled == yes && z[i].closing_stock == tokens.size());
        }
    }
    for (unsigned it = 0; it < 240; ++it) {
        unsigned n = rnd(11), k = rnd(4);
        vector<uint32_t> a(n);
        for (auto &x : a)
            x = rnd(18);
        vector<optional<U>> cost(1u << n);
        cost[0] = 0;
        for (unsigned mask = 1; mask < cost.size(); ++mask)
            if (popcount(mask) % 3 == 0) {
                for (unsigned i = 0; i < n; ++i)
                    if (mask >> i & 1)
                        for (unsigned j = i + 1; j < n; ++j)
                            if (mask >> j & 1)
                                for (unsigned h = j + 1; h < n; ++h)
                                    if (mask >> h & 1) {
                                        auto b = mask ^ (1u << i) ^ (1u << j) ^ (1u << h);
                                        if (!cost[b])
                                            continue;
                                        array<unsigned, 3> v{a[i], a[j], a[h]};
                                        sort(v.begin(), v.end());
                                        U diff = v[1] - v[0], d = *cost[b] + diff * diff;
                                        if (!cost[mask] || d < *cost[mask])
                                            cost[mask] = d;
                                    }
            }
        optional<U> best;
        for (unsigned m = 0; m < cost.size(); ++m)
            if (unsigned(popcount(m)) == 3 * k && cost[m] && (!best || *cost[m] < *best))
                best = cost[m];
        ck(spare_chopstick_triple_cost(a, k) == best);
    }
    for (unsigned it = 0; it < 260; ++it) {
        unsigned n = rnd(11);
        vector<pair<uint32_t, uint32_t>> a(n);
        for (auto &[s, c] : a) {
            s = rnd(7);
            c = rnd(4);
        }
        unsigned best = 0;
        for (unsigned m = 0; m < (1u << n); ++m) {
            vector<pair<uint32_t, uint32_t>> p;
            for (unsigned i = 0; i < n; ++i)
                if (m >> i & 1)
                    p.push_back(a[i]);
            sort(p.begin(), p.end(), greater<>());
            bool ok = true;
            for (unsigned j = 1; j < p.size(); ++j)
                ok &= p[j - 1].first > p[j].first && p[j - 1].second != p[j].second;
            if (ok)
                best = max(best, unsigned(p.size()));
        }
        auto z = alternating_color_floor_tower(a);
        ck(z.size() == best);
        for (unsigned j = 1; j < z.size(); ++j)
            ck(a[z[j - 1]].first > a[z[j]].first && a[z[j - 1]].second != a[z[j]].second);
    }
    cout << checks << " independent checks passed\n";
}
