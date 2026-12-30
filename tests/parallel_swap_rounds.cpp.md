---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ParallelSwapRounds.hpp
    title: "\u6DFB\u5B57\u306E\u91CD\u306A\u3089\u306A\u3044\u5BFE\u306E\u540C\u6642\
      \u4EA4\u63DB\u306B\u3088\u308B\u5217\u5909\u63DB\u306E\u6700\u5C0F\u56DE\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/ParallelSwapRounds.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelSwapRounds.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <map>\n#include <optional>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n// In a round\
    \ ANY pairs may be swapped, once per position. Pairs may cross.\nstruct ParallelSwapRounds\
    \ {\n    using S=std::size_t;\n    using Round=std::vector<std::pair<S,S>>;\n\
    \    std::vector<Round> rounds; // minimum number of rounds (0, 1 or 2)\n    S\
    \ swap_count() const {\n        S n=0;for(const auto& r:rounds)n+=r.size();return\
    \ n;\n    }\nprivate:\n    static ParallelSwapRounds factor(const std::vector<S>&\
    \ dest) {\n        Round first,second;\n        std::vector<char> seen(dest.size());\n\
    \        std::vector<S> c;\n        for(S i=0;i<dest.size();++i) if(!seen[i])\
    \ {\n            c.clear();\n            for(S j=i;!seen[j];j=dest[j]){seen[j]=true;c.push_back(j);}\n\
    \            const S m=c.size(); if(m<=1)continue;\n            // Cycle coordinates\
    \ t -> t+1 = (t -> 1-t) after (t -> -t).\n            for(S t=0;t<m;++t) {\n \
    \               const S a=t?m-t:0, b=t<=1?1-t:m-(t-1);\n                if(t<a)first.emplace_back(c[t],c[a]);\n\
    \                if(t<b)second.emplace_back(c[t],c[b]);\n            }\n     \
    \   }\n        ParallelSwapRounds out;\n        if(!first.empty())out.rounds.push_back(std::move(first));\n\
    \        if(!second.empty())out.rounds.push_back(std::move(second));\n       \
    \ return out;\n    }\npublic:\n    // q[j] = original ID of token that should\
    \ finish at position j.\n    static std::optional<ParallelSwapRounds> from_permutation(const\
    \ std::vector<S>& q) {\n        const S n=q.size();std::vector<S> dest(n,n);\n\
    \        for(S j=0;j<n;++j) {\n            if(q[j]>=n || dest[q[j]]!=n)return\
    \ std::nullopt;\n            dest[q[j]]=j;\n        }\n        return factor(dest);\n\
    \    }\n    // Equal values are interchangeable. Optimizes rounds, not the number\
    \ of\n    // individual swaps among all possible duplicate-occurrence matchings.\n\
    \    template<class Seq,class Compare=std::less<>>\n    static std::optional<ParallelSwapRounds>\
    \ solve(const Seq& p,const Seq& q,Compare cmp={}) {\n        const S n=p.size();\
    \ if(n!=q.size())return std::nullopt;\n        std::map<typename Seq::value_type,S,Compare>\
    \ id(cmp);\n        std::vector<S> a,b,need;\n        for(const auto& x:p) {\n\
    \            auto [it,fresh]=id.try_emplace(x,id.size());\n            if(fresh)need.push_back(0);\n\
    \            a.push_back(it->second);++need[it->second];\n        }\n        for(const\
    \ auto& x:q) {\n            auto it=id.find(x);if(it==id.end() || !need[it->second])return\
    \ std::nullopt;\n            b.push_back(it->second);--need[it->second];\n   \
    \     }\n        S wrong=0;\n        std::map<std::pair<S,S>,std::vector<S>> waiting;\n\
    \        std::vector<S> dest(n,n);Round pairs;\n        for(S i=0;i<n;++i) {\n\
    \            if(a[i]==b[i]) {dest[i]=i;continue;}\n            ++wrong;\n    \
    \        auto it=waiting.find({b[i],a[i]});\n            if(it!=waiting.end()\
    \ && !it->second.empty()) {\n                const S j=it->second.back();it->second.pop_back();\n\
    \                dest[i]=j;dest[j]=i;pairs.emplace_back(i,j);\n            } else\
    \ waiting[{a[i],b[i]}].push_back(i);\n        }\n        if(!wrong)return ParallelSwapRounds{};\n\
    \        if(wrong%2==0 && pairs.size()==wrong/2) {\n            ParallelSwapRounds\
    \ out;out.rounds.push_back(std::move(pairs));return out;\n        }\n        //\
    \ Keep direct reciprocal matches; arbitrarily assign the other\n        // occurrences\
    \ to unused target slots that request the same value.\n        std::vector<std::vector<S>>\
    \ want(need.size());\n        for(S i=0;i<n;++i)if(dest[i]==n)want[b[i]].push_back(i);\n\
    \        for(S i=0;i<n;++i)if(dest[i]==n) {\n            auto& v=want[a[i]];dest[i]=v.back();v.pop_back();\n\
    \        }\n        return factor(dest);\n    }\n};\n} // namespace eez::daily\n\
    #line 2 \"tests/parallel_swap_rounds.cpp\"\n#include <algorithm>\n#include <cassert>\n\
    #include <iostream>\n#line 6 \"tests/parallel_swap_rounds.cpp\"\n#include <numeric>\n\
    #include <queue>\n#include <string>\nusing T=eez::daily::ParallelSwapRounds;\n\
    using S=std::size_t;\nusing V=std::vector<int>;\nusing R=T::Round;\n\n// All matchings\
    \ of the complete graph, including the empty one. No use of\n// reciprocal mismatch\
    \ counts, cycles, or reflection factorization.\nstd::vector<R> matchings(S n)\
    \ {\n    std::vector<R> out;R r;std::vector<char> used(n);\n    auto dfs=[&](auto&&\
    \ self,S i)->void {\n        while(i<n && used[i])++i;\n        if(i==n){out.push_back(r);return;}\n\
    \        self(self,i+1); // leave i fixed\n        for(S j=i+1;j<n;++j)if(!used[j])\
    \ {\n            used[j]=true;r.emplace_back(i,j);self(self,i+1);r.pop_back();used[j]=false;\n\
    \        }\n    };\n    dfs(dfs,0);return out;\n}\nstd::map<V,int> bfs(const V&\
    \ p,const std::vector<R>& rules) {\n    std::map<V,int> d{{p,0}};std::queue<V>\
    \ todo;todo.push(p);\n    while(!todo.empty()) {\n        auto a=todo.front();todo.pop();int\
    \ h=d.at(a)+1;\n        for(const auto& r:rules) {\n            auto b=a;for(auto\
    \ [i,j]:r)std::swap(b[i],b[j]);\n            if(d.emplace(b,h).second)todo.push(b);\n\
    \        }\n    }\n    return d;\n}\nvoid replay(V p,const V& q,const T& t) {\n\
    \    S count=0;\n    for(const auto& r:t.rounds) {\n        assert(!r.empty());std::vector<char>\
    \ used(p.size());\n        for(auto [i,j]:r) {\n            assert(i<p.size()\
    \ && j<p.size() && i!=j && !used[i] && !used[j]);\n            used[i]=used[j]=true;std::swap(p[i],p[j]);++count;\n\
    \        }\n    }\n    assert(p==q && count==t.swap_count());\n}\nint main() {\n\
    \    S pairs=0,plans=0,perms=0;\n    for(int n=0,m=1;n<=6;++n,m*=3) {\n      \
    \  auto rules=matchings(n);std::vector<V> words(m,V(n));\n        for(int u=0;u<m;++u){int\
    \ k=u;for(int i=0;i<n;++i){words[u][i]=k%3;k/=3;}}\n        for(auto& p:words)\
    \ {\n            auto d=bfs(p,rules);\n            for(auto& q:words) {\n    \
    \            ++pairs;auto it=d.find(q);auto t=T::solve(p,q);assert(bool(t)==(it!=d.end()));\n\
    \                if(!t)continue;\n                assert(t->rounds.size()==S(it->second));replay(p,q,*t);++plans;\n\
    \            }\n        }\n    }\n    for(int n=0;n<=7;++n) {\n        V p(n);std::iota(p.begin(),p.end(),0);auto\
    \ rules=matchings(n),single=rules;\n        std::erase_if(single,[](const R& a){return\
    \ a.size()!=1;});\n        const auto d=bfs(p,rules),seq=bfs(p,single);V q=p;\n\
    \        do {\n            std::vector<S> ids(q.begin(),q.end());auto t=T::from_permutation(ids);\n\
    \            ++perms;assert(t && t->rounds.size()==S(d.at(q)) && t->swap_count()==S(seq.at(q)));\n\
    \            replay(p,q,*t);\n        }while(std::next_permutation(q.begin(),q.end()));\n\
    \    }\n    assert(!T::from_permutation({0,0}) && !T::from_permutation({2,1}));\n\
    \    assert(!T::solve(V{2},V{}) && !T::solve(V{0,0,1},V{0,1,1}));\n    auto s=T::solve(std::string(\"\
    aBc\"),std::string(\"CAb\"),[](char a,char b){return (a|32)<(b|32);});\n    assert(s\
    \ && s->rounds.size()==2);\n    constexpr S n=200000;\n    V p(n);std::iota(p.begin(),p.end(),0);auto\
    \ q=p;std::rotate(q.begin(),q.begin()+1,q.end());\n    auto t=T::solve(p,q);assert(t\
    \ && t->rounds.size()==2 && t->swap_count()==n-1);replay(p,q,*t);\n    for(S i=0;i<n;++i){p[i]=int(i%2);q[i]=1-p[i];}\n\
    \    auto h=T::solve(p,q);assert(h && h->rounds.size()==1 && h->swap_count()==n/2);replay(p,q,*h);\n\
    \    std::cout<<pairs<<\" BFS word pairs, \"<<plans<<\" complete schedules; \"\
    <<perms<<\" permutation round and swap optimality checks; N=200000 passed\\n\"\
    ;\n}\n"
  code: "#include \"../daily/algorithm/ParallelSwapRounds.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <iostream>\n#include <map>\n#include <numeric>\n\
    #include <queue>\n#include <string>\nusing T=eez::daily::ParallelSwapRounds;\n\
    using S=std::size_t;\nusing V=std::vector<int>;\nusing R=T::Round;\n\n// All matchings\
    \ of the complete graph, including the empty one. No use of\n// reciprocal mismatch\
    \ counts, cycles, or reflection factorization.\nstd::vector<R> matchings(S n)\
    \ {\n    std::vector<R> out;R r;std::vector<char> used(n);\n    auto dfs=[&](auto&&\
    \ self,S i)->void {\n        while(i<n && used[i])++i;\n        if(i==n){out.push_back(r);return;}\n\
    \        self(self,i+1); // leave i fixed\n        for(S j=i+1;j<n;++j)if(!used[j])\
    \ {\n            used[j]=true;r.emplace_back(i,j);self(self,i+1);r.pop_back();used[j]=false;\n\
    \        }\n    };\n    dfs(dfs,0);return out;\n}\nstd::map<V,int> bfs(const V&\
    \ p,const std::vector<R>& rules) {\n    std::map<V,int> d{{p,0}};std::queue<V>\
    \ todo;todo.push(p);\n    while(!todo.empty()) {\n        auto a=todo.front();todo.pop();int\
    \ h=d.at(a)+1;\n        for(const auto& r:rules) {\n            auto b=a;for(auto\
    \ [i,j]:r)std::swap(b[i],b[j]);\n            if(d.emplace(b,h).second)todo.push(b);\n\
    \        }\n    }\n    return d;\n}\nvoid replay(V p,const V& q,const T& t) {\n\
    \    S count=0;\n    for(const auto& r:t.rounds) {\n        assert(!r.empty());std::vector<char>\
    \ used(p.size());\n        for(auto [i,j]:r) {\n            assert(i<p.size()\
    \ && j<p.size() && i!=j && !used[i] && !used[j]);\n            used[i]=used[j]=true;std::swap(p[i],p[j]);++count;\n\
    \        }\n    }\n    assert(p==q && count==t.swap_count());\n}\nint main() {\n\
    \    S pairs=0,plans=0,perms=0;\n    for(int n=0,m=1;n<=6;++n,m*=3) {\n      \
    \  auto rules=matchings(n);std::vector<V> words(m,V(n));\n        for(int u=0;u<m;++u){int\
    \ k=u;for(int i=0;i<n;++i){words[u][i]=k%3;k/=3;}}\n        for(auto& p:words)\
    \ {\n            auto d=bfs(p,rules);\n            for(auto& q:words) {\n    \
    \            ++pairs;auto it=d.find(q);auto t=T::solve(p,q);assert(bool(t)==(it!=d.end()));\n\
    \                if(!t)continue;\n                assert(t->rounds.size()==S(it->second));replay(p,q,*t);++plans;\n\
    \            }\n        }\n    }\n    for(int n=0;n<=7;++n) {\n        V p(n);std::iota(p.begin(),p.end(),0);auto\
    \ rules=matchings(n),single=rules;\n        std::erase_if(single,[](const R& a){return\
    \ a.size()!=1;});\n        const auto d=bfs(p,rules),seq=bfs(p,single);V q=p;\n\
    \        do {\n            std::vector<S> ids(q.begin(),q.end());auto t=T::from_permutation(ids);\n\
    \            ++perms;assert(t && t->rounds.size()==S(d.at(q)) && t->swap_count()==S(seq.at(q)));\n\
    \            replay(p,q,*t);\n        }while(std::next_permutation(q.begin(),q.end()));\n\
    \    }\n    assert(!T::from_permutation({0,0}) && !T::from_permutation({2,1}));\n\
    \    assert(!T::solve(V{2},V{}) && !T::solve(V{0,0,1},V{0,1,1}));\n    auto s=T::solve(std::string(\"\
    aBc\"),std::string(\"CAb\"),[](char a,char b){return (a|32)<(b|32);});\n    assert(s\
    \ && s->rounds.size()==2);\n    constexpr S n=200000;\n    V p(n);std::iota(p.begin(),p.end(),0);auto\
    \ q=p;std::rotate(q.begin(),q.begin()+1,q.end());\n    auto t=T::solve(p,q);assert(t\
    \ && t->rounds.size()==2 && t->swap_count()==n-1);replay(p,q,*t);\n    for(S i=0;i<n;++i){p[i]=int(i%2);q[i]=1-p[i];}\n\
    \    auto h=T::solve(p,q);assert(h && h->rounds.size()==1 && h->swap_count()==n/2);replay(p,q,*h);\n\
    \    std::cout<<pairs<<\" BFS word pairs, \"<<plans<<\" complete schedules; \"\
    <<perms<<\" permutation round and swap optimality checks; N=200000 passed\\n\"\
    ;\n}\n"
  dependsOn:
  - daily/algorithm/ParallelSwapRounds.hpp
  isVerificationFile: false
  path: tests/parallel_swap_rounds.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/parallel_swap_rounds.cpp
layout: document
redirect_from:
- /library/tests/parallel_swap_rounds.cpp
- /library/tests/parallel_swap_rounds.cpp.html
title: tests/parallel_swap_rounds.cpp
---
