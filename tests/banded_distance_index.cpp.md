---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/graph/BandedDistanceIndex.hpp
    title: "\u5E2F\u5E45\u306E\u5C0F\u3055\u3044\u6709\u5411\u30B0\u30E9\u30D5\u306E\
      \u591A\u70B9\u9593\u6700\u77ED\u8DDD\u96E2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/BandedDistanceIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/BandedDistanceIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::fast {\n\n// Static exact distance oracle on a directed graph\
    \ whose supplied vertex order\n// puts arc endpoints at most B positions apart.\
    \ No bandwidth-order search.\nclass BandedDistanceIndex {\npublic:\n    struct\
    \ Arc { int from,to; std::int64_t weight; };\nprivate:\n    using Cost=std::uint64_t;\n\
    \    static constexpr Cost none=std::numeric_limits<Cost>::max();\n    static\
    \ constexpr Cost too_far=Cost{1}<<63; // reachable but not representable as int64\n\
    \    static Cost add(Cost a,Cost b) noexcept {\n        if(a==none || b==none)\
    \ return none;\n        if(a==too_far || b==too_far) return too_far;\n       \
    \ return std::min(a+b,too_far); // both operands <= INT64_MAX\n    }\n    struct\
    \ Node { int lo,hi,mid,pivots,left=-1,right=-1; std::size_t offset; };\n    struct\
    \ Hop { int v;Cost w; };\n    struct Graph {\n        std::vector<std::size_t>\
    \ first;\n        std::vector<Hop> to;\n        Graph(int n,std::span<const Arc>\
    \ arcs,bool reverse)\n            :first(static_cast<std::size_t>(n)+1),to(arcs.size())\
    \ {\n            for(auto a:arcs) ++first[static_cast<std::size_t>(reverse?a.to:a.from)+1];\n\
    \            for(int i=0;i<n;++i) first[static_cast<std::size_t>(i)+1]+=first[i];\n\
    \            auto next=first;\n            for(auto a:arcs) to[next[reverse?a.to:a.from]++]={reverse?a.from:a.to,static_cast<Cost>(a.weight)};\n\
    \        }\n    };\n    struct Heap {\n        std::vector<int> q,pos;\n     \
    \   Cost* dist=nullptr;\n        void reset(Cost* d,int n) {dist=d;q.clear();pos.assign(n,-1);}\n\
    \        // Every vertex has at most one live heap entry, even with parallel arcs.\n\
    \        void decrease(int v,Cost w) {\n            dist[v]=w;\n            int\
    \ old=pos[v];\n            std::size_t i=old<0?q.size():static_cast<std::size_t>(old);\n\
    \            if(old<0) q.push_back(v);\n            while(i) {\n             \
    \   std::size_t p=(i-1)/2;\n                if(dist[q[p]]<=w) break;\n       \
    \         pos[q[i]=q[p]]=static_cast<int>(i); i=p;\n            }\n          \
    \  pos[q[i]=v]=static_cast<int>(i);\n        }\n        int pop() {\n        \
    \    int u=q.front(),v=q.back();q.pop_back();pos[u]=-1;\n            if(q.empty())\
    \ return u;\n            std::size_t i=0;\n            // Test i < size/2 before\
    \ doubling (also safe on 32-bit targets).\n            while(i<q.size()/2) {\n\
    \                std::size_t j=2*i+1;\n                if(j+1<q.size() && dist[q[j+1]]<dist[q[j]])\
    \ ++j;\n                if(dist[v]<=dist[q[j]]) break;\n                pos[q[i]=q[j]]=static_cast<int>(i);i=j;\n\
    \            }\n            pos[q[i]=v]=static_cast<int>(i);return u;\n      \
    \  }\n    };\n    int n_,band_=0;\n    std::vector<Node> nodes_;\n    std::vector<Cost>\
    \ table_;\n    void vertex(int i) const {\n        if(i<0 || i>=n_) throw std::out_of_range(\"\
    band distance vertex\");\n    }\n    static void dijkstra(const Graph& g,int lo,int\
    \ hi,int s,Cost* dist,Heap& heap) {\n        std::fill_n(dist,hi-lo,none);\n \
    \       heap.reset(dist,hi-lo);heap.decrease(s-lo,0);\n        while(!heap.q.empty())\
    \ {\n            const int x=heap.pop(),u=lo+x;\n            const Cost d=dist[x];\n\
    \            for(std::size_t j=g.first[u];j<g.first[static_cast<std::size_t>(u)+1];++j)\
    \ {\n                const auto [v,w]=g.to[j];\n                if(v<lo || hi<=v)\
    \ continue;\n                const Cost sum=add(d,w);\n                if(sum<dist[v-lo])\
    \ heap.decrease(v-lo,sum);\n            }\n        }\n    }\npublic:\n    BandedDistanceIndex(int\
    \ n,std::span<const Arc> arcs,int max_bandwidth,\n                        std::size_t\
    \ max_table_bytes=std::numeric_limits<std::size_t>::max()):n_(n) {\n        if(n<0\
    \ || max_bandwidth<0) throw std::invalid_argument(\"negative size or bandwidth\"\
    );\n        for(auto [u,v,w]:arcs) {\n            vertex(u);vertex(v);\n     \
    \       if(w<0) throw std::invalid_argument(\"negative arc weight\");\n      \
    \      band_=std::max(band_,u<v?v-u:u-v);\n        }\n        if(band_>max_bandwidth)\
    \ throw std::invalid_argument(\"arc exceeds bandwidth limit\");\n        if(!band_)\
    \ return;\n        const auto limit=std::min(table_.max_size(),max_table_bytes/sizeof(Cost));\n\
    \        std::size_t cells=0;\n        auto plan=[&](auto&& self,int lo,int hi)->int\
    \ {\n            const int len=hi-lo,k=std::min(len,band_),mid=lo+(len-k)/2;\n\
    \            const auto twice_len=std::size_t{2}*static_cast<std::size_t>(len);\n\
    \            if(static_cast<std::size_t>(k)>(limit-cells)/twice_len)\n       \
    \         throw std::length_error(\"band distance table exceeds budget\");\n \
    \           int i=static_cast<int>(nodes_.size());\n            nodes_.push_back({lo,hi,mid,k,-1,-1,cells});\n\
    \            cells+=twice_len*static_cast<std::size_t>(k);\n            if(lo<mid)\
    \ { const int child=self(self,lo,mid); nodes_[i].left=child; }\n            if(mid+k<hi)\
    \ { const int child=self(self,mid+k,hi); nodes_[i].right=child; }\n          \
    \  return i;\n        };\n        plan(plan,0,n);table_.resize(cells);\n     \
    \   const Graph out(n,arcs,false),in(n,arcs,true);\n        Heap heap;\n     \
    \   for(const Node& v:nodes_) {\n            const int len=v.hi-v.lo;\n      \
    \      Cost* row=table_.data()+v.offset;\n            for(int p=0;p<v.pivots;++p)\
    \ {\n                dijkstra(in,v.lo,v.hi,v.mid+p,row,heap);\n              \
    \  dijkstra(out,v.lo,v.hi,v.mid+p,row+len,heap);\n                row+=std::size_t{2}*static_cast<std::size_t>(len);\n\
    \            }\n        }\n    }\n    int bandwidth() const noexcept { return\
    \ band_; }\n    std::size_t table_bytes() const noexcept { return table_.size()*sizeof(Cost);\
    \ }\n    // nullopt = unreachable; overflow_error = reachable but shortest distance\
    \ > INT64_MAX.\n    std::optional<std::int64_t> distance(int s,int t) const {\n\
    \        vertex(s);vertex(t);\n        if(s==t) return 0;\n        Cost best=none;\n\
    \        for(int i=nodes_.empty()?-1:0;i!=-1;) {\n            const auto& v=nodes_[i];\n\
    \            const auto len=static_cast<std::size_t>(v.hi-v.lo);\n           \
    \ const Cost* row=table_.data()+v.offset;\n            for(int p=0;p<v.pivots;++p,row+=2*len)\n\
    \                best=std::min(best,add(row[s-v.lo],row[len+static_cast<std::size_t>(t-v.lo)]));\n\
    \            if(!best) return 0;\n            if(s<v.mid && t<v.mid) i=v.left;\n\
    \            else if(s>=v.mid+v.pivots && t>=v.mid+v.pivots) i=v.right;\n    \
    \        else break;\n        }\n        if(best==none) return std::nullopt;\n\
    \        if(best==too_far) throw std::overflow_error(\"band shortest distance\
    \ exceeds INT64_MAX\");\n        return static_cast<std::int64_t>(best);\n   \
    \ }\n};\n\n} // namespace eez::fast\n#line 3 \"tests/banded_distance_index.cpp\"\
    \n#include <cassert>\n#line 7 \"tests/banded_distance_index.cpp\"\n#include <random>\n\
    #line 10 \"tests/banded_distance_index.cpp\"\n\n// An independent exact nonnegative\
    \ two-word sum for Floyd--Warshall.\n// Small oracle graphs ensure the high word\
    \ never exceeds the number of vertices.\nstruct Wide {\n    std::uint64_t hi=0,lo=0;\n\
    \    auto operator<=>(const Wide&) const=default;\n};\nstatic Wide plus(Wide a,Wide\
    \ b) {\n    auto l=a.lo+b.lo; return {a.hi+b.hi+(l<a.lo),l};\n}\nusing Optional=std::optional<Wide>;\n\
    using Index=eez::fast::BandedDistanceIndex;\nusing Arc=Index::Arc;\nconstexpr\
    \ auto imax=std::numeric_limits<std::int64_t>::max();\n\ntemplate<class Err,class\
    \ Fn> static void rejects(Fn f) {\n    bool ok=false;try { f(); }catch(const Err&){ok=true;}\
    \ assert(ok);\n}\nstatic void check(int n,const std::vector<Arc>& e,int cap) {\n\
    \    Index idx(n,e,cap);\n    int actual=0;\n    std::vector<std::vector<Optional>>\
    \ d(n,std::vector<Optional>(n));\n    for(int i=0;i<n;++i) d[i][i]=Wide{};\n \
    \   for(auto [u,v,w]:e) {\n        Wide cost{0,static_cast<std::uint64_t>(w)};\n\
    \        if(!d[u][v] || cost<*d[u][v]) d[u][v]=cost;\n        actual=std::max(actual,u<v?v-u:u-v);\n\
    \    }\n    assert(idx.bandwidth()==actual);\n    for(int k=0;k<n;++k) for(int\
    \ i=0;i<n;++i) for(int j=0;j<n;++j)\n        if(d[i][k] && d[k][j]) {\n      \
    \      Wide via=plus(*d[i][k],*d[k][j]);\n            if(!d[i][j] || via<*d[i][j])\
    \ d[i][j]=via;\n        }\n    for(int i=0;i<n;++i) for(int j=0;j<n;++j) {\n \
    \       if(!d[i][j]) assert(!idx.distance(i,j));\n        else if(d[i][j]->hi\
    \ || d[i][j]->lo>static_cast<std::uint64_t>(imax))\n            rejects<std::overflow_error>([&]{idx.distance(i,j);});\n\
    \        else assert(idx.distance(i,j)==static_cast<std::int64_t>(d[i][j]->lo));\n\
    \    }\n}\nint main() {\n    check(0,{},0); check(3,{{1,1,0},{2,2,imax}},0);\n\
    \    check(6,{{0,1,imax},{1,2,0},{2,3,imax},{3,4,imax},{4,5,1}},1);\n    // Ancestor\
    \ detour is cheaper than the path inside the left child.\n    check(9,{{0,2,17},{0,1,0},{1,3,0},{3,2,0},{2,0,9}},2);\n\
    \    // Overflowing route must not mask a shorter representable alternative.\n\
    \    check(5,{{0,1,imax},{1,2,imax},{0,2,imax},{2,3,1},{0,3,7},{3,4,0},{4,3,0}},4);\n\
    \    rejects<std::invalid_argument>([]{Index g(-1,{},0);});\n    rejects<std::invalid_argument>([]{Index\
    \ g(1,{},-1);});\n    rejects<std::out_of_range>([]{Index g(2,std::vector<Arc>{{0,3,0}},1);});\n\
    \    rejects<std::invalid_argument>([]{Index g(2,std::vector<Arc>{{0,1,-1}},1);});\n\
    \    rejects<std::invalid_argument>([]{Index g(4,std::vector<Arc>{{0,3,0}},2);});\n\
    \    const std::vector<Arc> edge{{0,1,0}};\n    Index one(2,edge,999);\n    assert(one.bandwidth()==1\
    \ && one.table_bytes()>0);\n    assert(Index(2,edge,1,one.table_bytes()).distance(0,1)==0);\n\
    \    rejects<std::length_error>([&]{Index g(2,edge,1,one.table_bytes()-1);});\n\
    \    rejects<std::out_of_range>([&]{one.distance(-1,0);});\n    rejects<std::out_of_range>([&]{one.distance(0,2);});\n\
    \    assert(Index(1200,{},1000,0).table_bytes()==0);\n    std::mt19937 gen(3421751);\n\
    \    for(int t=0;t<600;++t) {\n        int n=1+static_cast<int>(gen()%17),b=static_cast<int>(gen()%n);\n\
    \        std::vector<Arc> e;\n        for(int k=static_cast<int>(gen()%(4*n+1));k--;)\
    \ {\n            const int u=static_cast<int>(gen()%n);\n            const int\
    \ lo=std::max(0,u-b),hi=std::min(n-1,u+b);\n            const int v=lo+static_cast<int>(gen()%(hi-lo+1));\n\
    \            const auto w=gen()%9==0?imax-static_cast<int>(gen()%5):static_cast<int>(gen()%25);\n\
    \            e.push_back({u,v,w});\n            if(!(gen()%5)) e.push_back({u,v,0});\n\
    \        }\n        check(n,e,b);\n    }\n    std::vector<Arc> many;\n    for(int\
    \ w=100000;w>=0;--w) many.push_back({0,1,w});\n    check(3,many,1);\n    const\
    \ int n=30000;std::vector<Arc> path;\n    for(int i=1;i<n;++i) {path.push_back({i-1,i,1});path.push_back({i,i-1,2});}\n\
    \    const Index g(n,path,1);\n    for(int i=0;i<n;i+=13) {assert(g.distance(0,i)==i);assert(g.distance(i,0)==2*i);}\n\
    }\n"
  code: "#include \"../fast/graph/BandedDistanceIndex.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <random>\n#include <stdexcept>\n#include <vector>\n\n// An independent\
    \ exact nonnegative two-word sum for Floyd--Warshall.\n// Small oracle graphs\
    \ ensure the high word never exceeds the number of vertices.\nstruct Wide {\n\
    \    std::uint64_t hi=0,lo=0;\n    auto operator<=>(const Wide&) const=default;\n\
    };\nstatic Wide plus(Wide a,Wide b) {\n    auto l=a.lo+b.lo; return {a.hi+b.hi+(l<a.lo),l};\n\
    }\nusing Optional=std::optional<Wide>;\nusing Index=eez::fast::BandedDistanceIndex;\n\
    using Arc=Index::Arc;\nconstexpr auto imax=std::numeric_limits<std::int64_t>::max();\n\
    \ntemplate<class Err,class Fn> static void rejects(Fn f) {\n    bool ok=false;try\
    \ { f(); }catch(const Err&){ok=true;} assert(ok);\n}\nstatic void check(int n,const\
    \ std::vector<Arc>& e,int cap) {\n    Index idx(n,e,cap);\n    int actual=0;\n\
    \    std::vector<std::vector<Optional>> d(n,std::vector<Optional>(n));\n    for(int\
    \ i=0;i<n;++i) d[i][i]=Wide{};\n    for(auto [u,v,w]:e) {\n        Wide cost{0,static_cast<std::uint64_t>(w)};\n\
    \        if(!d[u][v] || cost<*d[u][v]) d[u][v]=cost;\n        actual=std::max(actual,u<v?v-u:u-v);\n\
    \    }\n    assert(idx.bandwidth()==actual);\n    for(int k=0;k<n;++k) for(int\
    \ i=0;i<n;++i) for(int j=0;j<n;++j)\n        if(d[i][k] && d[k][j]) {\n      \
    \      Wide via=plus(*d[i][k],*d[k][j]);\n            if(!d[i][j] || via<*d[i][j])\
    \ d[i][j]=via;\n        }\n    for(int i=0;i<n;++i) for(int j=0;j<n;++j) {\n \
    \       if(!d[i][j]) assert(!idx.distance(i,j));\n        else if(d[i][j]->hi\
    \ || d[i][j]->lo>static_cast<std::uint64_t>(imax))\n            rejects<std::overflow_error>([&]{idx.distance(i,j);});\n\
    \        else assert(idx.distance(i,j)==static_cast<std::int64_t>(d[i][j]->lo));\n\
    \    }\n}\nint main() {\n    check(0,{},0); check(3,{{1,1,0},{2,2,imax}},0);\n\
    \    check(6,{{0,1,imax},{1,2,0},{2,3,imax},{3,4,imax},{4,5,1}},1);\n    // Ancestor\
    \ detour is cheaper than the path inside the left child.\n    check(9,{{0,2,17},{0,1,0},{1,3,0},{3,2,0},{2,0,9}},2);\n\
    \    // Overflowing route must not mask a shorter representable alternative.\n\
    \    check(5,{{0,1,imax},{1,2,imax},{0,2,imax},{2,3,1},{0,3,7},{3,4,0},{4,3,0}},4);\n\
    \    rejects<std::invalid_argument>([]{Index g(-1,{},0);});\n    rejects<std::invalid_argument>([]{Index\
    \ g(1,{},-1);});\n    rejects<std::out_of_range>([]{Index g(2,std::vector<Arc>{{0,3,0}},1);});\n\
    \    rejects<std::invalid_argument>([]{Index g(2,std::vector<Arc>{{0,1,-1}},1);});\n\
    \    rejects<std::invalid_argument>([]{Index g(4,std::vector<Arc>{{0,3,0}},2);});\n\
    \    const std::vector<Arc> edge{{0,1,0}};\n    Index one(2,edge,999);\n    assert(one.bandwidth()==1\
    \ && one.table_bytes()>0);\n    assert(Index(2,edge,1,one.table_bytes()).distance(0,1)==0);\n\
    \    rejects<std::length_error>([&]{Index g(2,edge,1,one.table_bytes()-1);});\n\
    \    rejects<std::out_of_range>([&]{one.distance(-1,0);});\n    rejects<std::out_of_range>([&]{one.distance(0,2);});\n\
    \    assert(Index(1200,{},1000,0).table_bytes()==0);\n    std::mt19937 gen(3421751);\n\
    \    for(int t=0;t<600;++t) {\n        int n=1+static_cast<int>(gen()%17),b=static_cast<int>(gen()%n);\n\
    \        std::vector<Arc> e;\n        for(int k=static_cast<int>(gen()%(4*n+1));k--;)\
    \ {\n            const int u=static_cast<int>(gen()%n);\n            const int\
    \ lo=std::max(0,u-b),hi=std::min(n-1,u+b);\n            const int v=lo+static_cast<int>(gen()%(hi-lo+1));\n\
    \            const auto w=gen()%9==0?imax-static_cast<int>(gen()%5):static_cast<int>(gen()%25);\n\
    \            e.push_back({u,v,w});\n            if(!(gen()%5)) e.push_back({u,v,0});\n\
    \        }\n        check(n,e,b);\n    }\n    std::vector<Arc> many;\n    for(int\
    \ w=100000;w>=0;--w) many.push_back({0,1,w});\n    check(3,many,1);\n    const\
    \ int n=30000;std::vector<Arc> path;\n    for(int i=1;i<n;++i) {path.push_back({i-1,i,1});path.push_back({i,i-1,2});}\n\
    \    const Index g(n,path,1);\n    for(int i=0;i<n;i+=13) {assert(g.distance(0,i)==i);assert(g.distance(i,0)==2*i);}\n\
    }\n"
  dependsOn:
  - fast/graph/BandedDistanceIndex.hpp
  isVerificationFile: false
  path: tests/banded_distance_index.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:26:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/banded_distance_index.cpp
layout: document
redirect_from:
- /library/tests/banded_distance_index.cpp
- /library/tests/banded_distance_index.cpp.html
title: tests/banded_distance_index.cpp
---
