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
    - https://28q.github.io/eezCPLibrary/daily/string/ConstrainedMirrorEdits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/ConstrainedMirrorEdits.hpp
  bundledCode: "#line 2 \"daily/string/ConstrainedMirrorEdits.hpp\"\n            \
    \ // https://github.com/28q/eezCPLibrary/blob/main/daily/string/ConstrainedMirrorEdits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ConstrainedMirrorEdits.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct EmbeddingInsertion {\n    std::uint64_t embeddings;\n    std::size_t\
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
    \    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/string/ConstrainedMirrorEdits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ConstrainedMirrorEdits.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct EmbeddingInsertion {\n    std::uint64_t embeddings;\n    std::size_t\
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
    \    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/ConstrainedMirrorEdits.hpp
  requiredBy:
  - tests/fixed_string_operations_09.cpp
  timestamp: '2026-12-25 02:25:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/ConstrainedMirrorEdits.hpp
layout: document
title: "\u90E8\u5206\u5217\u51FA\u73FE\u30FB\u93E1\u6620\u30FB\u62EC\u5F27\u306E\u5236\
  \u7D04\u4ED8\u304D\u7DE8\u96C6"
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="text-max-embeddings-one-insert"></a>

任意パターン用のこのAPIに加え、長さ3専用の[別実装と旧API](WordMorphismsAndCutProfiles.hpp.html#text-one-insert-maximizes-three-letter-embeddings)も利用できます。

## 1文字挿入後の部分列出現数最大化

文字列に1文字を挿入した後の、指定パターンの部分列としての出現数を最大化する。

- **API:** `best_embedding_insertion(p,t,cap=2000000)`。非空パターン。真の最大値が uint64_t を超える場合のみ overflow_error。表が大きければ length_error。
- **根拠:** 新しい出現は挿入文字を使う位置で一意に分割できる。その前後の部分列個数の積を同じ文字について足す。
- **計算量:** 固定バイト文字集合で $O((N+1)M)$ 時間・空間。

<a id="text-allowed-mirror-insert"></a>

## 許可文字だけを挿入して回文化

入力列に対し、許可集合の文字のみを挿入して回文にする最少回数を求める。

- **API:** `allowed_mirror_insertions(p, allowed, cap=2000000)`。バイト列。表サイズ上限超過では length_error。
- **根拠:** 端同士を組にするか、片側の端に挿入文字を対応させる。両側に新規文字を置く最適解は不要。
- **計算量:** $O(N^2+A)$ 時間・$O(N^2)$ 空間。

<a id="text-largest-budget-palindrome"></a>

## 予算内の数字置換で最大の回文

十進数字列と位置置換の予算に対し、作れる辞書順最大の回文を求める。

- **API:** `greatest_budget_palindrome(p,budget)`。長さは固定、先頭0も文字として扱う。
- **根拠:** 左右の不一致に最低1手ずつを確保する。余剰手数で外側から9に上げられるか判定すれば辞書順で最大。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-histogram-palindrome-fill"></a>

## 文字頻度を指定した辞書順最小回文補完

穴付き列と使用後の全ての文字を表す多重集合に対し、辞書順最小の回文補完を求める。

- **API:** `histogram_palindrome_completion(pattern,bag)`。? は穴専用。比較は符号なしバイト順。
- **根拠:** 鏡像位置で確定した組を先に消費し、奇数頻度の文字を中央に確保する。残りの外側の穴に最小の同字組を順に置く。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-locked-dyck-deletion"></a>

## 固定括弧を残す最少削除

3種類の括弧列と削除禁止位置に対し、禁止位置を残して整った括弧列にする最少削除数を求める。

- **API:** `locked_bracket_deletions(p, lock, max_n=280)`。lock は同じ長さの01列で、1は削除禁止。上限超過では length_error。
- **根拠:** 左端を消すか、残すならそれと対応する閉じ括弧を選ぶ。対応の内側と右側は独立。
- **計算量:** $O(N^3)$ 時間、$O(N^2)$ 空間。

## 使用例

~~~cpp
#include "daily/string/ConstrainedMirrorEdits.hpp"
#include <cassert>
int main() {
    { auto x=eez::daily::best_embedding_insertion("ab","ab");assert(x.embeddings==2); }
    { auto x=eez::daily::allowed_mirror_insertions("ab","a");assert(x&&x->word=="aba"); }
    { assert(eez::daily::greatest_budget_palindrome("3943",1)=="3993"); }
    { assert(eez::daily::histogram_palindrome_completion("????","baba")=="abba"); }
    { auto x=eez::daily::locked_bracket_deletions("([)]","1010");assert(x&&x->deletions==2); }
}
~~~
