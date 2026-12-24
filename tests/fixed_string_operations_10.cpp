#include "../daily/string/LocalAlphabetRepairs.hpp"
#include "../daily/string/WordFragmentsAndFilters.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <set>
using namespace eez::daily;
using S = std::string;
using Z = std::size_t;
std::vector<S> words(S a, int depth) {
    std::vector<S> v{""}, layer = v;
    while (depth-- > 0) {
        std::vector<S> next;
        for (const auto &s : layer)
            for (char c : a)
                next.push_back(s + c);
        v.insert(v.end(), next.begin(), next.end());
        layer = next;
    }
    return v;
}
Z mxrun(const S &s) {
    Z best = 0, x = 0;
    char last = 0;
    for (char c : s) {
        x = c == last ? x + 1 : 1;
        last = c;
        best = std::max(best, x);
    }
    return best;
}
bool enough(S s, const S &q) {
    for (char c : q) {
        auto i = s.find(c);
        if (i == S::npos)
            return false;
        s.erase(i, 1);
    }
    return true;
}
bool caption(const S &s) {
    for (Z i = 0; i < s.size();) {
        auto j = i + 1;
        while (j < s.size() && s[j] == s[i])
            ++j;
        if (j - i < 3)
            return false;
        i = j;
    }
    return true;
}
int main() {
    Z checks = 0;
    for (auto &p : words("01", 8)) {
        auto n = p.size();
        std::vector<Z> want(n + 1, n);
        for (Z mask = 0; mask < Z(1) << n; ++mask) {
            auto s = p;
            Z cnt = 0;
            for (Z i = 0; i < n; ++i)
                if (mask >> i & 1) {
                    s[i] ^= 1;
                    ++cnt;
                }
            for (Z k = cnt; k <= n; ++k)
                want[k] = std::min(want[k], mxrun(s));
        }
        for (Z k = 0; k <= n + 1; ++k) {
            auto x = minimize_binary_max_run(p, k);
            auto s = p;
            for (auto pos : x.flips)
                s.at(pos) ^= 1;
            assert(mxrun(s) == x.max_run && x.flips.size() <= k && x.max_run == want[std::min(k, n)]);
            ++checks;
        }
    }
    for (auto &p : words("abc", 5))
        for (auto &q : words("ab", 3)) {
            auto x = minimum_end_quota(p, q);
            Z best = p.size() + 1;
            for (Z i = 0; i <= p.size(); ++i)
                for (Z j = 0; i + j <= p.size(); ++j)
                    if (enough(p.substr(0, i) + p.substr(p.size() - j), q))
                        best = std::min(best, i + j);
            assert((best <= p.size()) == x.has_value());
            if (x)
                assert(x->left + x->right == best &&
                       enough(p.substr(0, x->left) + p.substr(p.size() - x->right), q));
            ++checks;
        }
    for (auto &p : words("CJ?", 5))
        for (int a : {-3, 0, 4})
            for (int b : {-2, 0, 7}) {
                auto x = fill_directional_transitions(p, a, b);
                auto cost = [&](const S &s) {
                    int z = 0;
                    for (Z i = 1; i < s.size(); ++i)
                        if (s[i] != s[i - 1])
                            z += (s[i] == 'J') ? a : b;
                    return z;
                };
                int best = 1000;
                for (Z mask = 0; mask < Z(1) << p.size(); ++mask) {
                    auto s = p;
                    for (Z i = 0; i < s.size(); ++i)
                        if (s[i] == '?')
                            s[i] = (mask >> i & 1) ? 'J' : 'C';
                    best = std::min(best, cost(s));
                }
                assert(best == x.cost && best == cost(x.word));
                for (Z i = 0; i < p.size(); ++i)
                    assert(p[i] == '?' || p[i] == x.word[i]);
                ++checks;
            }
    for (int k = 1; k <= 4; ++k) {
        auto all = words(S("abcd").substr(0, k), 5);
        std::map<Z, std::vector<S>> by;
        for (auto &s : all) {
            bool good = true;
            for (Z i = 0; i < s.size(); ++i)
                for (Z j = 1; j <= 2 && j <= i; ++j)
                    if (s[i] == s[i - j])
                        good = false;
            if (good)
                by[s.size()].push_back(s);
        }
        for (auto &entry : by) {
            auto &v = entry.second;
            std::sort(v.begin(), v.end());
            for (Z i = 0; i < v.size(); ++i) {
                std::optional<S> w;
                if (i + 1 < v.size())
                    w = v[i + 1];
                assert(next_two_back_distinct(v[i], k) == w);
                ++checks;
            }
        }
    }
    auto caps = words("abc", 7);
    std::map<Z, std::vector<S>> targets;
    for (auto &s : caps)
        if (caption(s))
            targets[s.size()].push_back(s);
    for (auto &p : caps) {
        std::optional<std::pair<Z, S>> want;
        for (auto &s : targets[p.size()]) {
            Z d = 0;
            for (Z i = 0; i < s.size(); ++i)
                d += Z(std::abs(p[i] - s[i]));
            auto val = std::make_pair(d, s);
            if (!want || val < *want)
                want = val;
        }
        auto x = minimum_good_caption(p);
        assert(x.has_value() == want.has_value());
        if (x)
            assert(x->word == want->second && x->cost == want->first);
        ++checks;
    }
    for (auto &p : words("ab", 6))
        for (int ds = 0; ds < 16; ++ds) {
            std::array<std::string_view, 4> dict0{"a", "bb", "aba", "aa"};
            std::vector<std::string_view> dict;
            for (int j = 0; j < 4; ++j)
                if (ds >> j & 1)
                    dict.push_back(dict0[j]);
            auto valid = [&](const S &s) {
                return std::none_of(dict.begin(), dict.end(), [&](auto t) { return s.find(t) != S::npos; });
            };
            Z best = 0;
            for (Z m = 0; m < Z(1) << p.size(); ++m) {
                S s;
                for (Z i = 0; i < p.size(); ++i)
                    if (m >> i & 1)
                        s += p[i];
                if (valid(s))
                    best = std::max(best, s.size());
            }
            auto x = delete_forbidden_factors(p, dict);
            assert(x && x->deletions == p.size() - best);
            S s;
            for (auto i : x->kept)
                s += p.at(i);
            assert(s.size() == best && valid(s));
            ++checks;
        }
    for (auto &p : words("abc", 6)) {
        Z best = p.size() + 1;
        for (Z drop = 0; drop <= p.size(); ++drop) {
            auto s = p;
            if (drop < p.size())
                s.erase(drop, 1);
            if (s.size() % 2)
                continue;
            for (char a : S("abc"))
                for (char b : S("abc")) {
                    Z z = drop < p.size();
                    for (Z j = 0; j < s.size(); ++j)
                        z += s[j] != (j % 2 ? b : a);
                    best = std::min(best, z);
                }
        }
        auto x = repair_even_period_two(p);
        auto s = p;
        Z z = 0;
        if (x.deleted) {
            s.erase(*x.deleted, 1);
            ++z;
        }
        for (Z j = 0; j < s.size(); ++j)
            z += s[j] != (j % 2 ? x.odd : x.even);
        assert(z == best && x.edits == best && s.size() % 2 == 0);
        ++checks;
    }
    for (int k = 1; k <= 3; ++k) {
        std::vector<S> pool;
        for (auto &s : words("ab", k))
            if (int(s.size()) == k)
                pool.push_back(s);
        for (int len = 0; len <= 4; ++len) {
            Z all = 1;
            for (int i = 0; i < len; ++i)
                all *= pool.size();
            for (Z mask = 0; mask < all; ++mask) {
                std::vector<std::string_view> g;
                auto z = mask;
                for (int i = 0; i < len; ++i) {
                    g.push_back(pool[z % pool.size()]);
                    z /= pool.size();
                }
                auto perm = g;
                std::sort(perm.begin(), perm.end());
                bool ok = false;
                do {
                    bool good = true;
                    for (Z j = 1; j < perm.size(); ++j)
                        if (perm[j - 1].substr(1) != perm[j].substr(0, k - 1))
                            good = false;
                    if (good) {
                        ok = true;
                        break;
                    }
                } while (std::next_permutation(perm.begin(), perm.end()));
                auto x = assemble_kgrams(g);
                assert(x.has_value() == ok);
                if (x) {
                    auto ord = x->order;
                    std::sort(ord.begin(), ord.end());
                    assert(ord.size() == g.size());
                    for (Z i = 0; i < ord.size(); ++i) {
                        assert(ord[i] == i && std::string_view(x->word).substr(i, k) == g[x->order[i]]);
                    }
                }
                ++checks;
            }
        }
    }
    for (Z n = 2; n <= 4; ++n) {
        std::vector<S> pool;
        for (auto &s : words("ab", int(n)))
            if (s.size() == n)
                pool.push_back(s);
        for (auto &p : pool) {
            std::vector<S> base;
            for (Z k = 1; k < n; ++k) {
                base.push_back(p.substr(0, k));
                base.push_back(p.substr(n - k));
            }
            std::reverse(base.begin(), base.end());
            for (Z mutation = 0; mutation <= base.size(); ++mutation) {
                auto pieces = base;
                if (mutation < pieces.size())
                    pieces[mutation][0] = pieces[mutation][0] == 'a' ? 'b' : 'a';
                std::vector<std::string_view> v(pieces.begin(), pieces.end());
                auto x = restore_prefix_suffix_fragments(n, v);
                auto sorted = pieces;
                std::sort(sorted.begin(), sorted.end());
                std::set<S> want;
                for (auto &s : pool) {
                    std::vector<S> bag;
                    for (Z k = 1; k < n; ++k) {
                        bag.push_back(s.substr(0, k));
                        bag.push_back(s.substr(n - k));
                    }
                    std::sort(bag.begin(), bag.end());
                    if (sorted == bag)
                        want.insert(s);
                }
                std::set<S> got;
                for (auto &r : x) {
                    got.insert(r.word);
                    std::set<std::pair<Z, char>> used;
                    for (Z i = 0; i < v.size(); ++i) {
                        auto k = v[i].size();
                        assert(used.emplace(k, r.roles[i]).second);
                        assert(r.roles[i] == 'P' ? v[i] == r.word.substr(0, k)
                                                 : v[i] == r.word.substr(n - k));
                    }
                }
                assert(want == got && got.size() == x.size());
                ++checks;
            }
        }
    }
    for (auto &p : words("abz", 6))
        for (Z k = 0; k <= p.size() + 1; ++k) {
            std::optional<S> w;
            for (Z m = 0; m < Z(1) << p.size(); ++m) {
                Z groups = 0;
                auto s = p;
                for (Z i = 0; i < p.size(); ++i)
                    if (m >> i & 1) {
                        groups += !i || !(m >> (i - 1) & 1);
                        s[i] = s[i] == 'a' ? 'z' : char(s[i] - 1);
                    }
                if (groups == k && (!w || s < *w))
                    w = s;
            }
            auto x = smallest_interval_predecessors(p, k);
            assert(x.has_value() == w.has_value());
            if (x) {
                assert(x->word == *w && x->ranges.size() == k);
                auto s = p;
                Z last = 0;
                for (auto [l, r] : x->ranges) {
                    assert((!last || last < l) && l < r && r <= p.size());
                    last = r;
                    for (Z i = l; i < r; ++i)
                        s[i] = s[i] == 'a' ? 'z' : char(s[i] - 1);
                }
                assert(s == *w);
            }
            ++checks;
        }
    assert(!delete_forbidden_factors("abc", {""}));
    bool limited = false;
    try {
        (void)minimum_good_caption("aaaaa", 10);
    } catch (const std::length_error &) {
        limited = true;
    }
    assert(limited);
    std::cout << checks << " independent comparisons passed\n";
}