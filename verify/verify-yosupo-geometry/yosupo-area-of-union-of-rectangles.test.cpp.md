---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/geometry/RectangleCoverage.hpp
    title: "\u8EF8\u5E73\u884C\u9577\u65B9\u5F62\u306E\u88AB\u8986\u500B\u6570\u5225\
      \u306E\u9762\u7A4D\u30FB\u5468\u9577"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/area_of_union_of_rectangles
    links:
    - https://judge.yosupo.jp/problem/area_of_union_of_rectangles
  bundledCode: "#line 1 \"verify/verify-yosupo-geometry/yosupo-area-of-union-of-rectangles.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/area_of_union_of_rectangles\"\
    \n#line 2 \"fast/geometry/RectangleCoverage.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/RectangleCoverage.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast::coverage {\n\nstruct Rectangle { std::int64_t xl, yl, xr,\
    \ yr; };\nstruct Measure { __uint128_t area = 0, perimeter = 0; };\nstruct Profile\
    \ {\n    std::vector<Measure> at_least; // entry i means depth >= i+1\n    int\
    \ peak = 0;\n    std::optional<std::pair<std::int64_t, std::int64_t>> witness;\n\
    };\n\nnamespace detail {\ninline std::uint64_t gap(std::int64_t a, std::int64_t\
    \ b) {\n    return std::uint64_t(b) - std::uint64_t(a); // a <= b\n}\nstruct Cell\
    \ {\n    std::uint64_t length = 0;\n    int runs = 0;\n    bool left = false,\
    \ right = false;\n};\nstruct Node { int low = 0, high = 0, add = 0; };\n\n// Compact\
    \ preorder tree of elementary y-intervals. At each node store\n// superlevel sets\
    \ for low+1,...,low+k, never absolute levels.\n// A uniform shift then needs no\
    \ change to those k cells.\nclass Sweep {\n    const std::vector<std::int64_t>&\
    \ y_;\n    int k_, count_;\n    std::vector<Node> node_;\n    std::vector<Cell>\
    \ cell_;\n\n    Cell read(int i, int l, int r, int t) const {\n        const int\
    \ j = t - node_[i].low;\n        if (j <= 0) return {gap(y_[l], y_[r]), 1, true,\
    \ true};\n        return cell_[std::size_t(i)*k_+j-1];\n    }\n    void shift(int\
    \ i, int d) {\n        node_[i].low += d;\n        node_[i].high += d;\n     \
    \   node_[i].add += d;\n    }\n    void change(int i, int l, int r, int a, int\
    \ b, int d) {\n        if (a <= l && r <= b) { shift(i, d); return; }\n      \
    \  int m = (l+r)/2, x = i+1, z = i+2*(m-l);\n        auto& n = node_[i];\n   \
    \     if (n.add) {\n            shift(x, n.add); shift(z, n.add); n.add = 0;\n\
    \        }\n        if (a < m) change(x, l, m, a, b, d);\n        if (m < b) change(z,\
    \ m, r, a, b, d);\n        n.low = std::min(node_[x].low, node_[z].low);\n   \
    \     n.high = std::max(node_[x].high, node_[z].high);\n        for (int j = 0;\
    \ j < k_; ++j) {\n            int t = n.low+1+j;\n            Cell p = read(x,\
    \ l, m, t), q = read(z, m, r, t);\n            cell_[std::size_t(i)*k_+j] = {\n\
    \                p.length+q.length, p.runs+q.runs-int(p.right && q.left), p.left,\
    \ q.right\n            };\n        }\n    }\n\npublic:\n    Sweep(const std::vector<std::int64_t>&\
    \ y, int k)\n        : y_(y), k_(k), count_(int(y.size())-1), node_(2*count_-1),\n\
    \          cell_(node_.size()*k) {}\n\n    Cell get(int j) const { return read(0,\
    \ 0, count_, j+1); }\n    void change(int a, int b, int d) { change(0, 0, count_,\
    \ a, b, d); }\n    int peak() const { return node_[0].high; }\n    std::int64_t\
    \ first_peak() const {\n        int i = 0, l = 0, r = count_;\n        while (r-l\
    \ > 1) {\n            int m = (l+r)/2, x = i+1, z = i+2*(m-l);\n            //\
    \ Ancestor and current shifts are common to both children.\n            if (node_[x].high\
    \ >= node_[z].high) { i = x; r = m; }\n            else { i = z; l = m; }\n  \
    \      }\n        return y_[l];\n    }\n};\n} // namespace detail\n\n// Half-open\
    \ rectangles. The budget counts result entries and stored\n// superlevel cells;\
    \ it is not a byte limit for the whole sweep.\ninline Profile analyze(const std::vector<Rectangle>&\
    \ rect, int levels = 1,\n                       std::size_t budget = 8'000'000)\
    \ {\n    if (levels < 0) throw std::invalid_argument(\"negative threshold count\"\
    );\n    if (rect.size() > INT_MAX/4 || std::size_t(levels) > budget)\n       \
    \ throw std::length_error(\"rectangle coverage limit\");\n    std::vector<std::int64_t>\
    \ y;\n    y.reserve(2*rect.size());\n    for (auto [a,b,c,d] : rect) {\n     \
    \   if (a > c || b > d) throw std::invalid_argument(\"inverted rectangle\");\n\
    \        if (a < c && b < d) { y.push_back(b); y.push_back(d); }\n    }\n    const\
    \ int k = std::min(levels, int(y.size()/2));\n    std::sort(y.begin(), y.end());\n\
    \    y.erase(std::unique(y.begin(), y.end()), y.end());\n    if (k && (2*y.size()-3)\
    \ > (budget-std::size_t(levels))/k)\n        throw std::length_error(\"rectangle\
    \ coverage budget\");\n    Profile ans;\n    ans.at_least.resize(levels);\n  \
    \  if (y.empty()) return ans;\n\n    struct Corner { std::int64_t x; int j, delta;\
    \ };\n    std::vector<Corner> event;\n    event.reserve(4*rect.size());\n    for\
    \ (auto [a,b,c,d] : rect) if (a < c && b < d) {\n        int l = int(std::lower_bound(y.begin(),\
    \ y.end(), b)-y.begin());\n        int r = int(std::lower_bound(y.begin(), y.end(),\
    \ d)-y.begin());\n        event.push_back({a,l,1}); event.push_back({a,r,-1});\n\
    \        event.push_back({c,l,-1}); event.push_back({c,r,1});\n    }\n    std::sort(event.begin(),\
    \ event.end(), [](Corner a, Corner b) {\n        return a.x < b.x || (a.x == b.x\
    \ && a.j < b.j);\n    });\n\n    detail::Sweep s(y,k);\n    std::vector<std::uint64_t>\
    \ before(k);\n    for (std::size_t i = 0; i < event.size();) {\n        const\
    \ auto x = event[i].x;\n        int delta = 0;\n        // Apply each nonempty\
    \ y-span's NET change once. At t>1, adding\n        // starts before removing\
    \ ends would introduce phantom boundaries.\n        do {\n            const int\
    \ l = event[i].j;\n            do { delta += event[i++].delta; }\n           \
    \ while (i < event.size() && event[i].x == x && event[i].j == l);\n          \
    \  if (!delta) continue;\n            for (int j = 0; j < k; ++j) before[j] =\
    \ s.get(j).length;\n            s.change(l, event[i].j, delta);\n            for\
    \ (int j = 0; j < k; ++j) {\n                const auto now = s.get(j).length;\n\
    \                ans.at_least[j].perimeter += now > before[j] ? now-before[j]\
    \ : before[j]-now;\n            }\n        } while (i < event.size() && event[i].x\
    \ == x);\n        if (i == event.size()) break;\n        if (s.peak() > ans.peak)\
    \ {\n            ans.peak = s.peak();\n            ans.witness = {x, s.first_peak()};\n\
    \        }\n        const __uint128_t w = detail::gap(x, event[i].x);\n      \
    \  for (int j = 0; j < k; ++j) {\n            const auto f = s.get(j);\n     \
    \       ans.at_least[j].area += w * f.length;\n            ans.at_least[j].perimeter\
    \ += w * 2 * f.runs;\n        }\n    }\n    return ans;\n}\n} // namespace eez::fast::coverage\n\
    #line 3 \"verify/verify-yosupo-geometry/yosupo-area-of-union-of-rectangles.test.cpp\"\
    \n#include <iostream>\nint main(){using namespace eez::fast::coverage;std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ n;if(!(std::cin>>n))return 0;std::vector<Rectangle> r(n);for(auto& x:r)std::cin>>x.xl>>x.yl>>x.xr>>x.yr;std::cout<<static_cast<unsigned\
    \ long long>(analyze(r).at_least[0].area)<<'\\n';}\n"
  code: '#define PROBLEM "https://judge.yosupo.jp/problem/area_of_union_of_rectangles"

    #include "../../fast/geometry/RectangleCoverage.hpp"

    #include <iostream>

    int main(){using namespace eez::fast::coverage;std::cin.tie(nullptr)->sync_with_stdio(false);int
    n;if(!(std::cin>>n))return 0;std::vector<Rectangle> r(n);for(auto& x:r)std::cin>>x.xl>>x.yl>>x.xr>>x.yr;std::cout<<static_cast<unsigned
    long long>(analyze(r).at_least[0].area)<<''\n'';}

    '
  dependsOn:
  - fast/geometry/RectangleCoverage.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-geometry/yosupo-area-of-union-of-rectangles.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-geometry/yosupo-area-of-union-of-rectangles.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-geometry/yosupo-area-of-union-of-rectangles.test.cpp
- /verify/verify/verify-yosupo-geometry/yosupo-area-of-union-of-rectangles.test.cpp.html
title: verify/verify-yosupo-geometry/yosupo-area-of-union-of-rectangles.test.cpp
---
