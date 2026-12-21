---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/PersistentRangeFold.hpp
    title: "\u533A\u9593\u4F5C\u7528\u30FB\u5C65\u6B74\u9593\u30B3\u30D4\u30FC\u30FB\
      \u9806\u5E8F\u4ED8\u304D\u96C6\u7D04 (PersistentRangeFold)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/PersistentRangeFold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRangeFold.hpp.html\n\
    \n#include <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Fixed-size persistent lazy segment tree. Apply(action,value,length)\
    \ acts\n// on an aggregate; Compose(newer,older) represents newer after older.\n\
    template<class T,class Action,class Combine,class Map,class Compose>\nclass PersistentRangeFold\
    \ {\npublic:\n    using Version=std::size_t;\n\nprivate:\n    using Tag=std::optional<Action>;\n\
    \    struct Node { T value; Tag tag; int left,right; };\n    int n;\n    T id;\n\
    \    [[no_unique_address]] Combine combine;\n    [[no_unique_address]] Map map;\n\
    \    [[no_unique_address]] Compose compose;\n    std::vector<Node> arena;\n  \
    \  std::vector<int> roots;\n\n    static int checked_size(std::size_t size) {\n\
    \        if(size>std::size_t(std::numeric_limits<int>::max()/2))\n           \
    \ throw std::length_error(\"persistent range too large\");\n        return int(size);\n\
    \    }\n    int save(Node node) {\n        if(arena.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"persistent node index overflow\");\n  \
    \      int i=int(arena.size());\n        arena.push_back(std::move(node));\n \
    \       return i;\n    }\n    Version version(int root) {\n        roots.push_back(root);\n\
    \        return roots.size()-1;\n    }\n    void check_range(int l,int r) const\
    \ {\n        if(l<0 || l>r || r>n) throw std::out_of_range(\"invalid persistent\
    \ range\");\n    }\n    Tag joined(const Tag& newer,const Tag& older) const {\n\
    \        if(newer && older) return compose(*newer,*older);\n        return newer?newer:older;\n\
    \    }\n    int pull(int a,int b) {\n        return save({combine(arena[a].value,arena[b].value),std::nullopt,a,b});\n\
    \    }\n    int build(std::span<const T> initial,int l,int r) {\n        if(r-l==1)\
    \ return save({initial[l],std::nullopt,-1,-1});\n        int m=l+(r-l)/2;\n  \
    \      int a=build(initial,l,m),b=build(initial,m,r);\n        return pull(a,b);\n\
    \    }\n    // A stored aggregate includes its own tag, but not the external carry.\n\
    \    int materialize(int i,int len,const Tag& carry) {\n        if(!carry) return\
    \ i;\n        Node x=arena[i];\n        x.value=map(*carry,x.value,len);\n   \
    \     if(len>1) x.tag=joined(carry,x.tag);\n        return save(std::move(x));\n\
    \    }\n    int update(int i,int l,int r,int ql,int qr,const Tag& action,const\
    \ Tag& carry) {\n        if(qr<=l || r<=ql) return materialize(i,r-l,carry);\n\
    \        if(ql<=l && r<=qr) return materialize(i,r-l,joined(action,carry));\n\
    \        const auto c=joined(carry,arena[i].tag);\n        const int a=arena[i].left,b=arena[i].right,m=l+(r-l)/2;\n\
    \        int x=update(a,l,m,ql,qr,action,c),y=update(b,m,r,ql,qr,action,c);\n\
    \        return pull(x,y);\n    }\n    int copy_range(int dst,int src,int l,int\
    \ r,int ql,int qr,const Tag& to,const Tag& from) {\n        if(qr<=l || r<=ql)\
    \ return materialize(dst,r-l,to);\n        if(ql<=l && r<=qr) return materialize(src,r-l,from);\n\
    \        const auto dc=joined(to,arena[dst].tag),sc=joined(from,arena[src].tag);\n\
    \        const int dl=arena[dst].left,dr=arena[dst].right;\n        const int\
    \ sl=arena[src].left,sr=arena[src].right,m=l+(r-l)/2;\n        int x=copy_range(dl,sl,l,m,ql,qr,dc,sc);\n\
    \        int y=copy_range(dr,sr,m,r,ql,qr,dc,sc);\n        return pull(x,y);\n\
    \    }\n    T read(int i,int l,int r,int ql,int qr,const Tag& carry) const {\n\
    \        if(qr<=l || r<=ql) return id;\n        const Node& x=arena[i]; // read\
    \ never grows the arena\n        if(ql<=l && r<=qr) return carry?map(*carry,x.value,r-l):x.value;\n\
    \        const auto c=joined(carry,x.tag);\n        int m=l+(r-l)/2;\n       \
    \ return combine(read(x.left,l,m,ql,qr,c),read(x.right,m,r,ql,qr,c));\n    }\n\
    \npublic:\n    PersistentRangeFold(std::span<const T> initial,T identity,\n  \
    \                      Combine combine_op,Map mapping,Compose composition)\n \
    \       : n(checked_size(initial.size())),id(std::move(identity)),\n         \
    \ combine(std::move(combine_op)),map(std::move(mapping)),compose(std::move(composition))\
    \ {\n        if(n) arena.reserve(2*std::size_t(n)-1);\n        roots.push_back(n?build(initial,0,n):-1);\n\
    \    }\n    static constexpr Version initial_version() { return 0; }\n    int\
    \ size() const { return n; }\n    std::size_t storage_nodes() const { return arena.size();\
    \ }\n\n    Version apply(Version base,int l,int r,const Action& action) {\n  \
    \      check_range(l,r);\n        const int v=roots.at(base);\n        return\
    \ version(l==r?v:update(v,0,n,l,r,Tag(action),std::nullopt));\n    }\n    Version\
    \ splice(Version dst,Version src,int l,int r) {\n        check_range(l,r);\n \
    \       const int d=roots.at(dst),s=roots.at(src);\n        return version(l==r\
    \ || d==s?d:copy_range(d,s,0,n,l,r,std::nullopt,std::nullopt));\n    }\n    T\
    \ fold(Version v,int l,int r) const {\n        check_range(l,r);\n        const\
    \ int root=roots.at(v);\n        return l==r?id:read(root,0,n,l,r,std::nullopt);\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/persistent_range_fold.cpp\"\
    \n\n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <random>\n\
    \nusing eez::daily::PersistentRangeFold;\nstruct Matrix {\n    std::array<int,4>\
    \ a{};\n    friend bool operator==(const Matrix&,const Matrix&)=default;\n};\n\
    static constexpr int p=1009;\nstatic constexpr Matrix id{{1,0,0,1}};\nstatic Matrix\
    \ mul(const Matrix& a,const Matrix& b) {\n    Matrix c;\n    for(int i=0;i<2;++i)\
    \ for(int j=0;j<2;++j) for(int k=0;k<2;++k)\n        c.a[2*i+j]=(c.a[2*i+j]+a.a[2*i+k]*b.a[2*k+j])%p;\n\
    \    return c;\n}\nstruct Action { Matrix a,inverse; }; // no equality/default\
    \ tag required\nstatic Action compose(const Action& newer,const Action& older)\
    \ {\n    return {mul(newer.a,older.a),mul(older.inverse,newer.inverse)};\n}\n\
    static Matrix map(const Action& x,const Matrix& a,int) {\n    return mul(mul(x.a,a),x.inverse);\n\
    }\nusing Tree=PersistentRangeFold<Matrix,Action,decltype(&mul),decltype(&map),decltype(&compose)>;\n\
    int main() {\n    std::mt19937 rng(983811);\n    for(int t=0;t<350;++t) {\n  \
    \      const int n=rng()%45;\n        auto x=[&](int z) {\n            int a=int(rng()%p);\n\
    \            if(z%2) return Action{Matrix{{1,a,0,1}},Matrix{{1,(p-a)%p,0,1}}};\n\
    \            return Action{Matrix{{1,0,a,1}},Matrix{{1,0,(p-a)%p,1}}};\n     \
    \   };\n        std::vector<std::vector<Matrix>> oracle(1,std::vector<Matrix>(n));\n\
    \        for(auto& v:oracle[0]) for(auto& z:v.a) z=rng()%p;\n        Tree tree(oracle[0],id,mul,map,compose);\n\
    \        for(int q=0;q<150;++q) {\n            auto from=rng()%oracle.size(),to=rng()%oracle.size();\n\
    \            int l=rng()%(n+1),r=rng()%(n+1);\n            if(l>r) std::swap(l,r);\n\
    \            if(q%12<3) {l=0;r=n;}\n            if(q%12==3) {l=n/4;r=n-n/4;}\n\
    \            auto a=oracle[to];\n            std::size_t v,nodes=tree.storage_nodes();\n\
    \            if(q%12<3 || q%3==1) {\n                auto f=x(q);\n          \
    \      v=tree.apply(to,l,r,f);\n                for(int i=l;i<r;++i) a[i]=map(f,a[i],1);\n\
    \            } else {\n                if(q%12==3) from=oracle.size()-1; // donor\
    \ may hold full-range lazy tag\n                v=tree.splice(to,from,l,r);\n\
    \                std::copy(oracle[from].begin()+l,oracle[from].begin()+r,a.begin()+l);\n\
    \            }\n            if(l==r) assert(tree.storage_nodes()==nodes);\n  \
    \          assert(v==oracle.size());\n            oracle.push_back(std::move(a));\n\
    \            nodes=tree.storage_nodes();\n            for(auto target:{v,from,to})\
    \ {\n                int a0=rng()%(n+1),b=rng()%(n+1);\n                if(a0>b)\
    \ std::swap(a0,b);\n                auto expected=id;\n                for(int\
    \ i=a0;i<b;++i) expected=mul(expected,oracle[target][i]);\n                assert(tree.fold(target,a0,b)==expected);\n\
    \            }\n            assert(tree.storage_nodes()==nodes);\n        }\n\
    \        auto before=tree.storage_nodes();\n        auto v=tree.splice(0,0,0,n);\n\
    \        assert(tree.storage_nodes()==before && tree.fold(v,0,n)==tree.fold(0,0,n));\n\
    \    }\n    const std::vector<Matrix> empty;\n    Tree zero(empty,id,mul,map,compose);\n\
    \    assert(zero.fold(0,0,0)==id);\n    bool invalid=false;\n    try {zero.fold(2,0,0);}\
    \ catch(const std::out_of_range&) {invalid=true;}\n    assert(invalid);\n    invalid=false;\n\
    \    try {zero.apply(0,0,1,{id,id});} catch(const std::out_of_range&) {invalid=true;}\n\
    \    assert(invalid);\n}\n"
  code: "#include \"../daily/data-structure/PersistentRangeFold.hpp\"\n\n#include\
    \ <algorithm>\n#include <array>\n#include <cassert>\n#include <random>\n\nusing\
    \ eez::daily::PersistentRangeFold;\nstruct Matrix {\n    std::array<int,4> a{};\n\
    \    friend bool operator==(const Matrix&,const Matrix&)=default;\n};\nstatic\
    \ constexpr int p=1009;\nstatic constexpr Matrix id{{1,0,0,1}};\nstatic Matrix\
    \ mul(const Matrix& a,const Matrix& b) {\n    Matrix c;\n    for(int i=0;i<2;++i)\
    \ for(int j=0;j<2;++j) for(int k=0;k<2;++k)\n        c.a[2*i+j]=(c.a[2*i+j]+a.a[2*i+k]*b.a[2*k+j])%p;\n\
    \    return c;\n}\nstruct Action { Matrix a,inverse; }; // no equality/default\
    \ tag required\nstatic Action compose(const Action& newer,const Action& older)\
    \ {\n    return {mul(newer.a,older.a),mul(older.inverse,newer.inverse)};\n}\n\
    static Matrix map(const Action& x,const Matrix& a,int) {\n    return mul(mul(x.a,a),x.inverse);\n\
    }\nusing Tree=PersistentRangeFold<Matrix,Action,decltype(&mul),decltype(&map),decltype(&compose)>;\n\
    int main() {\n    std::mt19937 rng(983811);\n    for(int t=0;t<350;++t) {\n  \
    \      const int n=rng()%45;\n        auto x=[&](int z) {\n            int a=int(rng()%p);\n\
    \            if(z%2) return Action{Matrix{{1,a,0,1}},Matrix{{1,(p-a)%p,0,1}}};\n\
    \            return Action{Matrix{{1,0,a,1}},Matrix{{1,0,(p-a)%p,1}}};\n     \
    \   };\n        std::vector<std::vector<Matrix>> oracle(1,std::vector<Matrix>(n));\n\
    \        for(auto& v:oracle[0]) for(auto& z:v.a) z=rng()%p;\n        Tree tree(oracle[0],id,mul,map,compose);\n\
    \        for(int q=0;q<150;++q) {\n            auto from=rng()%oracle.size(),to=rng()%oracle.size();\n\
    \            int l=rng()%(n+1),r=rng()%(n+1);\n            if(l>r) std::swap(l,r);\n\
    \            if(q%12<3) {l=0;r=n;}\n            if(q%12==3) {l=n/4;r=n-n/4;}\n\
    \            auto a=oracle[to];\n            std::size_t v,nodes=tree.storage_nodes();\n\
    \            if(q%12<3 || q%3==1) {\n                auto f=x(q);\n          \
    \      v=tree.apply(to,l,r,f);\n                for(int i=l;i<r;++i) a[i]=map(f,a[i],1);\n\
    \            } else {\n                if(q%12==3) from=oracle.size()-1; // donor\
    \ may hold full-range lazy tag\n                v=tree.splice(to,from,l,r);\n\
    \                std::copy(oracle[from].begin()+l,oracle[from].begin()+r,a.begin()+l);\n\
    \            }\n            if(l==r) assert(tree.storage_nodes()==nodes);\n  \
    \          assert(v==oracle.size());\n            oracle.push_back(std::move(a));\n\
    \            nodes=tree.storage_nodes();\n            for(auto target:{v,from,to})\
    \ {\n                int a0=rng()%(n+1),b=rng()%(n+1);\n                if(a0>b)\
    \ std::swap(a0,b);\n                auto expected=id;\n                for(int\
    \ i=a0;i<b;++i) expected=mul(expected,oracle[target][i]);\n                assert(tree.fold(target,a0,b)==expected);\n\
    \            }\n            assert(tree.storage_nodes()==nodes);\n        }\n\
    \        auto before=tree.storage_nodes();\n        auto v=tree.splice(0,0,0,n);\n\
    \        assert(tree.storage_nodes()==before && tree.fold(v,0,n)==tree.fold(0,0,n));\n\
    \    }\n    const std::vector<Matrix> empty;\n    Tree zero(empty,id,mul,map,compose);\n\
    \    assert(zero.fold(0,0,0)==id);\n    bool invalid=false;\n    try {zero.fold(2,0,0);}\
    \ catch(const std::out_of_range&) {invalid=true;}\n    assert(invalid);\n    invalid=false;\n\
    \    try {zero.apply(0,0,1,{id,id});} catch(const std::out_of_range&) {invalid=true;}\n\
    \    assert(invalid);\n}\n"
  dependsOn:
  - daily/data-structure/PersistentRangeFold.hpp
  isVerificationFile: false
  path: tests/persistent_range_fold.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/persistent_range_fold.cpp
layout: document
redirect_from:
- /library/tests/persistent_range_fold.cpp
- /library/tests/persistent_range_fold.cpp.html
title: tests/persistent_range_fold.cpp
---
