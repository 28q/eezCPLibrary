---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/fixed_string_operations_09.cpp
    title: tests/fixed_string_operations_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordPrograms.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordPrograms.hpp
  bundledCode: "#line 2 \"daily/string/WordPrograms.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordPrograms.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <deque>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nnamespace word_program_detail {\ninline std::size_t\
    \ cells(std::size_t n, std::size_t m, std::size_t limit) {\n    if (n && m > limit\
    \ / n)\n        throw std::length_error(\"word program table cap\");\n    return\
    \ n * m;\n}\n} // namespace word_program_detail\n// LC471: concatenate lowercase\
    \ literals and decimal repetitions k[body], k>=2.\ninline std::string shortest_repeat_encoding(std::string_view\
    \ p, std::size_t max_n = 160) {\n    for (char c : p)\n        if (c < 'a' ||\
    \ c > 'z')\n            throw std::invalid_argument(\"lowercase letters required\"\
    );\n    const auto n = p.size();\n    if (n > max_n)\n        throw std::length_error(\"\
    encoding cap\");\n    if (!n)\n        return {};\n    const auto w = n + 1;\n\
    \    std::vector<std::string> d(word_program_detail::cells(w, w, std::numeric_limits<std::size_t>::max()));\n\
    \    auto at = [&](std::size_t i, std::size_t j) -> std::string & { return d[i\
    \ * w + j]; };\n    for (std::size_t len = 1; len <= n; ++len)\n        for (std::size_t\
    \ i = 0; i + len <= n; ++i) {\n            auto j = i + len;\n            auto\
    \ &best = at(i, j);\n            best = p.substr(i, len);\n            for (std::size_t\
    \ k = i + 1; k < j; ++k)\n                if (at(i, k).size() + at(k, j).size()\
    \ < best.size())\n                    best = at(i, k) + at(k, j);\n          \
    \  for (std::size_t k = 1; k <= len / 2; ++k)\n                if (len % k ==\
    \ 0 && p.substr(i, len - k) == p.substr(i + k, len - k)) {\n                 \
    \   auto t = std::to_string(len / k) + \"[\" + at(i, i + k) + \"]\";\n       \
    \             if (t.size() < best.size())\n                        best = std::move(t);\n\
    \                }\n        }\n    return at(0, n);\n}\n// Append one lowercase\
    \ character or repeat the entire nonempty tape by a digit 2..9.\ninline std::optional<char>\
    \ copied_tape_byte(std::string_view commands, std::uint64_t k) {\n    if (!k)\n\
    \        throw std::invalid_argument(\"index is one-based\");\n    bool any =\
    \ false;\n    for (char c : commands) {\n        if (c >= 'a' && c <= 'z')\n \
    \           any = true;\n        else if (c < '2' || c > '9' || !any)\n      \
    \      throw std::invalid_argument(\"bad tape command\");\n    }\n    std::vector<std::uint64_t>\
    \ before;\n    std::uint64_t n = 0;\n    for (char c : commands) {\n        before.push_back(n);\n\
    \        if (c >= 'a') {\n            ++n;\n        } else {\n            auto\
    \ d = std::uint64_t(c - '0');\n            n = n > (k - 1) / d ? k : n * d;\n\
    \        }\n        if (n >= k)\n            break;\n    }\n    if (n < k)\n \
    \       return std::nullopt;\n    for (auto j = before.size(); j--;) {\n     \
    \   auto n0 = before[j];\n        if (commands[j] >= 'a') {\n            if (k\
    \ > n0)\n                return commands[j];\n        } else\n            k =\
    \ (k - 1) % n0 + 1;\n    }\n    throw std::logic_error(\"unreachable\");\n}\n\
    // Shortest word accepted by both literal / ? / * patterns over a fixed alphabet.\n\
    inline std::optional<std::string> shortest_common_glob_word(std::string_view p,\
    \ std::string_view q,\n                                                      \
    \      std::string_view alphabet,\n                                          \
    \                  std::size_t cap = 2000000) {\n    const auto n = p.size(),\
    \ m = q.size(), w = m + 1, tot = word_program_detail::cells(n + 1, w, cap);\n\
    \    std::array<bool, 256> letters{};\n    for (unsigned char c : alphabet)\n\
    \        letters[c] = true;\n    const auto inf = std::numeric_limits<std::size_t>::max();\n\
    \    std::vector<std::size_t> d(tot, inf), prev(tot);\n    std::vector<int> edge(tot,\
    \ -1);\n    std::deque<std::size_t> dq{0};\n    d[0] = 0;\n    while (!dq.empty())\
    \ {\n        auto u = dq.front();\n        dq.pop_front();\n        auto i = u\
    \ / w, j = u % w;\n        auto relax = [&](std::size_t v, int c) {\n        \
    \    auto z = d[u] + (c >= 0);\n            if (z >= d[v])\n                return;\n\
    \            d[v] = z;\n            prev[v] = u;\n            edge[v] = c;\n \
    \           if (c < 0)\n                dq.push_front(v);\n            else\n\
    \                dq.push_back(v);\n        };\n        if (i < n && p[i] == '*')\n\
    \            relax(u + w, -1);\n        if (j < m && q[j] == '*')\n          \
    \  relax(u + 1, -1);\n        if (i == n || j == m)\n            continue;\n \
    \       bool a = p[i] == '*' || p[i] == '?', b = q[j] == '*' || q[j] == '?';\n\
    \        int c = -1;\n        if (a && b) {\n            if (!alphabet.empty())\n\
    \                c = static_cast<unsigned char>(alphabet[0]);\n        } else\
    \ if (a || b || p[i] == q[j]) {\n            auto x = static_cast<unsigned char>(a\
    \ ? q[j] : p[i]);\n            if (letters[x])\n                c = x;\n     \
    \   }\n        if (c >= 0)\n            relax((i + (p[i] != '*')) * w + j + (q[j]\
    \ != '*'), c);\n    }\n    auto u = tot - 1;\n    if (d[u] == inf)\n        return\
    \ std::nullopt;\n    std::string out;\n    while (u) {\n        if (edge[u] >=\
    \ 0)\n            out.push_back(static_cast<char>(edge[u]));\n        u = prev[u];\n\
    \    }\n    std::reverse(out.begin(), out.end());\n    return out;\n}\nstruct\
    \ WordActorPlan {\n    std::size_t actors = 0;\n    std::vector<std::size_t> actor_at;\n\
    };\ninline std::optional<WordActorPlan> word_actor_schedule(std::string_view stream,\
    \ std::string_view word) {\n    if (word.empty())\n        throw std::invalid_argument(\"\
    nonempty actor word required\");\n    std::array<int, 256> ix;\n    ix.fill(-1);\n\
    \    for (std::size_t i = 0; i < word.size(); ++i) {\n        auto x = static_cast<unsigned\
    \ char>(word[i]);\n        if (ix[x] >= 0)\n            throw std::invalid_argument(\"\
    actor word letters must be distinct\");\n        ix[x] = static_cast<int>(i);\n\
    \    }\n    std::vector<std::vector<std::size_t>> wait(word.size());\n    std::vector<std::size_t>\
    \ idle;\n    WordActorPlan out;\n    for (unsigned char c : stream) {\n      \
    \  int j = ix[c];\n        if (j < 0)\n            return std::nullopt;\n    \
    \    std::size_t id;\n        if (j == 0) {\n            if (idle.empty())\n \
    \               id = out.actors++;\n            else {\n                id = idle.back();\n\
    \                idle.pop_back();\n            }\n        } else {\n         \
    \   if (wait[j].empty())\n                return std::nullopt;\n            id\
    \ = wait[j].back();\n            wait[j].pop_back();\n        }\n        out.actor_at.push_back(id);\n\
    \        if (std::size_t(j) + 1 == word.size())\n            idle.push_back(id);\n\
    \        else\n            wait[j + 1].push_back(id);\n    }\n    if (idle.size()\
    \ != out.actors)\n        return std::nullopt;\n    return out;\n}\n// Insert\
    \ into P to ensure that every length-k word on the alphabet is a subsequence.\n\
    struct UniversalInsertions {\n    std::size_t insertions = 0;\n    std::string\
    \ word;\n};\ninline UniversalInsertions insert_for_subsequence_universality(std::string_view\
    \ p, std::string_view alphabet,\n                                            \
    \                   std::size_t k,\n                                         \
    \                      std::size_t work_cap = 10000000) {\n    std::array<bool,\
    \ 256> has{};\n    for (unsigned char c : alphabet) {\n        if (has[c])\n \
    \           throw std::invalid_argument(\"duplicate alphabet letter\");\n    \
    \    has[c] = true;\n    }\n    for (unsigned char c : p)\n        if (!has[c])\n\
    \            throw std::invalid_argument(\"outside alphabet\");\n    if (!k ||\
    \ alphabet.empty())\n        return {0, std::string(p)};\n    const auto n = p.size(),\
    \ w = n + 1, s = alphabet.size(), lim = std::numeric_limits<std::size_t>::max();\n\
    \    if (k > (lim - n) / s)\n        throw std::length_error(\"result size\");\n\
    \    word_program_detail::cells(word_program_detail::cells(k, w, work_cap), w,\
    \ work_cap);\n    std::vector<std::size_t> dp(w, lim), next(w), parent(k * w);\n\
    \    dp[0] = 0;\n    for (std::size_t t = 0; t < k; ++t) {\n        std::fill(next.begin(),\
    \ next.end(), lim);\n        for (std::size_t l = 0; l <= n; ++l)\n          \
    \  if (dp[l] != lim) {\n                std::array<bool, 256> seen{};\n      \
    \          std::size_t missing = s;\n                for (std::size_t r = l;;\
    \ ++r) {\n                    auto z = dp[l] + missing;\n                    if\
    \ (z < next[r]) {\n                        next[r] = z;\n                    \
    \    parent[t * w + r] = l;\n                    }\n                    if (r\
    \ == n)\n                        break;\n                    auto c = static_cast<unsigned\
    \ char>(p[r]);\n                    if (!seen[c]) {\n                        seen[c]\
    \ = true;\n                        --missing;\n                    }\n       \
    \         }\n            }\n        dp.swap(next);\n    }\n    std::vector<std::size_t>\
    \ cuts(k + 1);\n    cuts[k] = n;\n    for (auto t = k; t--;)\n        cuts[t]\
    \ = parent[t * w + cuts[t + 1]];\n    UniversalInsertions out{dp[n], {}};\n  \
    \  for (std::size_t t = 0; t < k; ++t) {\n        auto block = p.substr(cuts[t],\
    \ cuts[t + 1] - cuts[t]);\n        out.word += block;\n        std::array<bool,\
    \ 256> seen{};\n        for (unsigned char c : block)\n            seen[c] = true;\n\
    \        for (unsigned char c : alphabet)\n            if (!seen[c])\n       \
    \         out.word.push_back(static_cast<char>(c));\n    }\n    return out;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordPrograms.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordPrograms.hpp.html\n#include\
    \ <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <deque>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\n\nnamespace word_program_detail {\ninline std::size_t\
    \ cells(std::size_t n, std::size_t m, std::size_t limit) {\n    if (n && m > limit\
    \ / n)\n        throw std::length_error(\"word program table cap\");\n    return\
    \ n * m;\n}\n} // namespace word_program_detail\n// LC471: concatenate lowercase\
    \ literals and decimal repetitions k[body], k>=2.\ninline std::string shortest_repeat_encoding(std::string_view\
    \ p, std::size_t max_n = 160) {\n    for (char c : p)\n        if (c < 'a' ||\
    \ c > 'z')\n            throw std::invalid_argument(\"lowercase letters required\"\
    );\n    const auto n = p.size();\n    if (n > max_n)\n        throw std::length_error(\"\
    encoding cap\");\n    if (!n)\n        return {};\n    const auto w = n + 1;\n\
    \    std::vector<std::string> d(word_program_detail::cells(w, w, std::numeric_limits<std::size_t>::max()));\n\
    \    auto at = [&](std::size_t i, std::size_t j) -> std::string & { return d[i\
    \ * w + j]; };\n    for (std::size_t len = 1; len <= n; ++len)\n        for (std::size_t\
    \ i = 0; i + len <= n; ++i) {\n            auto j = i + len;\n            auto\
    \ &best = at(i, j);\n            best = p.substr(i, len);\n            for (std::size_t\
    \ k = i + 1; k < j; ++k)\n                if (at(i, k).size() + at(k, j).size()\
    \ < best.size())\n                    best = at(i, k) + at(k, j);\n          \
    \  for (std::size_t k = 1; k <= len / 2; ++k)\n                if (len % k ==\
    \ 0 && p.substr(i, len - k) == p.substr(i + k, len - k)) {\n                 \
    \   auto t = std::to_string(len / k) + \"[\" + at(i, i + k) + \"]\";\n       \
    \             if (t.size() < best.size())\n                        best = std::move(t);\n\
    \                }\n        }\n    return at(0, n);\n}\n// Append one lowercase\
    \ character or repeat the entire nonempty tape by a digit 2..9.\ninline std::optional<char>\
    \ copied_tape_byte(std::string_view commands, std::uint64_t k) {\n    if (!k)\n\
    \        throw std::invalid_argument(\"index is one-based\");\n    bool any =\
    \ false;\n    for (char c : commands) {\n        if (c >= 'a' && c <= 'z')\n \
    \           any = true;\n        else if (c < '2' || c > '9' || !any)\n      \
    \      throw std::invalid_argument(\"bad tape command\");\n    }\n    std::vector<std::uint64_t>\
    \ before;\n    std::uint64_t n = 0;\n    for (char c : commands) {\n        before.push_back(n);\n\
    \        if (c >= 'a') {\n            ++n;\n        } else {\n            auto\
    \ d = std::uint64_t(c - '0');\n            n = n > (k - 1) / d ? k : n * d;\n\
    \        }\n        if (n >= k)\n            break;\n    }\n    if (n < k)\n \
    \       return std::nullopt;\n    for (auto j = before.size(); j--;) {\n     \
    \   auto n0 = before[j];\n        if (commands[j] >= 'a') {\n            if (k\
    \ > n0)\n                return commands[j];\n        } else\n            k =\
    \ (k - 1) % n0 + 1;\n    }\n    throw std::logic_error(\"unreachable\");\n}\n\
    // Shortest word accepted by both literal / ? / * patterns over a fixed alphabet.\n\
    inline std::optional<std::string> shortest_common_glob_word(std::string_view p,\
    \ std::string_view q,\n                                                      \
    \      std::string_view alphabet,\n                                          \
    \                  std::size_t cap = 2000000) {\n    const auto n = p.size(),\
    \ m = q.size(), w = m + 1, tot = word_program_detail::cells(n + 1, w, cap);\n\
    \    std::array<bool, 256> letters{};\n    for (unsigned char c : alphabet)\n\
    \        letters[c] = true;\n    const auto inf = std::numeric_limits<std::size_t>::max();\n\
    \    std::vector<std::size_t> d(tot, inf), prev(tot);\n    std::vector<int> edge(tot,\
    \ -1);\n    std::deque<std::size_t> dq{0};\n    d[0] = 0;\n    while (!dq.empty())\
    \ {\n        auto u = dq.front();\n        dq.pop_front();\n        auto i = u\
    \ / w, j = u % w;\n        auto relax = [&](std::size_t v, int c) {\n        \
    \    auto z = d[u] + (c >= 0);\n            if (z >= d[v])\n                return;\n\
    \            d[v] = z;\n            prev[v] = u;\n            edge[v] = c;\n \
    \           if (c < 0)\n                dq.push_front(v);\n            else\n\
    \                dq.push_back(v);\n        };\n        if (i < n && p[i] == '*')\n\
    \            relax(u + w, -1);\n        if (j < m && q[j] == '*')\n          \
    \  relax(u + 1, -1);\n        if (i == n || j == m)\n            continue;\n \
    \       bool a = p[i] == '*' || p[i] == '?', b = q[j] == '*' || q[j] == '?';\n\
    \        int c = -1;\n        if (a && b) {\n            if (!alphabet.empty())\n\
    \                c = static_cast<unsigned char>(alphabet[0]);\n        } else\
    \ if (a || b || p[i] == q[j]) {\n            auto x = static_cast<unsigned char>(a\
    \ ? q[j] : p[i]);\n            if (letters[x])\n                c = x;\n     \
    \   }\n        if (c >= 0)\n            relax((i + (p[i] != '*')) * w + j + (q[j]\
    \ != '*'), c);\n    }\n    auto u = tot - 1;\n    if (d[u] == inf)\n        return\
    \ std::nullopt;\n    std::string out;\n    while (u) {\n        if (edge[u] >=\
    \ 0)\n            out.push_back(static_cast<char>(edge[u]));\n        u = prev[u];\n\
    \    }\n    std::reverse(out.begin(), out.end());\n    return out;\n}\nstruct\
    \ WordActorPlan {\n    std::size_t actors = 0;\n    std::vector<std::size_t> actor_at;\n\
    };\ninline std::optional<WordActorPlan> word_actor_schedule(std::string_view stream,\
    \ std::string_view word) {\n    if (word.empty())\n        throw std::invalid_argument(\"\
    nonempty actor word required\");\n    std::array<int, 256> ix;\n    ix.fill(-1);\n\
    \    for (std::size_t i = 0; i < word.size(); ++i) {\n        auto x = static_cast<unsigned\
    \ char>(word[i]);\n        if (ix[x] >= 0)\n            throw std::invalid_argument(\"\
    actor word letters must be distinct\");\n        ix[x] = static_cast<int>(i);\n\
    \    }\n    std::vector<std::vector<std::size_t>> wait(word.size());\n    std::vector<std::size_t>\
    \ idle;\n    WordActorPlan out;\n    for (unsigned char c : stream) {\n      \
    \  int j = ix[c];\n        if (j < 0)\n            return std::nullopt;\n    \
    \    std::size_t id;\n        if (j == 0) {\n            if (idle.empty())\n \
    \               id = out.actors++;\n            else {\n                id = idle.back();\n\
    \                idle.pop_back();\n            }\n        } else {\n         \
    \   if (wait[j].empty())\n                return std::nullopt;\n            id\
    \ = wait[j].back();\n            wait[j].pop_back();\n        }\n        out.actor_at.push_back(id);\n\
    \        if (std::size_t(j) + 1 == word.size())\n            idle.push_back(id);\n\
    \        else\n            wait[j + 1].push_back(id);\n    }\n    if (idle.size()\
    \ != out.actors)\n        return std::nullopt;\n    return out;\n}\n// Insert\
    \ into P to ensure that every length-k word on the alphabet is a subsequence.\n\
    struct UniversalInsertions {\n    std::size_t insertions = 0;\n    std::string\
    \ word;\n};\ninline UniversalInsertions insert_for_subsequence_universality(std::string_view\
    \ p, std::string_view alphabet,\n                                            \
    \                   std::size_t k,\n                                         \
    \                      std::size_t work_cap = 10000000) {\n    std::array<bool,\
    \ 256> has{};\n    for (unsigned char c : alphabet) {\n        if (has[c])\n \
    \           throw std::invalid_argument(\"duplicate alphabet letter\");\n    \
    \    has[c] = true;\n    }\n    for (unsigned char c : p)\n        if (!has[c])\n\
    \            throw std::invalid_argument(\"outside alphabet\");\n    if (!k ||\
    \ alphabet.empty())\n        return {0, std::string(p)};\n    const auto n = p.size(),\
    \ w = n + 1, s = alphabet.size(), lim = std::numeric_limits<std::size_t>::max();\n\
    \    if (k > (lim - n) / s)\n        throw std::length_error(\"result size\");\n\
    \    word_program_detail::cells(word_program_detail::cells(k, w, work_cap), w,\
    \ work_cap);\n    std::vector<std::size_t> dp(w, lim), next(w), parent(k * w);\n\
    \    dp[0] = 0;\n    for (std::size_t t = 0; t < k; ++t) {\n        std::fill(next.begin(),\
    \ next.end(), lim);\n        for (std::size_t l = 0; l <= n; ++l)\n          \
    \  if (dp[l] != lim) {\n                std::array<bool, 256> seen{};\n      \
    \          std::size_t missing = s;\n                for (std::size_t r = l;;\
    \ ++r) {\n                    auto z = dp[l] + missing;\n                    if\
    \ (z < next[r]) {\n                        next[r] = z;\n                    \
    \    parent[t * w + r] = l;\n                    }\n                    if (r\
    \ == n)\n                        break;\n                    auto c = static_cast<unsigned\
    \ char>(p[r]);\n                    if (!seen[c]) {\n                        seen[c]\
    \ = true;\n                        --missing;\n                    }\n       \
    \         }\n            }\n        dp.swap(next);\n    }\n    std::vector<std::size_t>\
    \ cuts(k + 1);\n    cuts[k] = n;\n    for (auto t = k; t--;)\n        cuts[t]\
    \ = parent[t * w + cuts[t + 1]];\n    UniversalInsertions out{dp[n], {}};\n  \
    \  for (std::size_t t = 0; t < k; ++t) {\n        auto block = p.substr(cuts[t],\
    \ cuts[t + 1] - cuts[t]);\n        out.word += block;\n        std::array<bool,\
    \ 256> seen{};\n        for (unsigned char c : block)\n            seen[c] = true;\n\
    \        for (unsigned char c : alphabet)\n            if (!seen[c])\n       \
    \         out.word.push_back(static_cast<char>(c));\n    }\n    return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/WordPrograms.hpp
  requiredBy:
  - tests/fixed_string_operations_09.cpp
  timestamp: '2026-12-25 02:25:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordPrograms.hpp
