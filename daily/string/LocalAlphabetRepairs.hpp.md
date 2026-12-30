---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/fixed_string_operations_10.cpp
    title: tests/fixed_string_operations_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/LocalAlphabetRepairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/LocalAlphabetRepairs.hpp
  bundledCode: "#line 2 \"daily/string/LocalAlphabetRepairs.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/string/LocalAlphabetRepairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/LocalAlphabetRepairs.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct BinaryRunRepair {\n    std::size_t max_run;\n    std::vector<std::size_t>\
    \ flips;\n};\ninline BinaryRunRepair minimize_binary_max_run(std::string_view\
    \ p, std::size_t k) {\n    for (char c : p)\n        if (c != '0' && c != '1')\n\
    \            throw std::invalid_argument(\"binary string required\");\n    const\
    \ auto n = p.size();\n    if (!n)\n        return {0, {}};\n    std::size_t even\
    \ = 0;\n    for (std::size_t i = 0; i < n; ++i)\n        even += p[i] != char('0'\
    \ + int(i % 2));\n    if (std::min(even, n - even) <= k) {\n        BinaryRunRepair\
    \ out{1, {}};\n        int first = even > n - even;\n        for (std::size_t\
    \ i = 0; i < n; ++i)\n            if (p[i] != char('0' + (first ^ int(i % 2))))\n\
    \                out.flips.push_back(i);\n        return out;\n    }\n    auto\
    \ runs = [&](auto visit) {\n        for (std::size_t l = 0; l < n;) {\n      \
    \      auto r = l + 1;\n            while (r < n && p[r] == p[l])\n          \
    \      ++r;\n            visit(l, r);\n            l = r;\n        }\n    };\n\
    \    auto needed = [&](std::size_t b) {\n        std::size_t z = 0;\n        runs([&](auto\
    \ l, auto r) { z += (r - l) / (b + 1); });\n        return z;\n    };\n    std::size_t\
    \ lo = 2, hi = n;\n    while (lo < hi) {\n        auto mid = lo + (hi - lo) /\
    \ 2;\n        if (needed(mid) <= k)\n            hi = mid;\n        else\n   \
    \         lo = mid + 1;\n    }\n    BinaryRunRepair out{lo, {}};\n    runs([&](auto\
    \ l, auto r) {\n        auto num = (r - l) / (lo + 1);\n        for (std::size_t\
    \ t = 1; t <= num; ++t) {\n            auto at = l + t * (lo + 1) - 1;\n     \
    \       out.flips.push_back(at - (at == r - 1));\n        }\n    });\n    return\
    \ out;\n}\n// Take bytes only from the two ends. Quota is a bag, e.g. \"aab\"\
    \ means at least 2 a's and 1 b.\nstruct EndQuotaPlan {\n    std::size_t left,\
    \ right;\n};\ninline std::optional<EndQuotaPlan> minimum_end_quota(std::string_view\
    \ p, std::string_view quota) {\n    std::array<std::size_t, 256> limit{}, now{};\n\
    \    for (unsigned char c : p)\n        ++limit[c];\n    for (unsigned char c\
    \ : quota) {\n        if (!limit[c])\n            return std::nullopt;\n     \
    \   --limit[c];\n    }\n    const auto n = p.size();\n    EndQuotaPlan best{0,\
    \ n};\n    std::size_t l = 0;\n    for (std::size_t r = 0; r < n; ++r) {\n   \
    \     auto c = static_cast<unsigned char>(p[r]);\n        ++now[c];\n        while\
    \ (now[c] > limit[c])\n            --now[static_cast<unsigned char>(p[l++])];\n\
    \        if (r + 1 - l > n - best.left - best.right)\n            best = {l, n\
    \ - 1 - r};\n    }\n    return best;\n}\nstruct TransitionFill {\n    std::int64_t\
    \ cost;\n    std::string word;\n};\ninline TransitionFill fill_directional_transitions(std::string_view\
    \ p, std::int32_t cj, std::int32_t jc) {\n    if (p.size() > std::size_t(INT32_MAX))\n\
    \        throw std::length_error(\"transition length\");\n    auto n = p.size();\n\
    \    if (!n)\n        return {0, {}};\n    std::vector<std::array<unsigned char,\
    \ 2>> par(n);\n    constexpr auto inf = INT64_MAX;\n    std::array<std::int64_t,\
    \ 2> d{0, 0};\n    for (std::size_t i = 0; i < n; ++i) {\n        if (p[i] !=\
    \ 'C' && p[i] != 'J' && p[i] != '?')\n            throw std::invalid_argument(\"\
    C,J,? required\");\n        std::array<std::int64_t, 2> g{inf, inf};\n       \
    \ for (int z = 0; z < 2; ++z)\n            if (p[i] == '?' || p[i] == (z ? 'J'\
    \ : 'C')) {\n                for (int a = 0; a < 2; ++a)\n                   \
    \ if (d[a] != inf) {\n                        auto val = d[a] + ((i && a != z)\
    \ ? (a ? jc : cj) : 0);\n                        if (val < g[z]) {\n         \
    \                   g[z] = val;\n                            par[i][z] = static_cast<unsigned\
    \ char>(a);\n                        }\n                    }\n            }\n\
    \        d = g;\n    }\n    int z = d[1] < d[0];\n    TransitionFill out{d[z],\
    \ std::string(p)};\n    for (auto i = n; i--;) {\n        out.word[i] = z ? 'J'\
    \ : 'C';\n        z = par[i][z];\n    }\n    return out;\n}\n// Valid words do\
    \ not repeat the previous one or two letters. Alphabet is a..a+k-1.\ninline std::optional<std::string>\
    \ next_two_back_distinct(std::string_view p, int k) {\n    if (k < 1 || k > 26)\n\
    \        throw std::invalid_argument(\"alphabet size\");\n    std::string s(p);\n\
    \    auto ok = [&](std::size_t i, int c) { return (!i || s[i - 1] != c) && (i\
    \ < 2 || s[i - 2] != c); };\n    for (std::size_t i = 0; i < s.size(); ++i)\n\
    \        if (s[i] < 'a' || s[i] >= 'a' + k || !ok(i, s[i]))\n            throw\
    \ std::invalid_argument(\"invalid input word\");\n    for (auto i = s.size();\
    \ i--;) {\n        for (int c = p[i] + 1; c < 'a' + k; ++c)\n            if (ok(i,\
    \ c)) {\n                s[i] = static_cast<char>(c);\n                bool possible\
    \ = true;\n                for (auto j = i + 1; j < s.size(); ++j) {\n       \
    \             int x = 'a';\n                    while (x < 'a' + k && !ok(j, x))\n\
    \                        ++x;\n                    if (x == 'a' + k) {\n     \
    \                   possible = false;\n                        break;\n      \
    \              }\n                    s[j] = static_cast<char>(x);\n         \
    \       }\n                if (possible)\n                    return s;\n    \
    \        }\n    }\n    return std::nullopt;\n}\nstruct CaptionRepair {\n    std::size_t\
    \ cost;\n    std::string word;\n};\n// Cost is the number of unit steps along\
    \ a..z. Every final run has length at least three.\ninline std::optional<CaptionRepair>\
    \ minimum_good_caption(std::string_view p, std::size_t cap = 20000000) {\n   \
    \ for (char c : p)\n        if (c < 'a' || c > 'z')\n            throw std::invalid_argument(\"\
    lowercase letters required\");\n    const auto n = p.size();\n    if (!n)\n  \
    \      return CaptionRepair{0, {}};\n    if (n < 3)\n        return std::nullopt;\n\
    \    if (n > cap / 78 || n > std::numeric_limits<std::size_t>::max() / 26)\n \
    \       throw std::length_error(\"caption cap\");\n    const auto inf = 26 * n\
    \ + 1;\n    std::vector<unsigned char> action(n * 78);\n    std::array<std::size_t,\
    \ 78> d, g;\n    for (int a = 0; a < 26; ++a) {\n        d[a * 3] = d[a * 3 +\
    \ 1] = inf;\n        d[a * 3 + 2] = 0;\n    }\n    using P = std::pair<std::size_t,\
    \ int>;\n    P start{};\n    for (auto i = n; i--;) {\n        const int src =\
    \ p[i] - 'a';\n        auto diff = [&](int c) { return std::size_t(c > src ? c\
    \ - src : src - c); };\n        P best{inf, 26}, second{inf, 26};\n        for\
    \ (int a = 0; a < 26; ++a) {\n            P v{std::min(inf, d[a * 3] + diff(a)),\
    \ a};\n            if (v < best) {\n                second = best;\n         \
    \       best = v;\n            } else if (v < second)\n                second\
    \ = v;\n        }\n        if (!i)\n            start = best;\n        for (int\
    \ a = 0; a < 26; ++a)\n            for (int run = 0; run < 3; ++run) {\n     \
    \           auto u = a * 3 + run;\n                P candidate{std::min(inf, d[a\
    \ * 3 + std::min(2, run + 1)] + diff(a)), a};\n                if (run == 2)\n\
    \                    candidate = std::min(candidate, best.second == a ? second\
    \ : best);\n                g[u] = candidate.first;\n                action[i\
    \ * 78 + u] = static_cast<unsigned char>(candidate.second);\n            }\n \
    \       d = g;\n    }\n    CaptionRepair out{start.first, std::string(1, char('a'\
    \ + start.second))};\n    int a = start.second, run = 0;\n    for (std::size_t\
    \ i = 1; i < n; ++i) {\n        int c = action[i * 78 + a * 3 + run];\n      \
    \  out.word.push_back(char('a' + c));\n        run = (a == c) ? std::min(2, run\
    \ + 1) : 0;\n        a = c;\n    }\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/string/LocalAlphabetRepairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/LocalAlphabetRepairs.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct BinaryRunRepair {\n    std::size_t max_run;\n    std::vector<std::size_t>\
    \ flips;\n};\ninline BinaryRunRepair minimize_binary_max_run(std::string_view\
    \ p, std::size_t k) {\n    for (char c : p)\n        if (c != '0' && c != '1')\n\
    \            throw std::invalid_argument(\"binary string required\");\n    const\
    \ auto n = p.size();\n    if (!n)\n        return {0, {}};\n    std::size_t even\
    \ = 0;\n    for (std::size_t i = 0; i < n; ++i)\n        even += p[i] != char('0'\
    \ + int(i % 2));\n    if (std::min(even, n - even) <= k) {\n        BinaryRunRepair\
    \ out{1, {}};\n        int first = even > n - even;\n        for (std::size_t\
    \ i = 0; i < n; ++i)\n            if (p[i] != char('0' + (first ^ int(i % 2))))\n\
    \                out.flips.push_back(i);\n        return out;\n    }\n    auto\
    \ runs = [&](auto visit) {\n        for (std::size_t l = 0; l < n;) {\n      \
    \      auto r = l + 1;\n            while (r < n && p[r] == p[l])\n          \
    \      ++r;\n            visit(l, r);\n            l = r;\n        }\n    };\n\
    \    auto needed = [&](std::size_t b) {\n        std::size_t z = 0;\n        runs([&](auto\
    \ l, auto r) { z += (r - l) / (b + 1); });\n        return z;\n    };\n    std::size_t\
    \ lo = 2, hi = n;\n    while (lo < hi) {\n        auto mid = lo + (hi - lo) /\
    \ 2;\n        if (needed(mid) <= k)\n            hi = mid;\n        else\n   \
    \         lo = mid + 1;\n    }\n    BinaryRunRepair out{lo, {}};\n    runs([&](auto\
    \ l, auto r) {\n        auto num = (r - l) / (lo + 1);\n        for (std::size_t\
    \ t = 1; t <= num; ++t) {\n            auto at = l + t * (lo + 1) - 1;\n     \
    \       out.flips.push_back(at - (at == r - 1));\n        }\n    });\n    return\
    \ out;\n}\n// Take bytes only from the two ends. Quota is a bag, e.g. \"aab\"\
    \ means at least 2 a's and 1 b.\nstruct EndQuotaPlan {\n    std::size_t left,\
    \ right;\n};\ninline std::optional<EndQuotaPlan> minimum_end_quota(std::string_view\
    \ p, std::string_view quota) {\n    std::array<std::size_t, 256> limit{}, now{};\n\
    \    for (unsigned char c : p)\n        ++limit[c];\n    for (unsigned char c\
    \ : quota) {\n        if (!limit[c])\n            return std::nullopt;\n     \
    \   --limit[c];\n    }\n    const auto n = p.size();\n    EndQuotaPlan best{0,\
    \ n};\n    std::size_t l = 0;\n    for (std::size_t r = 0; r < n; ++r) {\n   \
    \     auto c = static_cast<unsigned char>(p[r]);\n        ++now[c];\n        while\
    \ (now[c] > limit[c])\n            --now[static_cast<unsigned char>(p[l++])];\n\
    \        if (r + 1 - l > n - best.left - best.right)\n            best = {l, n\
    \ - 1 - r};\n    }\n    return best;\n}\nstruct TransitionFill {\n    std::int64_t\
    \ cost;\n    std::string word;\n};\ninline TransitionFill fill_directional_transitions(std::string_view\
    \ p, std::int32_t cj, std::int32_t jc) {\n    if (p.size() > std::size_t(INT32_MAX))\n\
    \        throw std::length_error(\"transition length\");\n    auto n = p.size();\n\
    \    if (!n)\n        return {0, {}};\n    std::vector<std::array<unsigned char,\
    \ 2>> par(n);\n    constexpr auto inf = INT64_MAX;\n    std::array<std::int64_t,\
    \ 2> d{0, 0};\n    for (std::size_t i = 0; i < n; ++i) {\n        if (p[i] !=\
    \ 'C' && p[i] != 'J' && p[i] != '?')\n            throw std::invalid_argument(\"\
    C,J,? required\");\n        std::array<std::int64_t, 2> g{inf, inf};\n       \
    \ for (int z = 0; z < 2; ++z)\n            if (p[i] == '?' || p[i] == (z ? 'J'\
    \ : 'C')) {\n                for (int a = 0; a < 2; ++a)\n                   \
    \ if (d[a] != inf) {\n                        auto val = d[a] + ((i && a != z)\
    \ ? (a ? jc : cj) : 0);\n                        if (val < g[z]) {\n         \
    \                   g[z] = val;\n                            par[i][z] = static_cast<unsigned\
    \ char>(a);\n                        }\n                    }\n            }\n\
    \        d = g;\n    }\n    int z = d[1] < d[0];\n    TransitionFill out{d[z],\
    \ std::string(p)};\n    for (auto i = n; i--;) {\n        out.word[i] = z ? 'J'\
    \ : 'C';\n        z = par[i][z];\n    }\n    return out;\n}\n// Valid words do\
    \ not repeat the previous one or two letters. Alphabet is a..a+k-1.\ninline std::optional<std::string>\
    \ next_two_back_distinct(std::string_view p, int k) {\n    if (k < 1 || k > 26)\n\
    \        throw std::invalid_argument(\"alphabet size\");\n    std::string s(p);\n\
    \    auto ok = [&](std::size_t i, int c) { return (!i || s[i - 1] != c) && (i\
    \ < 2 || s[i - 2] != c); };\n    for (std::size_t i = 0; i < s.size(); ++i)\n\
    \        if (s[i] < 'a' || s[i] >= 'a' + k || !ok(i, s[i]))\n            throw\
    \ std::invalid_argument(\"invalid input word\");\n    for (auto i = s.size();\
    \ i--;) {\n        for (int c = p[i] + 1; c < 'a' + k; ++c)\n            if (ok(i,\
    \ c)) {\n                s[i] = static_cast<char>(c);\n                bool possible\
    \ = true;\n                for (auto j = i + 1; j < s.size(); ++j) {\n       \
    \             int x = 'a';\n                    while (x < 'a' + k && !ok(j, x))\n\
    \                        ++x;\n                    if (x == 'a' + k) {\n     \
    \                   possible = false;\n                        break;\n      \
    \              }\n                    s[j] = static_cast<char>(x);\n         \
    \       }\n                if (possible)\n                    return s;\n    \
    \        }\n    }\n    return std::nullopt;\n}\nstruct CaptionRepair {\n    std::size_t\
    \ cost;\n    std::string word;\n};\n// Cost is the number of unit steps along\
    \ a..z. Every final run has length at least three.\ninline std::optional<CaptionRepair>\
    \ minimum_good_caption(std::string_view p, std::size_t cap = 20000000) {\n   \
    \ for (char c : p)\n        if (c < 'a' || c > 'z')\n            throw std::invalid_argument(\"\
    lowercase letters required\");\n    const auto n = p.size();\n    if (!n)\n  \
    \      return CaptionRepair{0, {}};\n    if (n < 3)\n        return std::nullopt;\n\
    \    if (n > cap / 78 || n > std::numeric_limits<std::size_t>::max() / 26)\n \
    \       throw std::length_error(\"caption cap\");\n    const auto inf = 26 * n\
    \ + 1;\n    std::vector<unsigned char> action(n * 78);\n    std::array<std::size_t,\
    \ 78> d, g;\n    for (int a = 0; a < 26; ++a) {\n        d[a * 3] = d[a * 3 +\
    \ 1] = inf;\n        d[a * 3 + 2] = 0;\n    }\n    using P = std::pair<std::size_t,\
    \ int>;\n    P start{};\n    for (auto i = n; i--;) {\n        const int src =\
    \ p[i] - 'a';\n        auto diff = [&](int c) { return std::size_t(c > src ? c\
    \ - src : src - c); };\n        P best{inf, 26}, second{inf, 26};\n        for\
    \ (int a = 0; a < 26; ++a) {\n            P v{std::min(inf, d[a * 3] + diff(a)),\
    \ a};\n            if (v < best) {\n                second = best;\n         \
    \       best = v;\n            } else if (v < second)\n                second\
    \ = v;\n        }\n        if (!i)\n            start = best;\n        for (int\
    \ a = 0; a < 26; ++a)\n            for (int run = 0; run < 3; ++run) {\n     \
    \           auto u = a * 3 + run;\n                P candidate{std::min(inf, d[a\
    \ * 3 + std::min(2, run + 1)] + diff(a)), a};\n                if (run == 2)\n\
    \                    candidate = std::min(candidate, best.second == a ? second\
    \ : best);\n                g[u] = candidate.first;\n                action[i\
    \ * 78 + u] = static_cast<unsigned char>(candidate.second);\n            }\n \
    \       d = g;\n    }\n    CaptionRepair out{start.first, std::string(1, char('a'\
    \ + start.second))};\n    int a = start.second, run = 0;\n    for (std::size_t\
    \ i = 1; i < n; ++i) {\n        int c = action[i * 78 + a * 3 + run];\n      \
    \  out.word.push_back(char('a' + c));\n        run = (a == c) ? std::min(2, run\
    \ + 1) : 0;\n        a = c;\n    }\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/LocalAlphabetRepairs.hpp
  requiredBy:
  - tests/fixed_string_operations_10.cpp
  timestamp: '2026-12-25 02:25:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/LocalAlphabetRepairs.hpp
