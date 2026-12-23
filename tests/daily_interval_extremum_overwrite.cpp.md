---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/IntervalExtremumOverwrite.hpp
    title: "\u533A\u9593\u3092\u73FE\u5728\u306E\u6700\u5927\u5024\u30FB\u6700\u5C0F\
      \u5024\u3067\u4E0A\u66F8\u304D\u3059\u308B\u6700\u77ED\u624B\u9806"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/IntervalExtremumOverwrite.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalExtremumOverwrite.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <iterator>\n\
    #include <numeric>\n#include <optional>\n#include <set>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nnamespace interval_extremum_overwrite_detail\
    \ {\nusing Plan = std::vector<std::pair<std::size_t, std::size_t>>;\ntemplate<class\
    \ Sequence, class Before>\ninline std::optional<Plan> solve(const Sequence& p,\
    \ const Sequence& q, Before before) {\n    const std::size_t n = p.size();\n \
    \   if (n != q.size()) return std::nullopt;\n    for (std::size_t i = 0; i < n;\
    \ ++i) if (before(q[i], p[i])) return std::nullopt;\n    std::vector<std::size_t>\
    \ src(n), dst(n);\n    std::iota(src.begin(), src.end(), std::size_t{0});\n  \
    \  std::iota(dst.begin(), dst.end(), std::size_t{0});\n    auto sort_by = [&](auto&\
    \ order, const auto& values) {\n        std::sort(order.begin(), order.end(),\
    \ [&](std::size_t i, std::size_t j) {\n            if (before(values[i], values[j]))\
    \ return true;\n            if (before(values[j], values[i])) return false;\n\
    \            return i < j;\n        });\n    };\n    sort_by(src, p);\n    sort_by(dst,\
    \ q);\n    // At value x, the cells between successive walls satisfy p[i] <= x\
    \ <= q[i]\n    // (all inequalities reversed for set-to-min). n is the permanent\
    \ right wall.\n    std::set<std::size_t> wall;\n    for (auto i : src) wall.insert(i);\n\
    \    wall.insert(n);\n    Plan answer;\n    std::size_t a = 0, b = 0;\n    while\
    \ (b < n) {\n        const auto& x = q[dst[b]];\n        while (a < n && before(p[src[a]],\
    \ x)) wall.erase(src[a++]);\n        const auto src_first = src.begin() + a;\n\
    \        while (a < n && !before(x, p[src[a]])) wall.erase(src[a++]);\n      \
    \  const auto src_last = src.begin() + a;  // positions of the original x, sorted\n\
    \        auto end = b;\n        while (end < n && !before(x, q[dst[end]])) ++end;\n\
    \        std::size_t last_wall = 0;\n        for (auto j = b; j < end; ++j) {\n\
    \            const auto i = dst[j];\n            if (!before(p[i], x)) continue;\
    \  // already equal\n            const auto hi = wall.lower_bound(i);  // i itself\
    \ is not a wall\n            if (*hi != last_wall) {\n                const auto\
    \ lo = hi == wall.begin() ? 0 : *std::prev(hi) + 1;\n                const auto\
    \ seed = std::lower_bound(src_first, src_last, lo);\n                if (seed\
    \ == src_last || *seed >= *hi) return std::nullopt;\n                answer.emplace_back(std::min(i,\
    \ *seed), std::max(i, *seed) + 1);\n                last_wall = *hi;\n       \
    \     } else {\n                answer.back().second = std::max(answer.back().second,\
    \ i + 1);\n            }\n        }\n        while (b < end) wall.insert(dst[b++]);\n\
    \    }\n    return answer;\n}\n} // namespace interval_extremum_overwrite_detail\n\
    \n// Each [l,r) is overwritten by its CURRENT maximum. The number of intervals\
    \ is minimal.\ntemplate<class Sequence>\ninline auto interval_set_to_max_plan(const\
    \ Sequence& p, const Sequence& q) {\n    return interval_extremum_overwrite_detail::solve(p,\
    \ q, std::less<>{});\n}\n// The dual uses one comparison direction; no negation\
    \ or numeric sentinel is needed.\ntemplate<class Sequence>\ninline auto interval_set_to_min_plan(const\
    \ Sequence& p, const Sequence& q) {\n    return interval_extremum_overwrite_detail::solve(p,\
    \ q, std::greater<>{});\n}\n} // namespace eez::daily\n#line 3 \"tests/daily_interval_extremum_overwrite.cpp\"\
    \n#include <array>\n#include <cassert>\n#include <cstdint>\n#include <iostream>\n\
    #include <limits>\n#include <queue>\n#line 10 \"tests/daily_interval_extremum_overwrite.cpp\"\
    \n\nint main() {\n    using namespace eez::daily;\n    std::uint64_t checked =\
    \ 0;\n    for (int n = 0, count = 1; n <= 6; ++n, count *= 3) {\n        std::vector<std::vector<int>>\
    \ s(count, std::vector<int>(n));\n        for (int v = 0; v < count; ++v) {\n\
    \            int tmp = v;\n            for (int i = n; i-- > 0;) { s[v][i] = tmp%3;\
    \ tmp/=3; }\n        }\n        for (bool mx : {false, true}) {\n            std::vector<std::vector<int>>\
    \ edge(count);\n            for (int v = 0; v < count; ++v) {\n              \
    \  for (int l = 0; l < n; ++l) for (int r = l+1; r <= n; ++r) {\n            \
    \        auto t = s[v];\n                    auto b = t.begin()+l, e = t.begin()+r;\n\
    \                    int x = mx ? *std::max_element(b,e) : *std::min_element(b,e);\n\
    \                    std::fill(b,e,x);\n                    int u = 0; for (int\
    \ y : t) u = u*3+y;\n                    if (u != v) edge[v].push_back(u);\n \
    \               }\n            }\n            for (int v = 0; v < count; ++v)\
    \ {\n                std::vector<int> d(count,-1);\n                d[v] = 0;\n\
    \                std::queue<int> queue; queue.push(v);\n                while\
    \ (!queue.empty()) {\n                    int x = queue.front(); queue.pop();\n\
    \                    for (int y : edge[x]) if (d[y] < 0) {\n                 \
    \       d[y] = d[x]+1; queue.push(y);\n                    }\n               \
    \ }\n                for (int u = 0; u < count; ++u) {\n                    const\
    \ auto p = mx ? interval_set_to_max_plan(s[v],s[u]) :\n                      \
    \                  interval_set_to_min_plan(s[v],s[u]);\n                    assert(p.has_value()\
    \ == (d[u] >= 0));\n                    if (p) {\n                        assert(p->size()\
    \ == static_cast<std::size_t>(d[u]));\n                        auto cur = s[v];\n\
    \                        for (auto [l,r] : *p) {\n                           \
    \ assert(l < r && r <= cur.size());\n                            auto b = cur.begin()+l,\
    \ e = cur.begin()+r;\n                            int x = mx ? *std::max_element(b,e)\
    \ : *std::min_element(b,e);\n                            std::fill(b,e,x);\n \
    \                       }\n                        assert(cur == s[u]);\n    \
    \                }\n                    ++checked;\n                }\n      \
    \      }\n        }\n    }\n    assert(checked == 1195742);\n    // Codeforces\
    \ 1904D1/D2 published samples (YES/NO only).\n    const std::vector<std::vector<int>>\
    \ a{{1,2,3,2,4}, {3,4,2,2,4}, {3,2,1,1,1}, {1,1}, {1,1,2}};\n    const std::vector<std::vector<int>>\
    \ b{{1,3,3,2,4}, {3,4,3,4,4}, {3,3,3,2,2}, {1,2}, {2,1,2}};\n    const bool yes[]\
    \ = {true,false,true,false,false};\n    for (std::size_t i = 0; i < a.size();\
    \ ++i) assert(interval_set_to_max_plan(a[i],b[i]).has_value()==yes[i]);\n    assert(!interval_set_to_min_plan(a[0],b[4]));\n\
    \    using Int = std::int64_t;\n    const Int lo = std::numeric_limits<Int>::min(),\
    \ hi = std::numeric_limits<Int>::max();\n    const std::array<Int,4> c{hi,lo,hi,lo},\
    \ d{lo,lo,lo,lo}, e{hi,hi,hi,hi};\n    assert(interval_set_to_min_plan(c,d)->size()==1\
    \ && interval_set_to_max_plan(c,e)->size()==1);\n    constexpr int n = 200000;\n\
    \    std::vector<int> large(n), target(n);\n    for (int i = 0; i < n; i += 2)\
    \ {\n        large[i] = target[i] = target[i+1] = i+1;\n        large[i+1] = -1;\n\
    \    }\n    const auto many = interval_set_to_max_plan(large,target);\n    assert(many\
    \ && many->size()==n/2);\n    for (auto [l,r] : *many) {\n        assert(r==l+2);\n\
    \        large[l+1] = std::max(large[l],large[l+1]);\n    }\n    assert(large==target);\n\
    \    std::cout << checked << \" min/max BFS pair distances and witness replays\
    \ passed\\n\";\n}\n"
  code: "#include \"../daily/algorithm/IntervalExtremumOverwrite.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <cstdint>\n#include <iostream>\n\
    #include <limits>\n#include <queue>\n#include <vector>\n\nint main() {\n    using\
    \ namespace eez::daily;\n    std::uint64_t checked = 0;\n    for (int n = 0, count\
    \ = 1; n <= 6; ++n, count *= 3) {\n        std::vector<std::vector<int>> s(count,\
    \ std::vector<int>(n));\n        for (int v = 0; v < count; ++v) {\n         \
    \   int tmp = v;\n            for (int i = n; i-- > 0;) { s[v][i] = tmp%3; tmp/=3;\
    \ }\n        }\n        for (bool mx : {false, true}) {\n            std::vector<std::vector<int>>\
    \ edge(count);\n            for (int v = 0; v < count; ++v) {\n              \
    \  for (int l = 0; l < n; ++l) for (int r = l+1; r <= n; ++r) {\n            \
    \        auto t = s[v];\n                    auto b = t.begin()+l, e = t.begin()+r;\n\
    \                    int x = mx ? *std::max_element(b,e) : *std::min_element(b,e);\n\
    \                    std::fill(b,e,x);\n                    int u = 0; for (int\
    \ y : t) u = u*3+y;\n                    if (u != v) edge[v].push_back(u);\n \
    \               }\n            }\n            for (int v = 0; v < count; ++v)\
    \ {\n                std::vector<int> d(count,-1);\n                d[v] = 0;\n\
    \                std::queue<int> queue; queue.push(v);\n                while\
    \ (!queue.empty()) {\n                    int x = queue.front(); queue.pop();\n\
    \                    for (int y : edge[x]) if (d[y] < 0) {\n                 \
    \       d[y] = d[x]+1; queue.push(y);\n                    }\n               \
    \ }\n                for (int u = 0; u < count; ++u) {\n                    const\
    \ auto p = mx ? interval_set_to_max_plan(s[v],s[u]) :\n                      \
    \                  interval_set_to_min_plan(s[v],s[u]);\n                    assert(p.has_value()\
    \ == (d[u] >= 0));\n                    if (p) {\n                        assert(p->size()\
    \ == static_cast<std::size_t>(d[u]));\n                        auto cur = s[v];\n\
    \                        for (auto [l,r] : *p) {\n                           \
    \ assert(l < r && r <= cur.size());\n                            auto b = cur.begin()+l,\
    \ e = cur.begin()+r;\n                            int x = mx ? *std::max_element(b,e)\
    \ : *std::min_element(b,e);\n                            std::fill(b,e,x);\n \
    \                       }\n                        assert(cur == s[u]);\n    \
    \                }\n                    ++checked;\n                }\n      \
    \      }\n        }\n    }\n    assert(checked == 1195742);\n    // Codeforces\
    \ 1904D1/D2 published samples (YES/NO only).\n    const std::vector<std::vector<int>>\
    \ a{{1,2,3,2,4}, {3,4,2,2,4}, {3,2,1,1,1}, {1,1}, {1,1,2}};\n    const std::vector<std::vector<int>>\
    \ b{{1,3,3,2,4}, {3,4,3,4,4}, {3,3,3,2,2}, {1,2}, {2,1,2}};\n    const bool yes[]\
    \ = {true,false,true,false,false};\n    for (std::size_t i = 0; i < a.size();\
    \ ++i) assert(interval_set_to_max_plan(a[i],b[i]).has_value()==yes[i]);\n    assert(!interval_set_to_min_plan(a[0],b[4]));\n\
    \    using Int = std::int64_t;\n    const Int lo = std::numeric_limits<Int>::min(),\
    \ hi = std::numeric_limits<Int>::max();\n    const std::array<Int,4> c{hi,lo,hi,lo},\
    \ d{lo,lo,lo,lo}, e{hi,hi,hi,hi};\n    assert(interval_set_to_min_plan(c,d)->size()==1\
    \ && interval_set_to_max_plan(c,e)->size()==1);\n    constexpr int n = 200000;\n\
    \    std::vector<int> large(n), target(n);\n    for (int i = 0; i < n; i += 2)\
    \ {\n        large[i] = target[i] = target[i+1] = i+1;\n        large[i+1] = -1;\n\
    \    }\n    const auto many = interval_set_to_max_plan(large,target);\n    assert(many\
    \ && many->size()==n/2);\n    for (auto [l,r] : *many) {\n        assert(r==l+2);\n\
    \        large[l+1] = std::max(large[l],large[l+1]);\n    }\n    assert(large==target);\n\
    \    std::cout << checked << \" min/max BFS pair distances and witness replays\
    \ passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/IntervalExtremumOverwrite.hpp
  isVerificationFile: false
  path: tests/daily_interval_extremum_overwrite.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_interval_extremum_overwrite.cpp
layout: document
redirect_from:
- /library/tests/daily_interval_extremum_overwrite.cpp
- /library/tests/daily_interval_extremum_overwrite.cpp.html
title: tests/daily_interval_extremum_overwrite.cpp
---