layout: document
title: "\u53CD\u5FA9\u8868\u8A18\u30FB\u30EF\u30A4\u30EB\u30C9\u30AB\u30FC\u30C9\u5171\
  \u901A\u5217\u30FB\u30D1\u30BF\u30FC\u30F3\u5206\u5272"
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="text-nested-repeat-encoding"></a>

## 連結と同一ブロックの反復表記の最小符号長

英小文字列に対し、文字の連結とブロック反復で最短の表記を求める。

- **API:** `shortest_repeat_encoding(p, max_n=160)`。反復は `k[式]`（十進整数 $k\ge2$）。上限超過は length_error。
- **根拠:** 最外部は文字、連結の分割、または区間全体の周期のいずれか。全候補を区間 DP で比較する。
- **計算量:** 文字列コピー込み $O(N^4)$ 時間、$O(N^3)$ 空間。

<a id="text-copied-tape-index"></a>

## 末尾追加と全体複製後の展開文字列での位置照会

末尾への一文字追加と現在列全体の末尾への複製を繰り返す操作列が与えられる。展開せずに最終列の指定位置の文字を求める。

- **API:** `copied_tape_byte(commands, k)`。英小文字は追記、2〜9は空でないテープをその倍数にする。位置は1始まりの uint64_t。
- **根拠:** 長さが $k$ に達するまで記録し、反復を逆にたどるたび元のコピー内の位置に戻す。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-shortest-common-glob"></a>

