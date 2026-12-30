---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/NeighborWordReductions.hpp
    title: "\u96A3\u63A5\u7E2E\u7D04\u30FB\u4E00\u6589\u524A\u9664\u30FB\u4EA4\u4E92\
      \u90E8\u5206\u5217\u5206\u5272"
  - icon: ':warning:'
    path: daily/string/RecursiveWordEdits.hpp
    title: "\u518D\u5E30\u4E8C\u5206\u30FB\u6841\u5217\u5909\u63DB\u30FB\u90E8\u5206\
      \u5217\u30FB\u6DFB\u5B57\u9593\u9694"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/RecursiveWordEdits.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/string/RecursiveWordEdits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/RecursiveWordEdits.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\n\n// Actions 'A': append A, 'B': append B THEN reverse\
    \ the whole current word.\ninline std::optional<std::string> append_ab_and_reverse_plan(std::string_view\
    \ p, std::string_view q,\n                                                   \
    \          std::size_t cells = 12'000'000) {\n    if (p.find_first_not_of(\"AB\"\
    ) != p.npos || q.find_first_not_of(\"AB\") != q.npos)\n        throw std::invalid_argument(\"\
    not an AB word\");\n    const auto n = q.size(), m = p.size();\n    if (m > n)\n\
    \        return std::nullopt;\n    if (p == q)\n        return std::string{};\n\
    \    if (n == std::numeric_limits<std::size_t>::max() || n + 1 > cells / (n +\
    \ 1) / 2)\n        throw std::length_error(\"AB table limit\");\n    const auto\
    \ w = n + 1;\n    std::vector<std::array<char, 2>> d(w * w);\n    for (std::size_t\
    \ l = 0; l + m <= n; l++)\n        for (unsigned rev = 0; rev < 2; rev++) {\n\
    \            bool ok = true;\n            for (std::size_t j = 0; j < m; ++j)\
    \ {\n                if (p[j] != q[rev ? l + m - 1 - j : l + j]) {\n         \
    \           ok = false;\n                    break;\n                }\n     \
    \       }\n            if (ok)\n                d[m * w + l][rev] = '.';\n   \
    \     }\n    for (auto len = m + 1; len <= n; len++)\n        for (std::size_t\
    \ l = 0; l + len <= n; l++)\n            for (unsigned v = 0; v < 2; v++) {\n\
    \                auto r = l + len;\n                char last = q[v ? l : r -\
    \ 1], first = q[v ? r - 1 : l];\n                if (last == 'A' && d[(len - 1)\
    \ * w + l + v][v])\n                    d[len * w + l][v] = 'A';\n           \
    \     else if (first == 'B' && d[(len - 1) * w + l + 1 - v][1 - v])\n        \
    \            d[len * w + l][v] = 'B';\n            }\n    if (!d[n * w][0])\n\
    \        return std::nullopt;\n    std::string out;\n    std::size_t l = 0;\n\
    \    unsigned v = 0;\n    for (auto len = n; len > m; --len) {\n        auto c\
    \ = d[len * w + l][v];\n        out += c;\n        if (c == 'A')\n           \
    \ l += v;\n        else {\n            l += 1 - v;\n            v = 1 - v;\n \
    \       }\n    }\n    std::reverse(out.begin(), out.end());\n    return out;\n\
    }\n// Recursively split into two nonempty parts, optionally exchange them, then\n\
    // apply the same construction inside each; count exchanged internal nodes.\n\
    inline std::optional<std::size_t> minimum_scramble_swaps(std::string_view p, std::string_view\
    \ q,\n                                                         std::size_t max_n\
    \ = 55) {\n    const auto n = p.size();\n    if (n != q.size())\n        return\
    \ std::nullopt;\n    if (p == q)\n        return 0;\n    if (n > max_n || n ==\
    \ std::numeric_limits<std::size_t>::max() ||\n        n + 1 > std::numeric_limits<std::size_t>::max()\
    \ / n / n)\n        throw std::length_error(\"scramble table limit\");\n    const\
    \ auto inf = n + 1;\n    std::vector<std::size_t> d((n + 1) * n * n, inf);\n \
    \   auto at = [&](std::size_t len, std::size_t i, std::size_t j) -> std::size_t\
    \ & {\n        return d[(len * n + i) * n + j];\n    };\n    for (std::size_t\
    \ i = 0; i < n; i++)\n        for (std::size_t j = 0; j < n; j++)\n          \
    \  if (p[i] == q[j])\n                at(1, i, j) = 0;\n    for (std::size_t len\
    \ = 2; len <= n; len++)\n        for (std::size_t i = 0; i <= n - len; i++)\n\
    \            for (std::size_t j = 0; j <= n - len; j++) {\n                auto\
    \ &best = at(len, i, j);\n                for (std::size_t k = 1; k < len && best;\
    \ k++) {\n                    best = std::min({best, at(k, i, j) + at(len - k,\
    \ i + k, j + k),\n                                     1 + at(k, i, j + len -\
    \ k) + at(len - k, i + k, j)});\n                }\n            }\n    if (at(n,\
    \ 0, 0) >= inf)\n        return std::nullopt;\n    return at(n, 0, 0);\n}\nstruct\
    \ GoodWordEdits {\n    std::size_t substitutions;\n    std::string word;\n};\n\
    // Level d: singleton is levels[d]; otherwise one half is all levels[d] and the\
    \ other is good at d+1.\ninline GoodWordEdits good_halves_substitutions(std::string_view\
    \ p,\n                                               std::string_view levels =\
    \ \"abcdefghijklmnopqrstuvwxyz\") {\n    auto n = p.size();\n    if (!std::has_single_bit(n)\
    \ || levels.size() < std::size_t(std::bit_width(n)))\n        throw std::invalid_argument(\"\
    power-of-two length and enough levels required\");\n    std::vector<bool> solid_left(n);\n\
    \    std::string word(p);\n    auto solve = [&](auto &&self, std::size_t u, std::size_t\
    \ l, std::size_t r, unsigned h) -> std::size_t {\n        if (r - l == 1)\n  \
    \          return p[l] != levels[h];\n        auto mid = l + (r - l) / 2;\n  \
    \      auto a = self(self, 2 * u, l, mid, h + 1), b = self(self, 2 * u + 1, mid,\
    \ r, h + 1);\n        auto mismatch = [&](std::size_t l0, std::size_t r0) {\n\
    \            return std::size_t(\n                std::count_if(p.begin() + l0,\
    \ p.begin() + r0, [&](char c) { return c != levels[h]; }));\n        };\n    \
    \    auto left = mismatch(l, mid) + b, right = mismatch(mid, r) + a;\n       \
    \ solid_left[u] = left <= right;\n        return std::min(left, right);\n    };\n\
    \    auto write = [&](auto &&self, std::size_t u, std::size_t l, std::size_t r,\
    \ unsigned h) -> void {\n        if (r - l == 1) {\n            word[l] = levels[h];\n\
    \            return;\n        }\n        auto mid = l + (r - l) / 2;\n       \
    \ if (solid_left[u]) {\n            std::fill(word.begin() + l, word.begin() +\
    \ mid, levels[h]);\n            self(self, 2 * u + 1, mid, r, h + 1);\n      \
    \  } else {\n            self(self, 2 * u, l, mid, h + 1);\n            std::fill(word.begin()\
    \ + mid, word.begin() + r, levels[h]);\n        }\n    };\n    auto cost = solve(solve,\
    \ 1, 0, n, 0);\n    write(write, 1, 0, n, 0);\n    return {cost, std::move(word)};\n\
    }\n// Shortest subsequence of P that is NOT a subsequence of Q. Return original\
    \ P positions.\ninline std::optional<std::vector<std::size_t>>\nshortest_uncommon_selection(std::string_view\
    \ p, std::string_view q, std::size_t cap = 20'000'000) {\n    const auto n = p.size(),\
    \ m = q.size(), lim = std::numeric_limits<std::size_t>::max();\n    if (!n)\n\
    \        return std::nullopt;\n    if (n == lim || m == lim || (n + 1) > cap /\
    \ (m + 1))\n        throw std::length_error(\"uncommon DP limit\");\n    const\
    \ auto w = m + 1, inf = n + 1;\n    std::vector<std::size_t> d((n + 1) * w, inf);\n\
    \    for (auto i = n; i--;) {\n        auto next = m;\n        for (auto j = m\
    \ + 1; j--;) {\n            if (j < m && q[j] == p[i])\n                next =\
    \ j;\n            auto take = next == m ? 1 : std::min(inf, 1 + d[(i + 1) * w\
    \ + next + 1]);\n            d[i * w + j] = std::min(take, d[(i + 1) * w + j]);\n\
    \        }\n    }\n    if (d[0] == inf)\n        return std::nullopt;\n    std::vector<std::size_t>\
    \ out;\n    std::size_t j = 0;\n    for (std::size_t i = 0; i < n; i++)\n    \
    \    if (d[i * w + j] != d[(i + 1) * w + j]) {\n            out.push_back(i);\n\
    \            auto k = q.find(p[i], j);\n            if (k == q.npos)\n       \
    \         break;\n            j = k + 1;\n        }\n    return out;\n}\n// Each\
    \ position may be changed into a new distinct symbol outside the original byte\
    \ alphabet.\n// Minimize changes so equal labels are always farther apart than\
    \ k.\ninline std::vector<std::size_t> fresh_label_spacing(std::string_view p,\
    \ std::size_t k) {\n    std::array<std::size_t, 256> last;\n    last.fill(p.size());\n\
    \    std::vector<std::size_t> changed;\n    for (std::size_t i = 0; i < p.size();\
    \ i++) {\n        auto c = static_cast<unsigned char>(p[i]);\n        if (last[c]\
    \ != p.size() && i - last[c] <= k)\n            changed.push_back(i);\n      \
    \  else\n            last[c] = i;\n    }\n    return changed;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/string/NeighborWordReductions.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/string/NeighborWordReductions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/NeighborWordReductions.hpp.html\n\
    #line 15 \"daily/string/NeighborWordReductions.hpp\"\n\nnamespace eez::daily {\n\
    \n// Merge unequal adjacent letters on {a,b,c} to the third one. Return the ends\
    \ of\n// source factors reducing to Q's letters, not a literal sequence of merge\
    \ indices.\ninline std::optional<std::vector<std::size_t>> ternary_neighbor_merge(std::string_view\
    \ p, std::string_view q,\n                                                   \
    \                   std::size_t max_n = 230) {\n    const auto n = p.size(), m\
    \ = q.size();\n    if (p.find_first_not_of(\"abc\") != p.npos || q.find_first_not_of(\"\
    abc\") != q.npos)\n        throw std::invalid_argument(\"ternary alphabet\");\n\
    \    if (m > n || (!m && n))\n        return std::nullopt;\n    if (n > max_n\
    \ || n == std::numeric_limits<std::size_t>::max() ||\n        n + 1 > std::numeric_limits<std::size_t>::max()\
    \ / (n + 1))\n        throw std::length_error(\"ternary DP limit\");\n    const\
    \ auto w = n + 1;\n    std::vector<unsigned char> d(w * w);\n    for (std::size_t\
    \ i = 0; i < n; i++)\n        d[i * w + i + 1] = static_cast<unsigned char>(1u\
    \ << (p[i] - 'a'));\n    unsigned char merge[8][8]{};\n    for (unsigned a = 0;\
    \ a < 8; a++)\n        for (unsigned b = 0; b < 8; b++)\n            for (int\
    \ i = 0; i < 3; i++)\n                for (int j = 0; j < 3; j++)\n          \
    \          if (i != j && (a >> i & 1) && (b >> j & 1))\n                     \
    \   merge[a][b] |= static_cast<unsigned char>(1u << (3 - i - j));\n    for (std::size_t\
    \ len = 2; len <= n; ++len)\n        for (std::size_t l = 0; l + len <= n; l++)\
    \ {\n            auto r = l + len;\n            for (auto k = l + 1; k < r &&\
    \ d[l * w + r] != 7; k++)\n                d[l * w + r] |= merge[d[l * w + k]][d[k\
    \ * w + r]];\n        }\n    std::vector<std::size_t> last((m + 1) * w, w);\n\
    \    last[0] = 0;\n    for (std::size_t j = 0; j < m; j++)\n        for (std::size_t\
    \ l = 0; l < n; l++)\n            if (last[j * w + l] != w) {\n              \
    \  for (auto r = l + 1; r <= n; r++)\n                    if (d[l * w + r] & (1u\
    \ << (q[j] - 'a')))\n                        last[(j + 1) * w + r] = l;\n    \
    \        }\n    if (last[m * w + n] == w)\n        return std::nullopt;\n    std::vector<std::size_t>\
    \ ends(m);\n    auto r = n;\n    for (auto j = m; j; j--) {\n        ends[j -\
    \ 1] = r;\n        r = last[j * w + r];\n    }\n    return ends;\n}\n// Erase\
    \ ADJACENT unequal letters until reaching Q. Return surviving original indices.\n\
    inline std::optional<std::vector<std::size_t>>\nadjacent_unlike_pair_erases(std::string_view\
    \ p, std::string_view q, std::size_t work = 50'000'000) {\n    const auto n =\
    \ p.size(), m = q.size();\n    if (m > n || (n - m) % 2)\n        return std::nullopt;\n\
    \    if (n == std::numeric_limits<std::size_t>::max() || n + 1 > work / (n + 1)\
    \ / (m + 1))\n        throw std::length_error(\"unlike erase work cap\");\n  \
    \  auto w = n + 1;\n    std::vector<bool> good(w * w);\n    for (std::size_t l\
    \ = 0; l <= n; l++) {\n        good[l * w + l] = true;\n        std::array<std::size_t,\
    \ 256> f{};\n        std::size_t hi = 0;\n        for (auto r = l; r < n; ++r)\
    \ {\n            hi = std::max(hi, ++f[static_cast<unsigned char>(p[r])]);\n \
    \           auto len = r - l + 1;\n            good[l * w + r + 1] = !(len % 2)\
    \ && hi <= len / 2;\n        }\n    }\n    std::vector<std::size_t> parent((m\
    \ + 1) * w, w);\n    parent[0] = 0;\n    for (std::size_t j = 0; j < m; j++)\n\
    \        for (std::size_t l = 0; l < n; l++)\n            if (parent[j * w + l]\
    \ != w)\n                for (auto i = l; i < n; ++i)\n                    if\
    \ (p[i] == q[j] && good[l * w + i])\n                        parent[(j + 1) *\
    \ w + i + 1] = l;\n    std::size_t r = 0;\n    while (r <= n && !(parent[m * w\
    \ + r] != w && good[r * w + n]))\n        ++r;\n    if (r > n)\n        return\
    \ std::nullopt;\n    std::vector<std::size_t> out(m);\n    for (auto j = m; j;\
    \ j--) {\n        out[j - 1] = r - 1;\n        r = parent[j * w + r];\n    }\n\
    \    return out;\n}\nstruct ErosionRounds {\n    std::string remaining;\n    std::vector<std::size_t>\
    \ removed_at;\n};\n// Simultaneously erase every byte with an unequal present\
    \ LEFT OR RIGHT neighbor in each round.\n// Round numbers are 1-based (zero for\
    \ survivors). Endpoints have only the actual neighbor.\ninline ErosionRounds color_boundary_erosion(std::string_view\
    \ p) {\n    const auto n = p.size();\n    ErosionRounds out{{}, std::vector<std::size_t>(n)};\n\
    \    std::vector<std::size_t> l(n), r(n), layer, next, check;\n    for (std::size_t\
    \ i = 0; i < n; i++) {\n        l[i] = i ? i - 1 : n;\n        r[i] = i + 1;\n\
    \    }\n    auto unstable = [&](std::size_t i) {\n        return (l[i] < n &&\
    \ p[l[i]] != p[i]) || (r[i] < n && p[r[i]] != p[i]);\n    };\n    for (std::size_t\
    \ i = 0; i < n; i++)\n        if (unstable(i)) {\n            layer.push_back(i);\n\
    \            out.removed_at[i] = 1;\n        }\n    for (std::size_t step = 1;\
    \ !layer.empty(); ++step) {\n        check.clear();\n        next.clear();\n \
    \       for (auto i : layer) {\n            auto a = l[i], b = r[i];\n       \
    \     if (a < n) {\n                r[a] = b;\n                check.push_back(a);\n\
    \            }\n            if (b < n) {\n                l[b] = a;\n        \
    \        check.push_back(b);\n            }\n        }\n        for (auto i :\
    \ check)\n            if (!out.removed_at[i] && unstable(i)) {\n             \
    \   next.push_back(i);\n                out.removed_at[i] = step + 1;\n      \
    \      }\n        layer.swap(next);\n    }\n    for (std::size_t i = 0; i < n;\
    \ i++)\n        if (!out.removed_at[i])\n            out.remaining += p[i];\n\
    \    return out;\n}\n// Partition a binary string into as few ALTERNATING subsequences\
    \ as possible.\ninline std::optional<std::vector<std::size_t>> alternating_subsequence_tracks(std::string_view\
    \ p) {\n    std::array<std::vector<std::size_t>, 2> end;\n    std::size_t num\
    \ = 0;\n    std::vector<std::size_t> out;\n    for (char c : p) {\n        if\
    \ (c != '0' && c != '1')\n            return std::nullopt;\n        auto bit =\
    \ unsigned(c - '0');\n        std::size_t id;\n        if (end[1 - bit].empty())\n\
    \            id = num++;\n        else {\n            id = end[1 - bit].back();\n\
    \            end[1 - bit].pop_back();\n        }\n        end[bit].push_back(id);\n\
    \        out.push_back(id);\n    }\n    return out;\n}\n// Five Roman-like ranks\
    \ A..E have magnitude 1,10,..10000. A term is negative\n// iff a strictly larger\
    \ rank occurs to its right. Maximize value under at most k substitutions.\ninline\
    \ std::int64_t ranom_substitution_value(std::string_view p, std::size_t k,\n \
    \                                            std::size_t work = 20'000'000) {\n\
    \    using I = std::int64_t;\n    if (p.find_first_not_of(\"ABCDE\") != p.npos)\n\
    \        throw std::invalid_argument(\"not A..E\");\n    if (p.empty())\n    \
    \    return 0;\n    k = std::min(k, p.size());\n    if (p.size() > std::uint64_t(std::numeric_limits<I>::max()\
    \ / 10000) || k + 1 > work / p.size())\n        throw std::length_error(\"Ranom\
    \ DP cap\");\n    constexpr std::array<I, 5> value{1, 10, 100, 1000, 10000};\n\
    \    const auto neg = std::numeric_limits<I>::min();\n    std::vector<std::array<I,\
    \ 6>> d(k + 1), nx = d;\n    for (auto &a : d)\n        a.fill(neg);\n    d[0][5]\
    \ = 0;\n    for (auto i = p.size(); i--;) {\n        for (auto &a : nx)\n    \
    \        a.fill(neg);\n        for (std::size_t t = 0; t <= k; t++)\n        \
    \    for (int high = 0; high < 6; high++) {\n                if (d[t][high] ==\
    \ neg)\n                    continue;\n                for (int c = 0; c < 5;\
    \ c++) {\n                    auto next = t + std::size_t(c != p[i] - 'A');\n\
    \                    if (next > k)\n                        continue;\n      \
    \              auto h = high == 5 ? c : std::max(c, high);\n                 \
    \   auto &ans = nx[next][h];\n                    ans = std::max(ans, d[t][high]\
    \ + (high != 5 && c < high ? -value[c] : value[c]));\n                }\n    \
    \        }\n        d.swap(nx);\n    }\n    I ans = neg;\n    for (const auto\
    \ &a : d)\n        ans = std::max(ans, *std::max_element(a.begin(), a.end()));\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 3 \"tests/fixed_string_operations_08.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <map>\n#include <queue>\n\
    #include <random>\n#include <set>\nusing namespace eez::daily;\nusing S = std::string;\n\
    using Z = std::size_t;\nusing VS = std::vector<S>;\nVS words(unsigned hi, S a)\
    \ {\n    VS v{\"\"}, cur{\"\"};\n    while (hi--) {\n        VS next;\n      \
    \  for (auto &s : cur)\n            for (char c : a)\n                next.push_back(s\
    \ + c);\n        v.insert(v.end(), next.begin(), next.end());\n        cur = std::move(next);\n\
    \    }\n    return v;\n}\nbool sub(const S &a, const S &b) {\n    Z j = 0;\n \
    \   for (auto c : b)\n        if (j < a.size() && a[j] == c)\n            ++j;\n\
    \    return j == a.size();\n}\nint main() {\n    Z checks = 0;\n    auto ab =\
    \ words(7, \"AB\");\n    for (auto &p : words(3, \"AB\")) {\n        std::set<S>\
    \ reach{p};\n        std::queue<S> todo;\n        todo.push(p);\n        while\
    \ (!todo.empty()) {\n            auto s = todo.front();\n            todo.pop();\n\
    \            if (s.size() == 7)\n                continue;\n            auto t\
    \ = s + \"B\";\n            std::reverse(t.begin(), t.end());\n            for\
    \ (auto x : VS{s + \"A\", t})\n                if (reach.insert(x).second)\n \
    \                   todo.push(x);\n        }\n        for (auto &q : ab) {\n \
    \           auto w = append_ab_and_reverse_plan(p, q);\n            assert(bool(w)\
    \ == reach.count(q));\n            if (w) {\n                auto s = p;\n   \
    \             for (char c : *w) {\n                    s += c;\n             \
    \       if (c == 'B')\n                        std::reverse(s.begin(), s.end());\n\
    \                }\n                assert(s == q);\n            }\n         \
    \   ++checks;\n        }\n    }\n    std::map<S, std::map<S, Z>> memo;\n    auto\
    \ scr = [&](auto &&self, const S &p) -> const std::map<S, Z> & {\n        if (auto\
    \ it = memo.find(p); it != memo.end())\n            return it->second;\n     \
    \   auto &out = memo[p];\n        out[p] = 0;\n        for (Z k = 1; k < p.size();\
    \ k++) {\n            auto &a = self(self, p.substr(0, k));\n            auto\
    \ &b = self(self, p.substr(k));\n            for (auto &[u, x] : a)\n        \
    \        for (auto &[v, y] : b) {\n                    for (auto z : std::array<std::pair<S,\
    \ Z>, 2>{{{u + v, x + y}, {v + u, 1 + x + y}}}) {\n                        auto\
    \ [it, ins] = out.emplace(z);\n                        if (!ins)\n           \
    \                 it->second = std::min(it->second, z.second);\n             \
    \       }\n                }\n        }\n        return out;\n    };\n    auto\
    \ bin = words(6, \"ab\");\n    for (auto &p : bin) {\n        auto &opts = scr(scr,\
    \ p);\n        for (auto &q : bin)\n            if (q.size() == p.size()) {\n\
    \                auto w = minimum_scramble_swaps(p, q);\n                auto\
    \ it = opts.find(q);\n                assert(bool(w) == (it != opts.end()));\n\
    \                if (w)\n                    assert(*w == it->second);\n     \
    \           ++checks;\n            }\n    }\n    auto good = [&](auto &&self,\
    \ unsigned h, unsigned depth) -> VS {\n        if (depth == 0)\n            return\
    \ {S(1, char('a' + h))};\n        auto child = self(self, h + 1, depth - 1);\n\
    \        VS out;\n        S solid(1u << (depth - 1), char('a' + h));\n       \
    \ for (auto &s : child) {\n            out.push_back(solid + s);\n           \
    \ out.push_back(s + solid);\n        }\n        return out;\n    };\n    std::mt19937\
    \ gen(912);\n    for (unsigned depth = 0; depth <= 6; depth++) {\n        auto\
    \ candidates = good(good, 0, depth);\n        for (unsigned j = 0; j < 150; j++)\
    \ {\n            S p(1u << depth, 'a');\n            for (char &c : p)\n     \
    \           c = char('a' + gen() % 7);\n            auto w = good_halves_substitutions(p);\n\
    \            Z best = p.size();\n            for (auto &t : candidates) {\n  \
    \              Z d = 0;\n                for (Z i = 0; i < t.size(); i++)\n  \
    \                  d += t[i] != p[i];\n                best = std::min(best, d);\n\
    \            }\n            assert(best == w.substitutions &&\n              \
    \     std::find(candidates.begin(), candidates.end(), w.word) != candidates.end());\n\
    \            ++checks;\n        }\n    }\n    for (auto &p : bin)\n        for\
    \ (auto &q : words(4, \"ab\")) {\n            Z best = 999;\n            for (unsigned\
    \ m = 1; m < (1u << p.size()); ++m) {\n                S t;\n                for\
    \ (Z i = 0; i < p.size(); ++i)\n                    if (m >> i & 1)\n        \
    \                t += p[i];\n                if (!sub(t, q))\n               \
    \     best = std::min(best, t.size());\n            }\n            auto w = shortest_uncommon_selection(p,\
    \ q);\n            assert(bool(w) == (best != 999));\n            if (w) {\n \
    \               S s;\n                for (auto i : *w)\n                    s\
    \ += p[i];\n                assert(w->size() == best && !sub(s, q));\n       \
    \     }\n            ++checks;\n        }\n    auto tri = words(5, \"abc\");\n\
    \    for (auto &p : tri) {\n        std::set<S> fused{p}, removed{p};\n      \
    \  for (auto state : std::array<std::set<S> *, 2>{&fused, &removed}) {\n     \
    \       std::queue<S> todo;\n            todo.push(p);\n            while (!todo.empty())\
    \ {\n                auto s = todo.front();\n                todo.pop();\n   \
    \             for (Z j = 1; j < s.size(); ++j)\n                    if (s[j] !=\
    \ s[j - 1]) {\n                        auto t = s;\n                        if\
    \ (state == &fused)\n                            t.replace(j - 1, 2, 1, char('a'\
    \ + 3 - (s[j] - 'a') - (s[j - 1] - 'a')));\n                        else\n   \
    \                         t.erase(j - 1, 2);\n                        if (state->insert(t).second)\n\
    \                            todo.push(t);\n                    }\n          \
    \  }\n        }\n        for (auto &q : words(3, \"abc\")) {\n            auto\
    \ w = ternary_neighbor_merge(p, q);\n            assert(bool(w) == fused.count(q));\n\
    \            if (w) {\n                assert(w->size() == q.size());\n      \
    \          if (!w->empty())\n                    assert(w->back() == p.size());\n\
    \            }\n            ++checks;\n            auto r = adjacent_unlike_pair_erases(p,\
    \ q);\n            assert(bool(r) == removed.count(q));\n            if (r) {\n\
    \                S t;\n                for (auto i : *r)\n                   \
    \ t += p[i];\n                assert(t == q);\n            }\n            ++checks;\n\
    \        }\n        for (Z k = 0; k <= 5; k++) {\n            Z best = p.size();\n\
    \            for (unsigned m = 0; m < (1u << p.size()); ++m) {\n             \
    \   bool ok = true;\n                for (Z i = 0; i < p.size(); i++)\n      \
    \              if (!(m >> i & 1))\n                        for (Z j = i + 1; j\
    \ < p.size() && j - i <= k; j++)\n                            if (!(m >> j & 1)\
    \ && p[j] == p[i])\n                                ok = false;\n            \
    \    if (ok)\n                    best = std::min(best, Z(std::popcount(m)));\n\
    \            }\n            auto w = fresh_label_spacing(p, k);\n            assert(w.size()\
    \ == best);\n            ++checks;\n        }\n    }\n    for (auto &p : words(8,\
    \ \"abc\")) {\n        std::vector<Z> live, dead(p.size());\n        for (Z i\
    \ = 0; i < p.size(); i++)\n            live.push_back(i);\n        for (Z round\
    \ = 1;; round++) {\n            std::vector<Z> nxt;\n            for (Z j = 0;\
    \ j < live.size(); j++)\n                if ((j && p[live[j]] != p[live[j - 1]])\
    \ ||\n                    (j + 1 < live.size() && p[live[j]] != p[live[j + 1]]))\n\
    \                    dead[live[j]] = round;\n                else\n          \
    \          nxt.push_back(live[j]);\n            if (live == nxt)\n           \
    \     break;\n            live = std::move(nxt);\n        }\n        auto w =\
    \ color_boundary_erosion(p);\n        S s;\n        for (auto i : live)\n    \
    \        s += p[i];\n        assert(w.remaining == s && w.removed_at == dead);\n\
    \        ++checks;\n    }\n    for (auto &p : words(8, \"01\")) {\n        Z best\
    \ = p.size();\n        auto solve = [&](auto &&self, Z i, S tails) -> void {\n\
    \            if (i == p.size()) {\n                best = std::min(best, tails.size());\n\
    \                return;\n            }\n            for (Z j = 0; j < tails.size();\
    \ j++)\n                if (tails[j] != p[i]) {\n                    S t = tails;\n\
    \                    t[j] = p[i];\n                    self(self, i + 1, t);\n\
    \                }\n            if (tails.size() < best)\n                self(self,\
    \ i + 1, tails + p[i]);\n        };\n        solve(solve, 0, \"\");\n        auto\
    \ w = alternating_subsequence_tracks(p);\n        assert(w);\n        std::map<Z,\
    \ char> tails;\n        for (Z i = 0; i < p.size(); i++) {\n            assert(!tails.count((*w)[i])\
    \ || tails[(*w)[i]] != p[i]);\n            tails[(*w)[i]] = p[i];\n        }\n\
    \        assert(tails.size() == best);\n        ++checks;\n    }\n    auto rom\
    \ = [](const S &s) -> std::int64_t {\n        constexpr std::array<int, 5> v{1,\
    \ 10, 100, 1000, 10000};\n        std::int64_t z = 0;\n        for (Z i = 0; i\
    \ < s.size(); i++) {\n            bool neg = false;\n            for (Z j = i\
    \ + 1; j < s.size(); j++)\n                neg = neg || s[j] > s[i];\n       \
    \     z += neg ? -v[s[i] - 'A'] : v[s[i] - 'A'];\n        }\n        return z;\n\
    \    };\n    auto candidates = words(4, \"ABCDE\");\n    for (auto &p : words(4,\
    \ \"ABDE\")) {\n        std::vector<std::int64_t> best(p.size() + 1, std::numeric_limits<std::int64_t>::min());\n\
    \        for (auto &q : candidates)\n            if (p.size() == q.size()) {\n\
    \                Z d = 0;\n                for (Z i = 0; i < p.size(); i++)\n\
    \                    d += p[i] != q[i];\n                for (auto k = d; k <=\
    \ p.size(); ++k)\n                    best[k] = std::max(best[k], rom(q));\n \
    \           }\n        for (Z k = 0; k <= p.size(); k++) {\n            assert(ranom_substitution_value(p,\
    \ k) == best[k]);\n            ++checks;\n        }\n    }\n    assert(!alternating_subsequence_tracks(\"\
    a\"));\n    assert(fresh_label_spacing(S(200000, 'a'), SIZE_MAX).size() == 199999);\n\
    \    std::cout << checks << \" independent comparisons passed\\n\";\n}\n"
  code: "#include \"../daily/string/RecursiveWordEdits.hpp\"\n#include \"../daily/string/NeighborWordReductions.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <map>\n#include <queue>\n\
    #include <random>\n#include <set>\nusing namespace eez::daily;\nusing S = std::string;\n\
    using Z = std::size_t;\nusing VS = std::vector<S>;\nVS words(unsigned hi, S a)\
    \ {\n    VS v{\"\"}, cur{\"\"};\n    while (hi--) {\n        VS next;\n      \
    \  for (auto &s : cur)\n            for (char c : a)\n                next.push_back(s\
    \ + c);\n        v.insert(v.end(), next.begin(), next.end());\n        cur = std::move(next);\n\
    \    }\n    return v;\n}\nbool sub(const S &a, const S &b) {\n    Z j = 0;\n \
    \   for (auto c : b)\n        if (j < a.size() && a[j] == c)\n            ++j;\n\
    \    return j == a.size();\n}\nint main() {\n    Z checks = 0;\n    auto ab =\
    \ words(7, \"AB\");\n    for (auto &p : words(3, \"AB\")) {\n        std::set<S>\
    \ reach{p};\n        std::queue<S> todo;\n        todo.push(p);\n        while\
    \ (!todo.empty()) {\n            auto s = todo.front();\n            todo.pop();\n\
    \            if (s.size() == 7)\n                continue;\n            auto t\
    \ = s + \"B\";\n            std::reverse(t.begin(), t.end());\n            for\
    \ (auto x : VS{s + \"A\", t})\n                if (reach.insert(x).second)\n \
    \                   todo.push(x);\n        }\n        for (auto &q : ab) {\n \
    \           auto w = append_ab_and_reverse_plan(p, q);\n            assert(bool(w)\
    \ == reach.count(q));\n            if (w) {\n                auto s = p;\n   \
    \             for (char c : *w) {\n                    s += c;\n             \
    \       if (c == 'B')\n                        std::reverse(s.begin(), s.end());\n\
    \                }\n                assert(s == q);\n            }\n         \
    \   ++checks;\n        }\n    }\n    std::map<S, std::map<S, Z>> memo;\n    auto\
    \ scr = [&](auto &&self, const S &p) -> const std::map<S, Z> & {\n        if (auto\
    \ it = memo.find(p); it != memo.end())\n            return it->second;\n     \
    \   auto &out = memo[p];\n        out[p] = 0;\n        for (Z k = 1; k < p.size();\
    \ k++) {\n            auto &a = self(self, p.substr(0, k));\n            auto\
    \ &b = self(self, p.substr(k));\n            for (auto &[u, x] : a)\n        \
    \        for (auto &[v, y] : b) {\n                    for (auto z : std::array<std::pair<S,\
    \ Z>, 2>{{{u + v, x + y}, {v + u, 1 + x + y}}}) {\n                        auto\
    \ [it, ins] = out.emplace(z);\n                        if (!ins)\n           \
    \                 it->second = std::min(it->second, z.second);\n             \
    \       }\n                }\n        }\n        return out;\n    };\n    auto\
    \ bin = words(6, \"ab\");\n    for (auto &p : bin) {\n        auto &opts = scr(scr,\
    \ p);\n        for (auto &q : bin)\n            if (q.size() == p.size()) {\n\
    \                auto w = minimum_scramble_swaps(p, q);\n                auto\
    \ it = opts.find(q);\n                assert(bool(w) == (it != opts.end()));\n\
    \                if (w)\n                    assert(*w == it->second);\n     \
    \           ++checks;\n            }\n    }\n    auto good = [&](auto &&self,\
    \ unsigned h, unsigned depth) -> VS {\n        if (depth == 0)\n            return\
    \ {S(1, char('a' + h))};\n        auto child = self(self, h + 1, depth - 1);\n\
    \        VS out;\n        S solid(1u << (depth - 1), char('a' + h));\n       \
    \ for (auto &s : child) {\n            out.push_back(solid + s);\n           \
    \ out.push_back(s + solid);\n        }\n        return out;\n    };\n    std::mt19937\
    \ gen(912);\n    for (unsigned depth = 0; depth <= 6; depth++) {\n        auto\
    \ candidates = good(good, 0, depth);\n        for (unsigned j = 0; j < 150; j++)\
    \ {\n            S p(1u << depth, 'a');\n            for (char &c : p)\n     \
    \           c = char('a' + gen() % 7);\n            auto w = good_halves_substitutions(p);\n\
    \            Z best = p.size();\n            for (auto &t : candidates) {\n  \
    \              Z d = 0;\n                for (Z i = 0; i < t.size(); i++)\n  \
    \                  d += t[i] != p[i];\n                best = std::min(best, d);\n\
    \            }\n            assert(best == w.substitutions &&\n              \
    \     std::find(candidates.begin(), candidates.end(), w.word) != candidates.end());\n\
    \            ++checks;\n        }\n    }\n    for (auto &p : bin)\n        for\
    \ (auto &q : words(4, \"ab\")) {\n            Z best = 999;\n            for (unsigned\
    \ m = 1; m < (1u << p.size()); ++m) {\n                S t;\n                for\
    \ (Z i = 0; i < p.size(); ++i)\n                    if (m >> i & 1)\n        \
    \                t += p[i];\n                if (!sub(t, q))\n               \
    \     best = std::min(best, t.size());\n            }\n            auto w = shortest_uncommon_selection(p,\
    \ q);\n            assert(bool(w) == (best != 999));\n            if (w) {\n \
    \               S s;\n                for (auto i : *w)\n                    s\
    \ += p[i];\n                assert(w->size() == best && !sub(s, q));\n       \
    \     }\n            ++checks;\n        }\n    auto tri = words(5, \"abc\");\n\
    \    for (auto &p : tri) {\n        std::set<S> fused{p}, removed{p};\n      \
    \  for (auto state : std::array<std::set<S> *, 2>{&fused, &removed}) {\n     \
    \       std::queue<S> todo;\n            todo.push(p);\n            while (!todo.empty())\
    \ {\n                auto s = todo.front();\n                todo.pop();\n   \
    \             for (Z j = 1; j < s.size(); ++j)\n                    if (s[j] !=\
    \ s[j - 1]) {\n                        auto t = s;\n                        if\
    \ (state == &fused)\n                            t.replace(j - 1, 2, 1, char('a'\
    \ + 3 - (s[j] - 'a') - (s[j - 1] - 'a')));\n                        else\n   \
    \                         t.erase(j - 1, 2);\n                        if (state->insert(t).second)\n\
    \                            todo.push(t);\n                    }\n          \
    \  }\n        }\n        for (auto &q : words(3, \"abc\")) {\n            auto\
    \ w = ternary_neighbor_merge(p, q);\n            assert(bool(w) == fused.count(q));\n\
    \            if (w) {\n                assert(w->size() == q.size());\n      \
    \          if (!w->empty())\n                    assert(w->back() == p.size());\n\
    \            }\n            ++checks;\n            auto r = adjacent_unlike_pair_erases(p,\
    \ q);\n            assert(bool(r) == removed.count(q));\n            if (r) {\n\
    \                S t;\n                for (auto i : *r)\n                   \
    \ t += p[i];\n                assert(t == q);\n            }\n            ++checks;\n\
    \        }\n        for (Z k = 0; k <= 5; k++) {\n            Z best = p.size();\n\
    \            for (unsigned m = 0; m < (1u << p.size()); ++m) {\n             \
    \   bool ok = true;\n                for (Z i = 0; i < p.size(); i++)\n      \
    \              if (!(m >> i & 1))\n                        for (Z j = i + 1; j\
    \ < p.size() && j - i <= k; j++)\n                            if (!(m >> j & 1)\
    \ && p[j] == p[i])\n                                ok = false;\n            \
    \    if (ok)\n                    best = std::min(best, Z(std::popcount(m)));\n\
    \            }\n            auto w = fresh_label_spacing(p, k);\n            assert(w.size()\
    \ == best);\n            ++checks;\n        }\n    }\n    for (auto &p : words(8,\
    \ \"abc\")) {\n        std::vector<Z> live, dead(p.size());\n        for (Z i\
    \ = 0; i < p.size(); i++)\n            live.push_back(i);\n        for (Z round\
    \ = 1;; round++) {\n            std::vector<Z> nxt;\n            for (Z j = 0;\
    \ j < live.size(); j++)\n                if ((j && p[live[j]] != p[live[j - 1]])\
    \ ||\n                    (j + 1 < live.size() && p[live[j]] != p[live[j + 1]]))\n\
    \                    dead[live[j]] = round;\n                else\n          \
    \          nxt.push_back(live[j]);\n            if (live == nxt)\n           \
    \     break;\n            live = std::move(nxt);\n        }\n        auto w =\
    \ color_boundary_erosion(p);\n        S s;\n        for (auto i : live)\n    \
    \        s += p[i];\n        assert(w.remaining == s && w.removed_at == dead);\n\
    \        ++checks;\n    }\n    for (auto &p : words(8, \"01\")) {\n        Z best\
    \ = p.size();\n        auto solve = [&](auto &&self, Z i, S tails) -> void {\n\
    \            if (i == p.size()) {\n                best = std::min(best, tails.size());\n\
    \                return;\n            }\n            for (Z j = 0; j < tails.size();\
    \ j++)\n                if (tails[j] != p[i]) {\n                    S t = tails;\n\
    \                    t[j] = p[i];\n                    self(self, i + 1, t);\n\
    \                }\n            if (tails.size() < best)\n                self(self,\
    \ i + 1, tails + p[i]);\n        };\n        solve(solve, 0, \"\");\n        auto\
    \ w = alternating_subsequence_tracks(p);\n        assert(w);\n        std::map<Z,\
    \ char> tails;\n        for (Z i = 0; i < p.size(); i++) {\n            assert(!tails.count((*w)[i])\
    \ || tails[(*w)[i]] != p[i]);\n            tails[(*w)[i]] = p[i];\n        }\n\
    \        assert(tails.size() == best);\n        ++checks;\n    }\n    auto rom\
    \ = [](const S &s) -> std::int64_t {\n        constexpr std::array<int, 5> v{1,\
    \ 10, 100, 1000, 10000};\n        std::int64_t z = 0;\n        for (Z i = 0; i\
    \ < s.size(); i++) {\n            bool neg = false;\n            for (Z j = i\
    \ + 1; j < s.size(); j++)\n                neg = neg || s[j] > s[i];\n       \
    \     z += neg ? -v[s[i] - 'A'] : v[s[i] - 'A'];\n        }\n        return z;\n\
    \    };\n    auto candidates = words(4, \"ABCDE\");\n    for (auto &p : words(4,\
    \ \"ABDE\")) {\n        std::vector<std::int64_t> best(p.size() + 1, std::numeric_limits<std::int64_t>::min());\n\
    \        for (auto &q : candidates)\n            if (p.size() == q.size()) {\n\
    \                Z d = 0;\n                for (Z i = 0; i < p.size(); i++)\n\
    \                    d += p[i] != q[i];\n                for (auto k = d; k <=\
    \ p.size(); ++k)\n                    best[k] = std::max(best[k], rom(q));\n \
    \           }\n        for (Z k = 0; k <= p.size(); k++) {\n            assert(ranom_substitution_value(p,\
    \ k) == best[k]);\n            ++checks;\n        }\n    }\n    assert(!alternating_subsequence_tracks(\"\
    a\"));\n    assert(fresh_label_spacing(S(200000, 'a'), SIZE_MAX).size() == 199999);\n\
    \    std::cout << checks << \" independent comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/string/RecursiveWordEdits.hpp
  - daily/string/NeighborWordReductions.hpp
  isVerificationFile: false
  path: tests/fixed_string_operations_08.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:25:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fixed_string_operations_08.cpp
layout: document
redirect_from:
- /library/tests/fixed_string_operations_08.cpp
- /library/tests/fixed_string_operations_08.cpp.html
title: tests/fixed_string_operations_08.cpp
---
