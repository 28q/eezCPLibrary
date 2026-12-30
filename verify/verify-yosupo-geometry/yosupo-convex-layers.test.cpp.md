---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/geometry/ActiveHull.hpp
    title: "\u9759\u7684\u5EA7\u6A19\u306E\u70B9\u6709\u52B9\u5316\u30FB\u7121\u52B9\
      \u5316\u4ED8\u304D\u52D5\u7684\u51F8\u5305\u3068\u51F8\u5C64\u5206\u89E3"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/convex_layers
    links:
    - https://judge.yosupo.jp/problem/convex_layers
  bundledCode: "#line 1 \"verify/verify-yosupo-geometry/yosupo-convex-layers.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/convex_layers\"\n#line 2 \"\
    fast/geometry/ActiveHull.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/ActiveHull.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Pre-register points, then toggle\
    \ each ID. Exact even on vertical sides:\n// the internal horizontal axis is x\
    \ + epsilon*y for positive infinitesimal epsilon.\nclass ActiveHull {\npublic:\n\
    \    using Point = std::pair<std::int32_t,std::int32_t>;\n\nprivate:\n    using\
    \ Wide = __int128_t;\n    struct Bridge { int a,b; };\n    struct Node {\n   \
    \     int jump = 0, first = 0;\n        Bridge link[2]{};\n    };\n    struct\
    \ Sample { long long dx,dy; Wide h; };\n\n    std::vector<Node> t_;\n    std::vector<Point>\
    \ p_;\n    std::vector<int> group_;\n    std::vector<unsigned char> active_;\n\
    \    std::vector<std::set<int>> ids_;\n    int base_ = 1, count_ = 0;\n\n    void\
    \ check(int id) const {\n        if (id < 0 || id >= int(group_.size())) throw\
    \ std::out_of_range(\"ActiveHull id\");\n    }\n    int below(int x, bool right)\
    \ const { return t_[2*x+right].jump; }\n    Wide height(int i, int split, long\
    \ long dx, long long dy) const {\n        const auto [x,y] = p_[i];\n        const\
    \ auto [s,h] = p_[split];\n        return (Wide(y)-h)*dx + (Wide(s)-x)*dy;\n \
    \   }\n    Sample sample(int x, int split, int upper) const {\n        auto [a,b]\
    \ = t_[x].link[upper];\n        long long dx = 1LL*p_[b].first-p_[a].first;\n\
    \        long long dy = 1LL*p_[b].second-p_[a].second;\n        return {dx,dy,height(a,split,dx,dy)};\n\
    \    }\n    // Find the common tangent across a split. Keep the INNER endpoint\n\
    \    // on each side on equality, so all collinear points survive.\n    Bridge\
    \ bridge(int l, int r, int upper) const {\n        int split = t_[r].first;\n\
    \        for (;;) {\n            if (l >= base_) {\n                if (r >= base_)\
    \ return {l-base_,r-base_};\n                auto b = sample(r,split,upper);\n\
    \                Wide h = height(l-base_,split,b.dx,b.dy)-b.h;\n             \
    \   r = below(r,upper ? h>0 : h<0);\n            } else if (r >= base_) {\n  \
    \              auto a = sample(l,split,upper);\n                Wide h = a.h-height(r-base_,split,a.dx,a.dy);\n\
    \                l = below(l,upper ? h>=0 : h<=0);\n            } else {\n   \
    \             auto a = sample(l,split,upper), b = sample(r,split,upper);\n   \
    \             Wide k = Wide(a.dy)*b.dx-Wide(b.dy)*a.dx;\n                Wide\
    \ h = a.h*b.dx-b.h*a.dx;\n                if (!h) h = a.h*b.dy-b.h*a.dy;\n   \
    \             if (!k && !h) {\n                    l = below(l,true);\n      \
    \              r = below(r,false);\n                } else {\n               \
    \     bool steeper = upper ? k<=0 : k>=0;\n                    bool lower = upper\
    \ ? h>0 : h<0;\n                    if (steeper != lower) l = below(l,lower);\n\
    \                    else r = below(r,lower);\n                }\n           \
    \ }\n        }\n    }\n    void pull(int x) {\n        int l = below(x,false),\
    \ r = below(x,true);\n        if (!l || !r) {\n            t_[x].jump = l ? l\
    \ : r;\n            return;\n        }\n        t_[x].jump = x;\n        t_[x].first\
    \ = t_[l].first;\n        for (int d=0; d<2; ++d) t_[x].link[d] = bridge(l,r,d);\n\
    \    }\n    void emit(int x, int d, int lo, int hi, std::vector<int>& out) const\
    \ {\n        if (x >= base_) {\n            out.push_back(x-base_);\n        \
    \    return;\n        }\n        auto [a,b] = t_[x].link[d];\n        if (lo <=\
    \ a) emit(below(x,false),d,lo,std::min(a,hi),out);\n        if (hi >= b) emit(below(x,true),d,std::max(b,lo),hi,out);\n\
    \    }\npublic:\n    explicit ActiveHull(const std::vector<Point>& points, bool\
    \ initially_active=true) {\n        if (points.size() > INT_MAX/4) throw std::length_error(\"\
    ActiveHull size\");\n        int n = int(points.size());\n        std::vector<int>\
    \ order(n);\n        std::iota(order.begin(),order.end(),0);\n        std::sort(order.begin(),order.end(),[&](int\
    \ a,int b) {\n            return points[a] == points[b] ? a<b : points[a]<points[b];\n\
    \        });\n        group_.resize(n);\n        active_.assign(n,initially_active);\n\
    \        for (int i : order) {\n            if (p_.empty() || p_.back() != points[i])\
    \ p_.push_back(points[i]);\n            group_[i] = int(p_.size())-1;\n      \
    \  }\n        ids_.resize(p_.size());\n        while (base_ < int(p_.size()))\
    \ base_ *= 2;\n        t_.resize(2*base_);\n        for (int i=0; i<int(p_.size());\
    \ ++i) t_[base_+i].first = i;\n        if (initially_active) {\n            count_\
    \ = n;\n            for (int i : order) {\n                int g = group_[i];\n\
    \                ids_[g].insert(ids_[g].end(),i);\n                t_[base_+g].jump\
    \ = base_+g;\n            }\n            for (int i=base_-1; i; --i) pull(i);\n\
    \        }\n    }\n    int size() const { return count_; }\n    bool is_active(int\
    \ id) const { check(id); return active_[id]; }\n    bool set_active(int id, bool\
    \ enabled) {\n        check(id);\n        if (active_[id] == enabled) return false;\n\
    \        int g = group_[id];\n        if (enabled) ids_[g].insert(id);\n     \
    \   else ids_[g].erase(id);\n        active_[id] = enabled;\n        count_ +=\
    \ enabled ? 1 : -1;\n        int x = base_+g;\n        if (bool(t_[x].jump) ==\
    \ !ids_[g].empty()) return true;\n        t_[x].jump = enabled ? x : 0;\n    \
    \    for (x/=2; x; x/=2) pull(x);\n        return true;\n    }\n\n    // Minimize\
    \ a*x+b*y; ties in increasing (x,y,id).\n    std::optional<int> minimum(long long\
    \ a, long long b) const {\n        int x = t_[1].jump;\n        if (!x) return\
    \ std::nullopt;\n        auto cost = [&](int g) { return Wide(a)*p_[g].first+Wide(b)*p_[g].second;\
    \ };\n        while (x < base_) {\n            auto [l,r] = t_[x].link[b<0];\n\
    \            x = below(x,cost(r)<cost(l));\n        }\n        return *ids_[x-base_].begin();\n\
    \    }\n\n    // CCW starting with the lexicographic minimum. All collinear: ascending.\n\
    \    std::vector<int> boundary() const {\n        int root = t_[1].jump;\n   \
    \     if (!root) return {};\n        std::vector<int> lower,upper,answer;\n  \
    \      emit(root,0,0,int(p_.size())-1,lower);\n        emit(root,1,0,int(p_.size())-1,upper);\n\
    \        auto append = [&](int g) {\n            for (int i : ids_[g]) answer.push_back(i);\n\
    \        };\n        for (int g : lower) append(g);\n        if (lower != upper)\n\
    \            for (int i=int(upper.size())-2; i>0; --i) append(upper[i]);\n   \
    \     return answer;\n    }\n\n    // Remove one entire layer. Touch each affected\
    \ internal node only once.\n    std::vector<int> peel_boundary() {\n        auto\
    \ answer = boundary();\n        std::vector<int> dirty;\n        dirty.reserve(answer.size());\n\
    \        for (int id : answer) {\n            int g = group_[id], x = base_+g;\n\
    \            active_[id] = 0;\n            if (t_[x].jump) {\n               \
    \ t_[x].jump = 0;\n                ids_[g].clear();\n                dirty.push_back(x);\n\
    \            }\n        }\n        count_ -= int(answer.size());\n        std::sort(dirty.begin(),dirty.end());\n\
    \        while (!dirty.empty() && dirty[0] > 1) {\n            int used = 0;\n\
    \            for (int x : dirty) {\n                int p = x/2;\n           \
    \     if (used && dirty[used-1] == p) continue;\n                dirty[used++]\
    \ = p;\n                pull(p);\n            }\n            dirty.resize(used);\n\
    \        }\n        return answer;\n    }\n};\n\ninline std::vector<int> convex_layers(const\
    \ std::vector<ActiveHull::Point>& points) {\n    ActiveHull hull(points);\n  \
    \  std::vector<int> layer(points.size());\n    for (int d=1; hull.size(); ++d)\
    \ {\n        for (int i : hull.peel_boundary()) layer[i] = d;\n    }\n    return\
    \ layer;\n}\n\n} // namespace eez::fast\n#line 3 \"verify/verify-yosupo-geometry/yosupo-convex-layers.test.cpp\"\
    \n#include <iostream>\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ n;if(!(std::cin>>n))return 0;\n std::vector<eez::fast::ActiveHull::Point> p(n);for(auto&\
    \ [x,y]:p)std::cin>>x>>y;\n for(auto x:eez::fast::convex_layers(p))std::cout<<x<<'\\\
    n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/convex_layers\"\n#include\
    \ \"../../fast/geometry/ActiveHull.hpp\"\n#include <iostream>\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ n;if(!(std::cin>>n))return 0;\n std::vector<eez::fast::ActiveHull::Point> p(n);for(auto&\
    \ [x,y]:p)std::cin>>x>>y;\n for(auto x:eez::fast::convex_layers(p))std::cout<<x<<'\\\
    n';\n}\n"
  dependsOn:
  - fast/geometry/ActiveHull.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-geometry/yosupo-convex-layers.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-geometry/yosupo-convex-layers.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-geometry/yosupo-convex-layers.test.cpp
- /verify/verify/verify-yosupo-geometry/yosupo-convex-layers.test.cpp.html
title: verify/verify-yosupo-geometry/yosupo-convex-layers.test.cpp
---