## 2ワイルドカードパターンの最短共通文字列

指定した文字集合と2個のワイルドカードパターンに対し、両方に一致する最短の文字列を求める。

- **API:** `shortest_common_glob_word(p,q,alphabet,cap=2000000)`。? は1文字、* は任意長。両パターンの位置対数が cap を超えると length_error。
- **根拠:** 星の終了をコスト0、両側で同時に1文字を読む遷移をコスト1として最短路を復元する。
- **計算量:** $O((N+1)(M+1)+A)$ 時間・空間、$A$ は入力アルファベットの長さ。

<a id="text-interleaved-actor-word"></a>

## 固定パターンの反復列への分割の最小並列列数

相異なる文字からなるパターンと入力文字列に対し、各部分列がパターンの反復になるよう全添字を分割する。必要部分列数の最小値と各添字の所属を求める。

- **API:** `word_actor_schedule(stream,word)`。全員が単語境界で終了する。空語・重複文字の語は invalid_argument。
- **根拠:** 文字は進行段階を一意に決める。開始時に休止中の人を優先すれば、必要人数は同時進行数の最大になる。
- **計算量:** 語長を $L$ として $O(N+L)$ 時間・空間。

<a id="text-insert-for-universality"></a>

## 全長 k の文字列を部分列として含む最小挿入数

有限アルファベット上の列に対し、長さ k の全語を部分列として含むようにする最少挿入を求める。

- **API:** `insert_for_subsequence_universality(p, alphabet, k, work_cap=10000000)`。重複のない alphabet のみ。超過時は length_error。
- **根拠:** 左から各文字を全て含む最短区間を切ると、その区間数が保証可能な長さになる。次に各区間を閉じる文字を取る反例が上界を与える。元列の空を許す $k$ 分割の各区間で不足文字を挿入すればよい。
- **計算量:** $O(K(N+1)^2+KA)$ 時間、出力以外 $O(K(N+1))$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordPrograms.hpp"
#include <cassert>
int main() {
    { assert(eez::daily::shortest_repeat_encoding("aaaaaaaaa")=="9[a]"); }
    { assert(eez::daily::copied_tape_byte("leet2code3",10)=='o'); }
    { assert(eez::daily::shortest_common_glob_word("a*b","?b","ab")=="ab"); }
    { auto x=eez::daily::word_actor_schedule("ccrrooaakk","croak");assert(x&&x->actors==2); }
    { auto x=eez::daily::insert_for_subsequence_universality("abba","ab",2);assert(x.insertions==0); }
}
~~~
