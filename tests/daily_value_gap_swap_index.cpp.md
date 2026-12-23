---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ValueGapSwapIndex.hpp
    title: "\u73FE\u5728\u306E\u5024\u306E\u5DEE\u304C\u95BE\u5024\u4EE5\u4E0B\u306E\
      \u4EA4\u63DB\uFF08\u5230\u9054\u5224\u5B9A\u30FB\u8F9E\u66F8\u9806\u6700\u5C0F\
      \u30FB\u624B\u9806\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/ValueGapSwapIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ValueGapSwapIndex.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Each move\
    \ can swap ANY two positions if their CURRENT values differ by <= L.\nclass ValueGapSwapIndex\
    \ {\n    using S=std::size_t; using I=std::int64_t; using U=std::uint64_t;\n \
    \   std::vector<I> value_;\n    std::vector<int> jump_,depth_,pre_;\n    std::vector<int>\
    \ order_,rank_,begin_,component_,component_begin_,representative_;\n    U limit_;\n\
    \    static U gap(I lo,I hi) { return static_cast<U>(hi)-static_cast<U>(lo); }\n\
    \    template<class Seq,class Use>\n    bool match(const Seq& q,Use use) const\
    \ {\n        if(q.size()!=order_.size()) return false;\n        auto next=begin_;\n\
    \        for (S i=0;i<q.size();++i) {\n            const I x=q[i];\n         \
    \   auto it=std::lower_bound(value_.begin(),value_.end(),x);\n            if(it==value_.end()\
    \ || *it!=x) return false;\n            const S b=static_cast<S>(it-value_.begin());\n\
    \            if(component_[b]!=component_[rank_[i]] || next[b]==begin_[b+1]) return\
    \ false;\n            use(i,order_[next[b]++]);\n        }\n        return true;\n\
    \    }\npublic:\n    class Plan {\n        friend class ValueGapSwapIndex;\n \
    \       // low/high are ranks of endpoint values; mode: 0 virtual equal-label\n\
    \        // relabelling, 1 direct allowed swap, 2 chain of distinct values.\n\
    \        struct Move {int u,v,low,high,mode;};\n        int n_=0; U count_=0;\n\
    \        std::vector<int> rep_,jump_;\n        std::vector<Move> moves_;\n   \
    \ public:\n        U count() const { return count_; }\n        template<class\
    \ Emit> void for_each_swap(Emit emit) const {\n            std::vector<int> where(n_);std::iota(where.begin(),where.end(),0);\n\
    \            std::vector<int> route;\n            auto exchange=[&](int a,int\
    \ b) {emit(where[a],where[b]); std::swap(where[a],where[b]);};\n            for(auto\
    \ [u,v,l,r,mode]:moves_) {\n                if(mode==0) {std::swap(where[u],where[v]);\
    \ continue;}\n                if(mode==1) {exchange(u,v);continue;}\n        \
    \        route.clear(); route.push_back(u);\n                for(int x=l;jump_[x]<r;)\
    \ {x=jump_[x];route.push_back(rep_[x]);}\n                route.push_back(v);\n\
    \                for(S j=1;j<route.size();++j) exchange(route[j-1],route[j]);\n\
    \                for(S j=route.size()-2;j>0;--j) exchange(route[j-1],route[j]);\n\
    \            }\n        }\n    };\n\n    template<class Seq,std::integral Limit>\n\
    \        requires std::signed_integral<typename Seq::value_type> && (sizeof(typename\
    \ Seq::value_type)<=8 && sizeof(Limit)<=8)\n    ValueGapSwapIndex(const Seq& p,\
    \ Limit limit) : limit_(static_cast<U>(limit)) {\n        if constexpr(std::signed_integral<Limit>)\n\
    \            if(limit<0) throw std::invalid_argument(\"negative value gap\");\n\
    \        if(p.size()>static_cast<S>(std::numeric_limits<int>::max()))\n      \
    \      throw std::length_error(\"too many swap positions\");\n        const int\
    \ n=static_cast<int>(p.size());\n        order_.resize(n); rank_.resize(n); std::iota(order_.begin(),order_.end(),0);\n\
    \        std::sort(order_.begin(),order_.end(),[&](int a,int b){\n           \
    \ return p[a]!=p[b]?p[a]<p[b]:a<b;\n        });\n        for(int j=0;j<n;++j)\
    \ {\n            const int i=order_[j]; const I x=p[i];\n            if(value_.empty()\
    \ || x!=value_.back()) {\n                if(value_.empty() || gap(value_.back(),x)>limit_)\
    \ component_begin_.push_back(j);\n                component_.push_back(static_cast<int>(component_begin_.size()-1));\n\
    \                begin_.push_back(j);value_.push_back(x);representative_.push_back(i);\n\
    \            }\n            rank_[i]=static_cast<int>(value_.size()-1);\n    \
    \    }\n        begin_.push_back(n);component_begin_.push_back(n);\n\n       \
    \ // f(i): furthest value rank reachable in one step to the right.\n        //\
    \ View i -> f(i) as a rooted forest, with children ordered by rank.\n        const\
    \ int d=static_cast<int>(value_.size());\n        jump_.resize(d);depth_.assign(d,0);pre_.resize(d);\n\
    \        std::vector<std::vector<int>> child(d);\n        for(int i=0,j=0;i<d;++i)\
    \ {\n            j=std::max(j,i);\n            while(j+1<d && gap(value_[i],value_[j+1])<=limit_)\
    \ ++j;\n            jump_[i]=j; if(i!=j) child[j].push_back(i);\n        }\n \
    \       for(int i=d-1;i>=0;--i) if(jump_[i]!=i) depth_[i]=depth_[jump_[i]]+1;\n\
    \        int clock=0;std::vector<int> stack;\n        for(int i=0;i<d;++i) if(jump_[i]==i)\
    \ {\n            stack.push_back(i);\n            while(!stack.empty()) {\n  \
    \              int v=stack.back();stack.pop_back();pre_[v]=clock++;\n        \
    \        stack.insert(stack.end(),child[v].rbegin(),child[v].rend());\n      \
    \      }\n        }\n    }\n    template<class Seq> requires std::signed_integral<typename\
    \ Seq::value_type> && (sizeof(typename Seq::value_type)<=8)\n    bool reachable(const\
    \ Seq& q) const { return match(q,[](S,int){}); }\n\n    // Lexicographically smallest\
    \ or largest reachable array.\n    std::vector<I> lexicographic(bool largest=false)\
    \ const {\n        auto next=component_begin_;\n        std::vector<I> out;out.reserve(order_.size());\n\
    \        for(int b:rank_) {\n            int c=component_[b];\n            const\
    \ int pos=largest?--next[c+1]:next[c]++;\n            out.push_back(value_[rank_[order_[pos]]]);\n\
    \        }\n        return out;\n    }\n    // Return a compact executable witness.\
    \ Its length need NOT be the minimum.\n    template<class Seq> requires std::signed_integral<typename\
    \ Seq::value_type> && (sizeof(typename Seq::value_type)<=8)\n    std::optional<Plan>\
    \ plan(const Seq& q) const {\n        Plan out;out.n_=static_cast<int>(order_.size());out.rep_=representative_;out.jump_=jump_;\n\
    \        std::vector<int> at(order_.size()),where(order_.size());\n        std::iota(at.begin(),at.end(),0);where=at;\n\
    \        bool ok=match(q,[&](S i,int v) {\n            int u=at[i]; if(u==v) return;\n\
    \            const int j=where[v];std::swap(at[i],at[j]);std::swap(where[u],where[v]);\n\
    \            int a=rank_[u],b=rank_[v];if(a>b){std::swap(a,b);std::swap(u,v);}\n\
    \            int mode=a==b?0:gap(value_[a],value_[b])<=limit_?1:2;\n         \
    \   out.moves_.push_back({u,v,a,b,mode});\n            if(mode!=0) {\n       \
    \         // At depth[b], the ancestor of a is before b exactly when\n       \
    \         // pre[a] < pre[b]. In that case one more greedy hop is needed.\n  \
    \              const int hops=depth_[a]-depth_[b]+static_cast<int>(pre_[a]<pre_[b]);\n\
    \                out.count_+=2*static_cast<U>(hops)-1;\n            }\n      \
    \  });\n        if(!ok) return std::nullopt;\n        return out;\n    }\n};\n\
    \n} // namespace eez::daily\n#line 2 \"tests/daily_value_gap_swap_index.cpp\"\n\
    #include <cassert>\n#include <iostream>\n#include <map>\n#include <queue>\n#include\
    \ <random>\n\nusing I=std::int64_t;using U=std::uint64_t;using A=std::vector<I>;\n\
    using eez::daily::ValueGapSwapIndex;\nstatic std::size_t checks=0;\nstatic bool\
    \ legal(I x,I y,U k) {\n    if(x>y)std::swap(x,y);\n    if(x>=0 || y<0)return\
    \ static_cast<U>(y-x)<=k;\n    return static_cast<U>(y)+static_cast<U>(-(x+1))+1<=k;\n\
    }\nstatic std::map<A,int> bfs(const A& p,U k) {\n    std::map<A,int> d{{p,0}};std::queue<A>\
    \ que;que.push(p);\n    while(!que.empty()){\n        A x=que.front();que.pop();auto\
    \ w=d.at(x);\n        for(std::size_t i=0;i<x.size();++i)for(std::size_t j=i+1;j<x.size();++j)\n\
    \            if(x[i]!=x[j] && legal(x[i],x[j],k)) {\n                std::swap(x[i],x[j]);if(d.emplace(x,w+1).second)que.push(x);std::swap(x[i],x[j]);\n\
    \            }\n    }\n    return d;\n}\nstatic void check(const ValueGapSwapIndex&\
    \ idx,A p,const A& q,U k,int d){\n    ++checks;assert(idx.reachable(q)==(d>=0));auto\
    \ plan=idx.plan(q);assert(bool(plan)==(d>=0));\n    if(!plan)return;\n    U count=0;\n\
    \    plan->for_each_swap([&](int i,int j){\n        assert(i!=j && p.at(i)!=p.at(j)\
    \ && legal(p.at(i),p.at(j),k));\n        std::swap(p[i],p[j]);++count;\n    });\n\
    \    assert(count==plan->count() && count>=static_cast<U>(d) && p==q);\n}\nstatic\
    \ std::vector<A> words(int n){\n    std::vector<A> all(1);\n    for(int i=0;i<n;++i)\
    \ {\n        std::vector<A> next;\n        for(auto a:all)for(auto x:{-2,0,1}){a.push_back(x);next.push_back(a);a.pop_back();}\n\
    \        all=std::move(next);\n    }return all;\n}\nint main(){\n for(int n=0;n<=4;n++){\n\
    \    auto w=words(n);\n    for(const auto& p:w)for(U k:{0u,1u,2u,3u}){\n     \
    \   auto d=bfs(p,k);ValueGapSwapIndex idx(p,k);\n        assert(idx.lexicographic()==d.begin()->first\
    \ && idx.lexicographic(true)==d.rbegin()->first);\n        for(const auto& q:w)check(idx,p,q,k,d.contains(q)?d.at(q):-1);\n\
    \    }\n }\n std::mt19937 rng(41212);\n for(int t=0;t<700;t++){\n    int n=4+rng()%5;A\
    \ p(n);for(auto& x:p)x=int(rng()%8)-4;U k=rng()%6;\n    auto d=bfs(p,k);ValueGapSwapIndex\
    \ idx(p,k);\n    assert(idx.lexicographic()==d.begin()->first && idx.lexicographic(true)==d.rbegin()->first);\n\
    \    int cap=80;for(const auto& [q,l]:d){check(idx,p,q,k,l);if(!--cap)break;}\n\
    \    auto q=p;std::shuffle(q.begin(),q.end(),rng);check(idx,p,q,k,d.contains(q)?d.at(q):-1);\n\
    \ }\n constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \ for(const A& p:std::vector<A>{{lo,hi},{lo,-1,0,hi},{lo,lo+1,hi-1,hi},{lo,hi,lo,hi}}){\n\
    \    for(U k:std::vector<U>{0,1,static_cast<U>(hi),U(1)<<63,~U(0)-1,~U(0)}){\n\
    \        auto d=bfs(p,k);ValueGapSwapIndex idx(p,k);\n        assert(idx.lexicographic()==d.begin()->first\
    \ && idx.lexicographic(true)==d.rbegin()->first);\n        A q=p;std::sort(q.begin(),q.end());do{check(idx,p,q,k,d.contains(q)?d.at(q):-1);}while(std::next_permutation(q.begin(),q.end()));\n\
    \    }\n }\n std::vector<int> other{2,1,3};ValueGapSwapIndex z(other,3);\n assert(!z.plan(std::vector<long\
    \ long>{3,2}));assert(!z.reachable(std::vector<long long>{3,0,2}));\n bool bad=false;try\
    \ {(void)ValueGapSwapIndex(other,-1);}catch(const std::invalid_argument&){bad=true;}assert(bad);\n\
    \ constexpr int n=200000;A p(n),q;std::iota(p.begin(),p.end(),0);q=p;std::reverse(q.begin(),q.end());\n\
    \ ValueGapSwapIndex idx(p,1);auto plan=idx.plan(q);\n assert(plan && plan->count()==U(n)*(n-1)/2\
    \ && idx.lexicographic(true)==q);\n // One endpoint transposition only: shortest\
    \ bridge = 2*d-1 swaps where\n // d is the shortest path in the value graph. Check\
    \ using direct value BFS.\n for(int t=0;t<350;++t){\n    int s=2+int(rng()%25);\
    \ A a(s); for(int i=1;i<s;++i)a[i]=a[i-1]+1+int(rng()%6);\n    U k=1+rng()%16;\
    \ ValueGapSwapIndex ix(a,k);\n    for(int i=0;i<s;++i){\n        std::vector<int>\
    \ d(s,-1);std::queue<int> que;d[i]=0;que.push(i);\n        while(!que.empty()){int\
    \ x=que.front();que.pop();\n            for(int j=0;j<s;++j)if(d[j]<0 && legal(a[x],a[j],k)){d[j]=d[x]+1;que.push(j);}}\n\
    \        for(int j=i+1;j<s;++j){auto target=a;std::swap(target[i],target[j]);auto\
    \ pl=ix.plan(target);\n            assert(bool(pl)==(d[j]>=0));if(pl)assert(pl->count()==U(2*d[j]-1));}\n\
    \    }\n }\n ValueGapSwapIndex generous(p,50000);\n auto short_plan=generous.plan(q);\
    \ assert(short_plan && short_plan->count()<800000);\n std::cout<<checks<<\" BFS\
    \ reachability/distance/witness checks, 200k plan represents \"<<plan->count()<<\"\
    \ swaps, larger threshold \"<<short_plan->count()<<\" swaps\\n\";\n}\n"
  code: "#include \"../daily/algorithm/ValueGapSwapIndex.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <map>\n#include <queue>\n#include <random>\n\nusing\
    \ I=std::int64_t;using U=std::uint64_t;using A=std::vector<I>;\nusing eez::daily::ValueGapSwapIndex;\n\
    static std::size_t checks=0;\nstatic bool legal(I x,I y,U k) {\n    if(x>y)std::swap(x,y);\n\
    \    if(x>=0 || y<0)return static_cast<U>(y-x)<=k;\n    return static_cast<U>(y)+static_cast<U>(-(x+1))+1<=k;\n\
    }\nstatic std::map<A,int> bfs(const A& p,U k) {\n    std::map<A,int> d{{p,0}};std::queue<A>\
    \ que;que.push(p);\n    while(!que.empty()){\n        A x=que.front();que.pop();auto\
    \ w=d.at(x);\n        for(std::size_t i=0;i<x.size();++i)for(std::size_t j=i+1;j<x.size();++j)\n\
    \            if(x[i]!=x[j] && legal(x[i],x[j],k)) {\n                std::swap(x[i],x[j]);if(d.emplace(x,w+1).second)que.push(x);std::swap(x[i],x[j]);\n\
    \            }\n    }\n    return d;\n}\nstatic void check(const ValueGapSwapIndex&\
    \ idx,A p,const A& q,U k,int d){\n    ++checks;assert(idx.reachable(q)==(d>=0));auto\
    \ plan=idx.plan(q);assert(bool(plan)==(d>=0));\n    if(!plan)return;\n    U count=0;\n\
    \    plan->for_each_swap([&](int i,int j){\n        assert(i!=j && p.at(i)!=p.at(j)\
    \ && legal(p.at(i),p.at(j),k));\n        std::swap(p[i],p[j]);++count;\n    });\n\
    \    assert(count==plan->count() && count>=static_cast<U>(d) && p==q);\n}\nstatic\
    \ std::vector<A> words(int n){\n    std::vector<A> all(1);\n    for(int i=0;i<n;++i)\
    \ {\n        std::vector<A> next;\n        for(auto a:all)for(auto x:{-2,0,1}){a.push_back(x);next.push_back(a);a.pop_back();}\n\
    \        all=std::move(next);\n    }return all;\n}\nint main(){\n for(int n=0;n<=4;n++){\n\
    \    auto w=words(n);\n    for(const auto& p:w)for(U k:{0u,1u,2u,3u}){\n     \
    \   auto d=bfs(p,k);ValueGapSwapIndex idx(p,k);\n        assert(idx.lexicographic()==d.begin()->first\
    \ && idx.lexicographic(true)==d.rbegin()->first);\n        for(const auto& q:w)check(idx,p,q,k,d.contains(q)?d.at(q):-1);\n\
    \    }\n }\n std::mt19937 rng(41212);\n for(int t=0;t<700;t++){\n    int n=4+rng()%5;A\
    \ p(n);for(auto& x:p)x=int(rng()%8)-4;U k=rng()%6;\n    auto d=bfs(p,k);ValueGapSwapIndex\
    \ idx(p,k);\n    assert(idx.lexicographic()==d.begin()->first && idx.lexicographic(true)==d.rbegin()->first);\n\
    \    int cap=80;for(const auto& [q,l]:d){check(idx,p,q,k,l);if(!--cap)break;}\n\
    \    auto q=p;std::shuffle(q.begin(),q.end(),rng);check(idx,p,q,k,d.contains(q)?d.at(q):-1);\n\
    \ }\n constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \ for(const A& p:std::vector<A>{{lo,hi},{lo,-1,0,hi},{lo,lo+1,hi-1,hi},{lo,hi,lo,hi}}){\n\
    \    for(U k:std::vector<U>{0,1,static_cast<U>(hi),U(1)<<63,~U(0)-1,~U(0)}){\n\
    \        auto d=bfs(p,k);ValueGapSwapIndex idx(p,k);\n        assert(idx.lexicographic()==d.begin()->first\
    \ && idx.lexicographic(true)==d.rbegin()->first);\n        A q=p;std::sort(q.begin(),q.end());do{check(idx,p,q,k,d.contains(q)?d.at(q):-1);}while(std::next_permutation(q.begin(),q.end()));\n\
    \    }\n }\n std::vector<int> other{2,1,3};ValueGapSwapIndex z(other,3);\n assert(!z.plan(std::vector<long\
    \ long>{3,2}));assert(!z.reachable(std::vector<long long>{3,0,2}));\n bool bad=false;try\
    \ {(void)ValueGapSwapIndex(other,-1);}catch(const std::invalid_argument&){bad=true;}assert(bad);\n\
    \ constexpr int n=200000;A p(n),q;std::iota(p.begin(),p.end(),0);q=p;std::reverse(q.begin(),q.end());\n\
    \ ValueGapSwapIndex idx(p,1);auto plan=idx.plan(q);\n assert(plan && plan->count()==U(n)*(n-1)/2\
    \ && idx.lexicographic(true)==q);\n // One endpoint transposition only: shortest\
    \ bridge = 2*d-1 swaps where\n // d is the shortest path in the value graph. Check\
    \ using direct value BFS.\n for(int t=0;t<350;++t){\n    int s=2+int(rng()%25);\
    \ A a(s); for(int i=1;i<s;++i)a[i]=a[i-1]+1+int(rng()%6);\n    U k=1+rng()%16;\
    \ ValueGapSwapIndex ix(a,k);\n    for(int i=0;i<s;++i){\n        std::vector<int>\
    \ d(s,-1);std::queue<int> que;d[i]=0;que.push(i);\n        while(!que.empty()){int\
    \ x=que.front();que.pop();\n            for(int j=0;j<s;++j)if(d[j]<0 && legal(a[x],a[j],k)){d[j]=d[x]+1;que.push(j);}}\n\
    \        for(int j=i+1;j<s;++j){auto target=a;std::swap(target[i],target[j]);auto\
    \ pl=ix.plan(target);\n            assert(bool(pl)==(d[j]>=0));if(pl)assert(pl->count()==U(2*d[j]-1));}\n\
    \    }\n }\n ValueGapSwapIndex generous(p,50000);\n auto short_plan=generous.plan(q);\
    \ assert(short_plan && short_plan->count()<800000);\n std::cout<<checks<<\" BFS\
    \ reachability/distance/witness checks, 200k plan represents \"<<plan->count()<<\"\
    \ swaps, larger threshold \"<<short_plan->count()<<\" swaps\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/ValueGapSwapIndex.hpp
  isVerificationFile: false
  path: tests/daily_value_gap_swap_index.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_value_gap_swap_index.cpp
layout: document
redirect_from:
- /library/tests/daily_value_gap_swap_index.cpp
- /library/tests/daily_value_gap_swap_index.cpp.html
title: tests/daily_value_gap_swap_index.cpp
---
