---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/PersistentFoldDeque.hpp
    title: "\u9806\u5E8F\u4ED8\u304D\u96C6\u7D04\u304C\u3067\u304D\u308B\u5B8C\u5168\
      \u6C38\u7D9A deque (PersistentFoldDeque)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/PersistentFoldDeque.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentFoldDeque.hpp.html\n\
    \n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Fully persistent deque over\
    \ a (possibly noncommutative) monoid.\n// Version 0 is empty. Every update appends\
    \ a new version.\ntemplate<class T,class Op>\nclass PersistentFoldDeque {\n  \
    \  struct Node {\n        int parent,jump,depth;\n        T value,up,down; //\
    \ both jump aggregates exclude the jump endpoint\n    };\n    struct Version {\
    \ int first,last,size; };\n    T id;\n    [[no_unique_address]] Op op;\n    std::vector<Node>\
    \ nodes;\n    std::vector<Version> versions;\n    static constexpr int max_size=std::numeric_limits<int>::max()/2;\n\
    \n    int new_node(int p,const T& x) {\n        if (nodes.size()>=std::size_t(max_size))\
    \ throw std::length_error(\"deque nodes\");\n        const int v=int(nodes.size()),q=nodes[p].jump,r=nodes[q].jump;\n\
    \        const int depth=nodes[p].depth+1;\n        if (nodes[p].depth-nodes[q].depth==nodes[q].depth-nodes[r].depth)\
    \ {\n            T up=op(op(x,nodes[p].up),nodes[q].up);\n            T down=op(op(nodes[q].down,nodes[p].down),x);\n\
    \            nodes.push_back({p,r,depth,x,std::move(up),std::move(down)});\n \
    \       } else {\n            nodes.push_back({p,p,depth,x,x,x});\n        }\n\
    \        return v;\n    }\n    int save(Version v) {\n        if (versions.size()>=std::size_t(max_size))\
    \ throw std::length_error(\"deque versions\");\n        const int i=int(versions.size());\n\
    \        versions.push_back(v);\n        return i;\n    }\n    int climb(int v,int\
    \ target_depth) const {\n        while (nodes[v].depth!=target_depth) {\n    \
    \        int j=nodes[v].jump;\n            v=nodes[j].depth>=target_depth ? j\
    \ : nodes[v].parent;\n        }\n        return v;\n    }\n    int lca(int a,int\
    \ b) const {\n        if (nodes[a].depth>nodes[b].depth) a=climb(a,nodes[b].depth);\n\
    \        else if (nodes[b].depth>nodes[a].depth) b=climb(b,nodes[a].depth);\n\
    \        while (a!=b) {\n            int ja=nodes[a].jump,jb=nodes[b].jump;\n\
    \            if (ja!=jb) { a=ja; b=jb; }\n            else { a=nodes[a].parent;\
    \ b=nodes[b].parent; }\n        }\n        return a;\n    }\n    int node_at(Version\
    \ v,int i) const {\n        if (i<0 || i>=v.size) throw std::out_of_range(\"deque\
    \ index\");\n        int w=lca(v.first,v.last);\n        const int left=nodes[v.first].depth-nodes[w].depth;\n\
    \        if (i<=left) return climb(v.first,nodes[v.first].depth-i);\n        return\
    \ climb(v.last,nodes[v.last].depth-(v.size-1-i));\n    }\n    // Walk from v toward\
    \ ancestor a. Exclude a from the aggregate.\n    T fold_to(int v,int a,bool reverse)\
    \ const {\n        T acc=id;\n        while (v!=a) {\n            const auto&\
    \ x=nodes[v];\n            if (nodes[x.jump].depth>=nodes[a].depth) {\n      \
    \          acc=reverse ? op(x.down,acc) : op(acc,x.up);\n                v=x.jump;\n\
    \            } else {\n                acc=reverse ? op(x.value,acc) : op(acc,x.value);\n\
    \                v=x.parent;\n            }\n        }\n        return acc;\n\
    \    }\n\npublic:\n    explicit PersistentFoldDeque(T identity,Op multiply,std::size_t\
    \ reserve_updates=0)\n        : id(std::move(identity)),op(std::move(multiply))\
    \ {\n        if (reserve_updates>=std::size_t(max_size)) throw std::length_error(\"\
    deque reserve\");\n        nodes.reserve(reserve_updates+1);\n        versions.reserve(reserve_updates+1);\n\
    \        nodes.push_back({0,0,0,id,id,id});\n        versions.push_back({0,0,0});\n\
    \    }\n    int size(int version) const { return versions.at(version).size; }\n\
    \    bool empty(int version) const { return size(version)==0; }\n\n    int push_front(int\
    \ version,const T& x) {\n        auto v=versions.at(version);\n        const int\
    \ a=new_node(v.first,x);\n        return save({a,v.size?v.last:a,v.size+1});\n\
    \    }\n    int push_back(int version,const T& x) {\n        auto v=versions.at(version);\n\
    \        const int b=new_node(v.last,x);\n        return save({v.size?v.first:b,b,v.size+1});\n\
    \    }\n    int pop_front(int version) {\n        auto v=versions.at(version);\n\
    \        if (!v.size) throw std::out_of_range(\"pop empty deque\");\n        return\
    \ v.size==1 ? save({0,0,0}) : save({node_at(v,1),v.last,v.size-1});\n    }\n \
    \   int pop_back(int version) {\n        auto v=versions.at(version);\n      \
    \  if (!v.size) throw std::out_of_range(\"pop empty deque\");\n        return\
    \ v.size==1 ? save({0,0,0}) : save({v.first,node_at(v,v.size-2),v.size-1});\n\
    \    }\n    int reverse(int version) {\n        auto v=versions.at(version);\n\
    \        return save({v.last,v.first,v.size});\n    }\n\n    T at(int version,int\
    \ i) const { return nodes[node_at(versions.at(version),i)].value; }\n    T front(int\
    \ version) const {\n        auto v=versions.at(version);\n        if (!v.size)\
    \ throw std::out_of_range(\"front empty deque\");\n        return nodes[v.first].value;\n\
    \    }\n    T back(int version) const {\n        auto v=versions.at(version);\n\
    \        if (!v.size) throw std::out_of_range(\"back empty deque\");\n       \
    \ return nodes[v.last].value;\n    }\n    T fold(int version) const {\n      \
    \  auto v=versions.at(version);\n        if (!v.size) return id;\n        int\
    \ w=lca(v.first,v.last);\n        return op(op(fold_to(v.first,w,false),nodes[w].value),fold_to(v.last,w,true));\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/persistent_fold_deque.cpp\"\
    \n\n#include <algorithm>\n#include <cstdint>\n#include <cassert>\n#include <deque>\n\
    #include <random>\n#include <string>\n\nusing eez::daily::PersistentFoldDeque;\n\
    int main() {\n    auto append=[](const std::string& x,const std::string& y){return\
    \ x+y;};\n    PersistentFoldDeque d(std::string{},append);\n    std::vector<std::deque<char>>\
    \ oracle(1);\n    std::mt19937 rng(77219);\n    for (int i=0;i<50000;++i) {\n\
    \        int version=i%3==0?i:int(rng()%oracle.size());\n        auto a=oracle[version];\n\
    \        char x=char('a'+rng()%26);\n        unsigned op=rng()%5;\n        if(a.empty())\
    \ op%=2;\n        int v=-1;\n        if(op==0) {a.push_front(x);v=d.push_front(version,std::string(1,x));}\n\
    \        if(op==1) {a.push_back(x);v=d.push_back(version,std::string(1,x));}\n\
    \        if(op==2) {a.pop_front();v=d.pop_front(version);}\n        if(op==3)\
    \ {a.pop_back();v=d.pop_back(version);}\n        if(op==4) {std::reverse(a.begin(),a.end());v=d.reverse(version);}\n\
    \        assert(v==int(oracle.size()));\n        oracle.push_back(a);\n      \
    \  for (int test:{v,version,int(rng()%oracle.size())}) {\n            const auto&\
    \ b=oracle[test];\n            assert(d.size(test)==int(b.size()) && d.empty(test)==b.empty());\n\
    \            assert(d.fold(test)==std::string(b.begin(),b.end()));\n         \
    \   for(int k=0;k<int(b.size());++k) assert(d.at(test,k)==std::string(1,b[k]));\n\
    \            if (!b.empty()) {\n                assert(d.front(test)==std::string(1,b.front()));\n\
    \                assert(d.back(test)==std::string(1,b.back()));\n            }\n\
    \        }\n    }\n    auto must_throw=[](auto f) {\n        bool rejected=false;\n\
    \        try { f(); } catch(const std::out_of_range&) {rejected=true;}\n     \
    \   assert(rejected);\n    };\n    must_throw([&]{d.front(0);});\n    must_throw([&]{d.back(0);});\n\
    \    must_throw([&]{d.pop_front(0);});\n    must_throw([&]{d.pop_back(0);});\n\
    \    must_throw([&]{d.size(-1);});\n    must_throw([&]{d.at(1,-1);});\n    must_throw([&]{d.at(1,1);});\n\
    \n    {\n        using F=std::pair<std::uint64_t,std::uint64_t>;\n        const\
    \ F identity{1,0};\n        // Unsigned affine maps compose modulo 2^64, in traversal\
    \ order.\n        auto compose=[](F x,F y) { return F{x.first*y.first,x.second*y.first+y.second};\
    \ };\n        PersistentFoldDeque affine(identity,compose,100000);\n        std::deque<F>\
    \ flat;\n        int v=0;\n        for (int j=0;j<100000;++j) {\n            F\
    \ x{rng()|1u,rng()};\n            if (j%2) { flat.push_back(x); v=affine.push_back(v,x);\
    \ }\n            else { flat.push_front(x); v=affine.push_front(v,x); }\n    \
    \        if (j%12001==0) {\n                const int flipped=affine.reverse(v);\n\
    \                F a=identity,b=identity;\n                for (auto e:flat) {\
    \ a=compose(a,e); b=compose(e,b); }\n                assert(affine.fold(v)==a\
    \ && affine.fold(flipped)==b);\n            }\n        }\n    }\n\n    // Long\
    \ chains and opposed branches at an internal LCA.\n    auto sum=[](long long a,long\
    \ long b){return a+b;};\n    PersistentFoldDeque deep(0LL,sum,800010);\n    int\
    \ v=0,n=500000;\n    for(int i=0;i<n;++i) v=deep.push_back(v,i);\n    auto r=deep.reverse(v);\n\
    \    for(int i=0;i<120000;++i) {\n        int j=rng()%n;\n        assert(deep.at(v,j)==j\
    \ && deep.at(r,j)==n-1-j);\n    }\n    assert(deep.fold(v)==1LL*n*(n-1)/2 && deep.fold(v)==deep.fold(r));\n\
    \    int z=deep.pop_front(deep.pop_back(v)),m=85000;\n    for(int j=1;j<=m;++j)\
    \ {\n        z=deep.push_back(z,n+j);\n        z=deep.push_front(z,-j);\n    }\n\
    \    assert(deep.front(z)==-m && deep.back(z)==n+m);\n    assert(deep.at(z,m)==1\
    \ && deep.at(z,m+n-3)==n-2);\n    assert(deep.fold(z)==1LL*n*(n-1)/2-(n-1)+1LL*m*n);\n\
    \    assert(deep.at(v,n-1)==n-1 && deep.at(r,n-1)==0);\n}\n"
  code: "#include \"../daily/data-structure/PersistentFoldDeque.hpp\"\n\n#include\
    \ <algorithm>\n#include <cstdint>\n#include <cassert>\n#include <deque>\n#include\
    \ <random>\n#include <string>\n\nusing eez::daily::PersistentFoldDeque;\nint main()\
    \ {\n    auto append=[](const std::string& x,const std::string& y){return x+y;};\n\
    \    PersistentFoldDeque d(std::string{},append);\n    std::vector<std::deque<char>>\
    \ oracle(1);\n    std::mt19937 rng(77219);\n    for (int i=0;i<50000;++i) {\n\
    \        int version=i%3==0?i:int(rng()%oracle.size());\n        auto a=oracle[version];\n\
    \        char x=char('a'+rng()%26);\n        unsigned op=rng()%5;\n        if(a.empty())\
    \ op%=2;\n        int v=-1;\n        if(op==0) {a.push_front(x);v=d.push_front(version,std::string(1,x));}\n\
    \        if(op==1) {a.push_back(x);v=d.push_back(version,std::string(1,x));}\n\
    \        if(op==2) {a.pop_front();v=d.pop_front(version);}\n        if(op==3)\
    \ {a.pop_back();v=d.pop_back(version);}\n        if(op==4) {std::reverse(a.begin(),a.end());v=d.reverse(version);}\n\
    \        assert(v==int(oracle.size()));\n        oracle.push_back(a);\n      \
    \  for (int test:{v,version,int(rng()%oracle.size())}) {\n            const auto&\
    \ b=oracle[test];\n            assert(d.size(test)==int(b.size()) && d.empty(test)==b.empty());\n\
    \            assert(d.fold(test)==std::string(b.begin(),b.end()));\n         \
    \   for(int k=0;k<int(b.size());++k) assert(d.at(test,k)==std::string(1,b[k]));\n\
    \            if (!b.empty()) {\n                assert(d.front(test)==std::string(1,b.front()));\n\
    \                assert(d.back(test)==std::string(1,b.back()));\n            }\n\
    \        }\n    }\n    auto must_throw=[](auto f) {\n        bool rejected=false;\n\
    \        try { f(); } catch(const std::out_of_range&) {rejected=true;}\n     \
    \   assert(rejected);\n    };\n    must_throw([&]{d.front(0);});\n    must_throw([&]{d.back(0);});\n\
    \    must_throw([&]{d.pop_front(0);});\n    must_throw([&]{d.pop_back(0);});\n\
    \    must_throw([&]{d.size(-1);});\n    must_throw([&]{d.at(1,-1);});\n    must_throw([&]{d.at(1,1);});\n\
    \n    {\n        using F=std::pair<std::uint64_t,std::uint64_t>;\n        const\
    \ F identity{1,0};\n        // Unsigned affine maps compose modulo 2^64, in traversal\
    \ order.\n        auto compose=[](F x,F y) { return F{x.first*y.first,x.second*y.first+y.second};\
    \ };\n        PersistentFoldDeque affine(identity,compose,100000);\n        std::deque<F>\
    \ flat;\n        int v=0;\n        for (int j=0;j<100000;++j) {\n            F\
    \ x{rng()|1u,rng()};\n            if (j%2) { flat.push_back(x); v=affine.push_back(v,x);\
    \ }\n            else { flat.push_front(x); v=affine.push_front(v,x); }\n    \
    \        if (j%12001==0) {\n                const int flipped=affine.reverse(v);\n\
    \                F a=identity,b=identity;\n                for (auto e:flat) {\
    \ a=compose(a,e); b=compose(e,b); }\n                assert(affine.fold(v)==a\
    \ && affine.fold(flipped)==b);\n            }\n        }\n    }\n\n    // Long\
    \ chains and opposed branches at an internal LCA.\n    auto sum=[](long long a,long\
    \ long b){return a+b;};\n    PersistentFoldDeque deep(0LL,sum,800010);\n    int\
    \ v=0,n=500000;\n    for(int i=0;i<n;++i) v=deep.push_back(v,i);\n    auto r=deep.reverse(v);\n\
    \    for(int i=0;i<120000;++i) {\n        int j=rng()%n;\n        assert(deep.at(v,j)==j\
    \ && deep.at(r,j)==n-1-j);\n    }\n    assert(deep.fold(v)==1LL*n*(n-1)/2 && deep.fold(v)==deep.fold(r));\n\
    \    int z=deep.pop_front(deep.pop_back(v)),m=85000;\n    for(int j=1;j<=m;++j)\
    \ {\n        z=deep.push_back(z,n+j);\n        z=deep.push_front(z,-j);\n    }\n\
    \    assert(deep.front(z)==-m && deep.back(z)==n+m);\n    assert(deep.at(z,m)==1\
    \ && deep.at(z,m+n-3)==n-2);\n    assert(deep.fold(z)==1LL*n*(n-1)/2-(n-1)+1LL*m*n);\n\
    \    assert(deep.at(v,n-1)==n-1 && deep.at(r,n-1)==0);\n}\n"
  dependsOn:
  - daily/data-structure/PersistentFoldDeque.hpp
  isVerificationFile: false
  path: tests/persistent_fold_deque.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/persistent_fold_deque.cpp
layout: document
redirect_from:
- /library/tests/persistent_fold_deque.cpp
- /library/tests/persistent_fold_deque.cpp.html
title: tests/persistent_fold_deque.cpp
---
