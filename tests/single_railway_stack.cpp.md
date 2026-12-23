---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SingleRailwayStack.hpp
    title: "1 \u672C\u306E\u30B9\u30BF\u30C3\u30AF\u3092\u901A\u3057\u305F\u5217\u306E\
      \u4E26\u3079\u66FF\u3048\uFF08\u91CD\u8907\u30FB\u6700\u5C0F\u5BB9\u91CF\u30FB\
      \u6570\u3048\u4E0A\u3052\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/SingleRailwayStack.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRailwayStack.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <map>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Read P left-to-right into ONE stack, pop it to\
    \ emit Q. Schedules distinguish\n// push/pop decisions, not arbitrary labelings\
    \ of equal occurrences.\nclass SingleRailwayStack {\n    using S=std::size_t;\n\
    \    using U=std::uint32_t;\n    using V=std::vector<S>;\npublic:\n    static\
    \ constexpr S max_duplicate_length=160;\n    enum class State { feasible, infeasible,\
    \ unknown };\n    enum class Action { push, pop };\n    struct Step { Action action;\
    \ S source_id; };\n    struct Result {\n        State state=State::unknown;\n\
    \        std::optional<S> min_peak;\n        std::optional<U> count_mod;\n   \
    \     S witness_peak=0;\n        std::vector<Step> witness; // empty for unknown\
    \ or impossible\n        std::optional<bool> fits_capacity(S capacity) const {\n\
    \            if (state==State::infeasible) return false;\n            if (min_peak)\
    \ return *min_peak<=capacity;\n            if (state==State::feasible && capacity>=witness_peak)\
    \ return true;\n            if (state==State::feasible && !capacity && !witness.empty())\
    \ return false;\n            return std::nullopt;\n        }\n    };\n\nprivate:\n\
    \    static Result no() {Result r;r.state=State::infeasible;r.count_mod=0;return\
    \ r;}\n    static void modulus(U mod) {\n        if (!mod) throw std::invalid_argument(\"\
    SingleRailwayStack: positive modulus required\");\n    }\n    struct Cell {U ways=0;std::uint8_t\
    \ peak=255,cut=0;};\n    static Result duplicate_dp(const V& p,const V& q,U mod)\
    \ {\n        const S n=p.size();\n        // (length,i,j): P[i,i+len), Q[j,j+len);\
    \ i>=j in this recurrence.\n        // Flat triangular slices; the universal empty\
    \ interval has one schedule.\n        std::vector<S> base(n+1); S total=0;\n \
    \       for (S len=1;len<=n;++len) {\n            base[len]=total;const S m=n-len+1;total+=m*(m+1)/2;\n\
    \        }\n        std::vector<Cell> dp(total);\n        const Cell empty{U(1%mod),0,0};\n\
    \        auto idx=[&](S len,S i,S j){return base[len]+i*(i+1)/2+j;};\n       \
    \ auto get=[&](S len,S i,S j)->const Cell&{return len?dp[idx(len,i,j)]:empty;};\n\
    \        for(S len=1;len<=n;++len) for(S i=0;i+len<=n;++i) for(S j=0;j<=i;++j)\
    \ {\n            Cell& c=dp[idx(len,i,j)];\n            for(S k=0;k<len;++k) if(p[i]==q[j+k])\
    \ {\n                const auto& a=get(k,i+1,j); if(a.peak==255)continue;\n  \
    \              const auto& b=get(len-k-1,i+k+1,j+k+1);if(b.peak==255)continue;\n\
    \                const int h=std::max(1+int(a.peak),int(b.peak));\n          \
    \      if(h<c.peak){c.peak=std::uint8_t(h);c.cut=std::uint8_t(k);}\n         \
    \       c.ways=U((std::uint64_t(a.ways)*b.ways+c.ways)%mod);\n            }\n\
    \        }\n        const auto& root=get(n,0,0);\n        if(root.peak==255)return\
    \ no();\n        Result r;r.state=State::feasible;r.min_peak=r.witness_peak=root.peak;r.count_mod=root.ways;\n\
    \        auto emit=[&](auto&& self,S len,S i,S j)->void {\n            if(!len)return;\n\
    \            S k=get(len,i,j).cut;\n            r.witness.push_back({Action::push,i});\n\
    \            self(self,k,i+1,j);\n            r.witness.push_back({Action::pop,i});\n\
    \            self(self,len-k-1,i+k+1,j+k+1);\n        };\n        emit(emit,n,0,0);return\
    \ r;\n    }\n\n    static Result greedy_duplicates(const V& p,const V& q) {\n\
    \        Result r;V stack;S j=0;\n        for(S i=0;i<p.size();++i) {\n      \
    \      stack.push_back(i);r.witness.push_back({Action::push,i});\n           \
    \ r.witness_peak=std::max(r.witness_peak,stack.size());\n            while(!stack.empty()\
    \ && p[stack.back()]==q[j]) {\n                r.witness.push_back({Action::pop,stack.back()});stack.pop_back();++j;\n\
    \            }\n        }\n        // Greedy failure is not a proof with equal\
    \ labels.\n        if(j!=q.size())return {};\n        r.state=State::feasible;\n\
    \        if(p==q)r.min_peak=p.empty()?0:1;\n        return r; // valid upper bound,\
    \ schedule multiplicity not computed\n    }\npublic:\n    // Input is [0,n) in\
    \ increasing order. q contains the desired original IDs.\n    static Result from_permutation(const\
    \ V& q,U mod=998244353) {\n        modulus(mod);Result r;V stack;S next=0;\n \
    \       for (S want:q) {\n            if(want>=q.size())return no();\n       \
    \     while(next<=want) {stack.push_back(next);r.witness.push_back({Action::push,next++});}\n\
    \            r.witness_peak=std::max(r.witness_peak,stack.size());\n         \
    \   if(stack.empty() || stack.back()!=want)return no();\n            stack.pop_back();r.witness.push_back({Action::pop,want});\n\
    \        }\n        r.state=State::feasible;r.min_peak=r.witness_peak;r.count_mod=1%mod;return\
    \ r;\n    }\n\n    // Above the duplicate cap, a successful greedy simulation\
    \ is still a\n    // certificate of feasibility; its failure returns unknown,\
    \ not infeasible.\n    template<class Seq,class Compare=std::less<>>\n    static\
    \ Result solve(const Seq& p,const Seq& q,U mod=998244353,S duplicate_limit=96,Compare\
    \ cmp={}) {\n        modulus(mod);const S n=p.size();\n        if(q.size()!=n)return\
    \ no();\n        std::map<typename Seq::value_type,S,Compare> id(cmp);\n     \
    \   V a,b,need;\n        for(const auto& x:p) {\n            auto [it,fresh]=id.try_emplace(x,id.size());\n\
    \            if(fresh) need.push_back(0);\n            a.push_back(it->second);++need[it->second];\n\
    \        }\n        for(const auto& x:q) {\n            auto it=id.find(x);\n\
    \            if(it==id.end() || !need[it->second])return no();\n            b.push_back(it->second);--need[it->second];\n\
    \        }\n        if(id.size()==n)return from_permutation(b,mod); // first-seen\
    \ IDs = source IDs\n        if(n<=std::min(duplicate_limit,max_duplicate_length))return\
    \ duplicate_dp(a,b,mod);\n        return greedy_duplicates(a,b);\n    }\n};\n\
    } // namespace eez::daily\n#line 3 \"tests/single_railway_stack.cpp\"\n#include\
    \ <cassert>\n#line 5 \"tests/single_railway_stack.cpp\"\n#include <iostream>\n\
    #include <limits>\n#line 8 \"tests/single_railway_stack.cpp\"\n#include <numeric>\n\
    #include <string>\n#line 11 \"tests/single_railway_stack.cpp\"\nusing T=eez::daily::SingleRailwayStack;\n\
    using S=std::size_t;\nusing V=std::vector<int>;\nstruct Exact {S best=std::numeric_limits<S>::max();std::uint64_t\
    \ ways=0;};\n\n// Enumerate *operations*, not decompositions of output intervals.\
    \ Different\n// physical schedules producing the same value sequence accumulate\
    \ separately.\nstd::map<V,Exact> oracle(const V& p) {\n    std::map<V,Exact> r;V\
    \ st,q;\n    auto dfs=[&](auto&& self,S i,S h)->void {\n        if(q.size()==p.size()){auto&\
    \ e=r[q];++e.ways;e.best=std::min(e.best,h);return;}\n        if(i<p.size()){st.push_back(p[i]);self(self,i+1,std::max(h,st.size()));st.pop_back();}\n\
    \        if(!st.empty()) {\n            int v=st.back();st.pop_back();q.push_back(v);self(self,i,h);q.pop_back();st.push_back(v);\n\
    \        }\n    };\n    dfs(dfs,0,0);return r;\n}\nvoid replay(const V& p,const\
    \ V& q,const T::Result& w) {\n    std::vector<S> st;V out;S next=0,high=0;\n \
    \   for(auto [op,id]:w.witness) {\n        if(op==T::Action::push) {assert(next<p.size()\
    \ && next==id);++next;st.push_back(id);high=std::max(high,st.size());}\n     \
    \   else {assert(!st.empty() && st.back()==id);st.pop_back();out.push_back(p[id]);}\n\
    \    }\n    assert(out==q && st.empty() && next==p.size() && high==w.witness_peak\
    \ && w.witness.size()==2*p.size());\n}\nint main() {\n    S pairs=0,good=0,perms=0;\n\
    \    for(int alphabet:{2,3}) for(int n=0,m=1;n<=(alphabet==2?7:5);++n,m*=alphabet)\
    \ {\n        std::vector<V> words(m,V(n));\n        for(int u=0;u<m;++u) {int\
    \ k=u;for(int j=0;j<n;++j){words[u][j]=k%alphabet;k/=alphabet;}}\n        for(int\
    \ u=0;u<m;++u) {\n            auto e=oracle(words[u]);\n            for(int v=0;v<m;++v)\
    \ {\n                const std::uint32_t mods[]={1,7,1000,std::numeric_limits<std::uint32_t>::max()};\n\
    \                const auto mod=mods[(3*u+v)%4];\n                ++pairs;auto\
    \ it=e.find(words[v]);auto w=T::solve(words[u],words[v],mod);\n              \
    \  if(it==e.end()){assert(w.state==T::State::infeasible && w.count_mod==0 && !w.min_peak\
    \ && w.fits_capacity(n)==false);continue;}\n                ++good;assert(w.state==T::State::feasible\
    \ && w.min_peak==it->second.best);\n                assert(w.count_mod==it->second.ways%mod\
    \ && w.witness_peak==*w.min_peak);\n                for(int h=0;h<=n;++h)assert(w.fits_capacity(h)==(S(h)>=it->second.best));\n\
    \                replay(words[u],words[v],w);\n            }\n        }\n    }\n\
    \    for(int n=0;n<=7;++n) {\n        V p(n);std::iota(p.begin(),p.end(),0);auto\
    \ e=oracle(p);V q=p;\n        do {\n            ++perms;std::vector<S> ids(q.begin(),q.end());auto\
    \ w=T::from_permutation(ids);\n            auto it=e.find(q);\n            if(it==e.end())assert(w.state==T::State::infeasible);\n\
    \            else {assert(it->second.ways==1 && w.count_mod==1 && w.min_peak==it->second.best);replay(p,q,w);}\n\
    \        }while(std::next_permutation(q.begin(),q.end()));\n    }\n    {\n   \
    \     V a{0,1,0,2},b{0,2,1,0};\n        auto exact=T::solve(a,b);assert(exact.state==T::State::feasible);replay(a,b,exact);\n\
    \        auto lim=T::solve(a,b,17,3);assert(lim.state==T::State::unknown && !lim.count_mod\
    \ && !lim.min_peak && !lim.fits_capacity(4));\n        V z{0,1,0,1},q{1,0,0,1};auto\
    \ g=T::solve(z,q,17,1);\n        assert(g.state==T::State::feasible && !g.count_mod\
    \ && !g.min_peak && g.fits_capacity(4)==true && !g.fits_capacity(1));\n      \
    \  replay(z,q,g);\n        assert(T::solve(V{0,0},V{0,1},7,0).state==T::State::infeasible);\n\
    \        assert(T::solve(V{0},V{0,1}).state==T::State::infeasible);\n        assert(T::from_permutation({0,0}).state==T::State::infeasible\
    \ && T::from_permutation({1}).state==T::State::infeasible);\n        bool err=false;try{(void)T::from_permutation({},0);}catch(const\
    \ std::invalid_argument&){err=true;}assert(err);\n        auto custom=T::solve(std::string(\"\
    aBA\"),std::string(\"baA\"),17,96,[](char a,char b){return (a|32)<(b|32);});\n\
    \        assert(custom.state==T::State::feasible);\n    }\n    {\n        constexpr\
    \ S n=T::max_duplicate_length;constexpr std::uint32_t mod=std::numeric_limits<std::uint32_t>::max();\n\
    \        std::vector<std::uint64_t> catalan(n+1);catalan[0]=1;\n        for(S\
    \ i=1;i<=n;++i)for(S j=0;j<i;++j)catalan[i]=(catalan[i]+catalan[j]*catalan[i-j-1])%mod;\n\
    \        V a(n,4);auto w=T::solve(a,a,mod,n);assert(w.count_mod==catalan.back()\
    \ && w.min_peak==1);replay(a,a,w);\n        a.push_back(4);auto big=T::solve(a,a,mod,std::numeric_limits<S>::max());\n\
    \        assert(!big.count_mod && big.min_peak==1 && big.state==T::State::feasible);replay(a,a,big);\n\
    \        std::vector<S> q(200000);std::iota(q.rbegin(),q.rend(),0);\n        auto\
    \ rev=T::from_permutation(q);assert(rev.count_mod==1 && rev.min_peak==q.size()\
    \ && rev.witness.size()==2*q.size());\n    }\n    std::cout<<pairs<<\" word pairs;\
    \ \"<<good<<\" optimal witnesses; \"<<perms<<\" permutation cases; duplicate cap\
    \ and N=200000 passed\\n\";\n}\n"
  code: "#include \"../daily/algorithm/SingleRailwayStack.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <iostream>\n#include <limits>\n\
    #include <map>\n#include <numeric>\n#include <string>\n#include <vector>\nusing\
    \ T=eez::daily::SingleRailwayStack;\nusing S=std::size_t;\nusing V=std::vector<int>;\n\
    struct Exact {S best=std::numeric_limits<S>::max();std::uint64_t ways=0;};\n\n\
    // Enumerate *operations*, not decompositions of output intervals. Different\n\
    // physical schedules producing the same value sequence accumulate separately.\n\
    std::map<V,Exact> oracle(const V& p) {\n    std::map<V,Exact> r;V st,q;\n    auto\
    \ dfs=[&](auto&& self,S i,S h)->void {\n        if(q.size()==p.size()){auto& e=r[q];++e.ways;e.best=std::min(e.best,h);return;}\n\
    \        if(i<p.size()){st.push_back(p[i]);self(self,i+1,std::max(h,st.size()));st.pop_back();}\n\
    \        if(!st.empty()) {\n            int v=st.back();st.pop_back();q.push_back(v);self(self,i,h);q.pop_back();st.push_back(v);\n\
    \        }\n    };\n    dfs(dfs,0,0);return r;\n}\nvoid replay(const V& p,const\
    \ V& q,const T::Result& w) {\n    std::vector<S> st;V out;S next=0,high=0;\n \
    \   for(auto [op,id]:w.witness) {\n        if(op==T::Action::push) {assert(next<p.size()\
    \ && next==id);++next;st.push_back(id);high=std::max(high,st.size());}\n     \
    \   else {assert(!st.empty() && st.back()==id);st.pop_back();out.push_back(p[id]);}\n\
    \    }\n    assert(out==q && st.empty() && next==p.size() && high==w.witness_peak\
    \ && w.witness.size()==2*p.size());\n}\nint main() {\n    S pairs=0,good=0,perms=0;\n\
    \    for(int alphabet:{2,3}) for(int n=0,m=1;n<=(alphabet==2?7:5);++n,m*=alphabet)\
    \ {\n        std::vector<V> words(m,V(n));\n        for(int u=0;u<m;++u) {int\
    \ k=u;for(int j=0;j<n;++j){words[u][j]=k%alphabet;k/=alphabet;}}\n        for(int\
    \ u=0;u<m;++u) {\n            auto e=oracle(words[u]);\n            for(int v=0;v<m;++v)\
    \ {\n                const std::uint32_t mods[]={1,7,1000,std::numeric_limits<std::uint32_t>::max()};\n\
    \                const auto mod=mods[(3*u+v)%4];\n                ++pairs;auto\
    \ it=e.find(words[v]);auto w=T::solve(words[u],words[v],mod);\n              \
    \  if(it==e.end()){assert(w.state==T::State::infeasible && w.count_mod==0 && !w.min_peak\
    \ && w.fits_capacity(n)==false);continue;}\n                ++good;assert(w.state==T::State::feasible\
    \ && w.min_peak==it->second.best);\n                assert(w.count_mod==it->second.ways%mod\
    \ && w.witness_peak==*w.min_peak);\n                for(int h=0;h<=n;++h)assert(w.fits_capacity(h)==(S(h)>=it->second.best));\n\
    \                replay(words[u],words[v],w);\n            }\n        }\n    }\n\
    \    for(int n=0;n<=7;++n) {\n        V p(n);std::iota(p.begin(),p.end(),0);auto\
    \ e=oracle(p);V q=p;\n        do {\n            ++perms;std::vector<S> ids(q.begin(),q.end());auto\
    \ w=T::from_permutation(ids);\n            auto it=e.find(q);\n            if(it==e.end())assert(w.state==T::State::infeasible);\n\
    \            else {assert(it->second.ways==1 && w.count_mod==1 && w.min_peak==it->second.best);replay(p,q,w);}\n\
    \        }while(std::next_permutation(q.begin(),q.end()));\n    }\n    {\n   \
    \     V a{0,1,0,2},b{0,2,1,0};\n        auto exact=T::solve(a,b);assert(exact.state==T::State::feasible);replay(a,b,exact);\n\
    \        auto lim=T::solve(a,b,17,3);assert(lim.state==T::State::unknown && !lim.count_mod\
    \ && !lim.min_peak && !lim.fits_capacity(4));\n        V z{0,1,0,1},q{1,0,0,1};auto\
    \ g=T::solve(z,q,17,1);\n        assert(g.state==T::State::feasible && !g.count_mod\
    \ && !g.min_peak && g.fits_capacity(4)==true && !g.fits_capacity(1));\n      \
    \  replay(z,q,g);\n        assert(T::solve(V{0,0},V{0,1},7,0).state==T::State::infeasible);\n\
    \        assert(T::solve(V{0},V{0,1}).state==T::State::infeasible);\n        assert(T::from_permutation({0,0}).state==T::State::infeasible\
    \ && T::from_permutation({1}).state==T::State::infeasible);\n        bool err=false;try{(void)T::from_permutation({},0);}catch(const\
    \ std::invalid_argument&){err=true;}assert(err);\n        auto custom=T::solve(std::string(\"\
    aBA\"),std::string(\"baA\"),17,96,[](char a,char b){return (a|32)<(b|32);});\n\
    \        assert(custom.state==T::State::feasible);\n    }\n    {\n        constexpr\
    \ S n=T::max_duplicate_length;constexpr std::uint32_t mod=std::numeric_limits<std::uint32_t>::max();\n\
    \        std::vector<std::uint64_t> catalan(n+1);catalan[0]=1;\n        for(S\
    \ i=1;i<=n;++i)for(S j=0;j<i;++j)catalan[i]=(catalan[i]+catalan[j]*catalan[i-j-1])%mod;\n\
    \        V a(n,4);auto w=T::solve(a,a,mod,n);assert(w.count_mod==catalan.back()\
    \ && w.min_peak==1);replay(a,a,w);\n        a.push_back(4);auto big=T::solve(a,a,mod,std::numeric_limits<S>::max());\n\
    \        assert(!big.count_mod && big.min_peak==1 && big.state==T::State::feasible);replay(a,a,big);\n\
    \        std::vector<S> q(200000);std::iota(q.rbegin(),q.rend(),0);\n        auto\
    \ rev=T::from_permutation(q);assert(rev.count_mod==1 && rev.min_peak==q.size()\
    \ && rev.witness.size()==2*q.size());\n    }\n    std::cout<<pairs<<\" word pairs;\
    \ \"<<good<<\" optimal witnesses; \"<<perms<<\" permutation cases; duplicate cap\
    \ and N=200000 passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/SingleRailwayStack.hpp
  isVerificationFile: false
  path: tests/single_railway_stack.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/single_railway_stack.cpp
layout: document
redirect_from:
- /library/tests/single_railway_stack.cpp
- /library/tests/single_railway_stack.cpp.html
title: tests/single_railway_stack.cpp
---
