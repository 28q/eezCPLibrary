#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordPrograms.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordPrograms.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

namespace word_program_detail {
inline std::size_t cells(std::size_t n, std::size_t m, std::size_t limit) {
    if (n && m > limit / n)
        throw std::length_error("word program table cap");
    return n * m;
}
} // namespace word_program_detail
// LC471: concatenate lowercase literals and decimal repetitions k[body], k>=2.
inline std::string shortest_repeat_encoding(std::string_view p, std::size_t max_n = 160) {
    for (char c : p)
        if (c < 'a' || c > 'z')
            throw std::invalid_argument("lowercase letters required");
    const auto n = p.size();
    if (n > max_n)
        throw std::length_error("encoding cap");
    if (!n)
        return {};
    const auto w = n + 1;
    std::vector<std::string> d(word_program_detail::cells(w, w, std::numeric_limits<std::size_t>::max()));
    auto at = [&](std::size_t i, std::size_t j) -> std::string & { return d[i * w + j]; };
    for (std::size_t len = 1; len <= n; ++len)
        for (std::size_t i = 0; i + len <= n; ++i) {
            auto j = i + len;
            auto &best = at(i, j);
            best = p.substr(i, len);
            for (std::size_t k = i + 1; k < j; ++k)
                if (at(i, k).size() + at(k, j).size() < best.size())
                    best = at(i, k) + at(k, j);
            for (std::size_t k = 1; k <= len / 2; ++k)
                if (len % k == 0 && p.substr(i, len - k) == p.substr(i + k, len - k)) {
                    auto t = std::to_string(len / k) + "[" + at(i, i + k) + "]";
                    if (t.size() < best.size())
                        best = std::move(t);
                }
        }
    return at(0, n);
}
// Append one lowercase character or repeat the entire nonempty tape by a digit 2..9.
inline std::optional<char> copied_tape_byte(std::string_view commands, std::uint64_t k) {
    if (!k)
        throw std::invalid_argument("index is one-based");
    bool any = false;
    for (char c : commands) {
        if (c >= 'a' && c <= 'z')
            any = true;
        else if (c < '2' || c > '9' || !any)
            throw std::invalid_argument("bad tape command");
    }
    std::vector<std::uint64_t> before;
    std::uint64_t n = 0;
    for (char c : commands) {
        before.push_back(n);
        if (c >= 'a') {
            ++n;
        } else {
            auto d = std::uint64_t(c - '0');
            n = n > (k - 1) / d ? k : n * d;
        }
        if (n >= k)
            break;
    }
    if (n < k)
        return std::nullopt;
    for (auto j = before.size(); j--;) {
        auto n0 = before[j];
        if (commands[j] >= 'a') {
            if (k > n0)
                return commands[j];
        } else
            k = (k - 1) % n0 + 1;
    }
    throw std::logic_error("unreachable");
}
// Shortest word accepted by both literal / ? / * patterns over a fixed alphabet.
inline std::optional<std::string> shortest_common_glob_word(std::string_view p, std::string_view q,
                                                            std::string_view alphabet,
                                                            std::size_t cap = 2000000) {
    const auto n = p.size(), m = q.size(), w = m + 1, tot = word_program_detail::cells(n + 1, w, cap);
    std::array<bool, 256> letters{};
    for (unsigned char c : alphabet)
        letters[c] = true;
    const auto inf = std::numeric_limits<std::size_t>::max();
    std::vector<std::size_t> d(tot, inf), prev(tot);
    std::vector<int> edge(tot, -1);
    std::deque<std::size_t> dq{0};
    d[0] = 0;
    while (!dq.empty()) {
        auto u = dq.front();
        dq.pop_front();
        auto i = u / w, j = u % w;
        auto relax = [&](std::size_t v, int c) {
            auto z = d[u] + (c >= 0);
            if (z >= d[v])
                return;
            d[v] = z;
            prev[v] = u;
            edge[v] = c;
            if (c < 0)
                dq.push_front(v);
            else
                dq.push_back(v);
        };
        if (i < n && p[i] == '*')
            relax(u + w, -1);
        if (j < m && q[j] == '*')
            relax(u + 1, -1);
        if (i == n || j == m)
            continue;
        bool a = p[i] == '*' || p[i] == '?', b = q[j] == '*' || q[j] == '?';
        int c = -1;
        if (a && b) {
            if (!alphabet.empty())
                c = static_cast<unsigned char>(alphabet[0]);
        } else if (a || b || p[i] == q[j]) {
            auto x = static_cast<unsigned char>(a ? q[j] : p[i]);
            if (letters[x])
                c = x;
        }
        if (c >= 0)
            relax((i + (p[i] != '*')) * w + j + (q[j] != '*'), c);
    }
    auto u = tot - 1;
    if (d[u] == inf)
        return std::nullopt;
    std::string out;
    while (u) {
        if (edge[u] >= 0)
            out.push_back(static_cast<char>(edge[u]));
        u = prev[u];
    }
    std::reverse(out.begin(), out.end());
    return out;
}
struct WordActorPlan {
    std::size_t actors = 0;
    std::vector<std::size_t> actor_at;
};
inline std::optional<WordActorPlan> word_actor_schedule(std::string_view stream, std::string_view word) {
    if (word.empty())
        throw std::invalid_argument("nonempty actor word required");
    std::array<int, 256> ix;
    ix.fill(-1);
    for (std::size_t i = 0; i < word.size(); ++i) {
        auto x = static_cast<unsigned char>(word[i]);
        if (ix[x] >= 0)
            throw std::invalid_argument("actor word letters must be distinct");
        ix[x] = static_cast<int>(i);
    }
    std::vector<std::vector<std::size_t>> wait(word.size());
    std::vector<std::size_t> idle;
    WordActorPlan out;
    for (unsigned char c : stream) {
        int j = ix[c];
        if (j < 0)
            return std::nullopt;
        std::size_t id;
        if (j == 0) {
            if (idle.empty())
                id = out.actors++;
            else {
                id = idle.back();
                idle.pop_back();
            }
        } else {
            if (wait[j].empty())
                return std::nullopt;
            id = wait[j].back();
            wait[j].pop_back();
        }
        out.actor_at.push_back(id);
        if (std::size_t(j) + 1 == word.size())
            idle.push_back(id);
        else
            wait[j + 1].push_back(id);
    }
    if (idle.size() != out.actors)
        return std::nullopt;
    return out;
}
// Insert into P to ensure that every length-k word on the alphabet is a subsequence.
struct UniversalInsertions {
    std::size_t insertions = 0;
    std::string word;
};
inline UniversalInsertions insert_for_subsequence_universality(std::string_view p, std::string_view alphabet,
                                                               std::size_t k,
                                                               std::size_t work_cap = 10000000) {
    std::array<bool, 256> has{};
    for (unsigned char c : alphabet) {
        if (has[c])
            throw std::invalid_argument("duplicate alphabet letter");
        has[c] = true;
    }
    for (unsigned char c : p)
        if (!has[c])
            throw std::invalid_argument("outside alphabet");
    if (!k || alphabet.empty())
        return {0, std::string(p)};
    const auto n = p.size(), w = n + 1, s = alphabet.size(), lim = std::numeric_limits<std::size_t>::max();
    if (k > (lim - n) / s)
        throw std::length_error("result size");
    word_program_detail::cells(word_program_detail::cells(k, w, work_cap), w, work_cap);
    std::vector<std::size_t> dp(w, lim), next(w), parent(k * w);
    dp[0] = 0;
    for (std::size_t t = 0; t < k; ++t) {
        std::fill(next.begin(), next.end(), lim);
        for (std::size_t l = 0; l <= n; ++l)
            if (dp[l] != lim) {
                std::array<bool, 256> seen{};
                std::size_t missing = s;
                for (std::size_t r = l;; ++r) {
                    auto z = dp[l] + missing;
                    if (z < next[r]) {
                        next[r] = z;
                        parent[t * w + r] = l;
                    }
                    if (r == n)
                        break;
                    auto c = static_cast<unsigned char>(p[r]);
                    if (!seen[c]) {
                        seen[c] = true;
                        --missing;
                    }
                }
            }
        dp.swap(next);
    }
    std::vector<std::size_t> cuts(k + 1);
    cuts[k] = n;
    for (auto t = k; t--;)
        cuts[t] = parent[t * w + cuts[t + 1]];
    UniversalInsertions out{dp[n], {}};
    for (std::size_t t = 0; t < k; ++t) {
        auto block = p.substr(cuts[t], cuts[t + 1] - cuts[t]);
        out.word += block;
        std::array<bool, 256> seen{};
        for (unsigned char c : block)
            seen[c] = true;
        for (unsigned char c : alphabet)
            if (!seen[c])
                out.word.push_back(static_cast<char>(c));
    }
    return out;
}
} // namespace eez::daily
