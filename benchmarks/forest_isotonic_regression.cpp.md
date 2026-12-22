---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/optimization/ForestIsotonicRegression.hpp
    title: "\u6839\u4ED8\u304D\u68EE\u306E\u91CD\u307F\u4ED8\u304D L1 \u5358\u8ABF\
      \u56DE\u5E30"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/optimization/ForestIsotonicRegression.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/ForestIsotonicRegression.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\nclass ForestIsotonicRegression {\n\
    public:\n    using Coordinate=std::int64_t;\n    using Weight=std::uint64_t;\n\
    \    using Cost=__uint128_t;\n    struct Vertex {\n        int parent=-1;\n  \
    \      Coordinate gap=0;\n        Coordinate lower=std::numeric_limits<Coordinate>::min();\n\
    \        Coordinate upper=std::numeric_limits<Coordinate>::max();\n    };\n  \
    \  struct Observation {\n        int vertex;\n        Coordinate target;\n   \
    \     Weight below=1,above=1;\n    };\n    struct Result {\n        std::vector<Coordinate>\
    \ labels;\n        std::optional<Cost> cost;\n    };\n\nprivate:\n    using I=std::int64_t;\n\
    \    using W=__int128_t;\n    using U=Cost;\n    using Id=std::uint32_t;\n   \
    \ static constexpr Id none=std::numeric_limits<Id>::max();\n\n    class Heaps\
    \ {\n        struct Node { W x=0; U mass=0; Id l=0,r=0; unsigned rank=0; };\n\
    \        std::vector<Node> a_;\n    public:\n        explicit Heaps(std::size_t\
    \ n) {\n            a_.reserve(n+1);\n            a_.emplace_back();\n       \
    \ }\n        Id merge(Id a,Id b) {\n            if(!a||!b)return a?a:b;\n    \
    \        if(a_[b].x<a_[a].x)std::swap(a,b);\n            a_[a].r=merge(a_[a].r,b);\n\
    \            if(a_[a_[a].l].rank<a_[a_[a].r].rank)std::swap(a_[a].l,a_[a].r);\n\
    \            a_[a].rank=a_[a_[a].r].rank+1;\n            return a;\n        }\n\
    \        Id insert(Id root,W x,U mass) {\n            if(!mass)return root;\n\
    \            const auto i=static_cast<Id>(a_.size());\n            a_.push_back({x,mass,0,0,1});\n\
    \            return merge(root,i);\n        }\n        W trim_left(Id& root,U\
    \ mass,W lowest) {\n            W threshold=lowest;\n            while(mass){\n\
    \                auto& v=a_[root];\n                threshold=v.x;\n         \
    \       if(v.mass>mass){v.mass-=mass;break;}\n                mass-=v.mass;\n\
    \                root=merge(v.l,v.r);\n            }\n            return threshold;\n\
    \        }\n        void clip_to_lower(Id& root,W lower) {\n            Id spare=0;\n\
    \            U mass=0;\n            while(root&&a_[root].x<lower){\n         \
    \       spare=root;\n                const auto v=a_[root];\n                mass+=v.mass;\n\
    \                root=merge(v.l,v.r);\n            }\n            if(spare){\n\
    \                a_[spare]={lower,mass,0,0,1};\n                root=merge(root,spare);\n\
    \            }\n        }\n    };\n\npublic:\n    // nullopt means infeasible;\
    \ a missing Result::cost means the exact cost exceeds uint128.\n    static std::optional<Result>\
    \ solve(std::span<const Vertex> vertices,\n                                  \
    \     std::span<const Observation> observations) {\n        const std::size_t\
    \ n=vertices.size(),k=observations.size();\n        if(n>std::size_t(std::numeric_limits<int>::max())||\n\
    \           k>=std::size_t(none)||k>=std::size_t(std::numeric_limits<std::ptrdiff_t>::max()))\n\
    \            throw std::length_error(\"forest isotonic input size\");\n      \
    \  std::vector<Id> first_child(n,none),sibling(n,none),order;\n        order.reserve(n);\n\
    \        for(Id v=0;v<n;++v){\n            const auto g=vertices[v];\n       \
    \     if(g.parent< -1||(g.parent>=0&&std::size_t(g.parent)>=n)||\n           \
    \    g.parent==int(v)||g.lower>g.upper)\n                throw std::invalid_argument(\"\
    invalid forest isotonic vertex\");\n            if(g.parent<0)order.push_back(v);\n\
    \            else{\n                sibling[v]=first_child[g.parent];\n      \
    \          first_child[g.parent]=v;\n            }\n        }\n        std::vector<Id>\
    \ obs_head(n,none),obs_next(k);\n        for(Id j=0;j<k;++j){\n            const\
    \ auto u=observations[j].vertex;\n            if(u<0||std::size_t(u)>=n)throw\
    \ std::invalid_argument(\"invalid isotonic observation vertex\");\n          \
    \  obs_next[j]=obs_head[u];obs_head[u]=j;\n        }\n        std::vector<W> offset(n),upper(n),threshold(n);\n\
    \        for(std::size_t j=0;j<order.size();++j){\n            const Id v=order[j];\n\
    \            upper[v]=W(vertices[v].upper)-offset[v];\n            for(Id c=first_child[v];c!=none;c=sibling[c]){\n\
    \                offset[c]=offset[v]+vertices[c].gap;\n                order.push_back(c);\n\
    \            }\n        }\n        if(order.size()!=n)throw std::invalid_argument(\"\
    cycle in forest isotonic input\");\n        for(std::size_t j=n;j--;){\n     \
    \       const Id v=order[j];\n            if(W(vertices[v].lower)-offset[v]>upper[v])return\
    \ std::nullopt;\n            const int p=vertices[v].parent;\n            if(p>=0)upper[p]=std::min(upper[p],upper[v]);\n\
    \        }\n        // Each message is a nondecreasing step derivative after minimizing\
    \ over the child.\n        Heaps heap(k);\n        std::vector<Id> incoming(n);\n\
    \        for(std::size_t j=n;j--;){\n            const Id v=order[j];\n      \
    \      Id root=incoming[v];\n            U undershoot=0;\n            for(Id i=obs_head[v];i!=none;i=obs_next[i]){\n\
    \                const auto t=observations[i];\n                undershoot+=t.below;\n\
    \                root=heap.insert(root,W(t.target)-offset[v],U(t.below)+t.above);\n\
    \            }\n            const W lower=W(vertices[v].lower)-offset[v];\n  \
    \          const W opt=heap.trim_left(root,undershoot,lower);\n            threshold[v]=std::clamp(opt,lower,upper[v]);\n\
    \            // Above an effective upper cap the message's derivative is never\
    \ queried.\n            if(opt>upper[v])root=0;\n            else heap.clip_to_lower(root,lower);\n\
    \            if(const int p=vertices[v].parent;p>=0) incoming[p]=heap.merge(incoming[p],root);\n\
    \        }\n        Result out{std::vector<I>(n),U(0)};\n        for(const Id\
    \ v:order){\n            const int p=vertices[v].parent;\n            if(p>=0)\
    \ threshold[v]=std::max(threshold[v],W(out.labels[p])-offset[p]);\n          \
    \  out.labels[v]=static_cast<I>(threshold[v]+offset[v]);\n        }\n        constexpr\
    \ U limit=U(0)-1;\n        U cost=0;\n        for(const auto t:observations){\n\
    \            const W delta=W(out.labels[t.vertex])-t.target;\n            const\
    \ U item=delta<0?U(-delta)*t.below:U(delta)*t.above;\n            if(cost>limit-item){\n\
    \                out.cost.reset();\n                return out;\n            }\n\
    \            cost+=item;\n        }\n        out.cost=cost;\n        return out;\n\
    \    }\n};\n\n} // namespace eez::fast\n#line 3 \"benchmarks/forest_isotonic_regression.cpp\"\
    \n#include <array>\n#include <cassert>\n#include <chrono>\n#line 7 \"benchmarks/forest_isotonic_regression.cpp\"\
    \n#include <iostream>\n#line 10 \"benchmarks/forest_isotonic_regression.cpp\"\n\
    #include <random>\n#line 13 \"benchmarks/forest_isotonic_regression.cpp\"\nusing\
    \ S=eez::fast::ForestIsotonicRegression;\nusing I=std::int64_t;\nusing V=S::Vertex;\n\
    using T=S::Observation;\nusing Time=std::chrono::steady_clock;\nconstexpr I inf=std::numeric_limits<I>::max()/4;\n\
    \nstatic std::optional<I> dense(const std::vector<V>& v,const std::vector<T>&\
    \ obs){\n    const auto n=v.size();\n    std::vector<I> shift(n),levels,lower(n),upper(n);\n\
    \    for(std::size_t i=0;i<n;i++){\n        if(v[i].parent>=0)shift[i]=shift[v[i].parent]+v[i].gap;\n\
    \        lower[i]=v[i].lower-shift[i];upper[i]=v[i].upper-shift[i];\n        levels.push_back(lower[i]);levels.push_back(upper[i]);\n\
    \    }\n    std::vector<std::vector<T>> events(n);\n    for(auto t:obs){\n   \
    \     t.target-=shift[t.vertex];\n        levels.push_back(t.target);\n      \
    \  events[t.vertex].push_back(t);\n    }\n    std::sort(levels.begin(),levels.end());\n\
    \    levels.erase(std::unique(levels.begin(),levels.end()),levels.end());\n  \
    \  const auto d=levels.size();\n    std::vector<std::vector<I>> row(n);\n    I\
    \ cost=0;\n    for(std::size_t i=n;i--;){\n        auto& here=row[i];\n      \
    \  if(here.empty())here.resize(d);\n        for(std::size_t j=0;j<d;j++){\n  \
    \          if(levels[j]<lower[i]||levels[j]>upper[i])here[j]=inf;\n          \
    \  else if(here[j]<inf)for(const auto t:events[i]){\n                const I err=levels[j]-t.target;\n\
    \                here[j]+=err<0?(-err)*I(t.below):err*I(t.above);\n          \
    \  }\n        }\n        const auto p=v[i].parent;\n        if(p<0)cost=std::min(inf,cost+*std::min_element(here.begin(),here.end()));\n\
    \        else{\n            auto& dst=row[p];\n            if(dst.empty())dst.resize(d);\n\
    \            I suffix=inf;\n            for(std::size_t j=d;j--;){\n         \
    \       suffix=std::min(suffix,here[j]);\n                dst[j]=std::min(inf,dst[j]+suffix);\n\
    \            }\n        }\n        std::vector<I>().swap(here);\n    }\n    return\
    \ cost==inf?std::nullopt:std::optional{cost};\n}\nstatic I evaluate(const std::vector<V>&\
    \ v,const std::vector<T>& obs,const std::vector<I>& y){\n    I total=0;\n    for(std::size_t\
    \ i=0;i<v.size();i++){\n        assert(v[i].lower<=y[i]&&y[i]<=v[i].upper);\n\
    \        if(v[i].parent>=0)assert(y[i]>=y[v[i].parent]+v[i].gap);\n    }\n   \
    \ for(auto t:obs){\n        const I d=y[t.vertex]-t.target;\n        total+=d<0?(-d)*I(t.below):d*I(t.above);\n\
    \    }\n    return total;\n}\nint main(){\n    std::mt19937_64 rng(19652345);\n\
    \    for(auto[n,mode]:{std::pair{7500,0},{4200,1},{40000,2},{24,3}}){\n      \
    \  std::vector<V> v(n);\n        std::vector<T> t;\n        for(int i=0;i<n;i++){\n\
    \            const int p=i==0?-1:mode==0?(i-1)/3:mode==1?i-1:(i-1)/2;\n      \
    \      const I gap=mode>=2?0:I(rng()%9)-4;\n            v[i]={p,gap,-100000,100000};\n\
    \            const I x=mode==2?11:I(rng()%160000)-80000;\n            t.push_back({i,x,1+rng()%100,1+rng()%100});\n\
    \            if(mode==0)t.push_back({i,-x,1+rng()%40,1+rng()%40});\n        }\n\
    \        std::array<std::vector<double>,2> ms;\n        const auto expect=dense(v,t);\n\
    \        assert(expect);\n        for(int j=0;j<5;j++)for(int d=0;d<2;d++){\n\
    \            const int algorithm=(j+d)%2;\n            const auto start=Time::now();\n\
    \            if(algorithm==0){\n                const auto got=dense(v,t);\n \
    \               const auto stop=Time::now();\n                assert(got==expect);\n\
    \                ms[0].push_back(std::chrono::duration<double,std::milli>(stop-start).count());\n\
    \            }else{\n                const auto got=S::solve(v,t);\n         \
    \       const auto stop=Time::now();\n                assert(got&&got->cost==S::Cost(*expect)&&evaluate(v,t,got->labels)==*expect);\n\
    \                ms[1].push_back(std::chrono::duration<double,std::milli>(stop-start).count());\n\
    \            }\n        }\n        for(auto& a:ms)std::sort(a.begin(),a.end());\n\
    \        std::cout<<\"mode=\"<<mode<<\" vertices=\"<<n<<\" terms=\"<<t.size()\n\
    \                 <<\" dense/heap \"<<ms[0][2]<<\"/\"<<ms[1][2]<<\"ms\\n\"<<std::flush;\n\
    \    }\n}\n"
  code: "#include \"../fast/optimization/ForestIsotonicRegression.hpp\"\n#include\
    \ <algorithm>\n#include <array>\n#include <cassert>\n#include <chrono>\n#include\
    \ <cstdint>\n#include <iostream>\n#include <limits>\n#include <optional>\n#include\
    \ <random>\n#include <utility>\n#include <vector>\nusing S=eez::fast::ForestIsotonicRegression;\n\
    using I=std::int64_t;\nusing V=S::Vertex;\nusing T=S::Observation;\nusing Time=std::chrono::steady_clock;\n\
    constexpr I inf=std::numeric_limits<I>::max()/4;\n\nstatic std::optional<I> dense(const\
    \ std::vector<V>& v,const std::vector<T>& obs){\n    const auto n=v.size();\n\
    \    std::vector<I> shift(n),levels,lower(n),upper(n);\n    for(std::size_t i=0;i<n;i++){\n\
    \        if(v[i].parent>=0)shift[i]=shift[v[i].parent]+v[i].gap;\n        lower[i]=v[i].lower-shift[i];upper[i]=v[i].upper-shift[i];\n\
    \        levels.push_back(lower[i]);levels.push_back(upper[i]);\n    }\n    std::vector<std::vector<T>>\
    \ events(n);\n    for(auto t:obs){\n        t.target-=shift[t.vertex];\n     \
    \   levels.push_back(t.target);\n        events[t.vertex].push_back(t);\n    }\n\
    \    std::sort(levels.begin(),levels.end());\n    levels.erase(std::unique(levels.begin(),levels.end()),levels.end());\n\
    \    const auto d=levels.size();\n    std::vector<std::vector<I>> row(n);\n  \
    \  I cost=0;\n    for(std::size_t i=n;i--;){\n        auto& here=row[i];\n   \
    \     if(here.empty())here.resize(d);\n        for(std::size_t j=0;j<d;j++){\n\
    \            if(levels[j]<lower[i]||levels[j]>upper[i])here[j]=inf;\n        \
    \    else if(here[j]<inf)for(const auto t:events[i]){\n                const I\
    \ err=levels[j]-t.target;\n                here[j]+=err<0?(-err)*I(t.below):err*I(t.above);\n\
    \            }\n        }\n        const auto p=v[i].parent;\n        if(p<0)cost=std::min(inf,cost+*std::min_element(here.begin(),here.end()));\n\
    \        else{\n            auto& dst=row[p];\n            if(dst.empty())dst.resize(d);\n\
    \            I suffix=inf;\n            for(std::size_t j=d;j--;){\n         \
    \       suffix=std::min(suffix,here[j]);\n                dst[j]=std::min(inf,dst[j]+suffix);\n\
    \            }\n        }\n        std::vector<I>().swap(here);\n    }\n    return\
    \ cost==inf?std::nullopt:std::optional{cost};\n}\nstatic I evaluate(const std::vector<V>&\
    \ v,const std::vector<T>& obs,const std::vector<I>& y){\n    I total=0;\n    for(std::size_t\
    \ i=0;i<v.size();i++){\n        assert(v[i].lower<=y[i]&&y[i]<=v[i].upper);\n\
    \        if(v[i].parent>=0)assert(y[i]>=y[v[i].parent]+v[i].gap);\n    }\n   \
    \ for(auto t:obs){\n        const I d=y[t.vertex]-t.target;\n        total+=d<0?(-d)*I(t.below):d*I(t.above);\n\
    \    }\n    return total;\n}\nint main(){\n    std::mt19937_64 rng(19652345);\n\
    \    for(auto[n,mode]:{std::pair{7500,0},{4200,1},{40000,2},{24,3}}){\n      \
    \  std::vector<V> v(n);\n        std::vector<T> t;\n        for(int i=0;i<n;i++){\n\
    \            const int p=i==0?-1:mode==0?(i-1)/3:mode==1?i-1:(i-1)/2;\n      \
    \      const I gap=mode>=2?0:I(rng()%9)-4;\n            v[i]={p,gap,-100000,100000};\n\
    \            const I x=mode==2?11:I(rng()%160000)-80000;\n            t.push_back({i,x,1+rng()%100,1+rng()%100});\n\
    \            if(mode==0)t.push_back({i,-x,1+rng()%40,1+rng()%40});\n        }\n\
    \        std::array<std::vector<double>,2> ms;\n        const auto expect=dense(v,t);\n\
    \        assert(expect);\n        for(int j=0;j<5;j++)for(int d=0;d<2;d++){\n\
    \            const int algorithm=(j+d)%2;\n            const auto start=Time::now();\n\
    \            if(algorithm==0){\n                const auto got=dense(v,t);\n \
    \               const auto stop=Time::now();\n                assert(got==expect);\n\
    \                ms[0].push_back(std::chrono::duration<double,std::milli>(stop-start).count());\n\
    \            }else{\n                const auto got=S::solve(v,t);\n         \
    \       const auto stop=Time::now();\n                assert(got&&got->cost==S::Cost(*expect)&&evaluate(v,t,got->labels)==*expect);\n\
    \                ms[1].push_back(std::chrono::duration<double,std::milli>(stop-start).count());\n\
    \            }\n        }\n        for(auto& a:ms)std::sort(a.begin(),a.end());\n\
    \        std::cout<<\"mode=\"<<mode<<\" vertices=\"<<n<<\" terms=\"<<t.size()\n\
    \                 <<\" dense/heap \"<<ms[0][2]<<\"/\"<<ms[1][2]<<\"ms\\n\"<<std::flush;\n\
    \    }\n}\n"
  dependsOn:
  - fast/optimization/ForestIsotonicRegression.hpp
  isVerificationFile: false
  path: benchmarks/forest_isotonic_regression.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/forest_isotonic_regression.cpp
layout: document
redirect_from:
- /library/benchmarks/forest_isotonic_regression.cpp
- /library/benchmarks/forest_isotonic_regression.cpp.html
title: benchmarks/forest_isotonic_regression.cpp
---
