---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/graph/GallaiEdmonds.hpp
    title: "\u4E00\u822C\u30B0\u30E9\u30D5\u306E\u6700\u5927\u30DE\u30C3\u30C1\u30F3\
      \u30B0\u30FB1\u9802\u70B9\u8FFD\u52A0/\u524A\u9664\u30FBGallai\u2013Edmonds\
      \ \u5206\u89E3"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/GallaiEdmonds.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/GallaiEdmonds.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <numeric>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Maximum-cardinality\
    \ matching, tight Tutte barrier and sensitivity to a\n// single missing or additional\
    \ vertex. Edges retain their input IDs.\nclass GallaiEdmonds {\npublic:\n    enum\
    \ class Region { D, A, C };\nprivate:\n    using List = std::vector<int>;\n  \
    \  using Edge = std::pair<int,int>;\n    struct Matching {\n        List mate,\
    \ id;\n        explicit Matching(int n) : mate(n, -1), id(n, -1) {}\n        void\
    \ pair(int a, int b, int e) {\n            mate[a] = b;\n            mate[b] =\
    \ a;\n            id[a] = id[b] = e;\n        }\n        List edges(int omit =\
    \ -1) const {\n            List ans;\n            for (int i = 0; i < int(mate.size());\
    \ ++i)\n                if (i < mate[i] && i != omit && mate[i] != omit)\n   \
    \                 ans.push_back(id[i]);\n            return ans;\n        }\n\
    \    };\n\n    int n_, size_ = 0, odd_ = 0;\n    Matching m_;\n    List pred_,\
    \ via_, part_;\n    std::vector<Region> kind_;\n\n    void check(int x) const\
    \ {\n        if (x < 0 || x >= n_) throw std::out_of_range(\"GallaiEdmonds: vertex\"\
    );\n    }\n\n    // Flip an even alternating path. Blossom contractions redirect\
    \ predecessor\n    // pointers so that starting at any outer vertex works without\
    \ expansion.\n    void uncover(Matching& m, int x) const {\n        int y = m.mate[x];\n\
    \        while (y >= 0) {\n            int v = pred_[y], next = m.mate[v];\n \
    \           m.pair(y, v, via_[y]);\n            y = next;\n        }\n       \
    \ m.mate[x] = m.id[x] = -1;\n    }\n\n    bool search(const std::vector<std::vector<Edge>>&\
    \ adj) {\n        List base(n_), root(n_, -1), queue;\n        std::iota(base.begin(),\
    \ base.end(), 0);\n        pred_.assign(n_, -1);\n        via_.assign(n_, -1);\n\
    \        auto outer = [&](int x, int r) {\n            root[x] = r;\n        \
    \    queue.push_back(x);\n        };\n        for (int i = 0; i < n_; ++i) if\
    \ (m_.mate[i] < 0) outer(i, i);\n\n        List marked(n_, -1);\n        int epoch\
    \ = 0;\n        auto meet = [&](int x, int y) {\n            ++epoch;\n      \
    \      for (int a = base[x];; a = base[pred_[m_.mate[a]]]) {\n               \
    \ marked[a] = epoch;\n                if (m_.mate[a] < 0) break;\n           \
    \ }\n            int b = base[y];\n            while (marked[b] != epoch) b =\
    \ base[pred_[m_.mate[b]]];\n            return b;\n        };\n        // Move\
    \ toward common base b. For a former inner vertex its even\n        // route uses\
    \ the edge x-child in the opposite arm of the cycle.\n        auto arm = [&](int\
    \ x, int child, int edge, int b) {\n            while (base[x] != b) {\n     \
    \           int y = m_.mate[x];\n                marked[base[x]] = marked[base[y]]\
    \ = epoch;\n                pred_[x] = child;\n                via_[x] = edge;\n\
    \                child = y;\n                edge = via_[y];\n               \
    \ x = pred_[y];\n            }\n        };\n\n        for (int h = 0; h < int(queue.size());\
    \ ++h) {\n            int x = queue[h];\n            for (auto [y,e] : adj[x])\
    \ {\n                if (base[x] == base[y] || m_.mate[x] == y) continue;\n  \
    \              if (root[y] < 0) {\n                    if (pred_[y] >= 0) continue;\
    \ // already inner\n                    pred_[y] = x;\n                    via_[y]\
    \ = e;\n                    outer(m_.mate[y], root[x]);\n                } else\
    \ if (root[x] != root[y]) {\n                    uncover(m_, x);\n           \
    \         uncover(m_, y);\n                    m_.pair(x, y, e);\n           \
    \         return true;\n                } else {\n                    int b =\
    \ meet(x,y);\n                    ++epoch;\n                    arm(x, y, e, b);\n\
    \                    arm(y, x, e, b);\n                    for (int i = 0; i <\
    \ n_; ++i) if (marked[base[i]] == epoch) {\n                        base[i] =\
    \ b;\n                        if (root[i] < 0) outer(i, root[x]);\n          \
    \          }\n                }\n            }\n        }\n\n        // Every\
    \ outer block is odd, and none touch an outer block or an\n        // unreached\
    \ vertex. The inner vertices form a tight barrier.\n        List index(n_, -1);\n\
    \        part_.assign(n_, -1);\n        kind_.assign(n_, Region::C);\n       \
    \ for (int x = 0; x < n_; ++x) {\n            if (root[x] >= 0) {\n          \
    \      kind_[x] = Region::D;\n                int& a = index[base[x]];\n     \
    \           if (a < 0) a = odd_++;\n                part_[x] = a;\n          \
    \  } else if (pred_[x] >= 0) kind_[x] = Region::A;\n        }\n        return\
    \ false;\n    }\n\npublic:\n    GallaiEdmonds(int n, const std::vector<Edge>&\
    \ edges) : n_(n), m_(std::max(0,n)) {\n        if (n < 0) throw std::invalid_argument(\"\
    GallaiEdmonds: vertex count\");\n        if (edges.size() > INT_MAX) throw std::length_error(\"\
    GallaiEdmonds: edges\");\n        std::vector<std::vector<Edge>> adj(n);\n   \
    \     for (int e = 0; e < int(edges.size()); ++e) {\n            auto [u,v] =\
    \ edges[e];\n            check(u);\n            check(v);\n            if (u ==\
    \ v) continue;\n            adj[u].emplace_back(v,e);\n            adj[v].emplace_back(u,e);\n\
    \            if (m_.mate[u] < 0 && m_.mate[v] < 0) {\n                m_.pair(u,v,e);\n\
    \                ++size_;\n            }\n        }\n        while (search(adj))\
    \ ++size_;\n    }\n\n    int size() const { return size_; }\n    List matching()\
    \ const { return m_.edges(); }\n    Region region(int v) const { check(v); return\
    \ kind_[v]; }\n    int odd_parts() const { return odd_; }\n    int odd_part(int\
    \ v) const { check(v); return part_[v]; }\n    List barrier() const {\n      \
    \  List out;\n        for (int v = 0; v < n_; ++v) if (kind_[v] == Region::A)\
    \ out.push_back(v);\n        return out;\n    }\n    int without(int v) const\
    \ { return size_ - (region(v) != Region::D); }\n    List matching_without(int\
    \ v) const {\n        if (region(v) != Region::D) return m_.edges(v);\n      \
    \  Matching copy = m_;\n        uncover(copy, v);\n        return copy.edges();\n\
    \    }\n    // Add one new vertex, with the given neighbors among original vertices.\n\
    \    int with_new_vertex(const List& neighbors) const {\n        bool can = false;\n\
    \        for (int v : neighbors) if (region(v) == Region::D) can = true;\n   \
    \     return size_ + can;\n    }\n};\n} // namespace eez::fast\n#line 2 \"tests/gallai_edmonds.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <random>\nusing G=eez::fast::GallaiEdmonds;\n\
    using E=std::pair<int,int>;\nint simple(int n, const std::vector<E>& edges,int\
    \ skip=-1){\n std::vector<std::vector<int>> adj(n);\n for(auto [u,v]:edges)if(u!=v&&u!=skip&&v!=skip){adj[u].push_back(v);adj[v].push_back(u);}\n\
    \ std::vector<int> mate(n,-1),par(n),base(n),q;\n std::vector<bool> visit(n),marked(n),seen(n);\n\
    \ auto ancestor=[&](int x,int y){\n  std::fill(seen.begin(),seen.end(),false);\n\
    \  for(;;){x=base[x];seen[x]=true;if(mate[x]<0)break;x=par[mate[x]];}\n  for(;;){y=base[y];if(seen[y])return\
    \ y;y=par[mate[y]];}\n };\n auto mark=[&](int x,int b,int child){\n  while(base[x]!=b){marked[base[x]]=marked[base[mate[x]]]=true;par[x]=child;child=mate[x];x=par[mate[x]];}\n\
    \ };\n int ans=0;\n for(int r=0;r<n;++r)if(r!=skip&&mate[r]<0){\n  std::fill(par.begin(),par.end(),-1);\n\
    \  std::iota(base.begin(),base.end(),0);\n  std::fill(visit.begin(),visit.end(),false);\n\
    \  visit[r]=true;q.assign(1,r);\n  int end=-1;\n  for(std::size_t i=0;i<q.size()&&end<0;++i){\n\
    \   int x=q[i];\n   for(int y:adj[x]){\n    if(base[x]==base[y]||mate[x]==y)continue;\n\
    \    if(y==r||(mate[y]>=0&&par[mate[y]]>=0)){\n     int a=ancestor(x,y);std::fill(marked.begin(),marked.end(),false);\n\
    \     mark(x,a,y);mark(y,a,x);\n     for(int u=0;u<n;++u)if(marked[base[u]]){base[u]=a;if(!visit[u]){visit[u]=true;q.push_back(u);}}\n\
    \    }else if(par[y]<0){\n     par[y]=x;\n     if(mate[y]<0){end=y;break;}\n \
    \    int z=mate[y];visit[z]=true;q.push_back(z);\n    }\n   }\n  }\n  if(end<0)continue;\n\
    \  ++ans;\n  while(end>=0){\n   int a=par[end],b=mate[a];\n   mate[end]=a;mate[a]=end;end=b;\n\
    \  }\n }\n return ans;\n}\nstd::vector<int> small(int n,const std::vector<E>&\
    \ edges){\n std::vector<unsigned> adj(n);\n for(auto [u,v]:edges)if(u!=v){adj[u]|=1U<<v;adj[v]|=1U<<u;}\n\
    \ std::vector<int> a(1<<n);\n for(unsigned mask=1;mask<a.size();++mask){\n  unsigned\
    \ bit=std::countr_zero(mask),rem=mask^(1U<<bit);a[mask]=a[rem];\n  for(unsigned\
    \ x=adj[bit]&rem;x;x&=x-1)a[mask]=std::max(a[mask],1+a[rem^(x&-x)]);\n }\n return\
    \ a;\n}\nvoid witness(const std::vector<int>& ids,const std::vector<E>& e,int\
    \ n,int omit,int size){\n assert((int)ids.size()==size);\n std::vector<bool> used(n);\n\
    \ for(int id:ids){\n  assert(0<=id&&id<int(e.size()));auto [u,v]=e[id];\n  assert(u!=v&&u!=omit&&v!=omit&&!used[u]&&!used[v]);\n\
    \  used[u]=used[v]=true;\n }\n}\n\nint main(){\n    std::mt19937 gen(6551);\n\
    \    for(int r=0;r<1700;++r){\n        int n=1+gen()%13;\n        std::vector<E>\
    \ e;for(int m=gen()%75;m--; )e.emplace_back(gen()%n,gen()%n);\n        auto dp=small(n,e);\n\
    \        G a(n,e);\n        assert(a.size()==dp.back());\n        witness(a.matching(),e,n,-1,dp.back());\n\
    \        std::vector<G::Region> regions(n,G::Region::C);\n        for(int i=0;i<n;++i){\n\
    \            int want=dp[(dp.size()-1)^(1U<<i)];\n            assert(a.without(i)==want);\n\
    \            witness(a.matching_without(i),e,n,i,want);\n            if(want==a.size())regions[i]=G::Region::D;\n\
    \        }\n        for(auto [x,y]:e){\n            if(regions[x]==G::Region::D&&regions[y]!=G::Region::D)regions[y]=G::Region::A;\n\
    \            if(regions[y]==G::Region::D&&regions[x]!=G::Region::D)regions[x]=G::Region::A;\n\
    \        }\n        std::vector<int> barrier;\n        for(int i=0;i<n;++i){\n\
    \            assert(a.region(i)==regions[i]);\n            if(regions[i]==G::Region::A)barrier.push_back(i);\n\
    \            if(regions[i]!=G::Region::D)assert(a.odd_part(i)==-1);\n        }\n\
    \        assert(a.barrier()==barrier);\n        assert(n-2*a.size()==a.odd_parts()-int(barrier.size()));\n\
    \        for(int t=0;t<3;++t){\n            std::vector<int> adj;\n          \
    \  auto q=e;\n            for(int z=gen()%8;z--;){int i=gen()%n;adj.push_back(i);q.emplace_back(i,n);}\n\
    \            assert(a.with_new_vertex(adj)==small(n+1,q).back());\n        }\n\
    \    }\n    for(int t=0;t<80;++t){\n        std::vector<E>e;for(int i=0;i<150;++i)e.emplace_back(gen()%40,gen()%40);\n\
    \        G a(40,e);assert(a.size()==simple(40,e));\n        for(int i=0;i<40;++i)assert(a.without(i)==simple(40,e,i));\n\
    \    }\n    constexpr int n=155555;\n    std::vector<E> cycle;\n    for(int i=0;i<n;++i)cycle.emplace_back(i,(i+1)%n);\n\
    \    G a(n,cycle);\n    assert(a.odd_parts()==1&&a.barrier().empty());\n    witness(a.matching_without(n/3),cycle,n,n/3,n/2);\n\
    \    G empty(0,{});assert(empty.size()==0&&empty.matching().empty()&&empty.odd_parts()==0);\n\
    \    bool caught=false;\n    try{a.with_new_vertex({0,-1});}catch(const std::out_of_range&){caught=true;}\n\
    \    assert(caught);caught=false;\n    try{G bad(0,{ {0,0} });}catch(const std::out_of_range&){caught=true;}\n\
    \    assert(caught);\n}\n"
  code: "#include \"../fast/graph/GallaiEdmonds.hpp\"\n#include <bit>\n#include <cassert>\n\
    #include <random>\nusing G=eez::fast::GallaiEdmonds;\nusing E=std::pair<int,int>;\n\
    int simple(int n, const std::vector<E>& edges,int skip=-1){\n std::vector<std::vector<int>>\
    \ adj(n);\n for(auto [u,v]:edges)if(u!=v&&u!=skip&&v!=skip){adj[u].push_back(v);adj[v].push_back(u);}\n\
    \ std::vector<int> mate(n,-1),par(n),base(n),q;\n std::vector<bool> visit(n),marked(n),seen(n);\n\
    \ auto ancestor=[&](int x,int y){\n  std::fill(seen.begin(),seen.end(),false);\n\
    \  for(;;){x=base[x];seen[x]=true;if(mate[x]<0)break;x=par[mate[x]];}\n  for(;;){y=base[y];if(seen[y])return\
    \ y;y=par[mate[y]];}\n };\n auto mark=[&](int x,int b,int child){\n  while(base[x]!=b){marked[base[x]]=marked[base[mate[x]]]=true;par[x]=child;child=mate[x];x=par[mate[x]];}\n\
    \ };\n int ans=0;\n for(int r=0;r<n;++r)if(r!=skip&&mate[r]<0){\n  std::fill(par.begin(),par.end(),-1);\n\
    \  std::iota(base.begin(),base.end(),0);\n  std::fill(visit.begin(),visit.end(),false);\n\
    \  visit[r]=true;q.assign(1,r);\n  int end=-1;\n  for(std::size_t i=0;i<q.size()&&end<0;++i){\n\
    \   int x=q[i];\n   for(int y:adj[x]){\n    if(base[x]==base[y]||mate[x]==y)continue;\n\
    \    if(y==r||(mate[y]>=0&&par[mate[y]]>=0)){\n     int a=ancestor(x,y);std::fill(marked.begin(),marked.end(),false);\n\
    \     mark(x,a,y);mark(y,a,x);\n     for(int u=0;u<n;++u)if(marked[base[u]]){base[u]=a;if(!visit[u]){visit[u]=true;q.push_back(u);}}\n\
    \    }else if(par[y]<0){\n     par[y]=x;\n     if(mate[y]<0){end=y;break;}\n \
    \    int z=mate[y];visit[z]=true;q.push_back(z);\n    }\n   }\n  }\n  if(end<0)continue;\n\
    \  ++ans;\n  while(end>=0){\n   int a=par[end],b=mate[a];\n   mate[end]=a;mate[a]=end;end=b;\n\
    \  }\n }\n return ans;\n}\nstd::vector<int> small(int n,const std::vector<E>&\
    \ edges){\n std::vector<unsigned> adj(n);\n for(auto [u,v]:edges)if(u!=v){adj[u]|=1U<<v;adj[v]|=1U<<u;}\n\
    \ std::vector<int> a(1<<n);\n for(unsigned mask=1;mask<a.size();++mask){\n  unsigned\
    \ bit=std::countr_zero(mask),rem=mask^(1U<<bit);a[mask]=a[rem];\n  for(unsigned\
    \ x=adj[bit]&rem;x;x&=x-1)a[mask]=std::max(a[mask],1+a[rem^(x&-x)]);\n }\n return\
    \ a;\n}\nvoid witness(const std::vector<int>& ids,const std::vector<E>& e,int\
    \ n,int omit,int size){\n assert((int)ids.size()==size);\n std::vector<bool> used(n);\n\
    \ for(int id:ids){\n  assert(0<=id&&id<int(e.size()));auto [u,v]=e[id];\n  assert(u!=v&&u!=omit&&v!=omit&&!used[u]&&!used[v]);\n\
    \  used[u]=used[v]=true;\n }\n}\n\nint main(){\n    std::mt19937 gen(6551);\n\
    \    for(int r=0;r<1700;++r){\n        int n=1+gen()%13;\n        std::vector<E>\
    \ e;for(int m=gen()%75;m--; )e.emplace_back(gen()%n,gen()%n);\n        auto dp=small(n,e);\n\
    \        G a(n,e);\n        assert(a.size()==dp.back());\n        witness(a.matching(),e,n,-1,dp.back());\n\
    \        std::vector<G::Region> regions(n,G::Region::C);\n        for(int i=0;i<n;++i){\n\
    \            int want=dp[(dp.size()-1)^(1U<<i)];\n            assert(a.without(i)==want);\n\
    \            witness(a.matching_without(i),e,n,i,want);\n            if(want==a.size())regions[i]=G::Region::D;\n\
    \        }\n        for(auto [x,y]:e){\n            if(regions[x]==G::Region::D&&regions[y]!=G::Region::D)regions[y]=G::Region::A;\n\
    \            if(regions[y]==G::Region::D&&regions[x]!=G::Region::D)regions[x]=G::Region::A;\n\
    \        }\n        std::vector<int> barrier;\n        for(int i=0;i<n;++i){\n\
    \            assert(a.region(i)==regions[i]);\n            if(regions[i]==G::Region::A)barrier.push_back(i);\n\
    \            if(regions[i]!=G::Region::D)assert(a.odd_part(i)==-1);\n        }\n\
    \        assert(a.barrier()==barrier);\n        assert(n-2*a.size()==a.odd_parts()-int(barrier.size()));\n\
    \        for(int t=0;t<3;++t){\n            std::vector<int> adj;\n          \
    \  auto q=e;\n            for(int z=gen()%8;z--;){int i=gen()%n;adj.push_back(i);q.emplace_back(i,n);}\n\
    \            assert(a.with_new_vertex(adj)==small(n+1,q).back());\n        }\n\
    \    }\n    for(int t=0;t<80;++t){\n        std::vector<E>e;for(int i=0;i<150;++i)e.emplace_back(gen()%40,gen()%40);\n\
    \        G a(40,e);assert(a.size()==simple(40,e));\n        for(int i=0;i<40;++i)assert(a.without(i)==simple(40,e,i));\n\
    \    }\n    constexpr int n=155555;\n    std::vector<E> cycle;\n    for(int i=0;i<n;++i)cycle.emplace_back(i,(i+1)%n);\n\
    \    G a(n,cycle);\n    assert(a.odd_parts()==1&&a.barrier().empty());\n    witness(a.matching_without(n/3),cycle,n,n/3,n/2);\n\
    \    G empty(0,{});assert(empty.size()==0&&empty.matching().empty()&&empty.odd_parts()==0);\n\
    \    bool caught=false;\n    try{a.with_new_vertex({0,-1});}catch(const std::out_of_range&){caught=true;}\n\
    \    assert(caught);caught=false;\n    try{G bad(0,{ {0,0} });}catch(const std::out_of_range&){caught=true;}\n\
    \    assert(caught);\n}\n"
  dependsOn:
  - fast/graph/GallaiEdmonds.hpp
  isVerificationFile: false
  path: tests/gallai_edmonds.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/gallai_edmonds.cpp
layout: document
redirect_from:
- /library/tests/gallai_edmonds.cpp
- /library/tests/gallai_edmonds.cpp.html
title: tests/gallai_edmonds.cpp
---