layout: document
title: "\u540C\u5B57\u9023\u7D9A\u9577\u30FB\u96A3\u63A5\u6587\u5B57\u5236\u7D04\u3068\
  \u8F9E\u66F8\u9806\u7DE8\u96C6"
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="text-minimax-binary-run-flips"></a>

## 最大の連続長を抑えるビット反転

二値列と点反転の予算に対し、同一ビットの連続長の最大値を最小化する。

- **API:** `minimize_binary_max_run(p,k)`。高々 k 個の位置を反転する。空列は最大長0。
- **根拠:** 上限1では交互列2種の距離を調べる。上限 $b\ge2$ では元の長さ $r$ の run に $\lfloor r/(b+1)\rfloor$ 回が必要。内部でその間隔で反転し、最後が端なら1つ内側にずらせるので十分。
- **計算量:** $O(N\log N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-shortest-two-end-quota"></a>

## 各文字の必要個数を満たす最小接頭辞・接尾辞取得数

列と必要な文字の多重集合に対し、左右の端から最少何文字を取れば必要個数を満たすか求める。

- **API:** `minimum_end_quota(p, quota)`。余分に取る文字を許す。返す2区間は重ならない。
- **根拠:** 残す区間については各個数が「総数−必要数」以下であればよい。右端を伸ばし、超過した文字があれば左端を詰める。
- **計算量:** $O(N+M)$ 時間、$O(1)$ 補助空間。

<a id="text-directional-transition-fill"></a>

## 隣接文字の遷移費用の総和を最小化するワイルドカード補完

C・J・? からなる列と向き別の料金に対し、全ての穴を埋める最小遷移費用を求める。

- **API:** `fill_directional_transitions(p,cj,jc)`。連続 CJ は cj、JC は jc。負料金可、どちらも int32_t。長さは INT32_MAX 以下。
- **根拠:** 末尾の文字2状態で最小費用を更新する。各遷移コストは直前の1文字だけで確定する。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-next-two-back-distinct"></a>

## 直前2文字を繰り返さない列の辞書順次候補

直前1・2文字のどちらとも異なる文字からなる列に対し、同じ条件と長さを保つ次の列を求める。

- **API:** `next_two_back_distinct(p,k)`。最初の k 英小文字、$1\le k\le26$。元の列が違反すると invalid_argument。
- **根拠:** 変更位置を右から探し、その位置だけ大きくして後方を最小にする。3文字以上ならどの有効な接頭辞も延長できる。
- **計算量:** $O(NK)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-neighbor-letter-caption"></a>

## 各極大同字連続区間を長さ3以上にする最小文字シフト費用

英小文字列に対し、アルファベットで隣の文字へ置換し、同じ文字の連続部分を全て長さ3以上にする。

- **API:** `minimum_good_caption(p,cap=20000000)`。端をまたぐ a↔z の置換は不可。解なしは nullopt、復元表の上限超過は length_error。
- **根拠:** 直前の文字とrun長（3以上は同一）を状態とする。文字を変える候補の上位2件を位置ごとに共有し、同点は現在の文字が小さい候補を選ぶ。
- **計算量:** 英字数を $A=26$ として $O(AN)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/string/LocalAlphabetRepairs.hpp"
#include <cassert>
int main() {
    { auto x=eez::daily::minimize_binary_max_run("000001",1);assert(x.max_run==2); }
    { auto x=eez::daily::minimum_end_quota("aaabcc","ac");assert(x&&x->left+x->right==2); }
    { auto x=eez::daily::fill_directional_transitions("C?J",2,3);assert(x.cost==2); }
    { assert(eez::daily::next_two_back_distinct("ab",3)=="ac"); }
    { auto x=eez::daily::minimum_good_caption("cdb");assert(x&&x->cost==2&&x->word=="ccc"); }
}
~~~
