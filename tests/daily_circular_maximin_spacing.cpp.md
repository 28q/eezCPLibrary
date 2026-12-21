---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/CircularMaximinSpacing.hpp
    title: "\u5186\u5468\u4E0A\u3067\u306E\u6700\u5C0F\u9593\u9694\u306E\u6700\u5927\
      \u5316"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/CircularMaximinSpacing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/CircularMaximinSpacing.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass CircularMaximinSpacing {\n\
    public:\n    using U=std::uint64_t;\n    struct Result { U gap; std::vector<std::size_t>\
    \ indices; };\nprivate:\n    using Z=std::size_t;\n    U circumference_;\n   \
    \ std::vector<std::pair<U,Z>> order_;\n\n    // i<j<=i+n, i,j in the doubled index\
    \ space, without doubling coordinates.\n    U distance(Z i,Z j) const {\n    \
    \    const auto n=order_.size();\n        const auto a=order_[i%n].first,b=order_[j%n].first;\n\
    \        return i/n==j/n?b-a:(circumference_-a)+b;\n    }\n    std::vector<Z>\
    \ successors(U gap) const {\n        const auto n=order_.size(),m=2*n;\n     \
    \   std::vector<Z> next(m,m);\n        for (Z i=0,j=0;i<m;++i) {\n           \
    \ j=std::max(j,i+1);\n            while (j<m && j-i<n && distance(i,j)<gap) ++j;\n\
    \            next[i]=j;\n        }\n        return next;\n    }\n    std::optional<Z>\
    \ feasible(const std::vector<Z>& next,Z k,U gap) const {\n        const auto n=order_.size(),m=next.size();\n\
    \        std::vector<Z> first(m+1,m),sibling(m,m);\n        for (Z i=0;i<m;++i)\
    \ {\n            sibling[i]=first[next[i]];\n            first[next[i]]=i;\n \
    \       }\n        std::vector<Z> path{m};\n        for (auto v=first[m];v!=m;)\
    \ {\n            path.push_back(v);\n            if (v<n && path.size()>k) {\n\
    \                const auto last=path[path.size()-k];\n                if (last<v+n\
    \ && circumference_-distance(v,last)>=gap) return v;\n            }\n        \
    \    if (first[v]!=m) { v=first[v]; continue; }\n            v=m;\n          \
    \  while (path.size()>1) {\n                const auto u=path.back();\n      \
    \          path.pop_back();\n                if (sibling[u]!=m) { v=sibling[u];\
    \ break; }\n            }\n        }\n        return std::nullopt;\n    }\npublic:\n\
    \    CircularMaximinSpacing(U circumference,std::span<const U> positions)\n  \
    \      : circumference_(circumference) {\n        if (!circumference) throw std::invalid_argument(\"\
    zero circumference\");\n        if (positions.size()>(std::numeric_limits<Z>::max()-1)/2)\n\
    \            throw std::length_error(\"too many circular positions\");\n     \
    \   order_.reserve(positions.size());\n        for (Z i=0;i<positions.size();++i)\
    \ {\n            if (positions[i]>=circumference) throw std::out_of_range(\"circular\
    \ position outside track\");\n            order_.emplace_back(positions[i],i);\n\
    \        }\n        std::sort(order_.begin(),order_.end());\n    }\n\n    std::optional<Result>\
    \ solve(Z k) const {\n        if (!k) throw std::invalid_argument(\"choose at\
    \ least one circular position\");\n        if (k>order_.size()) return std::nullopt;\n\
    \        if (k==1) return Result{circumference_,{order_.front().second}};\n  \
    \      U l=0,r=circumference_/k;\n        while (l<r) {\n            const auto\
    \ d=r-l,mid=l+d/2+d%2;\n            if (feasible(successors(mid),k,mid)) l=mid;\n\
    \            else r=mid-1;\n        }\n        const auto next=successors(l);\n\
    \        auto v=*feasible(next,k,l);\n        Result out{l,{}};\n        out.indices.reserve(k);\n\
    \        for (Z i=0;i<k;++i) {\n            out.indices.push_back(order_[v%order_.size()].second);\n\
    \            if (i+1<k) v=next[v];\n        }\n        return out;\n    }\n};\n\
    \n} // namespace eez::daily\n#line 2 \"tests/daily_circular_maximin_spacing.cpp\"\
    \n#include <cassert>\n#include <numeric>\n#include <random>\n#include <set>\n\
    using C=eez::daily::CircularMaximinSpacing;\nusing U=C::U;\nusing Z=std::size_t;\n\
    \nU spacing(U circumference,std::vector<U> p) {\n    std::sort(p.begin(),p.end());\n\
    \    U best=circumference-(p.back()-p.front());\n    for (Z j=1;j<p.size();++j)\
    \ best=std::min(best,p[j]-p[j-1]);\n    return best;\n}\nvoid check(U circumference,const\
    \ std::vector<U>& points) {\n    const C index(circumference,points);\n    const\
    \ auto n=points.size();\n    std::vector<U> want(n+1,0);\n    for (unsigned mask=1;mask<(1U<<n);++mask)\
    \ {\n        std::vector<U> use;\n        for (Z j=0;j<n;++j) if ((mask>>j)&1)\
    \ use.push_back(points[j]);\n        want[use.size()]=std::max(want[use.size()],spacing(circumference,use));\n\
    \    }\n    for (Z k=1;k<=n;++k) {\n        const auto r=index.solve(k);\n   \
    \     assert(r && r->gap==want[k] && r->indices.size()==k);\n        std::set<Z>\
    \ ids(r->indices.begin(),r->indices.end());\n        assert(ids.size()==k && *ids.rbegin()<n);\n\
    \        std::vector<U> selected;\n        for (auto id:r->indices) selected.push_back(points[id]);\n\
    \        auto actual=circumference;\n        for (Z j=0;j<k;++j) {\n         \
    \   auto x=selected[j],y=selected[(j+1)%k];\n            if (k==1) break;\n  \
    \          // At equality use the sorted-order closing edge to handle repeated\
    \ coordinates.\n            if (x!=y) actual=std::min(actual,x<y?y-x:(circumference-x)+y);\n\
    \            else actual=0;\n        }\n        assert(actual==r->gap && spacing(circumference,selected)==r->gap);\n\
    \    }\n    assert(!index.solve(n+1));\n}\nint main() {\n    std::mt19937 rng(7809);\n\
    \    for (int i=0;i<4800;++i) {\n        const U c=1+rng()%50;\n        std::vector<U>\
    \ p(rng()%12);\n        for (auto& x:p) x=rng()%c;\n        check(c,p);\n    }\n\
    \    const auto max=std::numeric_limits<U>::max();\n    check(max,{0,0,3,max/2,max-3,max-1});\n\
    \    check(max,{0,max/2});\n    check(1,{0,0,0});\n    const U bad[]={8};\n  \
    \  try { C q(8,bad); assert(false); } catch (const std::out_of_range&) {}\n  \
    \  std::vector<U> large(200000);\n    for (Z i=0;i<large.size();++i) large[i]=i*5;\n\
    \    const auto result=C(1000000,large).solve(50000);\n    assert(result && result->gap==20\
    \ && result->indices.size()==50000);\n    for (Z i=1;i<result->indices.size();++i)\
    \ assert((200000+result->indices[i]-result->indices[i-1])%200000==4);\n}\n"
  code: "#include \"../daily/geometry/CircularMaximinSpacing.hpp\"\n#include <cassert>\n\
    #include <numeric>\n#include <random>\n#include <set>\nusing C=eez::daily::CircularMaximinSpacing;\n\
    using U=C::U;\nusing Z=std::size_t;\n\nU spacing(U circumference,std::vector<U>\
    \ p) {\n    std::sort(p.begin(),p.end());\n    U best=circumference-(p.back()-p.front());\n\
    \    for (Z j=1;j<p.size();++j) best=std::min(best,p[j]-p[j-1]);\n    return best;\n\
    }\nvoid check(U circumference,const std::vector<U>& points) {\n    const C index(circumference,points);\n\
    \    const auto n=points.size();\n    std::vector<U> want(n+1,0);\n    for (unsigned\
    \ mask=1;mask<(1U<<n);++mask) {\n        std::vector<U> use;\n        for (Z j=0;j<n;++j)\
    \ if ((mask>>j)&1) use.push_back(points[j]);\n        want[use.size()]=std::max(want[use.size()],spacing(circumference,use));\n\
    \    }\n    for (Z k=1;k<=n;++k) {\n        const auto r=index.solve(k);\n   \
    \     assert(r && r->gap==want[k] && r->indices.size()==k);\n        std::set<Z>\
    \ ids(r->indices.begin(),r->indices.end());\n        assert(ids.size()==k && *ids.rbegin()<n);\n\
    \        std::vector<U> selected;\n        for (auto id:r->indices) selected.push_back(points[id]);\n\
    \        auto actual=circumference;\n        for (Z j=0;j<k;++j) {\n         \
    \   auto x=selected[j],y=selected[(j+1)%k];\n            if (k==1) break;\n  \
    \          // At equality use the sorted-order closing edge to handle repeated\
    \ coordinates.\n            if (x!=y) actual=std::min(actual,x<y?y-x:(circumference-x)+y);\n\
    \            else actual=0;\n        }\n        assert(actual==r->gap && spacing(circumference,selected)==r->gap);\n\
    \    }\n    assert(!index.solve(n+1));\n}\nint main() {\n    std::mt19937 rng(7809);\n\
    \    for (int i=0;i<4800;++i) {\n        const U c=1+rng()%50;\n        std::vector<U>\
    \ p(rng()%12);\n        for (auto& x:p) x=rng()%c;\n        check(c,p);\n    }\n\
    \    const auto max=std::numeric_limits<U>::max();\n    check(max,{0,0,3,max/2,max-3,max-1});\n\
    \    check(max,{0,max/2});\n    check(1,{0,0,0});\n    const U bad[]={8};\n  \
    \  try { C q(8,bad); assert(false); } catch (const std::out_of_range&) {}\n  \
    \  std::vector<U> large(200000);\n    for (Z i=0;i<large.size();++i) large[i]=i*5;\n\
    \    const auto result=C(1000000,large).solve(50000);\n    assert(result && result->gap==20\
    \ && result->indices.size()==50000);\n    for (Z i=1;i<result->indices.size();++i)\
    \ assert((200000+result->indices[i]-result->indices[i-1])%200000==4);\n}\n"
  dependsOn:
  - daily/geometry/CircularMaximinSpacing.hpp
  isVerificationFile: false
  path: tests/daily_circular_maximin_spacing.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_circular_maximin_spacing.cpp
layout: document
redirect_from:
- /library/tests/daily_circular_maximin_spacing.cpp
- /library/tests/daily_circular_maximin_spacing.cpp.html
title: tests/daily_circular_maximin_spacing.cpp
---
