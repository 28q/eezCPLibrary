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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/geometry/ActiveHull.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/ActiveHull.hpp.html\n\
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
    \ layer;\n}\n\n} // namespace eez::fast\n#line 2 \"tests/active_hull.cpp\"\n#include\
    \ <cassert>\n#include <random>\nusing H = eez::fast::ActiveHull;\nusing P = H::Point;\n\
    using W = __int128_t;\nstruct HullOracle{\n const std::vector<P>&p;\n std::vector<int>\
    \ s;\n std::vector<unsigned char> alive;\n HullOracle(const std::vector<P>&a):p(a),s(a.size()),alive(a.size(),1){\n\
    \  std::iota(s.begin(),s.end(),0);\n  std::sort(s.begin(),s.end(),[&](int x,int\
    \ y){return p[x]!=p[y]?p[x]<p[y]:x<y;});\n }\n int min(long long a,long long b)\
    \ const {\n  auto val=[&](int i){return W(a)*p[i].first+W(b)*p[i].second;};\n\
    \  int x=-1;for(int i:s)if(alive[i]&&(x<0||val(i)<val(x)))x=i;return x;\n }\n\
    \ W cross(int a,int b,int c) const {\n  auto [x,y]=p[a];auto [u,v]=p[b];auto [s0,t]=p[c];\n\
    \  return W((long long)u-x)*((long long)t-y)-W((long long)v-y)*((long long)s0-x);\n\
    \ }\n std::vector<int> boundary() const {\n  std::vector<int> reps,low,up,res;\n\
    \  std::vector<std::vector<int>> ids;\n  for(int i:s)if(alive[i]){\n   if(reps.empty()\
    \ || p[i]!=p[reps.back()]){\n    reps.push_back(i);ids.emplace_back();\n   }\n\
    \   ids.back().push_back(i);\n  }\n  auto put=[&](std::vector<int>&o,int i){\n\
    \   while(o.size()>=2 && cross(reps[o[o.size()-2]],reps[o.back()],reps[i])<0)o.pop_back();\n\
    \   o.push_back(i);\n  };\n  for(int i=0;i<int(reps.size());++i)put(low,i);\n\
    \  for(int i=int(reps.size())-1;i>=0;--i)put(up,i);\n  auto append=[&](int x){res.insert(res.end(),ids[x].begin(),ids[x].end());};\n\
    \  for(int i:low)append(i);\n  if(!std::equal(low.begin(),low.end(),up.rbegin(),up.rend()))\n\
    \   for(int i=1;i+1<int(up.size());++i)append(up[i]);\n  return res;\n }\n};\n\
    int main(){\n    std::mt19937 rng(16127);\n    for(int tc=0;tc<500;++tc) {\n \
    \       int n=rng()%41;\n        std::vector<P> input(n);\n        for(auto& [x,y]:input)\
    \ {\n            x=int(rng()%19)-9;y=int(rng()%19)-9;\n            if(tc%9==0)y=x;\n\
    \            if(tc%7==0)x=x<0?INT32_MIN:INT32_MAX;\n            if(tc%5==0)y=y<0?INT32_MIN:INT32_MAX;\n\
    \        }\n        H h(input,tc%2==0);\n        HullOracle o(input);\n      \
    \  if(tc%2)std::fill(o.alive.begin(),o.alive.end(),0);\n        for(int q=0;q<110;++q)\
    \ {\n            if(q%9==0){\n                auto expected=o.boundary();\n  \
    \              assert(h.peel_boundary()==expected);\n                for(int i:expected)o.alive[i]=0;\n\
    \            }else if(n){\n                int i=rng()%n;bool active=rng()%2;\n\
    \                assert(h.set_active(i,active)==(o.alive[i]!=active));\n     \
    \           o.alive[i]=active;\n                assert(h.is_active(i)==active);\n\
    \            }\n            assert(h.size()==std::count(o.alive.begin(),o.alive.end(),1));\n\
    \            for(auto [a,b]:std::vector<std::pair<long long,long long>>{\n   \
    \                 {int(rng()%61)-30,int(rng()%61)-30},{LLONG_MIN,LLONG_MAX},{0,0}}){\n\
    \                assert(h.minimum(a,b).value_or(-1)==o.min(a,b));\n          \
    \  }\n            assert(h.boundary()==o.boundary());\n        }\n        if(tc%3==0){\n\
    \            auto layers=eez::fast::convex_layers(input);\n            HullOracle\
    \ initial(input);std::vector<int> want(n);\n            int gone=0;\n        \
    \    for(int z=1;gone<n;++z) {\n                for(int i:initial.boundary()){want[i]=z;initial.alive[i]=0;++gone;}\n\
    \            }\n            assert(layers==want);\n        }\n    }\n    H empty({});\n\
    \    assert(empty.peel_boundary().empty() && !empty.minimum(0,0));\n    int bad=0;\n\
    \    try { (void)empty.is_active(-1); } catch(const std::out_of_range&) {++bad;}\n\
    \    try { (void)empty.set_active(0,true); } catch(const std::out_of_range&) {++bad;}\n\
    \    assert(bad==2);\n    std::vector<P> squares;\n    for(int r=1;r<=2000;++r)\n\
    \        for(P a:std::vector<P>{ {-r,-r},{-r,r},{r,r},{r,-r} })squares.push_back(a);\n\
    \    auto levels=eez::fast::convex_layers(squares);\n    for(int i=0;i<int(squares.size());++i)assert(levels[i]==2000-i/4);\n\
    }\n"
  code: "#include \"../fast/geometry/ActiveHull.hpp\"\n#include <cassert>\n#include\
    \ <random>\nusing H = eez::fast::ActiveHull;\nusing P = H::Point;\nusing W = __int128_t;\n\
    struct HullOracle{\n const std::vector<P>&p;\n std::vector<int> s;\n std::vector<unsigned\
    \ char> alive;\n HullOracle(const std::vector<P>&a):p(a),s(a.size()),alive(a.size(),1){\n\
    \  std::iota(s.begin(),s.end(),0);\n  std::sort(s.begin(),s.end(),[&](int x,int\
    \ y){return p[x]!=p[y]?p[x]<p[y]:x<y;});\n }\n int min(long long a,long long b)\
    \ const {\n  auto val=[&](int i){return W(a)*p[i].first+W(b)*p[i].second;};\n\
    \  int x=-1;for(int i:s)if(alive[i]&&(x<0||val(i)<val(x)))x=i;return x;\n }\n\
    \ W cross(int a,int b,int c) const {\n  auto [x,y]=p[a];auto [u,v]=p[b];auto [s0,t]=p[c];\n\
    \  return W((long long)u-x)*((long long)t-y)-W((long long)v-y)*((long long)s0-x);\n\
    \ }\n std::vector<int> boundary() const {\n  std::vector<int> reps,low,up,res;\n\
    \  std::vector<std::vector<int>> ids;\n  for(int i:s)if(alive[i]){\n   if(reps.empty()\
    \ || p[i]!=p[reps.back()]){\n    reps.push_back(i);ids.emplace_back();\n   }\n\
    \   ids.back().push_back(i);\n  }\n  auto put=[&](std::vector<int>&o,int i){\n\
    \   while(o.size()>=2 && cross(reps[o[o.size()-2]],reps[o.back()],reps[i])<0)o.pop_back();\n\
    \   o.push_back(i);\n  };\n  for(int i=0;i<int(reps.size());++i)put(low,i);\n\
    \  for(int i=int(reps.size())-1;i>=0;--i)put(up,i);\n  auto append=[&](int x){res.insert(res.end(),ids[x].begin(),ids[x].end());};\n\
    \  for(int i:low)append(i);\n  if(!std::equal(low.begin(),low.end(),up.rbegin(),up.rend()))\n\
    \   for(int i=1;i+1<int(up.size());++i)append(up[i]);\n  return res;\n }\n};\n\
    int main(){\n    std::mt19937 rng(16127);\n    for(int tc=0;tc<500;++tc) {\n \
    \       int n=rng()%41;\n        std::vector<P> input(n);\n        for(auto& [x,y]:input)\
    \ {\n            x=int(rng()%19)-9;y=int(rng()%19)-9;\n            if(tc%9==0)y=x;\n\
    \            if(tc%7==0)x=x<0?INT32_MIN:INT32_MAX;\n            if(tc%5==0)y=y<0?INT32_MIN:INT32_MAX;\n\
    \        }\n        H h(input,tc%2==0);\n        HullOracle o(input);\n      \
    \  if(tc%2)std::fill(o.alive.begin(),o.alive.end(),0);\n        for(int q=0;q<110;++q)\
    \ {\n            if(q%9==0){\n                auto expected=o.boundary();\n  \
    \              assert(h.peel_boundary()==expected);\n                for(int i:expected)o.alive[i]=0;\n\
    \            }else if(n){\n                int i=rng()%n;bool active=rng()%2;\n\
    \                assert(h.set_active(i,active)==(o.alive[i]!=active));\n     \
    \           o.alive[i]=active;\n                assert(h.is_active(i)==active);\n\
    \            }\n            assert(h.size()==std::count(o.alive.begin(),o.alive.end(),1));\n\
    \            for(auto [a,b]:std::vector<std::pair<long long,long long>>{\n   \
    \                 {int(rng()%61)-30,int(rng()%61)-30},{LLONG_MIN,LLONG_MAX},{0,0}}){\n\
    \                assert(h.minimum(a,b).value_or(-1)==o.min(a,b));\n          \
    \  }\n            assert(h.boundary()==o.boundary());\n        }\n        if(tc%3==0){\n\
    \            auto layers=eez::fast::convex_layers(input);\n            HullOracle\
    \ initial(input);std::vector<int> want(n);\n            int gone=0;\n        \
    \    for(int z=1;gone<n;++z) {\n                for(int i:initial.boundary()){want[i]=z;initial.alive[i]=0;++gone;}\n\
    \            }\n            assert(layers==want);\n        }\n    }\n    H empty({});\n\
    \    assert(empty.peel_boundary().empty() && !empty.minimum(0,0));\n    int bad=0;\n\
    \    try { (void)empty.is_active(-1); } catch(const std::out_of_range&) {++bad;}\n\
    \    try { (void)empty.set_active(0,true); } catch(const std::out_of_range&) {++bad;}\n\
    \    assert(bad==2);\n    std::vector<P> squares;\n    for(int r=1;r<=2000;++r)\n\
    \        for(P a:std::vector<P>{ {-r,-r},{-r,r},{r,r},{r,-r} })squares.push_back(a);\n\
    \    auto levels=eez::fast::convex_layers(squares);\n    for(int i=0;i<int(squares.size());++i)assert(levels[i]==2000-i/4);\n\
    }\n"
  dependsOn:
  - fast/geometry/ActiveHull.hpp
  isVerificationFile: false
  path: tests/active_hull.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/active_hull.cpp
layout: document
redirect_from:
- /library/tests/active_hull.cpp
- /library/tests/active_hull.cpp.html
title: tests/active_hull.cpp
---
