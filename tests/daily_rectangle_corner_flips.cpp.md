---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/RectangleCornerFlips.hpp
    title: "\u9577\u65B9\u5F62\u306E\u56DB\u9685\u3092\u53CD\u8EE2\u3057\u3066\u4E8C\
      \u5024\u76E4\u9762\u3092\u4E00\u81F4\u3055\u305B\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/RectangleCornerFlips.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RectangleCornerFlips.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <ranges>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct RectangleCornerFlip\
    \ {\n    std::size_t top, bottom, left, right;  // inclusive corner cells; top\
    \ < bottom, left < right\n};\nstruct RectangleCornerFlipPlan {\n    std::vector<RectangleCornerFlip>\
    \ moves;\n    std::size_t lower_bound = 0;          // ceil(number of mismatches\
    \ / 4)\n    bool certified_minimum() const { return moves.size() == lower_bound;\
    \ }\n};\n\nnamespace rectangle_corner_detail {\nusing U = std::size_t;\n\ntemplate<class\
    \ Grid>\nstd::pair<U,U> shape(const Grid& g) {\n    const U h = g.size(), w =\
    \ h ? g[0].size() : 0;\n    for (const auto& row : g)\n        if (row.size()\
    \ != w) throw std::invalid_argument(\"ragged rectangle corner grid\");\n    return\
    \ {h,w};\n}\n\ntemplate<class Row>\nbool read(const Row& r, U j) {\n    using\
    \ Cell = std::ranges::range_value_t<Row>;\n    static_assert(std::integral<Cell>);\n\
    \    const Cell v = r[j];\n    if constexpr (std::same_as<Cell,char>) {\n    \
    \    if (v == '0' || v == '1') return v == '1';\n    }\n    if (v == 0 || v ==\
    \ 1) return v != 0;\n    throw std::invalid_argument(\"rectangle corner grid requires\
    \ binary cells\");\n}\n\nstruct Stats {\n    U h = 0, w = 0, mismatches = 0, row\
    \ = 0, col = 0, row_max = 0, col_max = 0;\n};\ntemplate<class P, class Q>\nstd::optional<Stats>\
    \ scan(const P& p, const Q& q) {\n    const auto [h,w] = shape(p);\n    if (shape(q)\
    \ != std::pair{h,w}) return std::nullopt;\n    Stats out;\n    out.h = h; out.w\
    \ = w;\n    std::vector<U> columns(w);\n    bool even = true;\n    for (U i =\
    \ 0; i < h; ++i) {\n        U row = 0;\n        for (U j = 0; j < w; ++j) if (read(p[i],\
    \ j) != read(q[i], j)) {\n            ++row; ++columns[j];\n        }\n      \
    \  even &= row % 2 == 0;\n        if (row > out.row_max) { out.row = i; out.row_max\
    \ = row; }\n        if (row > std::numeric_limits<U>::max() - out.mismatches)\n\
    \            throw std::overflow_error(\"rectangle corner mismatch count\");\n\
    \        out.mismatches += row;\n    }\n    for (U j = 0; j < w; ++j) {\n    \
    \    even &= columns[j] % 2 == 0;\n        if (columns[j] > out.col_max) { out.col\
    \ = j; out.col_max = columns[j]; }\n    }\n    if (!even) return std::nullopt;\n\
    \    return out;\n}\n\n// An adjacent 2x2 square at (i,j) must be used with the\
    \ parity of the\n// inclusive 2D prefix of mismatches ending at (i,j).\ntemplate<class\
    \ P, class Q, class Emit>\nbool adjacent(const P& p, const Q& q, Emit emit) {\n\
    \    const auto [h,w] = shape(p);\n    if (shape(q) != std::pair{h,w}) return\
    \ false;\n    std::vector<bool> column_prefix(w);\n    bool feasible = true;\n\
    \    for (U i = 0; i < h; ++i) {\n        bool prefix = false;\n        for (U\
    \ j = 0; j < w; ++j) {\n            if (read(p[i], j) != read(q[i], j)) column_prefix[j].flip();\n\
    \            prefix ^= column_prefix[j];\n            if (prefix) {\n        \
    \        if (i + 1 < h && j + 1 < w) emit(i,j);\n                else feasible\
    \ = false;\n            }\n        }\n    }\n    return feasible;\n}\n}  // namespace\
    \ rectangle_corner_detail\n\n// Both arbitrary rectangle corners and adjacent\
    \ 2x2 flips have exactly this reachability test.\ntemplate<class P, class Q>\n\
    bool rectangle_corner_flips_reachable(const P& p, const Q& q) {\n    return rectangle_corner_detail::scan(p,\
    \ q).has_value();\n}\n\n// Uses one common pivot row or column. Always a feasible\
    \ witness when present;\n// not generally shortest. At most twice the optimum,\
    \ exact when certified_minimum().\ntemplate<class P, class Q>\nstd::optional<RectangleCornerFlipPlan>\
    \ rectangle_corner_flip_plan(const P& p, const Q& q) {\n    using namespace rectangle_corner_detail;\n\
    \    const auto s = scan(p, q);\n    if (!s) return std::nullopt;\n    RectangleCornerFlipPlan\
    \ result;\n    if (!s->mismatches) return result;\n    result.lower_bound = s->mismatches\
    \ / 4 + (s->mismatches % 4 != 0);\n    result.moves.reserve((s->mismatches - std::max(s->row_max,\
    \ s->col_max)) / 2);\n    if (s->row_max >= s->col_max) {\n        for (U i =\
    \ 0; i < s->h; ++i) if (i != s->row) {\n            U left = s->w;\n         \
    \   for (U j = 0; j < s->w; ++j) if (read(p[i], j) != read(q[i], j)) {\n     \
    \           if (left == s->w) left = j;\n                else {\n            \
    \        result.moves.push_back({std::min(i,s->row), std::max(i,s->row), left,\
    \ j});\n                    left = s->w;\n                }\n            }\n \
    \       }\n    } else {\n        std::vector<U> top(s->w, s->h);\n        for\
    \ (U i = 0; i < s->h; ++i) for (U j = 0; j < s->w; ++j)\n            if (j !=\
    \ s->col && read(p[i], j) != read(q[i], j)) {\n                if (top[j] == s->h)\
    \ top[j] = i;\n                else {\n                    result.moves.push_back({top[j],\
    \ i, std::min(j,s->col), std::max(j,s->col)});\n                    top[j] = s->h;\n\
    \                }\n            }\n    }\n    return result;\n}\n\n// Exactly\
    \ the minimum count when only adjacent 2x2 squares are allowed.\ntemplate<class\
    \ P, class Q>\nstd::optional<std::size_t> adjacent_square_corner_flip_count(const\
    \ P& p, const Q& q) {\n    std::size_t count = 0;\n    if (!rectangle_corner_detail::adjacent(p,\
    \ q, [&](std::size_t, std::size_t) {\n        if (count == std::numeric_limits<std::size_t>::max())\n\
    \            throw std::overflow_error(\"adjacent corner flip count\");\n    \
    \    ++count;\n    })) return std::nullopt;\n    return count;\n}\ntemplate<class\
    \ P, class Q>\nstd::optional<std::vector<RectangleCornerFlip>> adjacent_square_corner_flip_plan(const\
    \ P& p, const Q& q) {\n    std::vector<RectangleCornerFlip> moves;\n    if (!rectangle_corner_detail::adjacent(p,\
    \ q, [&](std::size_t i, std::size_t j) {\n        moves.push_back({i, i+1, j,\
    \ j+1});\n    })) return std::nullopt;\n    return moves;\n}\n\n}  // namespace\
    \ eez::daily\n#line 3 \"tests/daily_rectangle_corner_flips.cpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <queue>\n#include <random>\n#include <string>\n\
    #line 9 \"tests/daily_rectangle_corner_flips.cpp\"\n\nusing namespace eez::daily;\n\
    using Grid = std::vector<std::string>;\n\nstd::vector<int> bfs(int h, int w, bool\
    \ adjacent) {\n    std::vector<int> toggles;\n    std::vector<int> d(1 << (h*w),\
    \ -1);\n    for (int a = 0; a < h; ++a) for (int b = a+1; b < h; ++b)\n      \
    \  for (int c = 0; c < w; ++c) for (int e = c+1; e < w; ++e) {\n            if\
    \ (adjacent && (b-a != 1 || e-c != 1)) continue;\n            toggles.push_back((1<<(a*w+c))\
    \ | (1<<(a*w+e)) | (1<<(b*w+c)) | (1<<(b*w+e)));\n        }\n    std::queue<int>\
    \ q;\n    d[0] = 0; q.push(0);\n    while (!q.empty()) {\n        const int v\
    \ = q.front(); q.pop();\n        for (int toggle : toggles) if (d[v^toggle] <\
    \ 0) {\n            d[v^toggle] = d[v]+1; q.push(v^toggle);\n        }\n    }\n\
    \    return d;\n}\nvoid replay(Grid a, const Grid& b, const std::vector<RectangleCornerFlip>&\
    \ ops, bool adjacent) {\n    for (auto [t, bot, l, r] : ops) {\n        assert(t\
    \ < bot && bot < a.size() && l < r && r < a[t].size());\n        if (adjacent)\
    \ assert(bot-t == 1 && r-l == 1);\n        for (auto row : {t,bot}) for (auto\
    \ col : {l,r})\n            a[row][col] = a[row][col] == '0' ? '1' : '0';\n  \
    \  }\n    assert(a == b);\n}\nint main() {\n    std::mt19937 rng(2026);\n    std::size_t\
    \ both = 0, yes = 0;\n    for (int h = 0; h <= 4; ++h) for (int w = 0; w <= 4;\
    \ ++w) {\n        const auto da = bfs(h, w, false), ds = bfs(h, w, true);\n  \
    \      for (int target = 0; target < (1<<(h*w)); ++target) {\n            Grid\
    \ p(h,std::string(w,'0')), q=p;\n            for (int i = 0; i < h; ++i) for (int\
    \ j = 0; j < w; ++j) {\n                bool x = rng() & 1U;\n               \
    \ p[i][j] = char('0' + x);\n                q[i][j] = char('0' + (x ^ ((target\
    \ >> (i*w+j)) & 1)));\n            }\n            const auto plan = rectangle_corner_flip_plan(p,\
    \ q);\n            const auto adj = adjacent_square_corner_flip_plan(p, q);\n\
    \            const auto count = adjacent_square_corner_flip_count(p, q);\n   \
    \         assert(bool(plan) == (da[target] >= 0) && bool(adj) == (ds[target] >=\
    \ 0));\n            assert(rectangle_corner_flips_reachable(p, q) == bool(plan));\n\
    \            assert(bool(plan) == bool(adj) && bool(adj) == bool(count));\n  \
    \          if (plan) {\n                assert(plan->lower_bound <= std::size_t(da[target]));\n\
    \                assert(std::size_t(da[target]) <= plan->moves.size());\n    \
    \            assert(plan->moves.size() <= std::size_t(2*da[target]));\n      \
    \          if (h <= 2 || w <= 2 || plan->certified_minimum())\n              \
    \      assert(std::size_t(da[target]) == plan->moves.size());\n              \
    \  assert(std::size_t(ds[target]) == *count && *count == adj->size());\n     \
    \           replay(p, q, plan->moves, false); replay(p, q, *adj, true);\n    \
    \            ++yes;\n            }\n            ++both;\n        }\n    }\n  \
    \  const Grid z(4, \"0000\"), two{\"1100\",\"1100\",\"0011\",\"0011\"};\n    auto\
    \ gap = rectangle_corner_flip_plan(z,two);\n    assert(gap && gap->moves.size()\
    \ == 3 && gap->lower_bound == 2 && !gap->certified_minimum());\n    assert(adjacent_square_corner_flip_count(z,two)\
    \ == 2);\n    assert(!rectangle_corner_flip_plan(Grid{},Grid{\"\"}));\n    assert(!adjacent_square_corner_flip_count(Grid{\"\
    0\"},Grid{\"00\"}));\n    assert(!rectangle_corner_flip_plan(Grid{\"000\"},Grid{\"\
    110\"}));\n    std::vector<std::vector<bool>> b{{1,1},{1,1}};\n    assert(rectangle_corner_flip_plan(Grid{\"\
    00\",\"00\"},b)->certified_minimum());\n    for (int i = 0; i < 2; ++i) {\n  \
    \      bool threw = false;\n        try {\n            Grid bad = i ? Grid{\"\
    00\",\"0x\"} : Grid{\"0\",\"00\"};\n            (void)rectangle_corner_flip_plan(bad,\
    \ bad);\n        } catch(const std::invalid_argument&) { threw = true; }\n   \
    \     assert(threw);\n    }\n    // A thin grid with many disagreements: one rectangle\
    \ hits four missing\n    // cells, so we know the unrestricted optimum without\
    \ an exponential oracle.\n    constexpr std::size_t w = 200000;\n    Grid p(2,std::string(w,'0')),\
    \ q(2,std::string(w,'1'));\n    const auto thin = rectangle_corner_flip_plan(p,\
    \ q);\n    assert(thin && thin->certified_minimum() && thin->moves.size() == w/2);\n\
    \    replay(p, q, thin->moves, false);\n    // Force the column-pivot branch rather\
    \ than relying on a tie.\n    Grid u(20000,std::string(3,'0')), v=u;\n    for\
    \ (std::size_t i=0;i<v.size();++i) { v[i][0]='1'; v[i][1+i%2]='1'; }\n    const\
    \ auto tall=rectangle_corner_flip_plan(u,v);\n    assert(tall && tall->certified_minimum()\
    \ && tall->moves.size() == v.size()/2);\n    replay(u,v,tall->moves,false);\n\
    \    std::cout << both << \" BFS differences, \" << yes << \" reachable; both\
    \ witnesses replayed\\n\";\n}\n"
  code: "#include \"../daily/algorithm/RectangleCornerFlips.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <iostream>\n#include <queue>\n#include <random>\n\
    #include <string>\n#include <vector>\n\nusing namespace eez::daily;\nusing Grid\
    \ = std::vector<std::string>;\n\nstd::vector<int> bfs(int h, int w, bool adjacent)\
    \ {\n    std::vector<int> toggles;\n    std::vector<int> d(1 << (h*w), -1);\n\
    \    for (int a = 0; a < h; ++a) for (int b = a+1; b < h; ++b)\n        for (int\
    \ c = 0; c < w; ++c) for (int e = c+1; e < w; ++e) {\n            if (adjacent\
    \ && (b-a != 1 || e-c != 1)) continue;\n            toggles.push_back((1<<(a*w+c))\
    \ | (1<<(a*w+e)) | (1<<(b*w+c)) | (1<<(b*w+e)));\n        }\n    std::queue<int>\
    \ q;\n    d[0] = 0; q.push(0);\n    while (!q.empty()) {\n        const int v\
    \ = q.front(); q.pop();\n        for (int toggle : toggles) if (d[v^toggle] <\
    \ 0) {\n            d[v^toggle] = d[v]+1; q.push(v^toggle);\n        }\n    }\n\
    \    return d;\n}\nvoid replay(Grid a, const Grid& b, const std::vector<RectangleCornerFlip>&\
    \ ops, bool adjacent) {\n    for (auto [t, bot, l, r] : ops) {\n        assert(t\
    \ < bot && bot < a.size() && l < r && r < a[t].size());\n        if (adjacent)\
    \ assert(bot-t == 1 && r-l == 1);\n        for (auto row : {t,bot}) for (auto\
    \ col : {l,r})\n            a[row][col] = a[row][col] == '0' ? '1' : '0';\n  \
    \  }\n    assert(a == b);\n}\nint main() {\n    std::mt19937 rng(2026);\n    std::size_t\
    \ both = 0, yes = 0;\n    for (int h = 0; h <= 4; ++h) for (int w = 0; w <= 4;\
    \ ++w) {\n        const auto da = bfs(h, w, false), ds = bfs(h, w, true);\n  \
    \      for (int target = 0; target < (1<<(h*w)); ++target) {\n            Grid\
    \ p(h,std::string(w,'0')), q=p;\n            for (int i = 0; i < h; ++i) for (int\
    \ j = 0; j < w; ++j) {\n                bool x = rng() & 1U;\n               \
    \ p[i][j] = char('0' + x);\n                q[i][j] = char('0' + (x ^ ((target\
    \ >> (i*w+j)) & 1)));\n            }\n            const auto plan = rectangle_corner_flip_plan(p,\
    \ q);\n            const auto adj = adjacent_square_corner_flip_plan(p, q);\n\
    \            const auto count = adjacent_square_corner_flip_count(p, q);\n   \
    \         assert(bool(plan) == (da[target] >= 0) && bool(adj) == (ds[target] >=\
    \ 0));\n            assert(rectangle_corner_flips_reachable(p, q) == bool(plan));\n\
    \            assert(bool(plan) == bool(adj) && bool(adj) == bool(count));\n  \
    \          if (plan) {\n                assert(plan->lower_bound <= std::size_t(da[target]));\n\
    \                assert(std::size_t(da[target]) <= plan->moves.size());\n    \
    \            assert(plan->moves.size() <= std::size_t(2*da[target]));\n      \
    \          if (h <= 2 || w <= 2 || plan->certified_minimum())\n              \
    \      assert(std::size_t(da[target]) == plan->moves.size());\n              \
    \  assert(std::size_t(ds[target]) == *count && *count == adj->size());\n     \
    \           replay(p, q, plan->moves, false); replay(p, q, *adj, true);\n    \
    \            ++yes;\n            }\n            ++both;\n        }\n    }\n  \
    \  const Grid z(4, \"0000\"), two{\"1100\",\"1100\",\"0011\",\"0011\"};\n    auto\
    \ gap = rectangle_corner_flip_plan(z,two);\n    assert(gap && gap->moves.size()\
    \ == 3 && gap->lower_bound == 2 && !gap->certified_minimum());\n    assert(adjacent_square_corner_flip_count(z,two)\
    \ == 2);\n    assert(!rectangle_corner_flip_plan(Grid{},Grid{\"\"}));\n    assert(!adjacent_square_corner_flip_count(Grid{\"\
    0\"},Grid{\"00\"}));\n    assert(!rectangle_corner_flip_plan(Grid{\"000\"},Grid{\"\
    110\"}));\n    std::vector<std::vector<bool>> b{{1,1},{1,1}};\n    assert(rectangle_corner_flip_plan(Grid{\"\
    00\",\"00\"},b)->certified_minimum());\n    for (int i = 0; i < 2; ++i) {\n  \
    \      bool threw = false;\n        try {\n            Grid bad = i ? Grid{\"\
    00\",\"0x\"} : Grid{\"0\",\"00\"};\n            (void)rectangle_corner_flip_plan(bad,\
    \ bad);\n        } catch(const std::invalid_argument&) { threw = true; }\n   \
    \     assert(threw);\n    }\n    // A thin grid with many disagreements: one rectangle\
    \ hits four missing\n    // cells, so we know the unrestricted optimum without\
    \ an exponential oracle.\n    constexpr std::size_t w = 200000;\n    Grid p(2,std::string(w,'0')),\
    \ q(2,std::string(w,'1'));\n    const auto thin = rectangle_corner_flip_plan(p,\
    \ q);\n    assert(thin && thin->certified_minimum() && thin->moves.size() == w/2);\n\
    \    replay(p, q, thin->moves, false);\n    // Force the column-pivot branch rather\
    \ than relying on a tie.\n    Grid u(20000,std::string(3,'0')), v=u;\n    for\
    \ (std::size_t i=0;i<v.size();++i) { v[i][0]='1'; v[i][1+i%2]='1'; }\n    const\
    \ auto tall=rectangle_corner_flip_plan(u,v);\n    assert(tall && tall->certified_minimum()\
    \ && tall->moves.size() == v.size()/2);\n    replay(u,v,tall->moves,false);\n\
    \    std::cout << both << \" BFS differences, \" << yes << \" reachable; both\
    \ witnesses replayed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/RectangleCornerFlips.hpp
  isVerificationFile: false
  path: tests/daily_rectangle_corner_flips.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_rectangle_corner_flips.cpp
layout: document
redirect_from:
- /library/tests/daily_rectangle_corner_flips.cpp
- /library/tests/daily_rectangle_corner_flips.cpp.html
title: tests/daily_rectangle_corner_flips.cpp
---
