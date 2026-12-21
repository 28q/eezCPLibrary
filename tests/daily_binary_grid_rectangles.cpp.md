---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BinaryGridRectangles.hpp
    title: "\u4E8C\u5024\u30B0\u30EA\u30C3\u30C9\u306E\u9577\u65B9\u5F62\u30FB\u6B63\
      \u65B9\u5F62"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/BinaryGridRectangles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryGridRectangles.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass BinaryGridRectangles {\npublic:\n    struct\
    \ Box {\n        std::size_t top = 0, left = 0, bottom = 0, right = 0;\n     \
    \   std::uint64_t area() const {\n            return std::uint64_t(bottom - top)\
    \ * std::uint64_t(right - left);\n        }\n        friend bool operator==(const\
    \ Box&, const Box&) = default;\n    };\n    struct Profile {\n        std::optional<std::uint64_t>\
    \ rectangle_count = 0, square_count = 0;\n        Box largest_rectangle, largest_square;\n\
    \        friend bool operator==(const Profile&, const Profile&) = default;\n \
    \   };\n\nprivate:\n    struct Bar { std::size_t left, height; };\n    static\
    \ constexpr auto max_count = std::numeric_limits<std::uint64_t>::max();\n    std::size_t\
    \ rows_ = 0;\n    std::vector<std::size_t> heights_, square_;\n    std::vector<Bar>\
    \ stack_;\n    Profile total_;\n\n    static void add_count(std::optional<std::uint64_t>&\
    \ a, std::optional<std::uint64_t> b) {\n        if (!a) return;\n        if (!b\
    \ || *b > max_count - *a) a.reset();\n        else *a += *b;\n    }\n    static\
    \ void take(Box& best, Box b) {\n        if (b.area() > best.area() || (b.area()\
    \ == best.area() &&\n            std::tie(b.top,b.left,b.bottom,b.right) <\n \
    \           std::tie(best.top,best.left,best.bottom,best.right))) best = b;\n\
    \    }\n\npublic:\n    explicit BinaryGridRectangles(std::size_t width) : heights_(width),\
    \ square_(width) {\n        stack_.reserve(width);\n    }\n    std::size_t width()\
    \ const { return heights_.size(); }\n    std::size_t rows() const { return rows_;\
    \ }\n    Profile total() const { return total_; }\n\n    // mask(c) must be a\
    \ non-throwing test for whether column c is usable.\n    template<class Mask>\n\
    \    Profile append_mask(Mask mask) {\n        const auto w = width();\n     \
    \   if (rows_ == std::numeric_limits<std::size_t>::max() ||\n            (w !=\
    \ 0 && rows_ >= max_count / w))\n            throw std::overflow_error(\"grid\
    \ area or row count out of range\");\n        const auto bottom = ++rows_;\n \
    \       Profile row;\n        std::uint64_t ending = 0;\n        std::size_t diag\
    \ = 0, prev = 0;\n        stack_.clear();\n        for (std::size_t c = 0; c <\
    \ w; ++c) {\n            const bool good = static_cast<bool>(mask(c));\n     \
    \       const auto above = square_[c];\n            prev = square_[c] = good ?\
    \ 1 + std::min({diag,above,prev}) : 0;\n            diag = above;\n          \
    \  if (prev != 0) {\n                add_count(row.square_count, prev);\n    \
    \            take(row.largest_square, {bottom-prev,c+1-prev,bottom,c+1});\n  \
    \          }\n\n            const auto h = heights_[c] = good ? heights_[c] +\
    \ 1 : 0;\n            auto left = c;\n            while (!stack_.empty() && stack_.back().height\
    \ >= h) {\n                const auto b = stack_.back();\n                stack_.pop_back();\n\
    \                ending -= std::uint64_t(left-b.left) * b.height;\n          \
    \      take(row.largest_rectangle, {bottom-b.height,b.left,bottom,c});\n     \
    \           left = b.left;\n            }\n            if (h != 0) {\n       \
    \         stack_.push_back({left,h});\n                ending += std::uint64_t(c+1-left)\
    \ * h;\n            }\n            add_count(row.rectangle_count, ending);\n \
    \       }\n        for (const auto b : stack_)\n            take(row.largest_rectangle,\
    \ {bottom-b.height,b.left,bottom,w});\n\n        add_count(total_.rectangle_count,\
    \ row.rectangle_count);\n        add_count(total_.square_count, row.square_count);\n\
    \        take(total_.largest_rectangle, row.largest_rectangle);\n        take(total_.largest_square,\
    \ row.largest_square);\n        return row;\n    }\n\n    template<class Row>\n\
    \    Profile append_row(const Row& row) {\n        if (width() != row.size())\
    \ throw std::invalid_argument(\"grid row width\");\n        return append_mask([&](std::size_t\
    \ c) { return static_cast<bool>(row[c]); });\n    }\n};\n\n}  // namespace eez::daily\n\
    #line 2 \"tests/daily_binary_grid_rectangles.cpp\"\n\n#line 4 \"tests/daily_binary_grid_rectangles.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <string>\n#line 9 \"tests/daily_binary_grid_rectangles.cpp\"\
    \n\nusing Grid = eez::daily::BinaryGridRectangles;\nusing Rows = std::vector<std::vector<bool>>;\n\
    static void pick(Grid::Box& best, Grid::Box candidate) {\n    const auto key =\
    \ [](Grid::Box x) {\n        return std::tuple(-static_cast<long long>(x.area()),x.top,x.left,x.bottom,x.right);\n\
    \    };\n    if (key(candidate) < key(best)) best = candidate;\n}\nstatic Grid::Profile\
    \ brute(const Rows& a, bool last_only) {\n    Grid::Profile ans;\n    if (a.empty())\
    \ return ans;\n    for (std::size_t t = 0; t < a.size(); ++t)\n      for (std::size_t\
    \ b = last_only ? a.size() : t+1; b <= a.size(); ++b)\n        for (std::size_t\
    \ l = 0; l < a[0].size(); ++l)\n          for (std::size_t r = l+1; r <= a[0].size();\
    \ ++r) {\n            bool good = true;\n            for (std::size_t y = t; y\
    \ < b && good; ++y)\n                for (std::size_t x = l; x < r; ++x)\n   \
    \                 if (!a[y][x]) { good = false; break; }\n            if (!good)\
    \ continue;\n            ++*ans.rectangle_count;\n            pick(ans.largest_rectangle,{t,l,b,r});\n\
    \            if (b-t == r-l) {\n                ++*ans.square_count;\n       \
    \         pick(ans.largest_square,{t,l,b,r});\n            }\n          }\n  \
    \  return ans;\n}\nstatic void check(const Rows& full, unsigned width) {\n   \
    \ Grid g(width);\n    assert(g.width() == width && g.rows() == 0 && g.total()\
    \ == Grid::Profile{});\n    Rows prefix;\n    for (const auto& row : full) {\n\
    \        const auto res = g.append_row(row);\n        prefix.push_back(row);\n\
    \        assert(res == brute(prefix,true));\n        assert(g.total() == brute(prefix,false));\n\
    \        assert(g.rows() == prefix.size());\n    }\n}\nint main() {\n    for (unsigned\
    \ h = 0; h <= 4; ++h) for (unsigned w = 0; w <= 4; ++w) {\n        if (h*w > 12)\
    \ continue;\n        for (unsigned bits = 0; bits < (1U << (h*w)); ++bits) {\n\
    \            Rows a(h,std::vector<bool>(w));\n            for (unsigned i = 0;\
    \ i < h; ++i)\n                for (unsigned j = 0; j < w; ++j) a[i][j] = (bits\
    \ >> (i*w+j)) & 1U;\n            check(a,w);\n        }\n    }\n    check(Rows(0),12);\n\
    \    std::mt19937 rng(61144);\n    for (int trial = 0; trial < 2700; ++trial)\
    \ {\n        const unsigned h = 1 + rng()%12, w = 1 + rng()%12, threshold = rng()%17;\n\
    \        Rows a(h,std::vector<bool>(w));\n        for (auto& row : a)\n      \
    \      for (unsigned j = 0; j < w; ++j) row[j] = rng()%16 < threshold;\n     \
    \   check(a,w);\n    }\n\n    // Official AOJ DPL_3_A / DPL_3_B statement sample\
    \ (usable cells are 0).\n    Grid sample(5);\n    for (const std::string row :\
    \ {\"00100\",\"10000\",\"00010\",\"00010\"})\n        sample.append_mask([&](std::size_t\
    \ c) { return row[c] == '0'; });\n    assert(sample.total().largest_square.area()\
    \ == 4);\n    assert(sample.total().largest_rectangle.area() == 6);\n    const\
    \ auto old = sample.total();\n    bool rejected = false;\n    try { sample.append_row(std::vector<bool>{true});\
    \ }\n    catch (const std::invalid_argument&) { rejected = true; }\n    assert(rejected\
    \ && old == sample.total() && sample.rows() == 4);\n\n    constexpr std::uint64_t\
    \ h = 1000, w = 1700;\n    Grid stress(w);\n    for (std::uint64_t b = 1; b <=\
    \ h; ++b) {\n        const auto r = stress.append_mask([](std::size_t) { return\
    \ true; });\n        assert(r.rectangle_count == b*w*(w+1)/2);\n        assert(r.square_count\
    \ == b*(w+1)-b*(b+1)/2);\n    }\n    const auto x = stress.total();\n    assert(x.rectangle_count\
    \ == h*(h+1)/2*w*(w+1)/2);\n    assert(x.square_count == (w+1)*h*(h+1)/2 - h*(h+1)*(h+2)/6);\n\
    \    assert((x.largest_rectangle == Grid::Box{0,0,h,w}));\n    assert((x.largest_square\
    \ == Grid::Box{0,0,h,h}));\n}\n"
  code: "#include \"../daily/algorithm/BinaryGridRectangles.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <random>\n#include <string>\n#include <tuple>\n#include\
    \ <vector>\n\nusing Grid = eez::daily::BinaryGridRectangles;\nusing Rows = std::vector<std::vector<bool>>;\n\
    static void pick(Grid::Box& best, Grid::Box candidate) {\n    const auto key =\
    \ [](Grid::Box x) {\n        return std::tuple(-static_cast<long long>(x.area()),x.top,x.left,x.bottom,x.right);\n\
    \    };\n    if (key(candidate) < key(best)) best = candidate;\n}\nstatic Grid::Profile\
    \ brute(const Rows& a, bool last_only) {\n    Grid::Profile ans;\n    if (a.empty())\
    \ return ans;\n    for (std::size_t t = 0; t < a.size(); ++t)\n      for (std::size_t\
    \ b = last_only ? a.size() : t+1; b <= a.size(); ++b)\n        for (std::size_t\
    \ l = 0; l < a[0].size(); ++l)\n          for (std::size_t r = l+1; r <= a[0].size();\
    \ ++r) {\n            bool good = true;\n            for (std::size_t y = t; y\
    \ < b && good; ++y)\n                for (std::size_t x = l; x < r; ++x)\n   \
    \                 if (!a[y][x]) { good = false; break; }\n            if (!good)\
    \ continue;\n            ++*ans.rectangle_count;\n            pick(ans.largest_rectangle,{t,l,b,r});\n\
    \            if (b-t == r-l) {\n                ++*ans.square_count;\n       \
    \         pick(ans.largest_square,{t,l,b,r});\n            }\n          }\n  \
    \  return ans;\n}\nstatic void check(const Rows& full, unsigned width) {\n   \
    \ Grid g(width);\n    assert(g.width() == width && g.rows() == 0 && g.total()\
    \ == Grid::Profile{});\n    Rows prefix;\n    for (const auto& row : full) {\n\
    \        const auto res = g.append_row(row);\n        prefix.push_back(row);\n\
    \        assert(res == brute(prefix,true));\n        assert(g.total() == brute(prefix,false));\n\
    \        assert(g.rows() == prefix.size());\n    }\n}\nint main() {\n    for (unsigned\
    \ h = 0; h <= 4; ++h) for (unsigned w = 0; w <= 4; ++w) {\n        if (h*w > 12)\
    \ continue;\n        for (unsigned bits = 0; bits < (1U << (h*w)); ++bits) {\n\
    \            Rows a(h,std::vector<bool>(w));\n            for (unsigned i = 0;\
    \ i < h; ++i)\n                for (unsigned j = 0; j < w; ++j) a[i][j] = (bits\
    \ >> (i*w+j)) & 1U;\n            check(a,w);\n        }\n    }\n    check(Rows(0),12);\n\
    \    std::mt19937 rng(61144);\n    for (int trial = 0; trial < 2700; ++trial)\
    \ {\n        const unsigned h = 1 + rng()%12, w = 1 + rng()%12, threshold = rng()%17;\n\
    \        Rows a(h,std::vector<bool>(w));\n        for (auto& row : a)\n      \
    \      for (unsigned j = 0; j < w; ++j) row[j] = rng()%16 < threshold;\n     \
    \   check(a,w);\n    }\n\n    // Official AOJ DPL_3_A / DPL_3_B statement sample\
    \ (usable cells are 0).\n    Grid sample(5);\n    for (const std::string row :\
    \ {\"00100\",\"10000\",\"00010\",\"00010\"})\n        sample.append_mask([&](std::size_t\
    \ c) { return row[c] == '0'; });\n    assert(sample.total().largest_square.area()\
    \ == 4);\n    assert(sample.total().largest_rectangle.area() == 6);\n    const\
    \ auto old = sample.total();\n    bool rejected = false;\n    try { sample.append_row(std::vector<bool>{true});\
    \ }\n    catch (const std::invalid_argument&) { rejected = true; }\n    assert(rejected\
    \ && old == sample.total() && sample.rows() == 4);\n\n    constexpr std::uint64_t\
    \ h = 1000, w = 1700;\n    Grid stress(w);\n    for (std::uint64_t b = 1; b <=\
    \ h; ++b) {\n        const auto r = stress.append_mask([](std::size_t) { return\
    \ true; });\n        assert(r.rectangle_count == b*w*(w+1)/2);\n        assert(r.square_count\
    \ == b*(w+1)-b*(b+1)/2);\n    }\n    const auto x = stress.total();\n    assert(x.rectangle_count\
    \ == h*(h+1)/2*w*(w+1)/2);\n    assert(x.square_count == (w+1)*h*(h+1)/2 - h*(h+1)*(h+2)/6);\n\
    \    assert((x.largest_rectangle == Grid::Box{0,0,h,w}));\n    assert((x.largest_square\
    \ == Grid::Box{0,0,h,h}));\n}\n"
  dependsOn:
  - daily/algorithm/BinaryGridRectangles.hpp
  isVerificationFile: false
  path: tests/daily_binary_grid_rectangles.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_binary_grid_rectangles.cpp
layout: document
redirect_from:
- /library/tests/daily_binary_grid_rectangles.cpp
- /library/tests/daily_binary_grid_rectangles.cpp.html
title: tests/daily_binary_grid_rectangles.cpp
---
