---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RollbackPotentialDSU.hpp
    title: "\u975E\u53EF\u63DB\u30DD\u30C6\u30F3\u30B7\u30E3\u30EB\u5236\u7D04\u306E\
      \u30ED\u30FC\u30EB\u30D0\u30C3\u30AF Union-Find (RollbackPotentialDSU)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/unionfind_with_potential_non_commutative_group
    links:
    - https://judge.yosupo.jp/problem/unionfind_with_potential_non_commutative_group
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-unionfind-with-potential-non-commutative-group.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/unionfind_with_potential_non_commutative_group\"\
    \n#line 2 \"daily/data-structure/RollbackPotentialDSU.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackPotentialDSU.hpp.html\n\
    \n#include <cstddef>\n#include <functional>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Constraints\
    \ A_u = A_v * x in an arbitrary group, not necessarily abelian.\ntemplate<class\
    \ T,class Op,class Inv,class Eq=std::equal_to<T>>\nclass RollbackPotentialDSU\
    \ {\n    struct Change {\n        int winner, loser, parent_winner, parent_loser,\
    \ bad_count;\n        bool bad_winner;\n    };\n    T id;\n    [[no_unique_address]]\
    \ Op op;\n    [[no_unique_address]] Inv inv;\n    [[no_unique_address]] Eq eq;\n\
    \    std::vector<int> parent;\n    std::vector<T> link;\n    std::vector<bool>\
    \ bad;\n    std::vector<Change> history;\n    int bad_count=0;\n\n    static std::size_t\
    \ valid_size(int n) {\n        if (n<0) throw std::invalid_argument(\"negative\
    \ DSU size\");\n        return std::size_t(n);\n    }\n    // link[v] = inverse(A_parent[v])\
    \ * A_v. Prepend while climbing.\n    std::pair<int,T> locate(int v) const {\n\
    \        T p=id;\n        while (parent.at(v)>=0) {\n            p=op(link[v],p);\n\
    \            v=parent[v];\n        }\n        return {v,std::move(p)};\n    }\n\
    \    void remember(int a,int b) {\n        history.push_back({a,b,parent[a],b<0?0:parent[b],bad_count,bad[a]});\n\
    \    }\n\npublic:\n    RollbackPotentialDSU(int n,T identity,Op multiply,Inv inverse,Eq\
    \ equal={})\n        : id(std::move(identity)),op(std::move(multiply)),inv(std::move(inverse)),\n\
    \          eq(std::move(equal)),parent(valid_size(n),-1),link(parent.size(),id),\n\
    \          bad(parent.size(),false) {}\n\n    std::size_t snapshot() const { return\
    \ history.size(); }\n    void rollback(std::size_t token) {\n        if (token>history.size())\
    \ throw std::out_of_range(\"invalid rollback depth\");\n        while (history.size()>token)\
    \ {\n            auto [a,b,pa,pb,count,old_bad]=history.back();\n            history.pop_back();\n\
    \            bad_count=count;\n            bad[a]=old_bad;\n            parent[a]=pa;\n\
    \            if (b>=0) { parent[b]=pb; link[b]=id; }\n        }\n    }\n    bool\
    \ connected(int u,int v) const { return locate(u).first==locate(v).first; }\n\
    \    bool consistent() const { return bad_count==0; }\n    bool component_consistent(int\
    \ v) const { return !bad[locate(v).first]; }\n\n    // Retain the constraint even\
    \ when contradictory. Return whether the\n    // resulting component is consistent.\
    \ Roll back to reject a constraint.\n    bool impose(int u,int v,const T& x) {\n\
    \        auto [ru,U]=locate(u);\n        auto [rv,V]=locate(v);\n        if (ru==rv)\
    \ {\n            if (!bad[ru] && !eq(U,op(V,x))) {\n                remember(ru,-1);\n\
    \                bad[ru]=true;\n                ++bad_count;\n            }\n\
    \            return !bad[ru];\n        }\n        T rel=op(op(V,x),inv(U)); //\
    \ A_rv^-1 * A_ru\n        if (parent[rv]>parent[ru]) {\n            std::swap(ru,rv);\n\
    \            rel=inv(rel);\n        }\n        remember(rv,ru);\n        bad_count-=int(bad[ru])+int(bad[rv]);\n\
    \        bad[rv]=bad[rv] || bad[ru];\n        bad_count+=int(bad[rv]);\n     \
    \   parent[rv]+=parent[ru];\n        parent[ru]=rv;\n        link[ru]=std::move(rel);\n\
    \        return !bad[rv];\n    }\n    // A_v^-1 * A_u, or no answer when disconnected/inconsistent.\n\
    \    std::optional<T> relation(int u,int v) const {\n        auto [ru,U]=locate(u);\n\
    \        auto [rv,V]=locate(v);\n        if (ru!=rv || bad[ru]) return std::nullopt;\n\
    \        return op(inv(V),U);\n    }\n};\n\n} // namespace eez::daily\n#line 3\
    \ \"verify/verify-yosupo-ds/yosupo-unionfind-with-potential-non-commutative-group.test.cpp\"\
    \n\n#include <array>\n#include <iostream>\n\nusing Matrix=std::array<long long,4>;\n\
    constexpr long long mod=998244353;\nstatic Matrix mul(const Matrix& a,const Matrix&\
    \ b) {\n    return {(a[0]*b[0]+a[1]*b[2])%mod,(a[0]*b[1]+a[1]*b[3])%mod,\n   \
    \         (a[2]*b[0]+a[3]*b[2])%mod,(a[2]*b[1]+a[3]*b[3])%mod};\n}\nstatic Matrix\
    \ inv(const Matrix& a) {\n    return {a[3],(mod-a[1])%mod,(mod-a[2])%mod,a[0]};\n\
    }\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n,q;\n    if (!(std::cin>>n>>q)) return 0;\n    const Matrix id{1,0,0,1};\n\
    \    eez::daily::RollbackPotentialDSU d(n,id,mul,inv);\n    while (q--) {\n  \
    \      int type,u,v;\n        std::cin>>type>>u>>v;\n        if(type==0) {\n \
    \           Matrix x;\n            for(auto& a:x) std::cin>>a;\n            auto\
    \ t=d.snapshot();\n            bool accepted=d.impose(u,v,x);\n            if(!accepted)\
    \ d.rollback(t);\n            std::cout<<int(accepted)<<'\\n';\n        } else\
    \ {\n            auto x=d.relation(u,v);\n            if(!x) std::cout<<\"-1\\\
    n\";\n            else for(int i=0;i<4;++i) std::cout<<(*x)[i]<<(i==3?'\\n':'\
    \ ');\n        }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/unionfind_with_potential_non_commutative_group\"\
    \n#include \"../../daily/data-structure/RollbackPotentialDSU.hpp\"\n\n#include\
    \ <array>\n#include <iostream>\n\nusing Matrix=std::array<long long,4>;\nconstexpr\
    \ long long mod=998244353;\nstatic Matrix mul(const Matrix& a,const Matrix& b)\
    \ {\n    return {(a[0]*b[0]+a[1]*b[2])%mod,(a[0]*b[1]+a[1]*b[3])%mod,\n      \
    \      (a[2]*b[0]+a[3]*b[2])%mod,(a[2]*b[1]+a[3]*b[3])%mod};\n}\nstatic Matrix\
    \ inv(const Matrix& a) {\n    return {a[3],(mod-a[1])%mod,(mod-a[2])%mod,a[0]};\n\
    }\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n,q;\n    if (!(std::cin>>n>>q)) return 0;\n    const Matrix id{1,0,0,1};\n\
    \    eez::daily::RollbackPotentialDSU d(n,id,mul,inv);\n    while (q--) {\n  \
    \      int type,u,v;\n        std::cin>>type>>u>>v;\n        if(type==0) {\n \
    \           Matrix x;\n            for(auto& a:x) std::cin>>a;\n            auto\
    \ t=d.snapshot();\n            bool accepted=d.impose(u,v,x);\n            if(!accepted)\
    \ d.rollback(t);\n            std::cout<<int(accepted)<<'\\n';\n        } else\
    \ {\n            auto x=d.relation(u,v);\n            if(!x) std::cout<<\"-1\\\
    n\";\n            else for(int i=0;i<4;++i) std::cout<<(*x)[i]<<(i==3?'\\n':'\
    \ ');\n        }\n    }\n}\n"
  dependsOn:
  - daily/data-structure/RollbackPotentialDSU.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-unionfind-with-potential-non-commutative-group.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-unionfind-with-potential-non-commutative-group.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-unionfind-with-potential-non-commutative-group.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-unionfind-with-potential-non-commutative-group.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-unionfind-with-potential-non-commutative-group.test.cpp
---
