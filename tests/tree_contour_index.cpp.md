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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/TreeContourIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeContourIndex.hpp.html\n\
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
    };\n\n} // namespace eez::daily\n#line 2 \"tests/tree_contour_index.cpp\"\n\n\
    #include <cassert>\n#include <climits>\n#include <queue>\n#include <random>\n\n\
    using eez::daily::TreeContourIndex;\nusing Edges=std::vector<std::pair<int,int>>;\n\
    static std::vector<int> bfs(const std::vector<std::vector<int>>& g,int s) {\n\
    \    std::vector<int> d(g.size(),-1);\n    std::queue<int> q;\n    q.push(s);\
    \ d[s]=0;\n    while (!q.empty()) {\n        int u=q.front(); q.pop();\n     \
    \   for(int v:g[u]) if(d[v]==-1) {d[v]=d[u]+1;q.push(v);}\n    }\n    return d;\n\
    }\nstruct MinTree {\n    int n=1;\n    std::vector<int> a;\n    explicit MinTree(std::size_t\
    \ size) {\n        while(std::size_t(n)<size)n*=2;\n        a.assign(2*n,INT_MAX);\n\
    \    }\n    void set(int i,int x) {\n        for (a[i+=n]=x;i/=2;) a[i]=std::min(a[2*i],a[2*i+1]);\n\
    \    }\n    int min(int l,int r) const {\n        int ans=INT_MAX;\n        for(l+=n,r+=n;l<r;l/=2,r/=2)\
    \ {\n            if(l%2) ans=std::min(ans,a[l++]);\n            if(r%2) ans=std::min(ans,a[--r]);\n\
    \        }\n        return ans;\n    }\n};\nint main() {\n    std::mt19937 rng(759923);\n\
    \    for(int t=0;t<1500;++t) {\n        int n=1+rng()%42;\n        Edges edges;\n\
    \        std::vector<std::vector<int>> g(n);\n        for(int v=1;v<n;++v) {\n\
    \            int u=t%4==0?0:t%4==1?v-1:int(rng()%v);\n            if(t%2) edges.emplace_back(u,v);\n\
    \            else edges.emplace_back(v,u);\n            g[u].push_back(v); g[v].push_back(u);\n\
    \        }\n        std::shuffle(edges.begin(),edges.end(),rng);\n        TreeContourIndex\
    \ tree(n,edges);\n        auto slots=tree.slots();\n        std::vector<std::vector<int>>\
    \ distances;\n        std::vector<int> values(n), flat(slots.size()),count_at(slots.size());\n\
    \        MinTree seg(slots.size());\n        auto set=[&](int v,int x) {\n   \
    \         values[v]=x;\n            tree.for_each_position(v,[&](int i){\n   \
    \             assert(slots[i]==v);\n                flat[i]=x;\n             \
    \   seg.set(i,x);\n                ++count_at[i];\n            });\n        };\n\
    \        for(int v=0;v<n;++v) {\n            distances.push_back(bfs(g,v));\n\
    \            set(v,v-17);\n        }\n        for(int c:count_at) assert(c==1);\n\
    \        for(int v=0;v<n;++v) {\n            for(int r=1;r<=n;++r) {\n       \
    \         std::vector<int> got(n);\n                tree.for_each_range(v,r-1,r,[&](int\
    \ l,int h){\n                    for(int i=l;i<h;++i) ++got[slots[i]];\n     \
    \           });\n                for(int u=0;u<n;++u) assert(got[u]==(distances[v][u]==r-1));\n\
    \            }\n        }\n        for(int q=0;q<42;++q) {\n            int v=rng()%n;\
    \ set(v,int(rng()%600)-300);\n            int s=rng()%n;\n            long long\
    \ l=q%7==0?LLONG_MIN:int(rng()%(n+3))-3;\n            long long r=q%7==1?LLONG_MAX:int(rng()%(n+4))-2;\n\
    \            int sum=0,min=INT_MAX,expect_sum=0,expect_min=INT_MAX;\n        \
    \    tree.for_each_range(s,l,r,[&](int a,int b) {\n                min=std::min(min,seg.min(a,b));\n\
    \                for(int i=a;i<b;++i) sum+=flat[i];\n            });\n       \
    \     for(int u=0;u<n;++u) if(l<=distances[s][u] && distances[s][u]<r) {\n   \
    \             expect_sum+=values[u]; expect_min=std::min(expect_min,values[u]);\n\
    \            }\n            assert(sum==expect_sum && min==expect_min);\n    \
    \    }\n    }\n    for(bool star:{false,true}) {\n        const int n=100000;\n\
    \        Edges edges;\n        for(int v=1;v<n;++v) edges.emplace_back(star?0:v-1,v);\n\
    \        TreeContourIndex tree(n,edges);\n        int count=0;\n        tree.for_each_range(n-1,LLONG_MIN,LLONG_MAX,[&](int\
    \ a,int b){count+=b-a;});\n        assert(count==n);\n        count=0;\n     \
    \   tree.for_each_range(n-1,1,2,[&](int a,int b){count+=b-a;});\n        assert(count==1);\n\
    \    }\n    TreeContourIndex empty(0,{});\n    assert(empty.slots().empty());\n\
    \    bool rejected=false;\n    try { const Edges e{{0,1},{0,1}}; TreeContourIndex\
    \ inval(3,e); }\n    catch(const std::invalid_argument&) {rejected=true;}\n  \
    \  assert(rejected);\n}\n"
  code: "#include \"../daily/tree/TreeContourIndex.hpp\"\n\n#include <cassert>\n#include\
    \ <climits>\n#include <queue>\n#include <random>\n\nusing eez::daily::TreeContourIndex;\n\
    using Edges=std::vector<std::pair<int,int>>;\nstatic std::vector<int> bfs(const\
    \ std::vector<std::vector<int>>& g,int s) {\n    std::vector<int> d(g.size(),-1);\n\
    \    std::queue<int> q;\n    q.push(s); d[s]=0;\n    while (!q.empty()) {\n  \
    \      int u=q.front(); q.pop();\n        for(int v:g[u]) if(d[v]==-1) {d[v]=d[u]+1;q.push(v);}\n\
    \    }\n    return d;\n}\nstruct MinTree {\n    int n=1;\n    std::vector<int>\
    \ a;\n    explicit MinTree(std::size_t size) {\n        while(std::size_t(n)<size)n*=2;\n\
    \        a.assign(2*n,INT_MAX);\n    }\n    void set(int i,int x) {\n        for\
    \ (a[i+=n]=x;i/=2;) a[i]=std::min(a[2*i],a[2*i+1]);\n    }\n    int min(int l,int\
    \ r) const {\n        int ans=INT_MAX;\n        for(l+=n,r+=n;l<r;l/=2,r/=2) {\n\
    \            if(l%2) ans=std::min(ans,a[l++]);\n            if(r%2) ans=std::min(ans,a[--r]);\n\
    \        }\n        return ans;\n    }\n};\nint main() {\n    std::mt19937 rng(759923);\n\
    \    for(int t=0;t<1500;++t) {\n        int n=1+rng()%42;\n        Edges edges;\n\
    \        std::vector<std::vector<int>> g(n);\n        for(int v=1;v<n;++v) {\n\
    \            int u=t%4==0?0:t%4==1?v-1:int(rng()%v);\n            if(t%2) edges.emplace_back(u,v);\n\
    \            else edges.emplace_back(v,u);\n            g[u].push_back(v); g[v].push_back(u);\n\
    \        }\n        std::shuffle(edges.begin(),edges.end(),rng);\n        TreeContourIndex\
    \ tree(n,edges);\n        auto slots=tree.slots();\n        std::vector<std::vector<int>>\
    \ distances;\n        std::vector<int> values(n), flat(slots.size()),count_at(slots.size());\n\
    \        MinTree seg(slots.size());\n        auto set=[&](int v,int x) {\n   \
    \         values[v]=x;\n            tree.for_each_position(v,[&](int i){\n   \
    \             assert(slots[i]==v);\n                flat[i]=x;\n             \
    \   seg.set(i,x);\n                ++count_at[i];\n            });\n        };\n\
    \        for(int v=0;v<n;++v) {\n            distances.push_back(bfs(g,v));\n\
    \            set(v,v-17);\n        }\n        for(int c:count_at) assert(c==1);\n\
    \        for(int v=0;v<n;++v) {\n            for(int r=1;r<=n;++r) {\n       \
    \         std::vector<int> got(n);\n                tree.for_each_range(v,r-1,r,[&](int\
    \ l,int h){\n                    for(int i=l;i<h;++i) ++got[slots[i]];\n     \
    \           });\n                for(int u=0;u<n;++u) assert(got[u]==(distances[v][u]==r-1));\n\
    \            }\n        }\n        for(int q=0;q<42;++q) {\n            int v=rng()%n;\
    \ set(v,int(rng()%600)-300);\n            int s=rng()%n;\n            long long\
    \ l=q%7==0?LLONG_MIN:int(rng()%(n+3))-3;\n            long long r=q%7==1?LLONG_MAX:int(rng()%(n+4))-2;\n\
    \            int sum=0,min=INT_MAX,expect_sum=0,expect_min=INT_MAX;\n        \
    \    tree.for_each_range(s,l,r,[&](int a,int b) {\n                min=std::min(min,seg.min(a,b));\n\
    \                for(int i=a;i<b;++i) sum+=flat[i];\n            });\n       \
    \     for(int u=0;u<n;++u) if(l<=distances[s][u] && distances[s][u]<r) {\n   \
    \             expect_sum+=values[u]; expect_min=std::min(expect_min,values[u]);\n\
    \            }\n            assert(sum==expect_sum && min==expect_min);\n    \
    \    }\n    }\n    for(bool star:{false,true}) {\n        const int n=100000;\n\
    \        Edges edges;\n        for(int v=1;v<n;++v) edges.emplace_back(star?0:v-1,v);\n\
    \        TreeContourIndex tree(n,edges);\n        int count=0;\n        tree.for_each_range(n-1,LLONG_MIN,LLONG_MAX,[&](int\
    \ a,int b){count+=b-a;});\n        assert(count==n);\n        count=0;\n     \
    \   tree.for_each_range(n-1,1,2,[&](int a,int b){count+=b-a;});\n        assert(count==1);\n\
    \    }\n    TreeContourIndex empty(0,{});\n    assert(empty.slots().empty());\n\
    \    bool rejected=false;\n    try { const Edges e{{0,1},{0,1}}; TreeContourIndex\
    \ inval(3,e); }\n    catch(const std::invalid_argument&) {rejected=true;}\n  \
    \  assert(rejected);\n}\n"
  dependsOn:
  - daily/tree/TreeContourIndex.hpp
  isVerificationFile: false
  path: tests/tree_contour_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/tree_contour_index.cpp
layout: document
redirect_from:
- /library/tests/tree_contour_index.cpp
- /library/tests/tree_contour_index.cpp.html
title: tests/tree_contour_index.cpp
---
