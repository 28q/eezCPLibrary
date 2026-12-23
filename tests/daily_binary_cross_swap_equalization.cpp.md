---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/BinaryCrossSwapEqualization.hpp
    title: "2 \u672C\u306E\u4E8C\u9032\u5217\u3092\u5217\u9593\u4EA4\u63DB\u3067\u4E00\
      \u81F4\u3055\u305B\u308B\u6700\u5C0F\u56DE\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/BinaryCrossSwapEqualization.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/BinaryCrossSwapEqualization.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <optional>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace binary_cross_swap_detail\
    \ {\ntemplate<class Emit>\ninline std::optional<std::size_t> solve(std::string_view\
    \ top, std::string_view bottom,\n                                       char a,\
    \ char b, Emit emit) {\n    const std::size_t n = top.size();\n    if (n != bottom.size()\
    \ || a == b) return std::nullopt;\n    std::array<std::size_t, 2> pending{n, n};\n\
    \    std::size_t cost = 0;\n    for (std::size_t i = 0; i < n; ++i) {\n      \
    \  const char x = top[i], y = bottom[i];\n        if ((x != a && x != b) || (y\
    \ != a && y != b)) return std::nullopt;\n        if (x == y) continue;\n     \
    \   auto& first = pending[x == b];\n        if (first == n) first = i;\n     \
    \   else {\n            // Equal mismatch orientations are both fixed by one cross\
    \ swap.\n            emit(first, i); ++cost;\n            first = n;\n       \
    \ }\n    }\n    if ((pending[0] == n) != (pending[1] == n)) return std::nullopt;\n\
    \    if (pending[0] != n) {\n        // The same column is legal: reverse its\
    \ mismatch orientation first.\n        emit(pending[0], pending[0]);\n       \
    \ emit(pending[0], pending[1]);\n        cost += 2;\n    }\n    return cost;\n\
    }\n} // namespace binary_cross_swap_detail\n\n// One operation is swap(top[i],\
    \ bottom[j]), i and j may coincide.\n// Return the fewest swaps until the two\
    \ strings coincide, not a swap distance to bottom.\ninline std::optional<std::size_t>\
    \ binary_cross_swap_equalization_count(\n        std::string_view top, std::string_view\
    \ bottom, char a = '0', char b = '1') {\n    return binary_cross_swap_detail::solve(top,\
    \ bottom, a, b, [](std::size_t, std::size_t) {});\n}\n\n// Replay each pair (i,j)\
    \ by swapping top[i] and bottom[j] in the CURRENT strings.\ninline std::optional<std::vector<std::pair<std::size_t,\
    \ std::size_t>>> binary_cross_swap_equalization_plan(\n        std::string_view\
    \ top, std::string_view bottom, char a = '0', char b = '1') {\n    const auto\
    \ count = binary_cross_swap_equalization_count(top, bottom, a, b);\n    if (!count)\
    \ return std::nullopt;\n    std::vector<std::pair<std::size_t, std::size_t>> ops;\n\
    \    if (*count != 0) {\n        ops.reserve(*count);\n        binary_cross_swap_detail::solve(top,\
    \ bottom, a, b,\n            [&](std::size_t i, std::size_t j) { ops.emplace_back(i,\
    \ j); });\n    }\n    return ops;\n}\n} // namespace eez::daily\n#line 2 \"tests/daily_binary_cross_swap_equalization.cpp\"\
    \n#include <cassert>\n#include <cstdint>\n#include <iostream>\n#include <queue>\n\
    #include <string>\n#line 9 \"tests/daily_binary_cross_swap_equalization.cpp\"\n\
    \nint main() {\n    using namespace eez::daily;\n    std::uint64_t pairs = 0;\n\
    \    for (int n = 0; n <= 7; ++n) {\n        int half = 1<<n, states = half*half;\n\
    \        std::vector<int> d(states, -1);\n        std::queue<int> q;\n       \
    \ // Multi-source BFS starts in every already-equal pair.\n        for (int x\
    \ = 0; x < half; ++x) {\n            int s = (x<<n) | x;\n            d[s]=0;\
    \ q.push(s);\n        }\n        while (!q.empty()) {\n            int s = q.front();\
    \ q.pop();\n            for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j)\
    \ {\n                if (((s>>i) & 1) == ((s>>(n+j)) & 1)) continue;\n       \
    \         int t = s ^ (1<<i) ^ (1<<(n+j));\n                if (d[t] == -1) {\
    \ d[t]=d[s]+1; q.push(t); }\n            }\n        }\n        for (int s = 0;\
    \ s < states; ++s) {\n            std::string a(n,'0'), b(n,'0');\n          \
    \  for (int i = 0; i < n; ++i) {\n                a[i]=char('0'+((s>>i)&1)); b[i]=char('0'+((s>>(n+i))&1));\n\
    \            }\n            const auto c = binary_cross_swap_equalization_count(a,b);\n\
    \            const auto p = binary_cross_swap_equalization_plan(a,b);\n      \
    \      assert(c.has_value()==(d[s]>=0) && p.has_value()==c.has_value());\n   \
    \         if (p) {\n                assert(p->size()==*c && *c==static_cast<std::size_t>(d[s]));\n\
    \                for (auto [i,j] : *p) { assert(i<a.size() && j<b.size()); std::swap(a[i],b[j]);\
    \ }\n                assert(a==b);\n            }\n            ++pairs;\n    \
    \    }\n    }\n    assert(pairs==21845);\n    // Three public LC1247 samples.\n\
    \    assert(binary_cross_swap_equalization_count(\"xx\",\"yy\",'x','y')==1);\n\
    \    assert(binary_cross_swap_equalization_count(\"xy\",\"yx\",'x','y')==2);\n\
    \    assert(!binary_cross_swap_equalization_count(\"xx\",\"xy\",'x','y'));\n \
    \   assert(!binary_cross_swap_equalization_plan(\"0\",\"00\"));\n    assert(!binary_cross_swap_equalization_count(\"\
    0x\",\"0x\"));\n    assert(!binary_cross_swap_equalization_count(\"\",\"\",'z','z'));\n\
    \    const std::string bytes(\"\\0\\xFF\",2), rev(bytes.rbegin(),bytes.rend());\n\
    \    assert(binary_cross_swap_equalization_count(bytes,rev,'\\0',char(0xff))==2);\n\
    \    std::string a(200000,'0'),b(200000,'1');\n    auto p=binary_cross_swap_equalization_plan(a,b);\n\
    \    assert(p && p->size()==100000);\n    for (auto [i,j] : *p) std::swap(a[i],b[j]);\n\
    \    assert(a==b);\n    std::cout<<pairs<<\" exhaustive two-string BFS pairs,\
    \ all shortest plans replayed\\n\";\n}\n"
  code: "#include \"../daily/string/BinaryCrossSwapEqualization.hpp\"\n#include <cassert>\n\
    #include <cstdint>\n#include <iostream>\n#include <queue>\n#include <string>\n\
    #include <utility>\n#include <vector>\n\nint main() {\n    using namespace eez::daily;\n\
    \    std::uint64_t pairs = 0;\n    for (int n = 0; n <= 7; ++n) {\n        int\
    \ half = 1<<n, states = half*half;\n        std::vector<int> d(states, -1);\n\
    \        std::queue<int> q;\n        // Multi-source BFS starts in every already-equal\
    \ pair.\n        for (int x = 0; x < half; ++x) {\n            int s = (x<<n)\
    \ | x;\n            d[s]=0; q.push(s);\n        }\n        while (!q.empty())\
    \ {\n            int s = q.front(); q.pop();\n            for (int i = 0; i <\
    \ n; ++i) for (int j = 0; j < n; ++j) {\n                if (((s>>i) & 1) == ((s>>(n+j))\
    \ & 1)) continue;\n                int t = s ^ (1<<i) ^ (1<<(n+j));\n        \
    \        if (d[t] == -1) { d[t]=d[s]+1; q.push(t); }\n            }\n        }\n\
    \        for (int s = 0; s < states; ++s) {\n            std::string a(n,'0'),\
    \ b(n,'0');\n            for (int i = 0; i < n; ++i) {\n                a[i]=char('0'+((s>>i)&1));\
    \ b[i]=char('0'+((s>>(n+i))&1));\n            }\n            const auto c = binary_cross_swap_equalization_count(a,b);\n\
    \            const auto p = binary_cross_swap_equalization_plan(a,b);\n      \
    \      assert(c.has_value()==(d[s]>=0) && p.has_value()==c.has_value());\n   \
    \         if (p) {\n                assert(p->size()==*c && *c==static_cast<std::size_t>(d[s]));\n\
    \                for (auto [i,j] : *p) { assert(i<a.size() && j<b.size()); std::swap(a[i],b[j]);\
    \ }\n                assert(a==b);\n            }\n            ++pairs;\n    \
    \    }\n    }\n    assert(pairs==21845);\n    // Three public LC1247 samples.\n\
    \    assert(binary_cross_swap_equalization_count(\"xx\",\"yy\",'x','y')==1);\n\
    \    assert(binary_cross_swap_equalization_count(\"xy\",\"yx\",'x','y')==2);\n\
    \    assert(!binary_cross_swap_equalization_count(\"xx\",\"xy\",'x','y'));\n \
    \   assert(!binary_cross_swap_equalization_plan(\"0\",\"00\"));\n    assert(!binary_cross_swap_equalization_count(\"\
    0x\",\"0x\"));\n    assert(!binary_cross_swap_equalization_count(\"\",\"\",'z','z'));\n\
    \    const std::string bytes(\"\\0\\xFF\",2), rev(bytes.rbegin(),bytes.rend());\n\
    \    assert(binary_cross_swap_equalization_count(bytes,rev,'\\0',char(0xff))==2);\n\
    \    std::string a(200000,'0'),b(200000,'1');\n    auto p=binary_cross_swap_equalization_plan(a,b);\n\
    \    assert(p && p->size()==100000);\n    for (auto [i,j] : *p) std::swap(a[i],b[j]);\n\
    \    assert(a==b);\n    std::cout<<pairs<<\" exhaustive two-string BFS pairs,\
    \ all shortest plans replayed\\n\";\n}\n"
  dependsOn:
  - daily/string/BinaryCrossSwapEqualization.hpp
  isVerificationFile: false
  path: tests/daily_binary_cross_swap_equalization.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:23:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_binary_cross_swap_equalization.cpp
layout: document
redirect_from:
- /library/tests/daily_binary_cross_swap_equalization.cpp
- /library/tests/daily_binary_cross_swap_equalization.cpp.html
title: tests/daily_binary_cross_swap_equalization.cpp
---
