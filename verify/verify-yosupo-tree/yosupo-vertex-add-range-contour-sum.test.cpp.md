---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreeContourIndex.hpp
    title: "\u6728\u306E\u8DDD\u96E2\u533A\u9593\u3092\u66F4\u65B0\u30FB\u96C6\u7D04\
      \u7528\u306E\u6DFB\u5B57\u5217\u306B\u5909\u63DB (TreeContourIndex)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/vertex_add_range_contour_sum_on_tree
    links:
    - https://judge.yosupo.jp/problem/vertex_add_range_contour_sum_on_tree
  bundledCode: "#line 1 \"verify/verify-yosupo-tree/yosupo-vertex-add-range-contour-sum.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/vertex_add_range_contour_sum_on_tree\"\
    \n#line 2 \"daily/tree/TreeContourIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeContourIndex.hpp.html\n\
    \n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Flatten a unit-weight tree into\
    \ slots supporting distance-annulus queries\n// with any commutative monoid. Each\
    \ vertex update must update all its slots.\nclass TreeContourIndex {\n    struct\
    \ Record { int slot, begin, end, base; };\n    struct Arc { int to, id, length;\
    \ };\n    struct Adj { std::array<Arc,3> arcs{}; int degree=0; };\n    using Point=std::pair<int,int>;\
    \ // distance from cut endpoint, vertex\n    std::vector<int> slots_, distances;\n\
    \    std::vector<std::vector<Record>> records;\n\npublic:\n    TreeContourIndex(int\
    \ n,std::span<const std::pair<int,int>> edges) {\n        if (n<0 || (n==0 ? !edges.empty()\
    \ : edges.size()!=std::size_t(n-1)))\n            throw std::invalid_argument(\"\
    tree size\");\n        if (n>std::numeric_limits<int>::max()/4)\n            throw\
    \ std::length_error(\"tree too large\");\n        if (!n) return;\n        std::vector<int>\
    \ degree(n),offset(n),used(n);\n        for (auto [u,v] : edges) {\n         \
    \   if (u<0 || u>=n || v<0 || v>=n || u==v)\n                throw std::invalid_argument(\"\
    invalid tree edge\");\n            ++degree[u]; ++degree[v];\n        }\n    \
    \    int size=n;\n        for (int u=0;u<n;++u) {\n            offset[u]=size;\n\
    \            size+=std::max(0,degree[u]-3);\n        }\n        std::vector<Adj>\
    \ graph(size);\n        std::vector<bool> cut;\n        auto edge=[&](int u,int\
    \ v,int length) {\n            const int id=int(cut.size());\n            cut.push_back(false);\n\
    \            graph[u].arcs[graph[u].degree++]={v,id,length};\n            graph[v].arcs[graph[v].degree++]={u,id,length};\n\
    \        };\n        for (int u=0;u<n;++u) {\n            int p=u;\n         \
    \   for (int j=0;j<degree[u]-3;++j) { edge(p,offset[u]+j,0); p=offset[u]+j; }\n\
    \        }\n        auto port=[&](int u) {\n            int j=used[u]++;\n   \
    \         int k=std::min(j-1,degree[u]-3);\n            return k<=0 ? u : offset[u]+k-1;\n\
    \        };\n        for (auto [u,v] : edges) edge(port(u),port(v),1);\n\n   \
    \     // Guarantee connectedness before traversing components by parent alone.\n\
    \        {\n            std::vector<bool> seen(size);\n            std::vector<int>\
    \ visit{0};\n            seen[0]=true;\n            for (std::size_t i=0;i<visit.size();++i)\
    \ {\n                int u=visit[i];\n                for(int j=0;j<graph[u].degree;++j)\
    \ {\n                    int v=graph[u].arcs[j].to;\n                    if (!seen[v])\
    \ { seen[v]=true; visit.push_back(v); }\n                }\n            }\n  \
    \          if (int(visit.size())!=size) throw std::invalid_argument(\"tree disconnected\"\
    );\n        }\n\n        slots_.resize(n);\n        std::iota(slots_.begin(),slots_.end(),0);\n\
    \        distances.resize(n);\n        records.resize(n);\n        std::vector<int>\
    \ parent(size), count(size), depth(size), order, pending{0};\n        auto walk=[&](int\
    \ start) {\n            order.clear(); order.push_back(start);\n            parent[start]=-1;\
    \ depth[start]=0;\n            for (std::size_t i=0;i<order.size();++i) {\n  \
    \              int u=order[i];\n                for (int j=0;j<graph[u].degree;++j)\
    \ {\n                    auto [v,id,w]=graph[u].arcs[j];\n                   \
    \ if (cut[id] || v==parent[u]) continue;\n                    parent[v]=u; depth[v]=depth[u]+w;\
    \ order.push_back(v);\n                }\n            }\n        };\n        std::vector<Point>\
    \ a,b;\n        auto collect=[&](int endpoint,std::vector<Point>& out) {\n   \
    \         walk(endpoint);\n            out.clear();\n            for (int u :\
    \ order) if (u<n) out.emplace_back(depth[u],u);\n        };\n        while (!pending.empty())\
    \ {\n            int start=pending.back();\n            pending.pop_back();\n\
    \            walk(start);\n            const int m=int(order.size());\n      \
    \      if (m==1) continue;\n            int centroid=start;\n            for(int\
    \ i=m;i-- > 0;) {\n                int u=order[i];\n                count[u]=1;\n\
    \                int big=0;\n                for(int j=0;j<graph[u].degree;++j)\
    \ {\n                    auto [v,id,w]=graph[u].arcs[j];\n                   \
    \ if(!cut[id] && v!=parent[u]) {\n                        count[u]+=count[v];\
    \ big=std::max(big,count[v]);\n                    }\n                }\n    \
    \            if(std::max(big,m-count[u])<=m/2) centroid=u;\n            }\n  \
    \          Arc best{};\n            int branch=0;\n            for (int j=0;j<graph[centroid].degree;++j)\
    \ {\n                auto arc=graph[centroid].arcs[j];\n                if (cut[arc.id])\
    \ continue;\n                int s=arc.to==parent[centroid] ? m-count[centroid]\
    \ : count[arc.to];\n                if (s>branch) { best=arc; branch=s; }\n  \
    \          }\n            cut[best.id]=true;\n            collect(centroid,a);\n\
    \            collect(best.to,b);\n            if (!a.empty() && !b.empty()) {\n\
    \                if (slots_.size()+a.size()+b.size()>std::size_t(std::numeric_limits<int>::max()))\n\
    \                    throw std::length_error(\"too many contour slots\");\n  \
    \              std::sort(a.begin(),a.end());\n                std::sort(b.begin(),b.end());\n\
    \                const int al=int(slots_.size()), bl=al+int(a.size()), br=bl+int(b.size());\n\
    \                auto append=[&](const std::vector<Point>& side,int l,int r) {\n\
    \                    for (auto [d,u] : side) {\n                        records[u].push_back({int(slots_.size()),l,r,d+best.length});\n\
    \                        slots_.push_back(u);\n                        distances.push_back(d);\n\
    \                    }\n                };\n                append(a,bl,br);\n\
    \                append(b,al,bl);\n            }\n            if (a.size()>1)\
    \ pending.push_back(centroid);\n            if (b.size()>1) pending.push_back(best.to);\n\
    \        }\n    }\n\n    std::span<const int> slots() const { return slots_; }\n\
    \n    template<class Emit>\n    void for_each_position(int v,Emit emit) const\
    \ {\n        const auto& row=records.at(v);\n        emit(v);\n        for (auto\
    \ [slot,begin,end,base] : row) emit(slot);\n    }\n\n    template<class Emit>\n\
    \    void for_each_range(int v,long long l,long long r,Emit emit) const {\n  \
    \      const auto& row=records.at(v);\n        if (r<=0 || l>=r) return;\n   \
    \     if (l<=0) emit(v,v+1);\n        for (auto [slot,begin,end,base] : row) {\n\
    \            if (r<=base) continue;\n            auto first=distances.begin()+begin,\
    \ last=distances.begin()+end;\n            auto lo=l<=base ? first : std::lower_bound(first,last,l-base);\n\
    \            auto hi=std::lower_bound(lo,last,r-base);\n            if (lo!=hi)\
    \ emit(int(lo-distances.begin()),int(hi-distances.begin()));\n        }\n    }\n\
    };\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-tree/yosupo-vertex-add-range-contour-sum.test.cpp\"\
    \n\n#include <iostream>\n\nstruct Fenwick {\n    std::vector<long long> a;\n \
    \   void add(std::size_t i,long long x) {\n        for (++i;i<a.size();i+=i&-i)\
    \ a[i]+=x;\n    }\n    long long sum(std::size_t r) const {\n        long long\
    \ x=0;\n        for (;r;r-=r&-r) x+=a[r];\n        return x;\n    }\n};\nint main()\
    \ {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    int\
    \ n,q;\n    if (!(std::cin>>n>>q)) return 0;\n    std::vector<long long> val(n);\n\
    \    for (auto& x:val) std::cin>>x;\n    std::vector<std::pair<int,int>> edges(n-1);\n\
    \    for (auto& [u,v]:edges) std::cin>>u>>v;\n    eez::daily::TreeContourIndex\
    \ contour(n,edges);\n    auto slots=contour.slots();\n    Fenwick bit{std::vector<long\
    \ long>(slots.size()+1)};\n    for (std::size_t i=1;i<bit.a.size();++i) {\n  \
    \      bit.a[i]+=val[slots[i-1]];\n        auto j=i+(i&-i);\n        if (j<bit.a.size())\
    \ bit.a[j]+=bit.a[i];\n    }\n    while (q--) {\n        int type,v;\n       \
    \ std::cin>>type>>v;\n        if (type==0) {\n            long long x;\n     \
    \       std::cin>>x;\n            contour.for_each_position(v,[&](int i){bit.add(i,x);});\n\
    \        } else {\n            int l,r;\n            std::cin>>l>>r;\n       \
    \     long long ans=0;\n            contour.for_each_range(v,l,r,[&](int a,int\
    \ b){ans+=bit.sum(b)-bit.sum(a);});\n            std::cout<<ans<<'\\n';\n    \
    \    }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/vertex_add_range_contour_sum_on_tree\"\
    \n#include \"../../daily/tree/TreeContourIndex.hpp\"\n\n#include <iostream>\n\n\
    struct Fenwick {\n    std::vector<long long> a;\n    void add(std::size_t i,long\
    \ long x) {\n        for (++i;i<a.size();i+=i&-i) a[i]+=x;\n    }\n    long long\
    \ sum(std::size_t r) const {\n        long long x=0;\n        for (;r;r-=r&-r)\
    \ x+=a[r];\n        return x;\n    }\n};\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n,q;\n    if (!(std::cin>>n>>q)) return 0;\n\
    \    std::vector<long long> val(n);\n    for (auto& x:val) std::cin>>x;\n    std::vector<std::pair<int,int>>\
    \ edges(n-1);\n    for (auto& [u,v]:edges) std::cin>>u>>v;\n    eez::daily::TreeContourIndex\
    \ contour(n,edges);\n    auto slots=contour.slots();\n    Fenwick bit{std::vector<long\
    \ long>(slots.size()+1)};\n    for (std::size_t i=1;i<bit.a.size();++i) {\n  \
    \      bit.a[i]+=val[slots[i-1]];\n        auto j=i+(i&-i);\n        if (j<bit.a.size())\
    \ bit.a[j]+=bit.a[i];\n    }\n    while (q--) {\n        int type,v;\n       \
    \ std::cin>>type>>v;\n        if (type==0) {\n            long long x;\n     \
    \       std::cin>>x;\n            contour.for_each_position(v,[&](int i){bit.add(i,x);});\n\
    \        } else {\n            int l,r;\n            std::cin>>l>>r;\n       \
    \     long long ans=0;\n            contour.for_each_range(v,l,r,[&](int a,int\
    \ b){ans+=bit.sum(b)-bit.sum(a);});\n            std::cout<<ans<<'\\n';\n    \
    \    }\n    }\n}\n"
  dependsOn:
  - daily/tree/TreeContourIndex.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-tree/yosupo-vertex-add-range-contour-sum.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-tree/yosupo-vertex-add-range-contour-sum.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-tree/yosupo-vertex-add-range-contour-sum.test.cpp
- /verify/verify/verify-yosupo-tree/yosupo-vertex-add-range-contour-sum.test.cpp.html
title: verify/verify-yosupo-tree/yosupo-vertex-add-range-contour-sum.test.cpp
---
