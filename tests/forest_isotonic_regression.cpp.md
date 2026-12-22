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
    \    }\n};\n\n} // namespace eez::fast\n#line 3 \"tests/forest_isotonic_regression.cpp\"\
    \n#include <cassert>\n#line 6 \"tests/forest_isotonic_regression.cpp\"\n#include\
    \ <functional>\n#include <iostream>\n#line 9 \"tests/forest_isotonic_regression.cpp\"\
    \n#include <numeric>\n#line 11 \"tests/forest_isotonic_regression.cpp\"\n#include\
    \ <random>\n#line 13 \"tests/forest_isotonic_regression.cpp\"\nusing S=eez::fast::ForestIsotonicRegression;\n\
    using I=S::Coordinate;\nusing U=S::Cost;\nusing W=__int128_t;\nusing Vert=S::Vertex;\n\
    using Obs=S::Observation;\nconstexpr U inf=U(1)<<125;\n\nstatic U objective(const\
    \ std::vector<I>& y,const std::vector<Obs>& terms){\n    U cost=0;\n    for(auto\
    \ t:terms){\n        const W d=W(y[t.vertex])-t.target;\n        cost+=d<0?U(-d)*t.below:U(d)*t.above;\n\
    \    }\n    return cost;\n}\nstatic bool feasible(const std::vector<I>& y,const\
    \ std::vector<Vert>& v){\n    for(std::size_t i=0;i<v.size();i++){\n        if(y[i]<v[i].lower||y[i]>v[i].upper)return\
    \ false;\n        if(v[i].parent>=0&&W(y[i])<W(y[v[i].parent])+v[i].gap)return\
    \ false;\n    }\n    return true;\n}\nstatic std::optional<S::Result> brute(const\
    \ std::vector<Vert>& v,const std::vector<Obs>& t){\n    std::vector<I> y(v.size()),ans;\n\
    \    U best=inf;\n    const auto dfs=[&](auto&& rec,std::size_t i)->void {\n \
    \       if(i==v.size()){\n            if(!feasible(y,v))return;\n            auto\
    \ z=objective(y,t);\n            if(z<best){best=z;ans=y;}\n            else if(z==best)for(std::size_t\
    \ j=0;j<y.size();j++)ans[j]=std::min(ans[j],y[j]);\n            return;\n    \
    \    }\n        for(I x=v[i].lower;x<=v[i].upper;x++){y[i]=x;rec(rec,i+1);}\n\
    \    };\n    dfs(dfs,0);\n    if(best==inf)return std::nullopt;\n    return S::Result{ans,best};\n\
    }\nstatic std::optional<S::Result> label_dp(const std::vector<Vert>& v,const std::vector<Obs>&\
    \ t){\n    std::vector<std::vector<std::size_t>> ch(v.size());\n    std::vector<std::size_t>\
    \ order;\n    for(std::size_t i=0;i<v.size();i++){\n        if(v[i].parent<0)order.push_back(i);else\
    \ ch[v[i].parent].push_back(i);\n    }\n    for(std::size_t k=0;k<order.size();k++)\n\
    \        for(auto c:ch[order[k]])order.push_back(c);\n    std::vector<std::vector<U>>\
    \ value(v.size());\n    for(std::size_t k=order.size();k--;){\n        const auto\
    \ i=order[k];\n        for(I x=v[i].lower;x<=v[i].upper;x++){\n            U now=0;\n\
    \            for(auto q:t)if(q.vertex==int(i)){\n                W d=W(x)-q.target;\n\
    \                now+=d<0?U(-d)*q.below:U(d)*q.above;\n            }\n       \
    \     for(auto c:ch[i]){\n                U best=inf;\n                for(I y=std::max(v[c].lower,x+v[c].gap);y<=v[c].upper;y++)\n\
    \                    best=std::min(best,value[c][std::size_t(y-v[c].lower)]);\n\
    \                if(best==inf){now=inf;break;}\n                now+=best;\n \
    \           }\n            value[i].push_back(now);\n        }\n    }\n    S::Result\
    \ out{std::vector<I>(v.size()),U(0)};\n    for(auto i:order){\n        U best=inf;\n\
    \        const auto p=v[i].parent;\n        for(I x=p<0?v[i].lower:std::max(v[i].lower,out.labels[p]+v[i].gap);x<=v[i].upper;x++){\n\
    \            auto q=value[i][std::size_t(x-v[i].lower)];\n            if(q<best){best=q;out.labels[i]=x;}\n\
    \        }\n        if(best==inf)return std::nullopt;\n        if(p<0)*out.cost+=best;\n\
    \    }\n    return out;\n}\nstatic void compare(const std::vector<Vert>& v,const\
    \ std::vector<Obs>& t,bool exhaustive){\n    const auto a=S::solve(v,t),b=label_dp(v,t);\n\
    \    assert(bool(a)==bool(b));\n    if(a){\n        assert(a->labels==b->labels&&a->cost==b->cost);\n\
    \        assert(feasible(a->labels,v)&&a->cost==objective(a->labels,t));\n   \
    \ }\n    if(exhaustive){\n        const auto r=brute(v,t);\n        assert(bool(a)==bool(r));\n\
    \        if(a)assert(a->labels==r->labels&&a->cost==r->cost);\n    }\n}\nint main(){\n\
    \    compare({}, {}, true);\n    std::mt19937_64 rng(18754911);\n    for(int tc=0;tc<9700;tc++){\n\
    \        const int n=tc<1200?int(rng()%7):int(rng()%42);\n        std::vector<Vert>\
    \ v(n);\n        std::vector<Obs> t;\n        std::vector<int> ix(n);\n      \
    \  std::iota(ix.begin(),ix.end(),0);\n        std::shuffle(ix.begin(),ix.end(),rng);\n\
    \        for(int i=0;i<n;i++){\n            const int p=i&&rng()%4?ix[rng()%i]:-1;\n\
    \            I l=I(rng()%9)-4,r=I(rng()%9)-4;\n            if(tc%4==0||tc%4==1){l=-4;r=4;}\n\
    \            if(l>r)std::swap(l,r);\n            v[ix[i]]={p,tc%4==0?0:I(rng()%7)-3,l,r};\n\
    \            for(auto k=rng()%5;k;k--)\n                t.push_back({ix[i],I(rng()%15)-7,rng()%7,rng()%7});\n\
    \        }\n        std::shuffle(t.begin(),t.end(),rng);\n        compare(v,t,tc<1200);\n\
    \    }\n    constexpr I L=std::numeric_limits<I>::min(),R=std::numeric_limits<I>::max();\n\
    \    constexpr auto M=std::numeric_limits<S::Weight>::max();\n    {\n        const\
    \ std::vector<Vert> v{{-1,100,R,R},{-1,100,R,R}};\n        const std::vector<Obs>\
    \ one{{0,L,M,M}},two{{0,L,M,M},{1,L,M,M}};\n        auto a=S::solve(v,one),b=S::solve(v,two);\n\
    \        assert(a&&b&&a->cost==U(M)*M&&!b->cost);\n        assert(a->labels==std::vector<I>({R,R})&&b->labels==a->labels);\n\
    \    }\n    {\n        const std::vector<Vert> v{{1,R,0,R},{2,R,-1,R},{-1,0,L,L}};\n\
    \        const auto a=S::solve(v,std::vector<Obs>{{0,L,0,0},{1,R,M,0},{1,L,0,M}});\n\
    \        assert(a&&a->labels==std::vector<I>({R-1,-1,L}));\n        assert(a->cost==U(M)*M);\n\
    \    }\n    {\n        const std::vector<Vert> v{{-1,0,1,2},{0,R,-10,-9}};\n \
    \       assert(!S::solve(v,{}));\n        bool cycle=false,bad=false;\n      \
    \  try { S::solve(std::vector<Vert>{{1},{0}},{}); }\n        catch(const std::invalid_argument&){cycle=true;}\n\
    \        try { S::solve(std::vector<Vert>{{}},std::vector<Obs>{{1,0}}); }\n  \
    \      catch(const std::invalid_argument&){bad=true;}\n        assert(cycle&&bad);\n\
    \    }\n    {\n        constexpr int n=180000;\n        std::vector<Vert> v(n);\n\
    \        std::vector<Obs> t;\n        t.reserve(n);\n        for(int i=0;i<n;i++){v[i].parent=i-1;t.push_back({i,n-i,1,1});}\n\
    \        auto a=S::solve(v,t);\n        assert(a&&a->labels.front()==n/2&&a->labels.back()==n/2&&a->cost==U(n/2)*(n/2));\n\
    \    }\n    std::cout<<\"9701 independent bounded forest optimizations (1201 exhaustive)\
    \ and signed-limit/deep checks\\n\";\n}\n"
  code: "#include \"../fast/optimization/ForestIsotonicRegression.hpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <functional>\n#include <iostream>\n#include <limits>\n#include <numeric>\n#include\
    \ <optional>\n#include <random>\n#include <vector>\nusing S=eez::fast::ForestIsotonicRegression;\n\
    using I=S::Coordinate;\nusing U=S::Cost;\nusing W=__int128_t;\nusing Vert=S::Vertex;\n\
    using Obs=S::Observation;\nconstexpr U inf=U(1)<<125;\n\nstatic U objective(const\
    \ std::vector<I>& y,const std::vector<Obs>& terms){\n    U cost=0;\n    for(auto\
    \ t:terms){\n        const W d=W(y[t.vertex])-t.target;\n        cost+=d<0?U(-d)*t.below:U(d)*t.above;\n\
    \    }\n    return cost;\n}\nstatic bool feasible(const std::vector<I>& y,const\
    \ std::vector<Vert>& v){\n    for(std::size_t i=0;i<v.size();i++){\n        if(y[i]<v[i].lower||y[i]>v[i].upper)return\
    \ false;\n        if(v[i].parent>=0&&W(y[i])<W(y[v[i].parent])+v[i].gap)return\
    \ false;\n    }\n    return true;\n}\nstatic std::optional<S::Result> brute(const\
    \ std::vector<Vert>& v,const std::vector<Obs>& t){\n    std::vector<I> y(v.size()),ans;\n\
    \    U best=inf;\n    const auto dfs=[&](auto&& rec,std::size_t i)->void {\n \
    \       if(i==v.size()){\n            if(!feasible(y,v))return;\n            auto\
    \ z=objective(y,t);\n            if(z<best){best=z;ans=y;}\n            else if(z==best)for(std::size_t\
    \ j=0;j<y.size();j++)ans[j]=std::min(ans[j],y[j]);\n            return;\n    \
    \    }\n        for(I x=v[i].lower;x<=v[i].upper;x++){y[i]=x;rec(rec,i+1);}\n\
    \    };\n    dfs(dfs,0);\n    if(best==inf)return std::nullopt;\n    return S::Result{ans,best};\n\
    }\nstatic std::optional<S::Result> label_dp(const std::vector<Vert>& v,const std::vector<Obs>&\
    \ t){\n    std::vector<std::vector<std::size_t>> ch(v.size());\n    std::vector<std::size_t>\
    \ order;\n    for(std::size_t i=0;i<v.size();i++){\n        if(v[i].parent<0)order.push_back(i);else\
    \ ch[v[i].parent].push_back(i);\n    }\n    for(std::size_t k=0;k<order.size();k++)\n\
    \        for(auto c:ch[order[k]])order.push_back(c);\n    std::vector<std::vector<U>>\
    \ value(v.size());\n    for(std::size_t k=order.size();k--;){\n        const auto\
    \ i=order[k];\n        for(I x=v[i].lower;x<=v[i].upper;x++){\n            U now=0;\n\
    \            for(auto q:t)if(q.vertex==int(i)){\n                W d=W(x)-q.target;\n\
    \                now+=d<0?U(-d)*q.below:U(d)*q.above;\n            }\n       \
    \     for(auto c:ch[i]){\n                U best=inf;\n                for(I y=std::max(v[c].lower,x+v[c].gap);y<=v[c].upper;y++)\n\
    \                    best=std::min(best,value[c][std::size_t(y-v[c].lower)]);\n\
    \                if(best==inf){now=inf;break;}\n                now+=best;\n \
    \           }\n            value[i].push_back(now);\n        }\n    }\n    S::Result\
    \ out{std::vector<I>(v.size()),U(0)};\n    for(auto i:order){\n        U best=inf;\n\
    \        const auto p=v[i].parent;\n        for(I x=p<0?v[i].lower:std::max(v[i].lower,out.labels[p]+v[i].gap);x<=v[i].upper;x++){\n\
    \            auto q=value[i][std::size_t(x-v[i].lower)];\n            if(q<best){best=q;out.labels[i]=x;}\n\
    \        }\n        if(best==inf)return std::nullopt;\n        if(p<0)*out.cost+=best;\n\
    \    }\n    return out;\n}\nstatic void compare(const std::vector<Vert>& v,const\
    \ std::vector<Obs>& t,bool exhaustive){\n    const auto a=S::solve(v,t),b=label_dp(v,t);\n\
    \    assert(bool(a)==bool(b));\n    if(a){\n        assert(a->labels==b->labels&&a->cost==b->cost);\n\
    \        assert(feasible(a->labels,v)&&a->cost==objective(a->labels,t));\n   \
    \ }\n    if(exhaustive){\n        const auto r=brute(v,t);\n        assert(bool(a)==bool(r));\n\
    \        if(a)assert(a->labels==r->labels&&a->cost==r->cost);\n    }\n}\nint main(){\n\
    \    compare({}, {}, true);\n    std::mt19937_64 rng(18754911);\n    for(int tc=0;tc<9700;tc++){\n\
    \        const int n=tc<1200?int(rng()%7):int(rng()%42);\n        std::vector<Vert>\
    \ v(n);\n        std::vector<Obs> t;\n        std::vector<int> ix(n);\n      \
    \  std::iota(ix.begin(),ix.end(),0);\n        std::shuffle(ix.begin(),ix.end(),rng);\n\
    \        for(int i=0;i<n;i++){\n            const int p=i&&rng()%4?ix[rng()%i]:-1;\n\
    \            I l=I(rng()%9)-4,r=I(rng()%9)-4;\n            if(tc%4==0||tc%4==1){l=-4;r=4;}\n\
    \            if(l>r)std::swap(l,r);\n            v[ix[i]]={p,tc%4==0?0:I(rng()%7)-3,l,r};\n\
    \            for(auto k=rng()%5;k;k--)\n                t.push_back({ix[i],I(rng()%15)-7,rng()%7,rng()%7});\n\
    \        }\n        std::shuffle(t.begin(),t.end(),rng);\n        compare(v,t,tc<1200);\n\
    \    }\n    constexpr I L=std::numeric_limits<I>::min(),R=std::numeric_limits<I>::max();\n\
    \    constexpr auto M=std::numeric_limits<S::Weight>::max();\n    {\n        const\
    \ std::vector<Vert> v{{-1,100,R,R},{-1,100,R,R}};\n        const std::vector<Obs>\
    \ one{{0,L,M,M}},two{{0,L,M,M},{1,L,M,M}};\n        auto a=S::solve(v,one),b=S::solve(v,two);\n\
    \        assert(a&&b&&a->cost==U(M)*M&&!b->cost);\n        assert(a->labels==std::vector<I>({R,R})&&b->labels==a->labels);\n\
    \    }\n    {\n        const std::vector<Vert> v{{1,R,0,R},{2,R,-1,R},{-1,0,L,L}};\n\
    \        const auto a=S::solve(v,std::vector<Obs>{{0,L,0,0},{1,R,M,0},{1,L,0,M}});\n\
    \        assert(a&&a->labels==std::vector<I>({R-1,-1,L}));\n        assert(a->cost==U(M)*M);\n\
    \    }\n    {\n        const std::vector<Vert> v{{-1,0,1,2},{0,R,-10,-9}};\n \
    \       assert(!S::solve(v,{}));\n        bool cycle=false,bad=false;\n      \
    \  try { S::solve(std::vector<Vert>{{1},{0}},{}); }\n        catch(const std::invalid_argument&){cycle=true;}\n\
    \        try { S::solve(std::vector<Vert>{{}},std::vector<Obs>{{1,0}}); }\n  \
    \      catch(const std::invalid_argument&){bad=true;}\n        assert(cycle&&bad);\n\
    \    }\n    {\n        constexpr int n=180000;\n        std::vector<Vert> v(n);\n\
    \        std::vector<Obs> t;\n        t.reserve(n);\n        for(int i=0;i<n;i++){v[i].parent=i-1;t.push_back({i,n-i,1,1});}\n\
    \        auto a=S::solve(v,t);\n        assert(a&&a->labels.front()==n/2&&a->labels.back()==n/2&&a->cost==U(n/2)*(n/2));\n\
    \    }\n    std::cout<<\"9701 independent bounded forest optimizations (1201 exhaustive)\
    \ and signed-limit/deep checks\\n\";\n}\n"
  dependsOn:
  - fast/optimization/ForestIsotonicRegression.hpp
  isVerificationFile: false
  path: tests/forest_isotonic_regression.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/forest_isotonic_regression.cpp
layout: document
redirect_from:
- /library/tests/forest_isotonic_regression.cpp
- /library/tests/forest_isotonic_regression.cpp.html
title: tests/forest_isotonic_regression.cpp
---
