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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/geometry/RectangleCoverage.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/RectangleCoverage.hpp.html\n\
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
    #line 2 \"tests/rectangle_coverage.cpp\"\n#include <cassert>\n#include <limits>\n\
    #include <random>\nusing namespace eez::fast::coverage;\nusing U=__uint128_t;\n\
    using I=std::int64_t;\nvoid unique(std::vector<I>&a){std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());}\n\
    U grid_gap(I a,I b){return U(__int128_t(b)-a);}\nProfile grid(const std::vector<Rectangle>&\
    \ a,int k){\n std::vector<I>x,y;\n for(auto z:a){x.push_back(z.xl);x.push_back(z.xr);y.push_back(z.yl);y.push_back(z.yr);}unique(x);unique(y);\n\
    \ int n=x.size(),m=y.size(); std::vector<int>d(n*m);\n Profile p; p.at_least.resize(k);\n\
    \ for(int i=0;i+1<n;++i)for(int j=0;j+1<m;++j){\n  int& s=d[i*m+j];for(auto z:a)s+=z.xl<=x[i]&&x[i]<z.xr&&z.yl<=y[j]&&y[j]<z.yr;\n\
    \  if(s>p.peak){p.peak=s;p.witness={x[i],y[j]};}\n }\n for(int i=0;i+1<n;++i)for(int\
    \ j=0;j+1<m;++j)for(int h=1;h<=std::min(k,d[i*m+j]);++h){\n  U w=grid_gap(x[i],x[i+1]),l=grid_gap(y[j],y[j+1]);auto&\
    \ z=p.at_least[h-1];\n  z.area+=w*l;\n  z.perimeter+=l*((i==0||d[(i-1)*m+j]<h)+(i+2==n||d[(i+1)*m+j]<h));\n\
    \  z.perimeter+=w*((j==0||d[i*m+j-1]<h)+(j+2==m||d[i*m+j+1]<h));\n }\n return\
    \ p;\n}\nint main(){\n std::mt19937 rng(502431);\n for(int tc=0;tc<2600;++tc){\n\
    \  int n=rng()%19,k=rng()%7;\n  std::vector<Rectangle> a;\n  for(int i=0;i<n;++i){\n\
    \   I x=int(rng()%17)-8,y=int(rng()%17)-8;\n   a.push_back({x,y,x+I(rng()%11),y+I(rng()%11)});\n\
    \   if(i&&rng()%4==0)a.back()=a.front();\n  }\n  auto p=analyze(a,k),q=grid(a,k);\n\
    \  assert(p.peak==q.peak&&p.witness==q.witness);\n  for(int j=0;j<k;++j){\n  \
    \ assert(p.at_least[j].area==q.at_least[j].area);\n   assert(p.at_least[j].perimeter==q.at_least[j].perimeter);\n\
    \  }\n }\n auto s=analyze({{0,0,1,1},{1,0,2,1}},3);\n assert(s.peak==1&&s.at_least[0].perimeter==6&&s.at_least[1].perimeter==0);\n\
    \ const I a=std::numeric_limits<I>::min(), b=std::numeric_limits<I>::max();\n\
    \ auto h=analyze({{a,a,b,b},{a,a,b,b},{b,a,b,b}},3);\n U side=(U(1)<<64)-1;\n\
    \ assert(h.peak==2&&h.witness->first==a&&h.witness->second==a);\n assert(h.at_least[1].area==side*side&&h.at_least[1].perimeter==4*side);\n\
    \ assert(h.at_least[2].area==0&&h.at_least[2].perimeter==0);\n int bad=0;\n try{(void)analyze({{1,0,0,1}});}catch(const\
    \ std::invalid_argument&){++bad;}\n try{(void)analyze({},-1);}catch(const std::invalid_argument&){++bad;}\n\
    \ try{(void)analyze({{0,0,1,1}},1,1);}catch(const std::length_error&){++bad;}\n\
    \ assert(bad==3);\n}\n"
  code: "#include \"../fast/geometry/RectangleCoverage.hpp\"\n#include <cassert>\n\
    #include <limits>\n#include <random>\nusing namespace eez::fast::coverage;\nusing\
    \ U=__uint128_t;\nusing I=std::int64_t;\nvoid unique(std::vector<I>&a){std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());}\n\
    U grid_gap(I a,I b){return U(__int128_t(b)-a);}\nProfile grid(const std::vector<Rectangle>&\
    \ a,int k){\n std::vector<I>x,y;\n for(auto z:a){x.push_back(z.xl);x.push_back(z.xr);y.push_back(z.yl);y.push_back(z.yr);}unique(x);unique(y);\n\
    \ int n=x.size(),m=y.size(); std::vector<int>d(n*m);\n Profile p; p.at_least.resize(k);\n\
    \ for(int i=0;i+1<n;++i)for(int j=0;j+1<m;++j){\n  int& s=d[i*m+j];for(auto z:a)s+=z.xl<=x[i]&&x[i]<z.xr&&z.yl<=y[j]&&y[j]<z.yr;\n\
    \  if(s>p.peak){p.peak=s;p.witness={x[i],y[j]};}\n }\n for(int i=0;i+1<n;++i)for(int\
    \ j=0;j+1<m;++j)for(int h=1;h<=std::min(k,d[i*m+j]);++h){\n  U w=grid_gap(x[i],x[i+1]),l=grid_gap(y[j],y[j+1]);auto&\
    \ z=p.at_least[h-1];\n  z.area+=w*l;\n  z.perimeter+=l*((i==0||d[(i-1)*m+j]<h)+(i+2==n||d[(i+1)*m+j]<h));\n\
    \  z.perimeter+=w*((j==0||d[i*m+j-1]<h)+(j+2==m||d[i*m+j+1]<h));\n }\n return\
    \ p;\n}\nint main(){\n std::mt19937 rng(502431);\n for(int tc=0;tc<2600;++tc){\n\
    \  int n=rng()%19,k=rng()%7;\n  std::vector<Rectangle> a;\n  for(int i=0;i<n;++i){\n\
    \   I x=int(rng()%17)-8,y=int(rng()%17)-8;\n   a.push_back({x,y,x+I(rng()%11),y+I(rng()%11)});\n\
    \   if(i&&rng()%4==0)a.back()=a.front();\n  }\n  auto p=analyze(a,k),q=grid(a,k);\n\
    \  assert(p.peak==q.peak&&p.witness==q.witness);\n  for(int j=0;j<k;++j){\n  \
    \ assert(p.at_least[j].area==q.at_least[j].area);\n   assert(p.at_least[j].perimeter==q.at_least[j].perimeter);\n\
    \  }\n }\n auto s=analyze({{0,0,1,1},{1,0,2,1}},3);\n assert(s.peak==1&&s.at_least[0].perimeter==6&&s.at_least[1].perimeter==0);\n\
    \ const I a=std::numeric_limits<I>::min(), b=std::numeric_limits<I>::max();\n\
    \ auto h=analyze({{a,a,b,b},{a,a,b,b},{b,a,b,b}},3);\n U side=(U(1)<<64)-1;\n\
    \ assert(h.peak==2&&h.witness->first==a&&h.witness->second==a);\n assert(h.at_least[1].area==side*side&&h.at_least[1].perimeter==4*side);\n\
    \ assert(h.at_least[2].area==0&&h.at_least[2].perimeter==0);\n int bad=0;\n try{(void)analyze({{1,0,0,1}});}catch(const\
    \ std::invalid_argument&){++bad;}\n try{(void)analyze({},-1);}catch(const std::invalid_argument&){++bad;}\n\
    \ try{(void)analyze({{0,0,1,1}},1,1);}catch(const std::length_error&){++bad;}\n\
    \ assert(bad==3);\n}\n"
  dependsOn:
  - fast/geometry/RectangleCoverage.hpp
  isVerificationFile: false
  path: tests/rectangle_coverage.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/rectangle_coverage.cpp
layout: document
redirect_from:
- /library/tests/rectangle_coverage.cpp
- /library/tests/rectangle_coverage.cpp.html
title: tests/rectangle_coverage.cpp
---
