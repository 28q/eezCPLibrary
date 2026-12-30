---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/ConstrainedMirrorEdits.hpp
    title: "\u90E8\u5206\u5217\u51FA\u73FE\u30FB\u93E1\u6620\u30FB\u62EC\u5F27\u306E\
      \u5236\u7D04\u4ED8\u304D\u7DE8\u96C6"
  - icon: ':warning:'
    path: daily/string/WordPrograms.hpp
    title: "\u53CD\u5FA9\u8868\u8A18\u30FB\u30EF\u30A4\u30EB\u30C9\u30AB\u30FC\u30C9\
      \u5171\u901A\u5217\u30FB\u30D1\u30BF\u30FC\u30F3\u5206\u5272"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    }\n} // namespace eez::daily\n#line 2 \"daily/string/ConstrainedMirrorEdits.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/string/ConstrainedMirrorEdits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ConstrainedMirrorEdits.hpp.html\n\
    #line 15 \"daily/string/ConstrainedMirrorEdits.hpp\"\n\nnamespace eez::daily {\n\
    \nstruct EmbeddingInsertion {\n    std::uint64_t embeddings;\n    std::size_t\
    \ position;\n    char byte;\n};\nnamespace mirror_edits_detail {\nstruct Count\
    \ {\n    std::uint64_t v = 0;\n    bool over = false;\n};\ninline Count add(Count\
    \ a, Count b) {\n    if (a.over || b.over || b.v > UINT64_MAX - a.v)\n       \
    \ return {0, true};\n    return {a.v + b.v, false};\n}\ninline Count mul(Count\
    \ a, Count b) {\n    if ((!a.over && !a.v) || (!b.over && !b.v))\n        return\
    \ {};\n    if (a.over || b.over || b.v > UINT64_MAX / a.v)\n        return {0,\
    \ true};\n    return {a.v * b.v, false};\n}\ninline std::size_t square(std::size_t\
    \ w, std::size_t cap) {\n    if (w > cap / w)\n        throw std::length_error(\"\
    mirror edit table cap\");\n    return w * w;\n}\n} // namespace mirror_edits_detail\n\
    // Insert exactly one byte to maximize the number of embeddings of a fixed nonempty\
    \ pattern.\ninline EmbeddingInsertion best_embedding_insertion(std::string_view\
    \ p, std::string_view t,\n                                                   std::size_t\
    \ cap = 2000000) {\n    if (t.empty())\n        throw std::invalid_argument(\"\
    nonempty pattern required\");\n    if (t.size() > p.size() && t.size() - p.size()\
    \ > 1)\n        return {0, 0, t[0]};\n    using namespace mirror_edits_detail;\n\
    \    const auto n = p.size(), m = t.size(), w = m + 1;\n    if (n + 1 > cap /\
    \ w)\n        throw std::length_error(\"embedding table cap\");\n    std::vector<Count>\
    \ suf((n + 1) * w), pre(w);\n    pre[0] = {1, false};\n    suf[n * w + m] = {1,\
    \ false};\n    for (auto i = n; i--;) {\n        suf[i * w + m] = {1, false};\n\
    \        for (auto j = m; j--;)\n            suf[i * w + j] = add(suf[(i + 1)\
    \ * w + j], p[i] == t[j] ? suf[(i + 1) * w + j + 1] : Count{});\n    }\n    EmbeddingInsertion\
    \ best{0, 0, t[0]};\n    const auto base = suf[0];\n    for (std::size_t i = 0;;\
    \ ++i) {\n        std::array<Count, 256> extra{};\n        for (std::size_t j\
    \ = 0; j < m; ++j) {\n            auto x = static_cast<unsigned char>(t[j]);\n\
    \            extra[x] = add(extra[x], mul(pre[j], suf[i * w + j + 1]));\n    \
    \    }\n        for (unsigned char c : t) {\n            auto z = add(base, extra[c]);\n\
    \            if (z.over)\n                throw std::overflow_error(\"best embedding\
    \ count\");\n            if (z.v > best.embeddings)\n                best = {z.v,\
    \ i, static_cast<char>(c)};\n        }\n        if (i == n)\n            break;\n\
    \        for (auto j = m; j > 0; --j)\n            if (p[i] == t[j - 1])\n   \
    \             pre[j] = add(pre[j], pre[j - 1]);\n    }\n    return best;\n}\n\
    struct MirrorInsertion {\n    std::size_t insertions;\n    std::string word;\n\
    };\ninline std::optional<MirrorInsertion> allowed_mirror_insertions(std::string_view\
    \ p, std::string_view allowed,\n                                             \
    \                   std::size_t cap = 2000000) {\n    std::array<bool, 256> ok{};\n\
    \    for (unsigned char c : allowed)\n        ok[c] = true;\n    const auto n\
    \ = p.size(), w = n + 1, inf = n + 1;\n    std::vector<std::size_t> d(mirror_edits_detail::square(w,\
    \ cap));\n    for (std::size_t len = 2; len <= n; ++len)\n        for (std::size_t\
    \ l = 0; l + len <= n; ++l) {\n            auto r = l + len;\n            auto\
    \ &val = d[l * w + r];\n            val = inf;\n            if (p[l] == p[r -\
    \ 1])\n                val = d[(l + 1) * w + r - 1];\n            if (ok[static_cast<unsigned\
    \ char>(p[l])])\n                val = std::min(val, 1 + d[(l + 1) * w + r]);\n\
    \            if (ok[static_cast<unsigned char>(p[r - 1])])\n                val\
    \ = std::min(val, 1 + d[l * w + r - 1]);\n        }\n    if (d[n] == inf)\n  \
    \      return std::nullopt;\n    std::string a, b;\n    std::size_t l = 0, r =\
    \ n;\n    while (r > l + 1) {\n        char c;\n        if (p[l] == p[r - 1] &&\
    \ d[l * w + r] == d[(l + 1) * w + r - 1]) {\n            c = p[l++];\n       \
    \     --r;\n        } else if (ok[static_cast<unsigned char>(p[l])] && d[l * w\
    \ + r] == 1 + d[(l + 1) * w + r])\n            c = p[l++];\n        else\n   \
    \         c = p[--r];\n        a.push_back(c);\n        b.push_back(c);\n    }\n\
    \    if (l < r)\n        a.push_back(p[l]);\n    std::reverse(b.begin(), b.end());\n\
    \    return MirrorInsertion{d[n], a + b};\n}\n// Lexicographically greatest decimal\
    \ palindrome with at most budget point substitutions.\ninline std::optional<std::string>\
    \ greatest_budget_palindrome(std::string_view p, std::size_t budget) {\n    for\
    \ (char c : p)\n        if (c < '0' || c > '9')\n            throw std::invalid_argument(\"\
    decimal digits required\");\n    std::string s(p);\n    const auto n = s.size();\n\
    \    std::size_t need = 0;\n    for (std::size_t i = 0; i < n / 2; ++i)\n    \
    \    need += s[i] != s[n - 1 - i];\n    if (need > budget)\n        return std::nullopt;\n\
    \    auto slack = budget - need;\n    for (std::size_t i = 0; i < n / 2; ++i)\
    \ {\n        auto j = n - 1 - i;\n        auto c = std::max(s[i], s[j]);\n   \
    \     if (c != '9') {\n            std::size_t extra = 1 + (s[i] == s[j]);\n \
    \           if (extra <= slack) {\n                c = '9';\n                slack\
    \ -= extra;\n            }\n        }\n        s[i] = s[j] = c;\n    }\n    if\
    \ (n % 2 && slack)\n        s[n / 2] = '9';\n    return s;\n}\n// Replace all\
    \ question marks using the exact target multiset; no fixed characters are changed.\n\
    inline std::optional<std::string> histogram_palindrome_completion(std::string_view\
    \ pattern,\n                                                                 \
    \ std::string_view bag) {\n    if (pattern.size() != bag.size())\n        return\
    \ std::nullopt;\n    std::array<std::size_t, 256> cnt{};\n    for (unsigned char\
    \ c : bag) {\n        if (c == '?')\n            throw std::invalid_argument(\"\
    reserved wildcard in bag\");\n        ++cnt[c];\n    }\n    std::string s(pattern);\n\
    \    const auto n = s.size();\n    for (std::size_t i = 0; i < n / 2; ++i) {\n\
    \        auto j = n - 1 - i;\n        if (s[i] == '?' && s[j] == '?')\n      \
    \      continue;\n        if (s[i] != '?' && s[j] != '?' && s[i] != s[j])\n  \
    \          return std::nullopt;\n        auto c = static_cast<unsigned char>(s[i]\
    \ == '?' ? s[j] : s[i]);\n        if (cnt[c] < 2)\n            return std::nullopt;\n\
    \        cnt[c] -= 2;\n        s[i] = s[j] = static_cast<char>(c);\n    }\n  \
    \  if (n % 2) {\n        int c = -1;\n        for (int a = 0; a < 256; ++a)\n\
    \            if (cnt[a] % 2) {\n                if (c != -1)\n               \
    \     return std::nullopt;\n                c = a;\n            }\n        if\
    \ (c < 0 || (s[n / 2] != '?' && static_cast<unsigned char>(s[n / 2]) != c))\n\
    \            return std::nullopt;\n        s[n / 2] = static_cast<char>(c);\n\
    \        --cnt[c];\n    }\n    int a = 0;\n    for (std::size_t i = 0; i < n /\
    \ 2; ++i)\n        if (s[i] == '?') {\n            while (a < 256 && cnt[a] <\
    \ 2)\n                ++a;\n            if (a == 256)\n                return\
    \ std::nullopt;\n            s[i] = s[n - 1 - i] = static_cast<char>(a);\n   \
    \         cnt[a] -= 2;\n        }\n    return s;\n}\nstruct LockedDyckDeletion\
    \ {\n    std::size_t deletions;\n    std::vector<std::size_t> kept;\n};\n// Keep\
    \ every locked bracket; delete other positions to obtain a well-nested word of\
    \ (),[],{}.\ninline std::optional<LockedDyckDeletion> locked_bracket_deletions(std::string_view\
    \ p, std::string_view lock,\n                                                \
    \                  std::size_t max_n = 280) {\n    if (p.size() != lock.size())\n\
    \        throw std::invalid_argument(\"lock length\");\n    for (char c : lock)\n\
    \        if (c != '0' && c != '1')\n            throw std::invalid_argument(\"\
    lock bits\");\n    for (char c : p)\n        if (std::string_view(\"()[]{}\").find(c)\
    \ == std::string_view::npos)\n            throw std::invalid_argument(\"bracket\
    \ alphabet\");\n    const auto n = p.size(), w = n + 1, inf = n + 1;\n    if (n\
    \ > max_n)\n        throw std::length_error(\"bracket cap\");\n    const auto\
    \ cells = mirror_edits_detail::square(w, std::numeric_limits<std::size_t>::max());\n\
    \    std::vector<std::size_t> d(cells), choice(cells, n);\n    auto match = [](char\
    \ a, char b) {\n        return (a == '(' && b == ')') || (a == '[' && b == ']')\
    \ || (a == '{' && b == '}');\n    };\n    for (std::size_t len = 1; len <= n;\
    \ ++len)\n        for (std::size_t i = 0; i + len <= n; ++i) {\n            auto\
    \ j = i + len, u = i * w + j;\n            d[u] = lock[i] == '0' ? std::min(inf,\
    \ 1 + d[(i + 1) * w + j]) : inf;\n            for (auto k = i + 1; k < j; ++k)\n\
    \                if (match(p[i], p[k])) {\n                    auto z = d[(i +\
    \ 1) * w + k] + d[(k + 1) * w + j];\n                    if (z < d[u]) {\n   \
    \                     d[u] = z;\n                        choice[u] = k;\n    \
    \                }\n                }\n        }\n    if (d[n] >= inf)\n     \
    \   return std::nullopt;\n    std::vector<bool> keep(n);\n    auto rec = [&](auto\
    \ &&self, std::size_t i, std::size_t j) -> void {\n        if (i == j)\n     \
    \       return;\n        auto k = choice[i * w + j];\n        if (k == n)\n  \
    \          self(self, i + 1, j);\n        else {\n            keep[i] = keep[k]\
    \ = true;\n            self(self, i + 1, k);\n            self(self, k + 1, j);\n\
    \        }\n    };\n    rec(rec, 0, n);\n    LockedDyckDeletion out{d[n], {}};\n\
    \    for (std::size_t i = 0; i < n; ++i)\n        if (keep[i])\n            out.kept.push_back(i);\n\
    \    return out;\n}\n} // namespace eez::daily\n#line 3 \"tests/fixed_string_operations_09.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <map>\n#include <set>\nusing\
    \ namespace eez::daily;\nusing S = std::string;\nusing Z = std::size_t;\nstd::vector<S>\
    \ words(S a, int depth) {\n    std::vector<S> v{\"\"}, layer = v;\n    while (depth--\
    \ > 0) {\n        std::vector<S> next;\n        for (const auto &s : layer)\n\
    \            for (char c : a)\n                next.push_back(s + c);\n      \
    \  v.insert(v.end(), next.begin(), next.end());\n        layer = next;\n    }\n\
    \    return v;\n}\nbool sub(const S &a, const S &b) {\n    Z i = 0;\n    for (char\
    \ c : b)\n        if (i < a.size() && a[i] == c)\n            ++i;\n    return\
    \ i == a.size();\n}\nbool pal(const S &s) { return std::equal(s.begin(), s.end(),\
    \ s.rbegin()); }\nbool glob(const S &p, const S &s, Z i = 0, Z j = 0) {\n    if\
    \ (i == p.size())\n        return j == s.size();\n    if (p[i] == '*')\n     \
    \   return glob(p, s, i + 1, j) || (j < s.size() && glob(p, s, i, j + 1));\n \
    \   return j < s.size() && (p[i] == '?' || p[i] == s[j]) && glob(p, s, i + 1,\
    \ j + 1);\n}\nS decode(const S &s, Z &i) {\n    S t;\n    while (i < s.size()\
    \ && s[i] != ']') {\n        if (s[i] >= 'a') {\n            t += s[i++];\n  \
    \          continue;\n        }\n        Z k = 0;\n        while (i < s.size()\
    \ && s[i] >= '0' && s[i] <= '9')\n            k = 10 * k + (s[i++] - '0');\n \
    \       assert(k >= 2 && i < s.size() && s[i++] == '[');\n        auto a = decode(s,\
    \ i);\n        assert(i < s.size() && s[i++] == ']');\n        while (k--)\n \
    \           t += a;\n    }\n    return t;\n}\nbool actors(S s, S pat, std::vector<Z>\
    \ &a, Z i = 0) {\n    if (i == s.size())\n        return std::all_of(a.begin(),\
    \ a.end(), [](Z j) { return !j; });\n    for (auto &j : a)\n        if (pat[j]\
    \ == s[i]) {\n            auto o = j;\n            j = (j + 1) % pat.size();\n\
    \            if (actors(s, pat, a, i + 1)) {\n                j = o;\n       \
    \         return true;\n            }\n            j = o;\n        }\n    return\
    \ false;\n}\nstd::uint64_t count(const S &p, const S &t) {\n    std::uint64_t\
    \ z = 0;\n    for (Z m = 0; m < (Z(1) << p.size()); ++m) {\n        S s;\n   \
    \     for (Z i = 0; i < p.size(); ++i)\n            if (m >> i & 1)\n        \
    \        s += p[i];\n        z += s == t;\n    }\n    return z;\n}\nbool dyck(const\
    \ S &s) {\n    S st;\n    for (char c : s)\n        if (c == '(' || c == '[' ||\
    \ c == '{')\n            st += c;\n        else {\n            if (st.empty())\n\
    \                return false;\n            auto a = st.back();\n            st.pop_back();\n\
    \            if (!((a == '(' && c == ')') || (a == '[' && c == ']') || (a == '{'\
    \ && c == '}')))\n                return false;\n        }\n    return st.empty();\n\
    }\nint main() {\n    Z checks = 0;\n    // Forward grammar closure by representation\
    \ length, without running the interval DP.\n    std::vector<std::set<S>> code(11);\n\
    \    std::map<S, Z> ans;\n    ans[\"\"] = 0;\n    code[1] = {\"a\", \"b\"};\n\
    \    for (Z l = 1; l < code.size(); ++l) {\n        for (Z h = 1; h < l; ++h)\n\
    \            for (const auto &a : code[h])\n                for (const auto &b\
    \ : code[l - h])\n                    if (a.size() + b.size() <= 10)\n       \
    \                 code[l].insert(a + b);\n        for (Z k = 2; k <= 10; ++k)\
    \ {\n            Z overhead = std::to_string(k).size() + 2;\n            if (overhead\
    \ >= l)\n                continue;\n            for (const auto &a : code[l -\
    \ overhead])\n                if (a.size() * k <= 10) {\n                    S\
    \ z;\n                    for (Z q = 0; q < k; ++q)\n                        z\
    \ += a;\n                    code[l].insert(z);\n                }\n        }\n\
    \        for (const auto &s : code[l])\n            ans.emplace(s, l);\n    }\n\
    \    for (auto &[s, cost] : ans) {\n        auto x = shortest_repeat_encoding(s);\n\
    \        Z i = 0;\n        auto decoded = decode(x, i);\n        assert(i == x.size()\
    \ && decoded == s && x.size() == cost);\n        ++checks;\n    }\n    for (auto\
    \ cmd : words(\"ab23\", 5)) {\n        if (cmd.empty() || cmd[0] < 'a')\n    \
    \        continue;\n        S tape;\n        for (char c : cmd) {\n          \
    \  if (c >= 'a')\n                tape += c;\n            else {\n           \
    \     auto a = tape;\n                for (int t = 1; t < c - '0'; ++t)\n    \
    \                tape += a;\n            }\n        }\n        for (Z k = 1; k\
    \ <= tape.size() + 1; ++k) {\n            auto a = copied_tape_byte(cmd, k);\n\
    \            assert((k <= tape.size()) == a.has_value());\n            if (a)\n\
    \                assert(*a == tape[k - 1]);\n            ++checks;\n        }\n\
    \    }\n    assert(copied_tape_byte(\"ab\" + S(200, '9'), UINT64_MAX) == 'a');\n\
    \    auto patterns = words(\"ab?*\", 3), models = words(\"ab\", 6);\n    for (auto\
    \ &p : patterns)\n        for (auto &q : patterns) {\n            auto x = shortest_common_glob_word(p,\
    \ q, \"ab\");\n            auto it = std::find_if(models.begin(), models.end(),\n\
    \                                   [&](const S &s) { return glob(p, s) && glob(q,\
    \ s); });\n            assert((it != models.end()) == x.has_value());\n      \
    \      if (x)\n                assert(x->size() == it->size() && glob(p, *x) &&\
    \ glob(q, *x));\n            ++checks;\n        }\n    for (S pat : {\"a\", \"\
    ab\", \"abc\"})\n        for (const auto &s : words(\"abc\", 6)) {\n         \
    \   auto x = word_actor_schedule(s, pat);\n            Z want = s.size() + 1;\n\
    \            for (Z k = 0; k <= s.size(); ++k) {\n                std::vector<Z>\
    \ a(k);\n                if (actors(s, pat, a)) {\n                    want =\
    \ k;\n                    break;\n                }\n            }\n         \
    \   assert((want <= s.size()) == x.has_value());\n            if (x) {\n     \
    \           assert(x->actors == want && x->actor_at.size() == s.size());\n   \
    \             std::vector<S> log(want);\n                for (Z j = 0; j < s.size();\
    \ ++j)\n                    log.at(x->actor_at[j]) += s[j];\n                for\
    \ (const auto &v : log) {\n                    assert(v.size() % pat.size() ==\
    \ 0);\n                    for (Z j = 0; j < v.size(); ++j)\n                \
    \        assert(v[j] == pat[j % pat.size()]);\n                }\n           \
    \ }\n            ++checks;\n        }\n    for (auto &p : words(\"ab\", 4))\n\
    \        for (int k = 0; k <= 3; ++k) {\n            auto x = insert_for_subsequence_universality(p,\
    \ \"ab\", k);\n            auto targets = words(\"ab\", k);\n            auto\
    \ good = [&](const S &t) {\n                return sub(p, t) &&\n            \
    \           std::all_of(targets.begin(), targets.end(), [&](const S &w) { return\
    \ sub(w, t); });\n            };\n            assert(good(x.word) && x.word.size()\
    \ == p.size() + x.insertions);\n            for (const auto &s : words(\"ab\"\
    , int(x.word.size()) - 1))\n                if (s.size() < x.word.size())\n  \
    \                  assert(!good(s));\n            ++checks;\n            if (x.word.empty())\n\
    \                break;\n        }\n    for (const auto &p : words(\"ab\", 5))\n\
    \        for (const auto &t : words(\"ab\", 4)) {\n            if (t.empty())\n\
    \                continue;\n            auto x = best_embedding_insertion(p, t);\n\
    \            std::uint64_t z = 0;\n            for (Z i = 0; i <= p.size(); ++i)\n\
    \                for (char c : S(\"ab\")) {\n                    auto s = p;\n\
    \                    s.insert(i, 1, c);\n                    z = std::max(z, count(s,\
    \ t));\n                }\n            auto s = p;\n            s.insert(x.position,\
    \ 1, x.byte);\n            assert(z == x.embeddings && z == count(s, t));\n  \
    \          ++checks;\n        }\n    for (auto &p : words(\"ab\", 4))\n      \
    \  for (S allowed : {\"\", \"a\", \"b\", \"ab\"}) {\n            auto x = allowed_mirror_insertions(p,\
    \ allowed);\n            std::set<S> layer{p};\n            bool got = false;\n\
    \            for (Z k = 0; k <= p.size() && !got; ++k) {\n                std::set<S>\
    \ next;\n                for (const auto &s : layer) {\n                    if\
    \ (pal(s)) {\n                        got = true;\n                        break;\n\
    \                    }\n                    for (Z i = 0; i <= s.size(); ++i)\n\
    \                        for (char c : allowed) {\n                          \
    \  auto t = s;\n                            t.insert(i, 1, c);\n             \
    \               next.insert(t);\n                        }\n                }\n\
    \                if (got) {\n                    assert(x && x->insertions ==\
    \ k && layer.count(x->word));\n                }\n                layer.swap(next);\n\
    \            }\n            assert(got == x.has_value());\n            ++checks;\n\
    \        }\n    auto digs = words(\"019\", 4);\n    for (const auto &p : digs)\n\
    \        for (Z k = 0; k <= p.size(); ++k) {\n            std::optional<S> want;\n\
    \            for (const auto &s : digs)\n                if (s.size() == p.size()\
    \ && pal(s)) {\n                    Z d = 0;\n                    for (Z j = 0;\
    \ j < p.size(); ++j)\n                        d += s[j] != p[j];\n           \
    \         if (d <= k && (!want || s > *want))\n                        want =\
    \ s;\n                }\n            assert(greatest_budget_palindrome(p, k) ==\
    \ want);\n            ++checks;\n        }\n    auto templates = words(\"ab?\"\
    , 4), bins = words(\"ab\", 4);\n    for (const auto &p : templates)\n        for\
    \ (const auto &bag : bins)\n            if (p.size() == bag.size()) {\n      \
    \          auto sorted = bag;\n                std::sort(sorted.begin(), sorted.end());\n\
    \                std::optional<S> want;\n                do {\n              \
    \      if (!pal(sorted))\n                        continue;\n                \
    \    bool ok = true;\n                    for (Z i = 0; i < p.size(); ++i)\n \
    \                       if (p[i] != '?' && p[i] != sorted[i])\n              \
    \              ok = false;\n                    if (ok) {\n                  \
    \      want = sorted;\n                        break;\n                    }\n\
    \                } while (std::next_permutation(sorted.begin(), sorted.end()));\n\
    \                assert(histogram_palindrome_completion(p, bag) == want);\n  \
    \              ++checks;\n            }\n    for (const auto &p : words(\"()[]\"\
    , 4))\n        for (Z mask = 0; mask < (Z(1) << p.size()); ++mask) {\n       \
    \     S lock;\n            for (Z i = 0; i < p.size(); ++i)\n                lock\
    \ += (mask >> i & 1) ? '1' : '0';\n            Z best = p.size() + 1;\n      \
    \      for (Z m = mask; m < (Z(1) << p.size()); ++m) {\n                if ((m\
    \ & mask) != mask)\n                    continue;\n                S s;\n    \
    \            for (Z i = 0; i < p.size(); ++i)\n                    if (m >> i\
    \ & 1)\n                        s += p[i];\n                if (dyck(s))\n   \
    \                 best = std::min(best, p.size() - s.size());\n            }\n\
    \            auto x = locked_bracket_deletions(p, lock);\n            assert((best\
    \ <= p.size()) == x.has_value());\n            if (x) {\n                assert(x->deletions\
    \ == best && x->kept.size() == p.size() - best);\n                S s;\n     \
    \           Z seen = 0;\n                for (auto i : x->kept) {\n          \
    \          s += p.at(i);\n                    seen |= Z(1) << i;\n           \
    \     }\n                assert(dyck(s) && (seen & mask) == mask);\n         \
    \   }\n            ++checks;\n        }\n    bool ov = false;\n    try {\n   \
    \     (void)best_embedding_insertion(S(100, 'a'), S(50, 'a'));\n    } catch (const\
    \ std::overflow_error &) {\n        ov = true;\n    }\n    assert(ov);\n    assert(best_embedding_insertion(S(100,\
    \ 'a'), S(50, 'a') + \"zz\").embeddings == 0);\n    std::cout << checks << \"\
    \ independent comparisons passed\\n\";\n}\n"
  code: "#include \"../daily/string/WordPrograms.hpp\"\n#include \"../daily/string/ConstrainedMirrorEdits.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <map>\n#include <set>\nusing\
    \ namespace eez::daily;\nusing S = std::string;\nusing Z = std::size_t;\nstd::vector<S>\
    \ words(S a, int depth) {\n    std::vector<S> v{\"\"}, layer = v;\n    while (depth--\
    \ > 0) {\n        std::vector<S> next;\n        for (const auto &s : layer)\n\
    \            for (char c : a)\n                next.push_back(s + c);\n      \
    \  v.insert(v.end(), next.begin(), next.end());\n        layer = next;\n    }\n\
    \    return v;\n}\nbool sub(const S &a, const S &b) {\n    Z i = 0;\n    for (char\
    \ c : b)\n        if (i < a.size() && a[i] == c)\n            ++i;\n    return\
    \ i == a.size();\n}\nbool pal(const S &s) { return std::equal(s.begin(), s.end(),\
    \ s.rbegin()); }\nbool glob(const S &p, const S &s, Z i = 0, Z j = 0) {\n    if\
    \ (i == p.size())\n        return j == s.size();\n    if (p[i] == '*')\n     \
    \   return glob(p, s, i + 1, j) || (j < s.size() && glob(p, s, i, j + 1));\n \
    \   return j < s.size() && (p[i] == '?' || p[i] == s[j]) && glob(p, s, i + 1,\
    \ j + 1);\n}\nS decode(const S &s, Z &i) {\n    S t;\n    while (i < s.size()\
    \ && s[i] != ']') {\n        if (s[i] >= 'a') {\n            t += s[i++];\n  \
    \          continue;\n        }\n        Z k = 0;\n        while (i < s.size()\
    \ && s[i] >= '0' && s[i] <= '9')\n            k = 10 * k + (s[i++] - '0');\n \
    \       assert(k >= 2 && i < s.size() && s[i++] == '[');\n        auto a = decode(s,\
    \ i);\n        assert(i < s.size() && s[i++] == ']');\n        while (k--)\n \
    \           t += a;\n    }\n    return t;\n}\nbool actors(S s, S pat, std::vector<Z>\
    \ &a, Z i = 0) {\n    if (i == s.size())\n        return std::all_of(a.begin(),\
    \ a.end(), [](Z j) { return !j; });\n    for (auto &j : a)\n        if (pat[j]\
    \ == s[i]) {\n            auto o = j;\n            j = (j + 1) % pat.size();\n\
    \            if (actors(s, pat, a, i + 1)) {\n                j = o;\n       \
    \         return true;\n            }\n            j = o;\n        }\n    return\
    \ false;\n}\nstd::uint64_t count(const S &p, const S &t) {\n    std::uint64_t\
    \ z = 0;\n    for (Z m = 0; m < (Z(1) << p.size()); ++m) {\n        S s;\n   \
    \     for (Z i = 0; i < p.size(); ++i)\n            if (m >> i & 1)\n        \
    \        s += p[i];\n        z += s == t;\n    }\n    return z;\n}\nbool dyck(const\
    \ S &s) {\n    S st;\n    for (char c : s)\n        if (c == '(' || c == '[' ||\
    \ c == '{')\n            st += c;\n        else {\n            if (st.empty())\n\
    \                return false;\n            auto a = st.back();\n            st.pop_back();\n\
    \            if (!((a == '(' && c == ')') || (a == '[' && c == ']') || (a == '{'\
    \ && c == '}')))\n                return false;\n        }\n    return st.empty();\n\
    }\nint main() {\n    Z checks = 0;\n    // Forward grammar closure by representation\
    \ length, without running the interval DP.\n    std::vector<std::set<S>> code(11);\n\
    \    std::map<S, Z> ans;\n    ans[\"\"] = 0;\n    code[1] = {\"a\", \"b\"};\n\
    \    for (Z l = 1; l < code.size(); ++l) {\n        for (Z h = 1; h < l; ++h)\n\
    \            for (const auto &a : code[h])\n                for (const auto &b\
    \ : code[l - h])\n                    if (a.size() + b.size() <= 10)\n       \
    \                 code[l].insert(a + b);\n        for (Z k = 2; k <= 10; ++k)\
    \ {\n            Z overhead = std::to_string(k).size() + 2;\n            if (overhead\
    \ >= l)\n                continue;\n            for (const auto &a : code[l -\
    \ overhead])\n                if (a.size() * k <= 10) {\n                    S\
    \ z;\n                    for (Z q = 0; q < k; ++q)\n                        z\
    \ += a;\n                    code[l].insert(z);\n                }\n        }\n\
    \        for (const auto &s : code[l])\n            ans.emplace(s, l);\n    }\n\
    \    for (auto &[s, cost] : ans) {\n        auto x = shortest_repeat_encoding(s);\n\
    \        Z i = 0;\n        auto decoded = decode(x, i);\n        assert(i == x.size()\
    \ && decoded == s && x.size() == cost);\n        ++checks;\n    }\n    for (auto\
    \ cmd : words(\"ab23\", 5)) {\n        if (cmd.empty() || cmd[0] < 'a')\n    \
    \        continue;\n        S tape;\n        for (char c : cmd) {\n          \
    \  if (c >= 'a')\n                tape += c;\n            else {\n           \
    \     auto a = tape;\n                for (int t = 1; t < c - '0'; ++t)\n    \
    \                tape += a;\n            }\n        }\n        for (Z k = 1; k\
    \ <= tape.size() + 1; ++k) {\n            auto a = copied_tape_byte(cmd, k);\n\
    \            assert((k <= tape.size()) == a.has_value());\n            if (a)\n\
    \                assert(*a == tape[k - 1]);\n            ++checks;\n        }\n\
    \    }\n    assert(copied_tape_byte(\"ab\" + S(200, '9'), UINT64_MAX) == 'a');\n\
    \    auto patterns = words(\"ab?*\", 3), models = words(\"ab\", 6);\n    for (auto\
    \ &p : patterns)\n        for (auto &q : patterns) {\n            auto x = shortest_common_glob_word(p,\
    \ q, \"ab\");\n            auto it = std::find_if(models.begin(), models.end(),\n\
    \                                   [&](const S &s) { return glob(p, s) && glob(q,\
    \ s); });\n            assert((it != models.end()) == x.has_value());\n      \
    \      if (x)\n                assert(x->size() == it->size() && glob(p, *x) &&\
    \ glob(q, *x));\n            ++checks;\n        }\n    for (S pat : {\"a\", \"\
    ab\", \"abc\"})\n        for (const auto &s : words(\"abc\", 6)) {\n         \
    \   auto x = word_actor_schedule(s, pat);\n            Z want = s.size() + 1;\n\
    \            for (Z k = 0; k <= s.size(); ++k) {\n                std::vector<Z>\
    \ a(k);\n                if (actors(s, pat, a)) {\n                    want =\
    \ k;\n                    break;\n                }\n            }\n         \
    \   assert((want <= s.size()) == x.has_value());\n            if (x) {\n     \
    \           assert(x->actors == want && x->actor_at.size() == s.size());\n   \
    \             std::vector<S> log(want);\n                for (Z j = 0; j < s.size();\
    \ ++j)\n                    log.at(x->actor_at[j]) += s[j];\n                for\
    \ (const auto &v : log) {\n                    assert(v.size() % pat.size() ==\
    \ 0);\n                    for (Z j = 0; j < v.size(); ++j)\n                \
    \        assert(v[j] == pat[j % pat.size()]);\n                }\n           \
    \ }\n            ++checks;\n        }\n    for (auto &p : words(\"ab\", 4))\n\
    \        for (int k = 0; k <= 3; ++k) {\n            auto x = insert_for_subsequence_universality(p,\
    \ \"ab\", k);\n            auto targets = words(\"ab\", k);\n            auto\
    \ good = [&](const S &t) {\n                return sub(p, t) &&\n            \
    \           std::all_of(targets.begin(), targets.end(), [&](const S &w) { return\
    \ sub(w, t); });\n            };\n            assert(good(x.word) && x.word.size()\
    \ == p.size() + x.insertions);\n            for (const auto &s : words(\"ab\"\
    , int(x.word.size()) - 1))\n                if (s.size() < x.word.size())\n  \
    \                  assert(!good(s));\n            ++checks;\n            if (x.word.empty())\n\
    \                break;\n        }\n    for (const auto &p : words(\"ab\", 5))\n\
    \        for (const auto &t : words(\"ab\", 4)) {\n            if (t.empty())\n\
    \                continue;\n            auto x = best_embedding_insertion(p, t);\n\
    \            std::uint64_t z = 0;\n            for (Z i = 0; i <= p.size(); ++i)\n\
    \                for (char c : S(\"ab\")) {\n                    auto s = p;\n\
    \                    s.insert(i, 1, c);\n                    z = std::max(z, count(s,\
    \ t));\n                }\n            auto s = p;\n            s.insert(x.position,\
    \ 1, x.byte);\n            assert(z == x.embeddings && z == count(s, t));\n  \
    \          ++checks;\n        }\n    for (auto &p : words(\"ab\", 4))\n      \
    \  for (S allowed : {\"\", \"a\", \"b\", \"ab\"}) {\n            auto x = allowed_mirror_insertions(p,\
    \ allowed);\n            std::set<S> layer{p};\n            bool got = false;\n\
    \            for (Z k = 0; k <= p.size() && !got; ++k) {\n                std::set<S>\
    \ next;\n                for (const auto &s : layer) {\n                    if\
    \ (pal(s)) {\n                        got = true;\n                        break;\n\
    \                    }\n                    for (Z i = 0; i <= s.size(); ++i)\n\
    \                        for (char c : allowed) {\n                          \
    \  auto t = s;\n                            t.insert(i, 1, c);\n             \
    \               next.insert(t);\n                        }\n                }\n\
    \                if (got) {\n                    assert(x && x->insertions ==\
    \ k && layer.count(x->word));\n                }\n                layer.swap(next);\n\
    \            }\n            assert(got == x.has_value());\n            ++checks;\n\
    \        }\n    auto digs = words(\"019\", 4);\n    for (const auto &p : digs)\n\
    \        for (Z k = 0; k <= p.size(); ++k) {\n            std::optional<S> want;\n\
    \            for (const auto &s : digs)\n                if (s.size() == p.size()\
    \ && pal(s)) {\n                    Z d = 0;\n                    for (Z j = 0;\
    \ j < p.size(); ++j)\n                        d += s[j] != p[j];\n           \
    \         if (d <= k && (!want || s > *want))\n                        want =\
    \ s;\n                }\n            assert(greatest_budget_palindrome(p, k) ==\
    \ want);\n            ++checks;\n        }\n    auto templates = words(\"ab?\"\
    , 4), bins = words(\"ab\", 4);\n    for (const auto &p : templates)\n        for\
    \ (const auto &bag : bins)\n            if (p.size() == bag.size()) {\n      \
    \          auto sorted = bag;\n                std::sort(sorted.begin(), sorted.end());\n\
    \                std::optional<S> want;\n                do {\n              \
    \      if (!pal(sorted))\n                        continue;\n                \
    \    bool ok = true;\n                    for (Z i = 0; i < p.size(); ++i)\n \
    \                       if (p[i] != '?' && p[i] != sorted[i])\n              \
    \              ok = false;\n                    if (ok) {\n                  \
    \      want = sorted;\n                        break;\n                    }\n\
    \                } while (std::next_permutation(sorted.begin(), sorted.end()));\n\
    \                assert(histogram_palindrome_completion(p, bag) == want);\n  \
    \              ++checks;\n            }\n    for (const auto &p : words(\"()[]\"\
    , 4))\n        for (Z mask = 0; mask < (Z(1) << p.size()); ++mask) {\n       \
    \     S lock;\n            for (Z i = 0; i < p.size(); ++i)\n                lock\
    \ += (mask >> i & 1) ? '1' : '0';\n            Z best = p.size() + 1;\n      \
    \      for (Z m = mask; m < (Z(1) << p.size()); ++m) {\n                if ((m\
    \ & mask) != mask)\n                    continue;\n                S s;\n    \
    \            for (Z i = 0; i < p.size(); ++i)\n                    if (m >> i\
    \ & 1)\n                        s += p[i];\n                if (dyck(s))\n   \
    \                 best = std::min(best, p.size() - s.size());\n            }\n\
    \            auto x = locked_bracket_deletions(p, lock);\n            assert((best\
    \ <= p.size()) == x.has_value());\n            if (x) {\n                assert(x->deletions\
    \ == best && x->kept.size() == p.size() - best);\n                S s;\n     \
    \           Z seen = 0;\n                for (auto i : x->kept) {\n          \
    \          s += p.at(i);\n                    seen |= Z(1) << i;\n           \
    \     }\n                assert(dyck(s) && (seen & mask) == mask);\n         \
    \   }\n            ++checks;\n        }\n    bool ov = false;\n    try {\n   \
    \     (void)best_embedding_insertion(S(100, 'a'), S(50, 'a'));\n    } catch (const\
    \ std::overflow_error &) {\n        ov = true;\n    }\n    assert(ov);\n    assert(best_embedding_insertion(S(100,\
    \ 'a'), S(50, 'a') + \"zz\").embeddings == 0);\n    std::cout << checks << \"\
    \ independent comparisons passed\\n\";\n}"
  dependsOn:
  - daily/string/WordPrograms.hpp
  - daily/string/ConstrainedMirrorEdits.hpp
  isVerificationFile: false
  path: tests/fixed_string_operations_09.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:25:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fixed_string_operations_09.cpp
layout: document
redirect_from:
- /library/tests/fixed_string_operations_09.cpp
- /library/tests/fixed_string_operations_09.cpp.html
title: tests/fixed_string_operations_09.cpp
---
