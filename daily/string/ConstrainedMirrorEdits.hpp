#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/string/ConstrainedMirrorEdits.hpp
// https://28q.github.io/eezCPLibrary/daily/string/ConstrainedMirrorEdits.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

struct EmbeddingInsertion {
    std::uint64_t embeddings;
    std::size_t position;
    char byte;
};
namespace mirror_edits_detail {
struct Count {
    std::uint64_t v = 0;
    bool over = false;
};
inline Count add(Count a, Count b) {
    if (a.over || b.over || b.v > UINT64_MAX - a.v)
        return {0, true};
    return {a.v + b.v, false};
}
inline Count mul(Count a, Count b) {
    if ((!a.over && !a.v) || (!b.over && !b.v))
        return {};
    if (a.over || b.over || b.v > UINT64_MAX / a.v)
        return {0, true};
    return {a.v * b.v, false};
}
inline std::size_t square(std::size_t w, std::size_t cap) {
    if (w > cap / w)
        throw std::length_error("mirror edit table cap");
    return w * w;
}
} // namespace mirror_edits_detail
// Insert exactly one byte to maximize the number of embeddings of a fixed nonempty pattern.
inline EmbeddingInsertion best_embedding_insertion(std::string_view p, std::string_view t,
                                                   std::size_t cap = 2000000) {
    if (t.empty())
        throw std::invalid_argument("nonempty pattern required");
    if (t.size() > p.size() && t.size() - p.size() > 1)
        return {0, 0, t[0]};
    using namespace mirror_edits_detail;
    const auto n = p.size(), m = t.size(), w = m + 1;
    if (n + 1 > cap / w)
        throw std::length_error("embedding table cap");
    std::vector<Count> suf((n + 1) * w), pre(w);
    pre[0] = {1, false};
    suf[n * w + m] = {1, false};
    for (auto i = n; i--;) {
        suf[i * w + m] = {1, false};
        for (auto j = m; j--;)
            suf[i * w + j] = add(suf[(i + 1) * w + j], p[i] == t[j] ? suf[(i + 1) * w + j + 1] : Count{});
    }
    EmbeddingInsertion best{0, 0, t[0]};
    const auto base = suf[0];
    for (std::size_t i = 0;; ++i) {
        std::array<Count, 256> extra{};
        for (std::size_t j = 0; j < m; ++j) {
            auto x = static_cast<unsigned char>(t[j]);
            extra[x] = add(extra[x], mul(pre[j], suf[i * w + j + 1]));
        }
        for (unsigned char c : t) {
            auto z = add(base, extra[c]);
            if (z.over)
                throw std::overflow_error("best embedding count");
            if (z.v > best.embeddings)
                best = {z.v, i, static_cast<char>(c)};
        }
        if (i == n)
            break;
        for (auto j = m; j > 0; --j)
            if (p[i] == t[j - 1])
                pre[j] = add(pre[j], pre[j - 1]);
    }
    return best;
}
struct MirrorInsertion {
    std::size_t insertions;
    std::string word;
};
inline std::optional<MirrorInsertion> allowed_mirror_insertions(std::string_view p, std::string_view allowed,
                                                                std::size_t cap = 2000000) {
    std::array<bool, 256> ok{};
    for (unsigned char c : allowed)
        ok[c] = true;
    const auto n = p.size(), w = n + 1, inf = n + 1;
    std::vector<std::size_t> d(mirror_edits_detail::square(w, cap));
    for (std::size_t len = 2; len <= n; ++len)
        for (std::size_t l = 0; l + len <= n; ++l) {
            auto r = l + len;
            auto &val = d[l * w + r];
            val = inf;
            if (p[l] == p[r - 1])
                val = d[(l + 1) * w + r - 1];
            if (ok[static_cast<unsigned char>(p[l])])
                val = std::min(val, 1 + d[(l + 1) * w + r]);
            if (ok[static_cast<unsigned char>(p[r - 1])])
                val = std::min(val, 1 + d[l * w + r - 1]);
        }
    if (d[n] == inf)
        return std::nullopt;
    std::string a, b;
    std::size_t l = 0, r = n;
    while (r > l + 1) {
        char c;
        if (p[l] == p[r - 1] && d[l * w + r] == d[(l + 1) * w + r - 1]) {
            c = p[l++];
            --r;
        } else if (ok[static_cast<unsigned char>(p[l])] && d[l * w + r] == 1 + d[(l + 1) * w + r])
            c = p[l++];
        else
            c = p[--r];
        a.push_back(c);
        b.push_back(c);
    }
    if (l < r)
        a.push_back(p[l]);
    std::reverse(b.begin(), b.end());
    return MirrorInsertion{d[n], a + b};
}
// Lexicographically greatest decimal palindrome with at most budget point substitutions.
inline std::optional<std::string> greatest_budget_palindrome(std::string_view p, std::size_t budget) {
    for (char c : p)
        if (c < '0' || c > '9')
            throw std::invalid_argument("decimal digits required");
    std::string s(p);
    const auto n = s.size();
    std::size_t need = 0;
    for (std::size_t i = 0; i < n / 2; ++i)
        need += s[i] != s[n - 1 - i];
    if (need > budget)
        return std::nullopt;
    auto slack = budget - need;
    for (std::size_t i = 0; i < n / 2; ++i) {
        auto j = n - 1 - i;
        auto c = std::max(s[i], s[j]);
        if (c != '9') {
            std::size_t extra = 1 + (s[i] == s[j]);
            if (extra <= slack) {
                c = '9';
                slack -= extra;
            }
        }
        s[i] = s[j] = c;
    }
    if (n % 2 && slack)
        s[n / 2] = '9';
    return s;
}
// Replace all question marks using the exact target multiset; no fixed characters are changed.
inline std::optional<std::string> histogram_palindrome_completion(std::string_view pattern,
                                                                  std::string_view bag) {
    if (pattern.size() != bag.size())
        return std::nullopt;
    std::array<std::size_t, 256> cnt{};
    for (unsigned char c : bag) {
        if (c == '?')
            throw std::invalid_argument("reserved wildcard in bag");
        ++cnt[c];
    }
    std::string s(pattern);
    const auto n = s.size();
    for (std::size_t i = 0; i < n / 2; ++i) {
        auto j = n - 1 - i;
        if (s[i] == '?' && s[j] == '?')
            continue;
        if (s[i] != '?' && s[j] != '?' && s[i] != s[j])
            return std::nullopt;
        auto c = static_cast<unsigned char>(s[i] == '?' ? s[j] : s[i]);
        if (cnt[c] < 2)
            return std::nullopt;
        cnt[c] -= 2;
        s[i] = s[j] = static_cast<char>(c);
    }
    if (n % 2) {
        int c = -1;
        for (int a = 0; a < 256; ++a)
            if (cnt[a] % 2) {
                if (c != -1)
                    return std::nullopt;
                c = a;
            }
        if (c < 0 || (s[n / 2] != '?' && static_cast<unsigned char>(s[n / 2]) != c))
            return std::nullopt;
        s[n / 2] = static_cast<char>(c);
        --cnt[c];
    }
    int a = 0;
    for (std::size_t i = 0; i < n / 2; ++i)
        if (s[i] == '?') {
            while (a < 256 && cnt[a] < 2)
                ++a;
            if (a == 256)
                return std::nullopt;
            s[i] = s[n - 1 - i] = static_cast<char>(a);
            cnt[a] -= 2;
        }
    return s;
}
struct LockedDyckDeletion {
    std::size_t deletions;
    std::vector<std::size_t> kept;
};
// Keep every locked bracket; delete other positions to obtain a well-nested word of (),[],{}.
inline std::optional<LockedDyckDeletion> locked_bracket_deletions(std::string_view p, std::string_view lock,
                                                                  std::size_t max_n = 280) {
    if (p.size() != lock.size())
        throw std::invalid_argument("lock length");
    for (char c : lock)
        if (c != '0' && c != '1')
            throw std::invalid_argument("lock bits");
    for (char c : p)
        if (std::string_view("()[]{}").find(c) == std::string_view::npos)
            throw std::invalid_argument("bracket alphabet");
    const auto n = p.size(), w = n + 1, inf = n + 1;
    if (n > max_n)
        throw std::length_error("bracket cap");
    const auto cells = mirror_edits_detail::square(w, std::numeric_limits<std::size_t>::max());
    std::vector<std::size_t> d(cells), choice(cells, n);
    auto match = [](char a, char b) {
        return (a == '(' && b == ')') || (a == '[' && b == ']') || (a == '{' && b == '}');
    };
    for (std::size_t len = 1; len <= n; ++len)
        for (std::size_t i = 0; i + len <= n; ++i) {
            auto j = i + len, u = i * w + j;
            d[u] = lock[i] == '0' ? std::min(inf, 1 + d[(i + 1) * w + j]) : inf;
            for (auto k = i + 1; k < j; ++k)
                if (match(p[i], p[k])) {
                    auto z = d[(i + 1) * w + k] + d[(k + 1) * w + j];
                    if (z < d[u]) {
                        d[u] = z;
                        choice[u] = k;
                    }
                }
        }
    if (d[n] >= inf)
        return std::nullopt;
    std::vector<bool> keep(n);
    auto rec = [&](auto &&self, std::size_t i, std::size_t j) -> void {
        if (i == j)
            return;
        auto k = choice[i * w + j];
        if (k == n)
            self(self, i + 1, j);
        else {
            keep[i] = keep[k] = true;
            self(self, i + 1, k);
            self(self, k + 1, j);
        }
    };
    rec(rec, 0, n);
    LockedDyckDeletion out{d[n], {}};
    for (std::size_t i = 0; i < n; ++i)
        if (keep[i])
            out.kept.push_back(i);
    return out;
}
} // namespace eez::daily
