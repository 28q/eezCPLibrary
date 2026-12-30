---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/StablePartitionRounds.hpp
    title: "\u5B89\u5B9A k \u5206\u5272\u306B\u3088\u308B\u9806\u5217\u5909\u63DB\u306E\
      \u6700\u5C0F\u64CD\u4F5C\u56DE\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/StablePartitionRounds.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StablePartitionRounds.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <map>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\nnamespace eez::daily\
    \ {\n// Distinct labeled tokens: one round of stable k-way bucketing.\nclass StablePartitionRounds\
    \ {\n    using S=std::size_t;\n    std::vector<S> group_; // original ID -> monotone\
    \ target run\n    S runs_;\n    StablePartitionRounds(std::vector<S> g,S r) :\
    \ group_(std::move(g)),runs_(r) {}\npublic:\n    // q[j] is the original 0-based\
    \ ID of target token j.\n    static std::optional<StablePartitionRounds> from_permutation(const\
    \ std::vector<S>& q) {\n        const S n=q.size();\n        std::vector<S> g(n,n);\n\
    \        S r=0;\n        for (S j=0;j<n;++j) {\n            const S x=q[j];\n\
    \            if (x>=n || g[x]!=n) return std::nullopt;\n            if (!j ||\
    \ q[j-1]>x) ++r;\n            g[x]=r-1;\n        }\n        return StablePartitionRounds(std::move(g),r);\n\
    \    }\n    // Duplicate or mismatched keys are invalid; this does not solve the\n\
    \    // unlabeled duplicate-valued version of the problem.\n    template<class\
    \ Seq,class Compare=std::less<>>\n    static std::optional<StablePartitionRounds>\
    \ from_sequences(const Seq& p,const Seq& q,Compare cmp={}) {\n        const S\
    \ n=p.size();\n        if (q.size()!=n) return std::nullopt;\n        std::map<typename\
    \ Seq::value_type,S,Compare> id(cmp);\n        S i=0;\n        for (const auto&\
    \ x : p) if (!id.try_emplace(x,i++).second) return std::nullopt;\n        std::vector<S>\
    \ target; target.reserve(n);\n        for (const auto& x : q) {\n            auto\
    \ it=id.find(x); if (it==id.end()) return std::nullopt;\n            target.push_back(it->second);\n\
    \        }\n        return from_permutation(target);\n    }\n    S rising_runs()\
    \ const { return runs_; }\n    const std::vector<S>& run_of_source() const { return\
    \ group_; }\n    // At k=0 or 1, only the zero-round identity is possible.\n \
    \   std::optional<S> min_rounds(S k=2) const {\n        if (runs_<=1) return 0;\n\
    \        if (k<2) return std::nullopt;\n        S r=0;\n        for (S x=runs_-1;x;x/=k)\
    \ ++r;\n        return r;\n    }\n    // Minimum POSITIVE k that suffices in at\
    \ most d rounds.\n    std::optional<S> min_buckets(S d) const {\n        if (runs_<=1)\
    \ return 1;\n        if (d==0) return std::nullopt;\n        S lo=2,hi=runs_;\n\
    \        while (lo<hi) {\n            const S k=lo+(hi-lo)/2;\n            if\
    \ (*min_rounds(k)<=d) hi=k; else lo=k+1;\n        }\n        return lo;\n    }\n\
    \    class Plan {\n        friend class StablePartitionRounds;\n        std::vector<S>\
    \ g_, power_; // least-significant digit first\n        S runs_,k_;\n        Plan(const\
    \ StablePartitionRounds& t,S k) : g_(t.group_),runs_(t.runs_),k_(k) {\n      \
    \      if (runs_<=1) return;\n            for (S p=1;;) {\n                power_.push_back(p);\n\
    \                if (p>(runs_-1)/k) break;\n                p*=k;\n          \
    \  }\n        }\n    public:\n        S rounds() const { return power_.size();\
    \ }\n        // An original ID always refers to the same token.\n        S bucket(S\
    \ original_id,S round) const {\n            return (g_.at(original_id)/power_.at(round))%k_;\n\
    \        }\n        std::vector<S> order_after(S completed) const {\n        \
    \    if (completed>rounds()) throw std::out_of_range(\"stable partition round\"\
    );\n            if (g_.empty()) return {};\n            const S mod=completed==rounds()?runs_:power_[completed];\n\
    \            std::vector<S> next(mod),out(g_.size());\n            for (S x:g_)\
    \ ++next[x%mod];\n            S sum=0;\n            for (auto& count:next) {const\
    \ S old=count;count=sum;sum+=old;}\n            for (S i=0;i<g_.size();++i) out[next[g_[i]%mod]++]=i;\n\
    \            return out;\n        }\n        // Colors indexed by position immediately\
    \ before this round.\n        std::vector<S> labels(S round) const {\n       \
    \     if (round>=rounds()) throw std::out_of_range(\"stable partition round\"\
    );\n            auto a=order_after(round);\n            for (auto& i:a) i=bucket(i,round);\n\
    \            return a;\n        }\n    };\n    std::optional<Plan> plan(S k=2)\
    \ const {\n        if (!min_rounds(k)) return std::nullopt;\n        return Plan(*this,k);\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"tests/stable_partition_rounds.cpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <iostream>\n#include <limits>\n\
    #line 7 \"tests/stable_partition_rounds.cpp\"\n#include <numeric>\n#include <queue>\n\
    #include <set>\n#include <string>\n#line 12 \"tests/stable_partition_rounds.cpp\"\
    \nusing T=eez::daily::StablePartitionRounds;\nusing S=std::size_t;\nusing V=std::vector<S>;\n\
    \nstd::map<V,int> oracle(S n,S k) {\n    V start(n); std::iota(start.begin(),start.end(),0);\n\
    \    // Enumerate every assignment in CURRENT position order, then stably\n  \
    \  // concatenate buckets by literal loops, independently of the run formula.\n\
    \    std::set<V> steps;\n    V colors(n);\n    auto rec=[&](auto&& self,S i)->void\
    \ {\n        if (i!=n) { for(S c=0;c<k;++c){colors[i]=c;self(self,i+1);} return;\
    \ }\n        V step;\n        for (S c=0;c<k;++c) for (S j=0;j<n;++j) if(colors[j]==c)\
    \ step.push_back(j);\n        if(step.size()==n) steps.insert(step);\n    };\n\
    \    rec(rec,0);\n    std::map<V,int> d{{start,0}}; std::queue<V> todo; todo.push(start);\n\
    \    while(!todo.empty()) {\n        V a=todo.front();todo.pop(); int nd=d.at(a)+1;\n\
    \        for(const auto& step:steps) {\n            V b(n);for(S j=0;j<n;++j)\
    \ b[j]=a[step[j]];\n            if(d.emplace(b,nd).second) todo.push(b);\n   \
    \     }\n    }\n    return d;\n}\n\nvoid replay(const T::Plan& plan,const V& target,S\
    \ k) {\n    V a(target.size());std::iota(a.begin(),a.end(),0);\n    assert(a==plan.order_after(0));\n\
    \    for (S t=0;t<plan.rounds();++t) {\n        V label=plan.labels(t);\n    \
    \    std::map<S,V> bucket;\n        for (S i=0;i<a.size();++i) {\n           \
    \ assert(label[i]==plan.bucket(a[i],t) && label[i]<k);\n            bucket[label[i]].push_back(a[i]);\n\
    \        }\n        a.clear();\n        for (auto& [c,v]:bucket) { (void)c; a.insert(a.end(),v.begin(),v.end());\
    \ }\n        assert(a==plan.order_after(t+1));\n    }\n    assert(a==target);\n\
    }\nint main() {\n    S cases=0,plans=0;\n    for(S n=0;n<=6;++n) {\n        std::vector<std::map<V,int>>\
    \ d;\n        for(S k=0;k<=4;++k) d.push_back(oracle(n,k));\n        V target(n);std::iota(target.begin(),target.end(),0);\n\
    \        do {\n            T t=T::from_permutation(target).value();\n        \
    \    for (S k=0;k<=4;++k) {\n                auto it=d[k].find(target);bool ok=it!=d[k].end();++cases;\n\
    \                auto c=t.min_rounds(k);auto w=t.plan(k);\n                assert(bool(c)==ok\
    \ && bool(w)==ok);\n                if(ok) {assert(*c==S(it->second) && w->rounds()==*c);replay(*w,target,k);++plans;}\n\
    \            }\n            for(S l=0;l<=6;++l) {\n                auto k=t.min_buckets(l);\n\
    \                if(!k) {assert(l==0 && t.rising_runs()>1);continue;}\n      \
    \          assert(*k>=1 && *t.min_rounds(*k)<=l);\n                if(*k>1) {auto\
    \ prev=t.min_rounds(*k-1); assert(!prev || *prev>l);}\n            }\n       \
    \ }while(std::next_permutation(target.begin(),target.end()));\n    }\n    assert(!T::from_permutation({0,0})\
    \ && !T::from_permutation({2,0}));\n    assert(!T::from_sequences(std::string(\"\
    aa\"),std::string(\"aa\")));\n    assert(!T::from_sequences(std::string(\"ab\"\
    ),std::string(\"aa\")));\n    assert(!T::from_sequences(std::string(\"ab\"),std::string(\"\
    ac\")));\n    assert(!T::from_sequences(std::string(\"ab\"),std::string(\"a\"\
    )));\n    auto s=T::from_sequences(std::string(\"Abc\"),std::string(\"cbA\"),[](char\
    \ a,char b){return (a|32)<(b|32);});\n    assert(s && s->min_rounds()==2 && s->min_buckets(1)==3);\n\
    \    auto exception=[](auto f) { try {f();}catch(const std::out_of_range&){return\
    \ true;}return false;};\n    auto z=T::from_permutation({})->plan(0).value();\n\
    \    assert(exception([&]{(void)z.labels(0);}) && exception([&]{(void)z.bucket(0,0);}));\n\
    \    assert(exception([&]{(void)z.order_after(1);}));\n    constexpr S n=200000;\n\
    \    V rev(n); std::iota(rev.rbegin(),rev.rend(),0);\n    T t=T::from_permutation(rev).value();\n\
    \    assert(t.rising_runs()==n && t.min_rounds(2)==18 && t.min_buckets(1)==n);\n\
    \    auto b=t.plan(2).value();replay(b,rev,2);\n    auto big=t.plan(std::numeric_limits<S>::max()).value();\n\
    \    assert(big.rounds()==1);replay(big,rev,std::numeric_limits<S>::max());\n\
    \    std::cout<<cases<<\" BFS distance comparisons; \"<<plans<<\" complete plans\
    \ replayed; N=200000, SIZE_MAX passed\\n\";\n}\n"
  code: "#include \"../daily/algorithm/StablePartitionRounds.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <iostream>\n#include <limits>\n#include <map>\n#include\
    \ <numeric>\n#include <queue>\n#include <set>\n#include <string>\n#include <vector>\n\
    using T=eez::daily::StablePartitionRounds;\nusing S=std::size_t;\nusing V=std::vector<S>;\n\
    \nstd::map<V,int> oracle(S n,S k) {\n    V start(n); std::iota(start.begin(),start.end(),0);\n\
    \    // Enumerate every assignment in CURRENT position order, then stably\n  \
    \  // concatenate buckets by literal loops, independently of the run formula.\n\
    \    std::set<V> steps;\n    V colors(n);\n    auto rec=[&](auto&& self,S i)->void\
    \ {\n        if (i!=n) { for(S c=0;c<k;++c){colors[i]=c;self(self,i+1);} return;\
    \ }\n        V step;\n        for (S c=0;c<k;++c) for (S j=0;j<n;++j) if(colors[j]==c)\
    \ step.push_back(j);\n        if(step.size()==n) steps.insert(step);\n    };\n\
    \    rec(rec,0);\n    std::map<V,int> d{{start,0}}; std::queue<V> todo; todo.push(start);\n\
    \    while(!todo.empty()) {\n        V a=todo.front();todo.pop(); int nd=d.at(a)+1;\n\
    \        for(const auto& step:steps) {\n            V b(n);for(S j=0;j<n;++j)\
    \ b[j]=a[step[j]];\n            if(d.emplace(b,nd).second) todo.push(b);\n   \
    \     }\n    }\n    return d;\n}\n\nvoid replay(const T::Plan& plan,const V& target,S\
    \ k) {\n    V a(target.size());std::iota(a.begin(),a.end(),0);\n    assert(a==plan.order_after(0));\n\
    \    for (S t=0;t<plan.rounds();++t) {\n        V label=plan.labels(t);\n    \
    \    std::map<S,V> bucket;\n        for (S i=0;i<a.size();++i) {\n           \
    \ assert(label[i]==plan.bucket(a[i],t) && label[i]<k);\n            bucket[label[i]].push_back(a[i]);\n\
    \        }\n        a.clear();\n        for (auto& [c,v]:bucket) { (void)c; a.insert(a.end(),v.begin(),v.end());\
    \ }\n        assert(a==plan.order_after(t+1));\n    }\n    assert(a==target);\n\
    }\nint main() {\n    S cases=0,plans=0;\n    for(S n=0;n<=6;++n) {\n        std::vector<std::map<V,int>>\
    \ d;\n        for(S k=0;k<=4;++k) d.push_back(oracle(n,k));\n        V target(n);std::iota(target.begin(),target.end(),0);\n\
    \        do {\n            T t=T::from_permutation(target).value();\n        \
    \    for (S k=0;k<=4;++k) {\n                auto it=d[k].find(target);bool ok=it!=d[k].end();++cases;\n\
    \                auto c=t.min_rounds(k);auto w=t.plan(k);\n                assert(bool(c)==ok\
    \ && bool(w)==ok);\n                if(ok) {assert(*c==S(it->second) && w->rounds()==*c);replay(*w,target,k);++plans;}\n\
    \            }\n            for(S l=0;l<=6;++l) {\n                auto k=t.min_buckets(l);\n\
    \                if(!k) {assert(l==0 && t.rising_runs()>1);continue;}\n      \
    \          assert(*k>=1 && *t.min_rounds(*k)<=l);\n                if(*k>1) {auto\
    \ prev=t.min_rounds(*k-1); assert(!prev || *prev>l);}\n            }\n       \
    \ }while(std::next_permutation(target.begin(),target.end()));\n    }\n    assert(!T::from_permutation({0,0})\
    \ && !T::from_permutation({2,0}));\n    assert(!T::from_sequences(std::string(\"\
    aa\"),std::string(\"aa\")));\n    assert(!T::from_sequences(std::string(\"ab\"\
    ),std::string(\"aa\")));\n    assert(!T::from_sequences(std::string(\"ab\"),std::string(\"\
    ac\")));\n    assert(!T::from_sequences(std::string(\"ab\"),std::string(\"a\"\
    )));\n    auto s=T::from_sequences(std::string(\"Abc\"),std::string(\"cbA\"),[](char\
    \ a,char b){return (a|32)<(b|32);});\n    assert(s && s->min_rounds()==2 && s->min_buckets(1)==3);\n\
    \    auto exception=[](auto f) { try {f();}catch(const std::out_of_range&){return\
    \ true;}return false;};\n    auto z=T::from_permutation({})->plan(0).value();\n\
    \    assert(exception([&]{(void)z.labels(0);}) && exception([&]{(void)z.bucket(0,0);}));\n\
    \    assert(exception([&]{(void)z.order_after(1);}));\n    constexpr S n=200000;\n\
    \    V rev(n); std::iota(rev.rbegin(),rev.rend(),0);\n    T t=T::from_permutation(rev).value();\n\
    \    assert(t.rising_runs()==n && t.min_rounds(2)==18 && t.min_buckets(1)==n);\n\
    \    auto b=t.plan(2).value();replay(b,rev,2);\n    auto big=t.plan(std::numeric_limits<S>::max()).value();\n\
    \    assert(big.rounds()==1);replay(big,rev,std::numeric_limits<S>::max());\n\
    \    std::cout<<cases<<\" BFS distance comparisons; \"<<plans<<\" complete plans\
    \ replayed; N=200000, SIZE_MAX passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/StablePartitionRounds.hpp
  isVerificationFile: false
  path: tests/stable_partition_rounds.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/stable_partition_rounds.cpp
layout: document
redirect_from:
- /library/tests/stable_partition_rounds.cpp
- /library/tests/stable_partition_rounds.cpp.html
title: tests/stable_partition_rounds.cpp
---
