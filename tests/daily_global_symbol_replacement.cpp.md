---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/GlobalSymbolReplacementPlan.hpp
    title: "\u540C\u4E00\u8A18\u53F7\u306E\u5168\u51FA\u73FE\u3092\u4E00\u62EC\u7F6E\
      \u63DB\u3059\u308B\u6700\u5C0F\u5217\u5909\u63DB\u56DE\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/GlobalSymbolReplacementPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/GlobalSymbolReplacementPlan.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace global_symbol_replacement_detail {\nusing\
    \ IdMoves = std::vector<std::pair<int, int>>;\n\n// f[x] is the unique final label\
    \ required for positions originally labeled x;\n// -1 denotes a symbol absent\
    \ from the source.\ninline std::optional<IdMoves> schedule(const std::vector<int>&\
    \ f) {\n    const int k = static_cast<int>(f.size());\n    std::vector<int> indeg(k),\
    \ pred(k), peel;\n    std::vector<unsigned char> target(k), done(k);\n    for\
    \ (int x = 0; x < k; ++x) if (f[x] >= 0) {\n        target[f[x]] = true;\n   \
    \     if (f[x] != x) ++indeg[f[x]];\n    }\n    int spare = -1;\n    for (int\
    \ x = 0; x < k; ++x) {\n        if (!target[x]) spare = x;\n        if (!indeg[x])\
    \ peel.push_back(x);\n    }\n    for (std::size_t i = 0; i < peel.size(); ++i)\
    \ {\n        const int x = peel[i], y = f[x];\n        if (y >= 0 && y != x &&\
    \ !--indeg[y]) peel.push_back(y);\n    }\n    // Exactly the vertices in nontrivial\
    \ cycles survive the peel.\n    for (int x = 0; x < k; ++x) if (indeg[x]) pred[f[x]]\
    \ = x;\n    IdMoves ops;\n    auto unwind = [&](int entry, int buffer) {\n   \
    \     int hole = pred[entry];\n        ops.emplace_back(hole, buffer);\n     \
    \   while (hole != entry) {\n            done[hole] = true;\n            ops.emplace_back(pred[hole],\
    \ hole);\n            hole = pred[hole];\n        }\n        done[entry] = true;\n\
    \        ops.emplace_back(buffer, entry);\n    };\n    // An incoming x->y is\
    \ a free buffer: x and pred[y] have the same goal.\n    for (int x : peel) {\n\
    \        const int y = f[x];\n        if (y >= 0 && indeg[y] && !done[y]) {\n\
    \            unwind(y, x);\n            done[x] = true;\n        }\n    }\n  \
    \  // Send all remaining tree vertices after their destinations are settled.\n\
    \    for (auto it = peel.rbegin(); it != peel.rend(); ++it) {\n        const int\
    \ x = *it;\n        if (!done[x] && f[x] >= 0 && f[x] != x) ops.emplace_back(x,\
    \ f[x]);\n    }\n    // A symbol missing in the target is now empty. Reuse it\
    \ for pure cycles.\n    for (int x = 0; x < k; ++x) if (indeg[x] && !done[x])\
    \ {\n        if (spare < 0) return std::nullopt;\n        unwind(x, spare);\n\
    \    }\n    return ops;\n}\n} // namespace global_symbol_replacement_detail\n\n\
    // Return a shortest sequence of global replacements x->y over labels [0,k).\n\
    inline std::optional<std::vector<std::pair<int, int>>> global_symbol_replacement_plan(\n\
    \    std::span<const int> source, std::span<const int> target, int k) {\n    if\
    \ (k < 0 || source.size() != target.size()) return std::nullopt;\n    std::vector<int>\
    \ f(k, -1);\n    for (std::size_t i = 0; i < source.size(); ++i) {\n        const\
    \ int x = source[i], y = target[i];\n        if (x < 0 || x >= k || y < 0 || y\
    \ >= k || (f[x] >= 0 && f[x] != y))\n            return std::nullopt;\n      \
    \  f[x] = y;\n    }\n    return global_symbol_replacement_detail::schedule(f);\n\
    }\n\n// Byte strings, explicit distinct allowed symbols (including any temporary\
    \ symbol).\ninline std::optional<std::vector<std::pair<char, char>>> global_symbol_replacement_plan(\n\
    \    std::string_view source, std::string_view target, std::string_view alphabet)\
    \ {\n    if (source.size() != target.size()) return std::nullopt;\n    std::array<int,\
    \ std::size_t{1} + std::numeric_limits<unsigned char>::max()> id;\n    id.fill(-1);\n\
    \    for (std::size_t j = 0; j < alphabet.size(); ++j) {\n        int& v = id[static_cast<unsigned\
    \ char>(alphabet[j])];\n        if (v >= 0) return std::nullopt;\n        v =\
    \ static_cast<int>(j);\n    }\n    std::vector<int> f(alphabet.size(), -1);\n\
    \    for (std::size_t i = 0; i < source.size(); ++i) {\n        const int x =\
    \ id[static_cast<unsigned char>(source[i])];\n        const int y = id[static_cast<unsigned\
    \ char>(target[i])];\n        if (x < 0 || y < 0 || (f[x] >= 0 && f[x] != y))\
    \ return std::nullopt;\n        f[x] = y;\n    }\n    const auto ids = global_symbol_replacement_detail::schedule(f);\n\
    \    if (!ids) return std::nullopt;\n    std::vector<std::pair<char, char>> ret;\n\
    \    ret.reserve(ids->size());\n    for (auto [x, y] : *ids) ret.emplace_back(alphabet[x],\
    \ alphabet[y]);\n    return ret;\n}\n} // namespace eez::daily\n#line 2 \"tests/daily_global_symbol_replacement.cpp\"\
    \n#include <algorithm>\n#include <cstdint>\n#include <cassert>\n#include <iostream>\n\
    #include <queue>\n#include <string>\n#line 9 \"tests/daily_global_symbol_replacement.cpp\"\
    \n\nstatic int encode(const std::vector<int>& a, int k) {\n    int t = 0;\n  \
    \  for (int x : a) t = t*k+x;\n    return t;\n}\nstatic void check(std::uint64_t&\
    \ cases, int k, int len, bool canonical) {\n    int states = 1;\n    for (int\
    \ i = 0; i < len; ++i) states *= k;\n    std::vector<std::vector<int>> s(states,\
    \ std::vector<int>(len)), edge(states);\n    for (int v = 0; v < states; ++v)\
    \ {\n        int q = v;\n        for (int j = len; j-- > 0;) { s[v][j] = q % k;\
    \ q /= k; }\n        // Literal operation, independent of any functional graph\
    \ or schedule.\n        for (int x = 0; x < k; ++x) for (int y = 0; y < k; ++y)\
    \ if (x != y) {\n            auto tmp = s[v]; std::replace(tmp.begin(), tmp.end(),\
    \ x, y);\n            const int next = encode(tmp,k);\n            if (next !=\
    \ v) edge[v].push_back(next);\n        }\n    }\n    std::vector<int> initial(len);\n\
    \    for (int i = 0; i < len; ++i) initial[i] = i;\n    for (int v = 0; v < states;\
    \ ++v) {\n        if (canonical && s[v] != initial) continue;\n        std::vector<int>\
    \ dist(states, -1);\n        dist[v] = 0;\n        std::queue<int> queue;\n  \
    \      queue.push(v);\n        while (!queue.empty()) {\n            int x = queue.front();\
    \ queue.pop();\n            for (int y : edge[x]) if (dist[y] < 0) {\n       \
    \         dist[y] = dist[x]+1;\n                queue.push(y);\n            }\n\
    \        }\n        for (int y = 0; y < states; ++y) {\n            const auto\
    \ p = eez::daily::global_symbol_replacement_plan(s[v], s[y], k);\n           \
    \ assert(p.has_value() == (dist[y] >= 0));\n            if (p) {\n           \
    \     assert(static_cast<int>(p->size()) == dist[y]);\n                auto tmp\
    \ = s[v];\n                for (auto [a,b] : *p) {\n                    assert(0\
    \ <= a && a < k && 0 <= b && b < k && a != b);\n                    assert(std::find(tmp.begin(),\
    \ tmp.end(), a) != tmp.end());\n                    std::replace(tmp.begin(),\
    \ tmp.end(), a, b);\n                }\n                assert(tmp == s[y]);\n\
    \            }\n            ++cases;\n        }\n    }\n}\nint main() {\n    using\
    \ eez::daily::global_symbol_replacement_plan;\n    std::uint64_t cases = 0;\n\
    \    for (int k = 1; k <= 4; ++k) for (int n = 0; n <= 4; ++n)\n        check(cases,\
    \ k, n, false);\n    // Every mapping from s distinct source symbols into an alphabet\
    \ of size 5.\n    for (int s = 0; s <= 5; ++s) check(cases, 5, s, true);\n   \
    \ assert(!global_symbol_replacement_plan(\"a\", \"b\", \"abbb\"));\n    assert(!global_symbol_replacement_plan(\"\
    a\", \"c\", \"ab\"));\n    assert(!global_symbol_replacement_plan(\"aa\", \"ab\"\
    , \"abc\"));\n    assert(!global_symbol_replacement_plan(\"a\", \"ab\", \"ab\"\
    ));\n    assert(!global_symbol_replacement_plan(\"ab\", \"ba\", \"ab\"));\n  \
    \  assert(global_symbol_replacement_plan(\"\", \"\", \"\")->empty());\n    std::string\
    \ bytes(\"\\0\\xFF\",2), target(bytes.rbegin(), bytes.rend()), alphabet = bytes+\"\
    x\";\n    const auto p = global_symbol_replacement_plan(bytes, target, alphabet);\n\
    \    assert(p && p->size() == 3);\n    for (auto [a,b] : *p) std::replace(bytes.begin(),\
    \ bytes.end(), a, b);\n    assert(bytes == target);\n    const std::vector<int>\
    \ empty, bad{-1}, too_big{3};\n    assert(!global_symbol_replacement_plan(empty,empty,-1));\n\
    \    assert(!global_symbol_replacement_plan(bad,bad,3));\n    assert(!global_symbol_replacement_plan(too_big,too_big,3));\n\
    \    // No initially empty label. First solve a branch entering cycle (0,1)\n\
    \    // and its chain; the vacated leaf is then recycled for two pure cycles.\n\
    \    std::string s = \"abcdefgh\", t = \"baacfehg\";\n    const auto mixed = global_symbol_replacement_plan(s,t,s);\n\
    \    assert(mixed && mixed->size()==10);\n    for (auto [a,b] : *mixed) std::replace(s.begin(),\
    \ s.end(), a, b);\n    assert(s == t);\n    constexpr int n = 100000;\n    std::vector<int>\
    \ a(n), b(n);\n    for (int i = 0; i < n; ++i) { a[i] = i; b[i] = std::min(n-1,i+1);\
    \ }\n    const auto chain = global_symbol_replacement_plan(a,b,n);\n    assert(chain\
    \ && chain->size() == n-1);\n    for (int i = 0; i < n-1; ++i) {\n        assert((*chain)[i].first\
    \ == n-2-i && (*chain)[i].second == n-1-i);\n    }\n    std::cout << cases <<\
    \ \" explicit BFS pairs; all reachable shortest schedules replayed\\n\";\n}\n"
  code: "#include \"../daily/string/GlobalSymbolReplacementPlan.hpp\"\n#include <algorithm>\n\
    #include <cstdint>\n#include <cassert>\n#include <iostream>\n#include <queue>\n\
    #include <string>\n#include <vector>\n\nstatic int encode(const std::vector<int>&\
    \ a, int k) {\n    int t = 0;\n    for (int x : a) t = t*k+x;\n    return t;\n\
    }\nstatic void check(std::uint64_t& cases, int k, int len, bool canonical) {\n\
    \    int states = 1;\n    for (int i = 0; i < len; ++i) states *= k;\n    std::vector<std::vector<int>>\
    \ s(states, std::vector<int>(len)), edge(states);\n    for (int v = 0; v < states;\
    \ ++v) {\n        int q = v;\n        for (int j = len; j-- > 0;) { s[v][j] =\
    \ q % k; q /= k; }\n        // Literal operation, independent of any functional\
    \ graph or schedule.\n        for (int x = 0; x < k; ++x) for (int y = 0; y <\
    \ k; ++y) if (x != y) {\n            auto tmp = s[v]; std::replace(tmp.begin(),\
    \ tmp.end(), x, y);\n            const int next = encode(tmp,k);\n           \
    \ if (next != v) edge[v].push_back(next);\n        }\n    }\n    std::vector<int>\
    \ initial(len);\n    for (int i = 0; i < len; ++i) initial[i] = i;\n    for (int\
    \ v = 0; v < states; ++v) {\n        if (canonical && s[v] != initial) continue;\n\
    \        std::vector<int> dist(states, -1);\n        dist[v] = 0;\n        std::queue<int>\
    \ queue;\n        queue.push(v);\n        while (!queue.empty()) {\n         \
    \   int x = queue.front(); queue.pop();\n            for (int y : edge[x]) if\
    \ (dist[y] < 0) {\n                dist[y] = dist[x]+1;\n                queue.push(y);\n\
    \            }\n        }\n        for (int y = 0; y < states; ++y) {\n      \
    \      const auto p = eez::daily::global_symbol_replacement_plan(s[v], s[y], k);\n\
    \            assert(p.has_value() == (dist[y] >= 0));\n            if (p) {\n\
    \                assert(static_cast<int>(p->size()) == dist[y]);\n           \
    \     auto tmp = s[v];\n                for (auto [a,b] : *p) {\n            \
    \        assert(0 <= a && a < k && 0 <= b && b < k && a != b);\n             \
    \       assert(std::find(tmp.begin(), tmp.end(), a) != tmp.end());\n         \
    \           std::replace(tmp.begin(), tmp.end(), a, b);\n                }\n \
    \               assert(tmp == s[y]);\n            }\n            ++cases;\n  \
    \      }\n    }\n}\nint main() {\n    using eez::daily::global_symbol_replacement_plan;\n\
    \    std::uint64_t cases = 0;\n    for (int k = 1; k <= 4; ++k) for (int n = 0;\
    \ n <= 4; ++n)\n        check(cases, k, n, false);\n    // Every mapping from\
    \ s distinct source symbols into an alphabet of size 5.\n    for (int s = 0; s\
    \ <= 5; ++s) check(cases, 5, s, true);\n    assert(!global_symbol_replacement_plan(\"\
    a\", \"b\", \"abbb\"));\n    assert(!global_symbol_replacement_plan(\"a\", \"\
    c\", \"ab\"));\n    assert(!global_symbol_replacement_plan(\"aa\", \"ab\", \"\
    abc\"));\n    assert(!global_symbol_replacement_plan(\"a\", \"ab\", \"ab\"));\n\
    \    assert(!global_symbol_replacement_plan(\"ab\", \"ba\", \"ab\"));\n    assert(global_symbol_replacement_plan(\"\
    \", \"\", \"\")->empty());\n    std::string bytes(\"\\0\\xFF\",2), target(bytes.rbegin(),\
    \ bytes.rend()), alphabet = bytes+\"x\";\n    const auto p = global_symbol_replacement_plan(bytes,\
    \ target, alphabet);\n    assert(p && p->size() == 3);\n    for (auto [a,b] :\
    \ *p) std::replace(bytes.begin(), bytes.end(), a, b);\n    assert(bytes == target);\n\
    \    const std::vector<int> empty, bad{-1}, too_big{3};\n    assert(!global_symbol_replacement_plan(empty,empty,-1));\n\
    \    assert(!global_symbol_replacement_plan(bad,bad,3));\n    assert(!global_symbol_replacement_plan(too_big,too_big,3));\n\
    \    // No initially empty label. First solve a branch entering cycle (0,1)\n\
    \    // and its chain; the vacated leaf is then recycled for two pure cycles.\n\
    \    std::string s = \"abcdefgh\", t = \"baacfehg\";\n    const auto mixed = global_symbol_replacement_plan(s,t,s);\n\
    \    assert(mixed && mixed->size()==10);\n    for (auto [a,b] : *mixed) std::replace(s.begin(),\
    \ s.end(), a, b);\n    assert(s == t);\n    constexpr int n = 100000;\n    std::vector<int>\
    \ a(n), b(n);\n    for (int i = 0; i < n; ++i) { a[i] = i; b[i] = std::min(n-1,i+1);\
    \ }\n    const auto chain = global_symbol_replacement_plan(a,b,n);\n    assert(chain\
    \ && chain->size() == n-1);\n    for (int i = 0; i < n-1; ++i) {\n        assert((*chain)[i].first\
    \ == n-2-i && (*chain)[i].second == n-1-i);\n    }\n    std::cout << cases <<\
    \ \" explicit BFS pairs; all reachable shortest schedules replayed\\n\";\n}\n"
  dependsOn:
  - daily/string/GlobalSymbolReplacementPlan.hpp
  isVerificationFile: false
  path: tests/daily_global_symbol_replacement.cpp
  requiredBy: []
  timestamp: '2026-12-24 00:53:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_global_symbol_replacement.cpp
layout: document
redirect_from:
- /library/tests/daily_global_symbol_replacement.cpp
- /library/tests/daily_global_symbol_replacement.cpp.html
title: tests/daily_global_symbol_replacement.cpp
---
