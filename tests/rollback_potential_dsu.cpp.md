---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/OfflineLifetimes.hpp
    title: "\u6709\u52B9\u671F\u9593\u4ED8\u304D\u306E\u8FFD\u52A0\u30FB\u524A\u9664\
      \u3092\u30AA\u30D5\u30E9\u30A4\u30F3\u51E6\u7406\u3059\u308B (OfflineLifetimes)"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RollbackPotentialDSU.hpp
    title: "\u975E\u53EF\u63DB\u30DD\u30C6\u30F3\u30B7\u30E3\u30EB\u5236\u7D04\u306E\
      \u30ED\u30FC\u30EB\u30D0\u30C3\u30AF Union-Find (RollbackPotentialDSU)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/RollbackPotentialDSU.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackPotentialDSU.hpp.html\n\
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
    \        return op(inv(V),U);\n    }\n};\n\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/OfflineLifetimes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineLifetimes.hpp.html\n\
    \n#include <cassert>\n#line 6 \"daily/algorithm/OfflineLifetimes.hpp\"\n#include\
    \ <span>\n#line 8 \"daily/algorithm/OfflineLifetimes.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct Lifetime { int begin, end, id; };\n\n// At each time t, calls answer(t)\
    \ with all begin <= t < end events applied\n// to the initial state. Overlapping\
    \ occurrences of the same ID apply twice.\n// Application order is unspecified;\
    \ answers must be independent of it.\n// State supplies snapshot(), apply(id),\
    \ rollback(token), answer(t).\n// Outputs written by answer() must survive rollback.\n\
    template<class State>\nvoid run_lifetimes(int times, std::span<const Lifetime>\
    \ events, State& state) {\n    assert(times >= 0);\n    std::size_t size = 1;\n\
    \    while (size < std::size_t(times)) size *= 2;\n    if (times == 0) return;\n\
    \    std::vector<std::vector<int>> buckets(2 * size);\n    for (auto [begin, end,\
    \ id] : events) {\n        assert(0 <= begin && begin <= end && end <= times);\n\
    \        auto l = size + begin, r = size + end;\n        for (; l < r; l /= 2,\
    \ r /= 2) {\n            if (l % 2) buckets[l++].push_back(id);\n            if\
    \ (r % 2) buckets[--r].push_back(id);\n        }\n    }\n    auto visit = [&](auto&&\
    \ self, std::size_t i, std::size_t l, std::size_t r) -> void {\n        if (l\
    \ >= std::size_t(times)) return;\n        const auto saved = state.snapshot();\n\
    \        for (int id : buckets[i]) state.apply(id);\n        if (r-l == 1) state.answer(int(l));\n\
    \        else {\n            auto m = l+(r-l)/2;\n            self(self, 2*i,\
    \ l, m);\n            self(self, 2*i+1, m, r);\n        }\n        state.rollback(saved);\n\
    \    };\n    visit(visit, 1, 0, size);\n}\n\n} // namespace eez::daily\n#line\
    \ 3 \"tests/rollback_potential_dsu.cpp\"\n\n#include <array>\n#line 6 \"tests/rollback_potential_dsu.cpp\"\
    \n#include <queue>\n#include <random>\n\nusing Perm=std::array<int,3>;\nstatic\
    \ constexpr Perm id{0,1,2};\nstatic Perm mul(Perm a,Perm b) {\n    return {a[b[0]],a[b[1]],a[b[2]]};\n\
    }\nstatic Perm inv(Perm a) {\n    Perm b{};\n    for(int i=0;i<3;++i) b[a[i]]=i;\n\
    \    return b;\n}\nusing DSU=eez::daily::RollbackPotentialDSU<Perm,decltype(&mul),decltype(&inv)>;\n\
    struct Constraint { int u,v; Perm x; };\nstatic void compare(const DSU& d,int\
    \ n,const std::vector<Constraint>& constraints) {\n    std::vector<std::vector<std::pair<int,Perm>>>\
    \ g(n);\n    for(auto [u,v,x]:constraints) {\n        g[v].emplace_back(u,x);\n\
    \        g[u].emplace_back(v,inv(x));\n    }\n    bool good=true;\n    for(int\
    \ v=0;v<n;++v) {\n        std::vector<std::optional<Perm>> val(n);\n        std::queue<int>\
    \ q;\n        val[v]=id; q.push(v);\n        bool valid=true;\n        while(!q.empty())\
    \ {\n            int p=q.front(); q.pop();\n            for(auto [u,x]:g[p]) {\n\
    \                auto want=mul(*val[p],x);\n                if(!val[u]) { val[u]=want;\
    \ q.push(u); }\n                else valid &= *val[u]==want;\n            }\n\
    \        }\n        good &= valid;\n        assert(d.component_consistent(v)==valid);\n\
    \        for(int u=0;u<n;++u) {\n            assert(d.connected(u,v)==val[u].has_value());\n\
    \            assert(d.relation(u,v)==(valid?val[u]:std::nullopt));\n        }\n\
    \    }\n    assert(d.consistent()==good);\n}\nstruct ActiveState {\n    DSU d;\n\
    \    int n;\n    const std::vector<Constraint>& constraints;\n    const std::vector<std::vector<Constraint>>&\
    \ active;\n    std::size_t snapshot() const { return d.snapshot(); }\n    void\
    \ rollback(std::size_t k) { d.rollback(k); }\n    void apply(int i) { auto [u,v,x]=constraints[i];\
    \ d.impose(u,v,x); }\n    void answer(int t) const { compare(d,n,active[t]); }\n\
    };\nint main() {\n    std::mt19937 rng(167283);\n    const std::array<Perm,6>\
    \ perms{Perm{0,1,2},Perm{0,2,1},Perm{1,0,2},\n                               \
    \    Perm{1,2,0},Perm{2,0,1},Perm{2,1,0}};\n    for(int t=0;t<420;++t) {\n   \
    \     int n=1+rng()%10;\n        DSU d(n,id,mul,inv);\n        std::vector<Constraint>\
    \ constraints;\n        std::vector<std::pair<std::size_t,std::size_t>> tokens;\n\
    \        for(int q=0;q<100;++q) {\n            if(q%5==0) tokens.emplace_back(d.snapshot(),constraints.size());\n\
    \            if(q%4==0 && !tokens.empty()) {\n                auto j=rng()%tokens.size();\n\
    \                auto [a,b]=tokens[j];\n                d.rollback(a);\n     \
    \           constraints.resize(b);\n                tokens.resize(j+1);\n    \
    \        } else {\n                Constraint c{int(rng()%n),int(rng()%n),perms[rng()%6]};\n\
    \                constraints.push_back(c);\n                const bool ok=d.impose(c.u,c.v,c.x);\n\
    \                assert(ok==d.component_consistent(c.u));\n            }\n   \
    \         compare(d,n,constraints);\n        }\n        if(t%3==0) {\n       \
    \     std::vector<eez::daily::Lifetime> lives;\n            std::vector<std::vector<Constraint>>\
    \ active(16);\n            for(int i=0;i<int(constraints.size());++i) {\n    \
    \            int l=rng()%16,r=l+1+rng()%(16-l);\n                lives.push_back({l,r,i});\n\
    \                for(int j=l;j<r;++j) active[j].push_back(constraints[i]);\n \
    \           }\n            ActiveState s{DSU(n,id,mul,inv),n,constraints,active};\n\
    \            eez::daily::run_lifetimes(16,lives,s);\n            assert(s.d.consistent()\
    \ && s.d.snapshot()==0);\n        }\n    }\n}\n"
  code: "#include \"../daily/data-structure/RollbackPotentialDSU.hpp\"\n#include \"\
    ../daily/algorithm/OfflineLifetimes.hpp\"\n\n#include <array>\n#include <cassert>\n\
    #include <queue>\n#include <random>\n\nusing Perm=std::array<int,3>;\nstatic constexpr\
    \ Perm id{0,1,2};\nstatic Perm mul(Perm a,Perm b) {\n    return {a[b[0]],a[b[1]],a[b[2]]};\n\
    }\nstatic Perm inv(Perm a) {\n    Perm b{};\n    for(int i=0;i<3;++i) b[a[i]]=i;\n\
    \    return b;\n}\nusing DSU=eez::daily::RollbackPotentialDSU<Perm,decltype(&mul),decltype(&inv)>;\n\
    struct Constraint { int u,v; Perm x; };\nstatic void compare(const DSU& d,int\
    \ n,const std::vector<Constraint>& constraints) {\n    std::vector<std::vector<std::pair<int,Perm>>>\
    \ g(n);\n    for(auto [u,v,x]:constraints) {\n        g[v].emplace_back(u,x);\n\
    \        g[u].emplace_back(v,inv(x));\n    }\n    bool good=true;\n    for(int\
    \ v=0;v<n;++v) {\n        std::vector<std::optional<Perm>> val(n);\n        std::queue<int>\
    \ q;\n        val[v]=id; q.push(v);\n        bool valid=true;\n        while(!q.empty())\
    \ {\n            int p=q.front(); q.pop();\n            for(auto [u,x]:g[p]) {\n\
    \                auto want=mul(*val[p],x);\n                if(!val[u]) { val[u]=want;\
    \ q.push(u); }\n                else valid &= *val[u]==want;\n            }\n\
    \        }\n        good &= valid;\n        assert(d.component_consistent(v)==valid);\n\
    \        for(int u=0;u<n;++u) {\n            assert(d.connected(u,v)==val[u].has_value());\n\
    \            assert(d.relation(u,v)==(valid?val[u]:std::nullopt));\n        }\n\
    \    }\n    assert(d.consistent()==good);\n}\nstruct ActiveState {\n    DSU d;\n\
    \    int n;\n    const std::vector<Constraint>& constraints;\n    const std::vector<std::vector<Constraint>>&\
    \ active;\n    std::size_t snapshot() const { return d.snapshot(); }\n    void\
    \ rollback(std::size_t k) { d.rollback(k); }\n    void apply(int i) { auto [u,v,x]=constraints[i];\
    \ d.impose(u,v,x); }\n    void answer(int t) const { compare(d,n,active[t]); }\n\
    };\nint main() {\n    std::mt19937 rng(167283);\n    const std::array<Perm,6>\
    \ perms{Perm{0,1,2},Perm{0,2,1},Perm{1,0,2},\n                               \
    \    Perm{1,2,0},Perm{2,0,1},Perm{2,1,0}};\n    for(int t=0;t<420;++t) {\n   \
    \     int n=1+rng()%10;\n        DSU d(n,id,mul,inv);\n        std::vector<Constraint>\
    \ constraints;\n        std::vector<std::pair<std::size_t,std::size_t>> tokens;\n\
    \        for(int q=0;q<100;++q) {\n            if(q%5==0) tokens.emplace_back(d.snapshot(),constraints.size());\n\
    \            if(q%4==0 && !tokens.empty()) {\n                auto j=rng()%tokens.size();\n\
    \                auto [a,b]=tokens[j];\n                d.rollback(a);\n     \
    \           constraints.resize(b);\n                tokens.resize(j+1);\n    \
    \        } else {\n                Constraint c{int(rng()%n),int(rng()%n),perms[rng()%6]};\n\
    \                constraints.push_back(c);\n                const bool ok=d.impose(c.u,c.v,c.x);\n\
    \                assert(ok==d.component_consistent(c.u));\n            }\n   \
    \         compare(d,n,constraints);\n        }\n        if(t%3==0) {\n       \
    \     std::vector<eez::daily::Lifetime> lives;\n            std::vector<std::vector<Constraint>>\
    \ active(16);\n            for(int i=0;i<int(constraints.size());++i) {\n    \
    \            int l=rng()%16,r=l+1+rng()%(16-l);\n                lives.push_back({l,r,i});\n\
    \                for(int j=l;j<r;++j) active[j].push_back(constraints[i]);\n \
    \           }\n            ActiveState s{DSU(n,id,mul,inv),n,constraints,active};\n\
    \            eez::daily::run_lifetimes(16,lives,s);\n            assert(s.d.consistent()\
    \ && s.d.snapshot()==0);\n        }\n    }\n}\n"
  dependsOn:
  - daily/data-structure/RollbackPotentialDSU.hpp
  - daily/algorithm/OfflineLifetimes.hpp
  isVerificationFile: false
  path: tests/rollback_potential_dsu.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/rollback_potential_dsu.cpp
layout: document
redirect_from:
- /library/tests/rollback_potential_dsu.cpp
- /library/tests/rollback_potential_dsu.cpp.html
title: tests/rollback_potential_dsu.cpp
---
