#include "../daily/string/WordPrograms.hpp"
#include "../daily/string/ConstrainedMirrorEdits.hpp"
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
bool sub(const S &a, const S &b) {
    Z i = 0;
    for (char c : b)
        if (i < a.size() && a[i] == c)
            ++i;
    return i == a.size();
}
bool pal(const S &s) { return std::equal(s.begin(), s.end(), s.rbegin()); }
bool glob(const S &p, const S &s, Z i = 0, Z j = 0) {
    if (i == p.size())
        return j == s.size();
    if (p[i] == '*')
        return glob(p, s, i + 1, j) || (j < s.size() && glob(p, s, i, j + 1));
    return j < s.size() && (p[i] == '?' || p[i] == s[j]) && glob(p, s, i + 1, j + 1);
}
S decode(const S &s, Z &i) {
    S t;
    while (i < s.size() && s[i] != ']') {
        if (s[i] >= 'a') {
            t += s[i++];
            continue;
        }
        Z k = 0;
        while (i < s.size() && s[i] >= '0' && s[i] <= '9')
            k = 10 * k + (s[i++] - '0');
        assert(k >= 2 && i < s.size() && s[i++] == '[');
        auto a = decode(s, i);
        assert(i < s.size() && s[i++] == ']');
        while (k--)
            t += a;
    }
    return t;
}
bool actors(S s, S pat, std::vector<Z> &a, Z i = 0) {
    if (i == s.size())
        return std::all_of(a.begin(), a.end(), [](Z j) { return !j; });
    for (auto &j : a)
        if (pat[j] == s[i]) {
            auto o = j;
            j = (j + 1) % pat.size();
            if (actors(s, pat, a, i + 1)) {
                j = o;
                return true;
            }
            j = o;
        }
    return false;
}
std::uint64_t count(const S &p, const S &t) {
    std::uint64_t z = 0;
    for (Z m = 0; m < (Z(1) << p.size()); ++m) {
        S s;
        for (Z i = 0; i < p.size(); ++i)
            if (m >> i & 1)
                s += p[i];
        z += s == t;
    }
    return z;
}
bool dyck(const S &s) {
    S st;
    for (char c : s)
        if (c == '(' || c == '[' || c == '{')
            st += c;
        else {
            if (st.empty())
                return false;
            auto a = st.back();
            st.pop_back();
            if (!((a == '(' && c == ')') || (a == '[' && c == ']') || (a == '{' && c == '}')))
                return false;
        }
    return st.empty();
}
int main() {
    Z checks = 0;
    // Forward grammar closure by representation length, without running the interval DP.
    std::vector<std::set<S>> code(11);
    std::map<S, Z> ans;
    ans[""] = 0;
    code[1] = {"a", "b"};
    for (Z l = 1; l < code.size(); ++l) {
        for (Z h = 1; h < l; ++h)
            for (const auto &a : code[h])
                for (const auto &b : code[l - h])
                    if (a.size() + b.size() <= 10)
                        code[l].insert(a + b);
        for (Z k = 2; k <= 10; ++k) {
            Z overhead = std::to_string(k).size() + 2;
            if (overhead >= l)
                continue;
            for (const auto &a : code[l - overhead])
                if (a.size() * k <= 10) {
                    S z;
                    for (Z q = 0; q < k; ++q)
                        z += a;
                    code[l].insert(z);
                }
        }
        for (const auto &s : code[l])
            ans.emplace(s, l);
    }
    for (auto &[s, cost] : ans) {
        auto x = shortest_repeat_encoding(s);
        Z i = 0;
        auto decoded = decode(x, i);
        assert(i == x.size() && decoded == s && x.size() == cost);
        ++checks;
    }
    for (auto cmd : words("ab23", 5)) {
        if (cmd.empty() || cmd[0] < 'a')
            continue;
        S tape;
        for (char c : cmd) {
            if (c >= 'a')
                tape += c;
            else {
                auto a = tape;
                for (int t = 1; t < c - '0'; ++t)
                    tape += a;
            }
        }
        for (Z k = 1; k <= tape.size() + 1; ++k) {
            auto a = copied_tape_byte(cmd, k);
            assert((k <= tape.size()) == a.has_value());
            if (a)
                assert(*a == tape[k - 1]);
            ++checks;
        }
    }
    assert(copied_tape_byte("ab" + S(200, '9'), UINT64_MAX) == 'a');
    auto patterns = words("ab?*", 3), models = words("ab", 6);
    for (auto &p : patterns)
        for (auto &q : patterns) {
            auto x = shortest_common_glob_word(p, q, "ab");
            auto it = std::find_if(models.begin(), models.end(),
                                   [&](const S &s) { return glob(p, s) && glob(q, s); });
            assert((it != models.end()) == x.has_value());
            if (x)
                assert(x->size() == it->size() && glob(p, *x) && glob(q, *x));
            ++checks;
        }
    for (S pat : {"a", "ab", "abc"})
        for (const auto &s : words("abc", 6)) {
            auto x = word_actor_schedule(s, pat);
            Z want = s.size() + 1;
            for (Z k = 0; k <= s.size(); ++k) {
                std::vector<Z> a(k);
                if (actors(s, pat, a)) {
                    want = k;
                    break;
                }
            }
            assert((want <= s.size()) == x.has_value());
            if (x) {
                assert(x->actors == want && x->actor_at.size() == s.size());
                std::vector<S> log(want);
                for (Z j = 0; j < s.size(); ++j)
                    log.at(x->actor_at[j]) += s[j];
                for (const auto &v : log) {
                    assert(v.size() % pat.size() == 0);
                    for (Z j = 0; j < v.size(); ++j)
                        assert(v[j] == pat[j % pat.size()]);
                }
            }
            ++checks;
        }
    for (auto &p : words("ab", 4))
        for (int k = 0; k <= 3; ++k) {
            auto x = insert_for_subsequence_universality(p, "ab", k);
            auto targets = words("ab", k);
            auto good = [&](const S &t) {
                return sub(p, t) &&
                       std::all_of(targets.begin(), targets.end(), [&](const S &w) { return sub(w, t); });
            };
            assert(good(x.word) && x.word.size() == p.size() + x.insertions);
            for (const auto &s : words("ab", int(x.word.size()) - 1))
                if (s.size() < x.word.size())
                    assert(!good(s));
            ++checks;
            if (x.word.empty())
                break;
        }
    for (const auto &p : words("ab", 5))
        for (const auto &t : words("ab", 4)) {
            if (t.empty())
                continue;
            auto x = best_embedding_insertion(p, t);
            std::uint64_t z = 0;
            for (Z i = 0; i <= p.size(); ++i)
                for (char c : S("ab")) {
                    auto s = p;
                    s.insert(i, 1, c);
                    z = std::max(z, count(s, t));
                }
            auto s = p;
            s.insert(x.position, 1, x.byte);
            assert(z == x.embeddings && z == count(s, t));
            ++checks;
        }
    for (auto &p : words("ab", 4))
        for (S allowed : {"", "a", "b", "ab"}) {
            auto x = allowed_mirror_insertions(p, allowed);
            std::set<S> layer{p};
            bool got = false;
            for (Z k = 0; k <= p.size() && !got; ++k) {
                std::set<S> next;
                for (const auto &s : layer) {
                    if (pal(s)) {
                        got = true;
                        break;
                    }
                    for (Z i = 0; i <= s.size(); ++i)
                        for (char c : allowed) {
                            auto t = s;
                            t.insert(i, 1, c);
                            next.insert(t);
                        }
                }
                if (got) {
                    assert(x && x->insertions == k && layer.count(x->word));
                }
                layer.swap(next);
            }
            assert(got == x.has_value());
            ++checks;
        }
    auto digs = words("019", 4);
    for (const auto &p : digs)
        for (Z k = 0; k <= p.size(); ++k) {
            std::optional<S> want;
            for (const auto &s : digs)
                if (s.size() == p.size() && pal(s)) {
                    Z d = 0;
                    for (Z j = 0; j < p.size(); ++j)
                        d += s[j] != p[j];
                    if (d <= k && (!want || s > *want))
                        want = s;
                }
            assert(greatest_budget_palindrome(p, k) == want);
            ++checks;
        }
    auto templates = words("ab?", 4), bins = words("ab", 4);
    for (const auto &p : templates)
        for (const auto &bag : bins)
            if (p.size() == bag.size()) {
                auto sorted = bag;
                std::sort(sorted.begin(), sorted.end());
                std::optional<S> want;
                do {
                    if (!pal(sorted))
                        continue;
                    bool ok = true;
                    for (Z i = 0; i < p.size(); ++i)
                        if (p[i] != '?' && p[i] != sorted[i])
                            ok = false;
                    if (ok) {
                        want = sorted;
                        break;
                    }
                } while (std::next_permutation(sorted.begin(), sorted.end()));
                assert(histogram_palindrome_completion(p, bag) == want);
                ++checks;
            }
    for (const auto &p : words("()[]", 4))
        for (Z mask = 0; mask < (Z(1) << p.size()); ++mask) {
            S lock;
            for (Z i = 0; i < p.size(); ++i)
                lock += (mask >> i & 1) ? '1' : '0';
            Z best = p.size() + 1;
            for (Z m = mask; m < (Z(1) << p.size()); ++m) {
                if ((m & mask) != mask)
                    continue;
                S s;
                for (Z i = 0; i < p.size(); ++i)
                    if (m >> i & 1)
                        s += p[i];
                if (dyck(s))
                    best = std::min(best, p.size() - s.size());
            }
            auto x = locked_bracket_deletions(p, lock);
            assert((best <= p.size()) == x.has_value());
            if (x) {
                assert(x->deletions == best && x->kept.size() == p.size() - best);
                S s;
                Z seen = 0;
                for (auto i : x->kept) {
                    s += p.at(i);
                    seen |= Z(1) << i;
                }
                assert(dyck(s) && (seen & mask) == mask);
            }
            ++checks;
        }
    bool ov = false;
    try {
        (void)best_embedding_insertion(S(100, 'a'), S(50, 'a'));
    } catch (const std::overflow_error &) {
        ov = true;
    }
    assert(ov);
    assert(best_embedding_insertion(S(100, 'a'), S(50, 'a') + "zz").embeddings == 0);
    std::cout << checks << " independent comparisons passed\n";
}