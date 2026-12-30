---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/graph/IntervalMSF.hpp
    title: "\u8FBA\u306E\u6709\u52B9\u671F\u9593\u4ED8\u304D\u6700\u5C0F\u5168\u57DF\
      \u68EE\uFF08\u30AA\u30D5\u30E9\u30A4\u30F3\u52D5\u7684 MST\uFF09"
  - icon: ':warning:'
    path: fast/graph/OfflineDynamicSpanningForest.hpp
    title: "\u8FBA\u306E\u8FFD\u52A0\u30FB\u524A\u9664\u30FB\u91CD\u307F\u5909\u66F4\
      \u3092\u307E\u3068\u3081\u3066\u51E6\u7406\u3059\u308B\u6700\u5C0F\u5168\u57DF\
      \u68EE"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/OfflineDynamicSpanningForest.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/OfflineDynamicSpanningForest.hpp.html\n\
    #line 2 \"fast/graph/IntervalMSF.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/IntervalMSF.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast::interval_msf\
    \ {\nstruct Edge { int u, v; long long weight; int l, r; };\nstruct Snapshot {\
    \ __int128_t weight; int components; };\nstruct Result {\n    std::vector<Snapshot>\
    \ at;\n    std::vector<std::vector<std::pair<int,int>>> active; // selected, not\
    \ merely present\n};\n\nnamespace detail {\nstruct Dsu {\n    std::vector<int>\
    \ p;\n    explicit Dsu(int n) : p(n,-1) {}\n    int root(int v) {\n        int\
    \ a = v;\n        while (p[a] >= 0) a = p[a];\n        while (v != a) {\n    \
    \        int u = p[v];\n            p[v] = a;\n            v = u;\n        }\n\
    \        return a;\n    }\n    bool join(int u,int v) {\n        u = root(u);\n\
    \        v = root(v);\n        if (u == v) return false;\n        if (p[u] > p[v])\
    \ std::swap(u,v);\n        p[u] += p[v];\n        p[v] = u;\n        return true;\n\
    \    }\n};\nstruct Candidate { int u, v, id, l, r; };\n} // namespace detail\n\
    \n// Offline Kruskal for every integer time 0..times-1. Ties use input order.\n\
    inline Result solve(int n,int times,const std::vector<Edge>& edges) {\n    if\
    \ (n < 0 || times < 0) throw std::invalid_argument(\"negative size\");\n    if\
    \ (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"too many edges\");\n    using Candidates = std::vector<detail::Candidate>;\n\
    \    Candidates all;\n    std::vector<int> events;\n    all.reserve(edges.size());\n\
    \    events.reserve(2*edges.size());\n    for (int i = 0; i < int(edges.size());\
    \ ++i) {\n        auto [u,v,w,l,r] = edges[i];\n        if (u < 0 || v < 0 ||\
    \ u >= n || v >= n) throw std::out_of_range(\"vertex index\");\n        if (l\
    \ < 0 || l > r || r > times) throw std::out_of_range(\"invalid interval\");\n\
    \        if (u == v || l == r) continue;\n        all.push_back({u,v,i,l,r});\n\
    \        if (l > 0) events.push_back(l);\n        if (r < times) events.push_back(r);\n\
    \    }\n    std::sort(all.begin(),all.end(),[&](const auto& a,const auto& b) {\n\
    \        long long x = edges[a.id].weight, y = edges[b.id].weight;\n        return\
    \ x != y ? x < y : a.id < b.id;\n    });\n    std::sort(events.begin(),events.end());\n\
    \    detail::Dsu fixed(n), worst(n), contracted(n);\n    Result out;\n    out.at.resize(times);\n\
    \    out.active.resize(edges.size());\n    using It = std::vector<int>::const_iterator;\n\
    \    auto rec = [&](auto&& self,int l,int r,It first,It last,Candidates list,Snapshot\
    \ base)->void {\n        // Reinitialize touched endpoints only. No ancestor uses\
    \ these DSUs\n        // after descent: each child already receives contracted\
    \ coordinates.\n        for (const auto& e : list) {\n            fixed.p[e.u]\
    \ = fixed.p[e.v] = -1;\n            worst.p[e.u] = worst.p[e.v] = -1;\n      \
    \      contracted.p[e.u] = contracted.p[e.v] = -1;\n        }\n        for (const\
    \ auto& e : list) if (e.l > l || e.r < r) worst.join(e.u,e.v);\n        std::size_t\
    \ keep = 0;\n        for (const auto& e : list) {\n            if (e.l > l ||\
    \ e.r < r) {\n                list[keep++] = e;\n                continue;\n \
    \           }\n            // A fixed edge rejected even in the absence of partial\
    \ edges\n            // never wins. An edge accepted with ALL partial edges first\n\
    \            // must win at every time in this interval.\n            if (!fixed.join(e.u,e.v))\
    \ continue;\n            if (!worst.join(e.u,e.v)) {\n                list[keep++]\
    \ = e;\n                continue;\n            }\n            contracted.join(e.u,e.v);\n\
    \            --base.components;\n            base.weight += edges[e.id].weight;\n\
    \            auto& runs = out.active[e.id];\n            if (!runs.empty() &&\
    \ runs.back().second == l) runs.back().second = r;\n            else runs.emplace_back(l,r);\n\
    \        }\n        if (!keep) {\n            std::fill(out.at.begin()+l,out.at.begin()+r,base);\n\
    \            return;\n        }\n\n        // Split by endpoint multiplicity,\
    \ not by elapsed time. There are\n        // <=2 retained candidates per interior\
    \ endpoint, so even with a\n        // highly skewed timeline outstanding siblings\
    \ occupy linear space.\n        It mid = first+(last-first)/2;\n        const\
    \ int t = *mid;\n        It a = std::lower_bound(first,mid,t), b = std::upper_bound(mid,last,t);\n\
    \        Candidates left,right;\n        left.reserve(keep);\n        right.reserve(keep);\n\
    \        for (std::size_t i = 0; i < keep; ++i) {\n            auto e = list[i];\n\
    \            e.u = contracted.root(e.u);\n            e.v = contracted.root(e.v);\n\
    \            if (e.u == e.v) continue;\n            if (e.l < t) left.push_back(e);\n\
    \            if (e.r > t) right.push_back(e);\n        }\n        Candidates().swap(list);\n\
    \        self(self,l,t,first,a,std::move(left),base);\n        self(self,t,r,b,last,std::move(right),base);\n\
    \    };\n    rec(rec,0,times,events.begin(),events.end(),std::move(all),Snapshot{0,n});\n\
    \    return out;\n}\n} // namespace eez::fast::interval_msf\n#line 7 \"fast/graph/OfflineDynamicSpanningForest.hpp\"\
    \n#include <optional>\n#include <span>\n#line 12 \"fast/graph/OfflineDynamicSpanningForest.hpp\"\
    \n\nnamespace eez::fast {\n\nclass OfflineDynamicSpanningForest {\npublic:\n \
    \   using Weight=std::int64_t;\n    using Total=__int128_t;\n    using Id=std::size_t;\n\
    \    struct Edge { int u,v; std::optional<Weight> weight; };\n    struct Update\
    \ { Id edge; std::optional<Weight> weight; };\n    struct State {\n        Total\
    \ weight=0;\n        int components=0;\n        bool operator==(const State&)\
    \ const=default;\n    };\n    struct Change {\n        std::optional<Id> added,removed;\n\
    \        bool operator==(const Change&) const=default;\n    };\n    struct Trace\
    \ {\n        std::vector<Id> initial_edges;\n        std::vector<Change> changes;\n\
    \        bool operator==(const Trace&) const=default;\n    };\n    struct Result\
    \ {\n        std::vector<State> states;\n        std::optional<Trace> trace;\n\
    \        bool operator==(const Result&) const=default;\n    };\n\n    // Each\
    \ fixed-weight version occupies one lifetime, grouped by logical edge ID\n   \
    \ // so the lifetime engine's ordering agrees with the original-ID tie rule.\n\
    \    static Result solve(int vertices,std::span<const Edge> edges,std::span<const\
    \ Update> updates,\n                        bool include_trace=false) {\n    \
    \    if(vertices<0)throw std::invalid_argument(\"negative dynamic spanning forest\
    \ vertex count\");\n        constexpr Id cap=std::numeric_limits<int>::max();\n\
    \        if(updates.size()>=cap)throw std::length_error(\"dynamic spanning forest\
    \ timeline size\");\n        const int end=static_cast<int>(updates.size()+1);\n\
    \        std::vector<std::optional<Weight>> weights(edges.size());\n        std::vector<Id>\
    \ first(edges.size()+1);\n        for(Id i=0;i<edges.size();++i){\n          \
    \  const auto e=edges[i];\n            if(e.u<0||e.u>=vertices||e.v<0||e.v>=vertices)\n\
    \                throw std::out_of_range(\"dynamic spanning forest edge endpoint\"\
    );\n            if(e.u!=e.v&&e.weight){weights[i]=e.weight;first[i+1]=1;}\n  \
    \      }\n        for(auto u:updates){\n            if(u.edge>=edges.size())throw\
    \ std::out_of_range(\"dynamic spanning forest update edge\");\n            const\
    \ auto e=edges[u.edge];\n            if(e.u==e.v||weights[u.edge]==u.weight)continue;\n\
    \            weights[u.edge]=u.weight;\n            if(u.weight)++first[u.edge+1];\n\
    \        }\n        for(Id i=1;i<first.size();++i){\n            if(first[i]>cap-first[i-1])throw\
    \ std::length_error(\"too many edge weight lifetimes\");\n            first[i]+=first[i-1];\n\
    \        }\n        std::vector<interval_msf::Edge> versions(first.back());\n\
    \        auto next=first;\n        for(Id i=0;i<edges.size();++i){\n         \
    \   const auto e=edges[i];\n            weights[i]=e.u==e.v?std::nullopt:e.weight;\n\
    \            if(weights[i])versions[next[i]++]={e.u,e.v,*e.weight,0,end};\n  \
    \      }\n        for(Id i=0;i<updates.size();++i){\n            const auto u=updates[i];\n\
    \            const auto e=edges[u.edge];\n            auto& old=weights[u.edge];\n\
    \            if(e.u==e.v||old==u.weight)continue;\n            const int t=static_cast<int>(i+1);\n\
    \            if(old)versions[next[u.edge]-1].r=t;\n            old=u.weight;\n\
    \            if(old)versions[next[u.edge]++]={e.u,e.v,*old,t,end};\n        }\n\
    \        const auto raw=interval_msf::solve(vertices,end,versions);\n        Result\
    \ out;\n        out.states.reserve(raw.at.size());\n        for(auto a:raw.at)out.states.push_back({a.weight,a.components});\n\
    \        if(include_trace){\n            out.trace.emplace();\n            out.trace->changes.resize(updates.size());\n\
    \            for(Id e=0;e<edges.size();++e){\n                int l=-1,r=-1;\n\
    \                const auto emit=[&](){\n                    if(l==0)out.trace->initial_edges.push_back(e);\n\
    \                    else if(l>0)out.trace->changes[l-1].added=e;\n          \
    \          if(r>0&&r<end)out.trace->changes[r-1].removed=e;\n                };\n\
    \                for(Id j=first[e];j<first[e+1];++j)for(auto [x,y]:raw.active[j]){\n\
    \                    if(x==r)r=y;\n                    else{emit();l=x;r=y;}\n\
    \                }\n                emit();\n            }\n        }\n      \
    \  return out;\n    }\n};\n\n} // namespace eez::fast\n#line 3 \"tests/offline_dynamic_spanning_forest.cpp\"\
    \n#include <bit>\n#include <cassert>\n#line 7 \"tests/offline_dynamic_spanning_forest.cpp\"\
    \n#include <iostream>\n#line 9 \"tests/offline_dynamic_spanning_forest.cpp\"\n\
    #include <numeric>\n#line 11 \"tests/offline_dynamic_spanning_forest.cpp\"\n#include\
    \ <random>\n#line 14 \"tests/offline_dynamic_spanning_forest.cpp\"\nusing S=eez::fast::OfflineDynamicSpanningForest;\n\
    using E=S::Edge;\nusing U=S::Update;\nusing I=S::Weight;\n\nstruct Ref {S::State\
    \ state;std::vector<std::size_t> ids;};\nstatic Ref baseline(int n,const std::vector<E>&\
    \ edges,bool exhaustive){\n    std::vector<std::size_t> a;\n    for(std::size_t\
    \ i=0;i<edges.size();i++)if(edges[i].weight)a.push_back(i);\n    std::sort(a.begin(),a.end(),[&](auto\
    \ i,auto j){\n        return std::pair{*edges[i].weight,i}<std::pair{*edges[j].weight,j};\n\
    \    });\n    std::vector<int> p(n);\n    const auto root=[&](int i){while(p[i]!=i)i=p[i];return\
    \ i;};\n    std::iota(p.begin(),p.end(),0);\n    Ref r{{0,n},{}};\n    for(auto\
    \ i:a){\n        const auto& e=edges[i];\n        const int x=root(e.u),y=root(e.v);\n\
    \        if(x!=y){p[x]=y;--r.state.components;r.state.weight+=*e.weight;r.ids.push_back(i);}\n\
    \    }\n    std::sort(r.ids.begin(),r.ids.end());\n    if(exhaustive){\n     \
    \   int card=-1;\n        S::Total cost=0;\n        std::vector<std::size_t> lex,best;\n\
    \        for(unsigned mask=0;mask<(1u<<a.size());mask++){\n            const int\
    \ k=std::popcount(mask);\n            if(k<card)continue;\n            std::iota(p.begin(),p.end(),0);\n\
    \            bool valid=true;\n            S::Total total=0;\n            std::vector<std::size_t>\
    \ now;\n            for(std::size_t j=0;j<a.size();j++)if(mask>>j&1){\n      \
    \          const auto& e=edges[a[j]];\n                const int x=root(e.u),y=root(e.v);\n\
    \                if(x==y){valid=false;break;}\n                p[x]=y;total+=*e.weight;now.push_back(j);\n\
    \            }\n            if(valid&&(k>card||total<cost||(total==cost&&now<lex))){\n\
    \                card=k;cost=total;lex=std::move(now);\n            }\n      \
    \  }\n        for(auto j:lex)best.push_back(a[j]);\n        std::sort(best.begin(),best.end());\n\
    \        assert(r.ids==best&&r.state.weight==cost&&r.state.components==n-card);\n\
    \    }\n    return r;\n}\nstatic std::size_t checked=0,enum_checked=0;\nstatic\
    \ void check(int n,std::vector<E> e,const std::vector<U>& u,bool exhaustive){\n\
    \    const auto a=S::solve(n,e,u,true),b=S::solve(n,e,u);\n    assert(a.states==b.states&&a.trace&&!b.trace&&a.states.size()==u.size()+1);\n\
    \    assert(a.trace->changes.size()==u.size());\n    auto known=a.trace->initial_edges;\n\
    \    for(std::size_t t=0;t<=u.size();t++){\n        if(t){\n            e[u[t-1].edge].weight=u[t-1].weight;\n\
    \            const auto change=a.trace->changes[t-1];\n            if(change.removed){\n\
    \                const auto x=std::lower_bound(known.begin(),known.end(),*change.removed);\n\
    \                assert(x!=known.end()&&*x==*change.removed);\n              \
    \  known.erase(x);\n            }\n            if(change.added){\n           \
    \     const auto x=std::lower_bound(known.begin(),known.end(),*change.added);\n\
    \                assert(x==known.end()||*x!=*change.added);\n                known.insert(x,*change.added);\n\
    \            }\n        }\n        auto v=baseline(n,e,exhaustive);\n        assert(a.states[t]==v.state&&known==v.ids);\n\
    \        ++checked;\n        enum_checked+=exhaustive;\n    }\n}\nint main(){\n\
    \    std::mt19937_64 gen(17951347);\n    constexpr I L=std::numeric_limits<I>::min(),R=std::numeric_limits<I>::max();\n\
    \    check(0,{}, {},true);\n    check(5,{{0,1,L},{0,1,L},{1,0,R},{2,2,L},{3,4,std::nullopt}},\n\
    \          {{0,L},{1,L},{0,std::nullopt},{4,R},{2,L},{3,std::nullopt},{2,std::nullopt},{0,L},\n\
    \           {4,std::nullopt},{4,L}},true);\n    for(int z=0;z<4500;z++){\n   \
    \     const int n=z<650?1+int(gen()%7):1+int(gen()%29);\n        const int m=z<650?int(gen()%11):int(gen()%98);\n\
    \        const int q=z<650?int(gen()%21):int(gen()%96);\n        std::vector<E>\
    \ e;\n        std::vector<U> u;\n        const auto weight=[&]()->std::optional<I>{\n\
    \            if(gen()%7==0)return std::nullopt;\n            if(z%9==0&&gen()%3==0)return\
    \ gen()%2?L:R;\n            return I(gen()%13)-6;\n        };\n        for(int\
    \ i=0;i<m;i++)e.push_back({int(gen()%n),int(gen()%n),weight()});\n        for(int\
    \ j=0;j<q&&m;j++)u.push_back({gen()%std::size_t(m),weight()});\n        check(n,e,u,z<650);\n\
    \    }\n    {\n        constexpr std::size_t q=180000;\n        std::vector<U>\
    \ u;\n        for(std::size_t i=0;i<q;i++){\n            if(i%3==0)u.push_back({2,L});\n\
    \            else if(i%3==1)u.push_back({2,R});\n            else u.push_back({2,std::nullopt});\n\
    \        }\n        const std::vector<E> e{{0,1,1},{1,2,2},{0,2,std::nullopt}};\n\
    \        const auto a=S::solve(3,e,u,true);\n        assert(a.states[0].weight==3&&a.trace->initial_edges==std::vector<std::size_t>({0,1}));\n\
    \        for(std::size_t i=0;i<q;i++){\n            assert(a.states[i+1].components==1);\n\
    \            assert(a.states[i+1].weight==(i%3==0?S::Total(L)+1:3));\n       \
    \     if(i%3==0)assert(a.trace->changes[i].added==2&&a.trace->changes[i].removed==1);\n\
    \            if(i%3==1)assert(a.trace->changes[i].added==1&&a.trace->changes[i].removed==2);\n\
    \            if(i%3==2)assert((a.trace->changes[i]==S::Change{}));\n        }\n\
    \    }\n    {\n        const std::vector<E> loops{{149999,149999,0}};\n      \
    \  const std::vector<U> updates(20000,{0,1});\n        const auto a=S::solve(150000,loops,updates,true);\n\
    \        assert(a.states.back().components==150000&&a.states.back().weight==0);\n\
    \        assert(a.trace->initial_edges.empty()&&a.trace->changes.back()==S::Change{});\n\
    \    }\n    bool bad_edge=false,bad_update=false;\n    try{S::solve(1,std::vector<E>{{0,1,0}},{});}catch(const\
    \ std::out_of_range&){bad_edge=true;}\n    try{S::solve(1,{},std::vector<U>{{0,0}});}catch(const\
    \ std::out_of_range&){bad_update=true;}\n    assert(bad_edge&&bad_update);\n \
    \   std::cout<<checked<<\" snapshots with exact canonical membership and \"<<enum_checked<<\"\
    \ exhaustive forest checks\\n\";\n}\n"
  code: "#include \"../fast/graph/OfflineDynamicSpanningForest.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <iostream>\n#include <limits>\n#include <numeric>\n#include <optional>\n#include\
    \ <random>\n#include <utility>\n#include <vector>\nusing S=eez::fast::OfflineDynamicSpanningForest;\n\
    using E=S::Edge;\nusing U=S::Update;\nusing I=S::Weight;\n\nstruct Ref {S::State\
    \ state;std::vector<std::size_t> ids;};\nstatic Ref baseline(int n,const std::vector<E>&\
    \ edges,bool exhaustive){\n    std::vector<std::size_t> a;\n    for(std::size_t\
    \ i=0;i<edges.size();i++)if(edges[i].weight)a.push_back(i);\n    std::sort(a.begin(),a.end(),[&](auto\
    \ i,auto j){\n        return std::pair{*edges[i].weight,i}<std::pair{*edges[j].weight,j};\n\
    \    });\n    std::vector<int> p(n);\n    const auto root=[&](int i){while(p[i]!=i)i=p[i];return\
    \ i;};\n    std::iota(p.begin(),p.end(),0);\n    Ref r{{0,n},{}};\n    for(auto\
    \ i:a){\n        const auto& e=edges[i];\n        const int x=root(e.u),y=root(e.v);\n\
    \        if(x!=y){p[x]=y;--r.state.components;r.state.weight+=*e.weight;r.ids.push_back(i);}\n\
    \    }\n    std::sort(r.ids.begin(),r.ids.end());\n    if(exhaustive){\n     \
    \   int card=-1;\n        S::Total cost=0;\n        std::vector<std::size_t> lex,best;\n\
    \        for(unsigned mask=0;mask<(1u<<a.size());mask++){\n            const int\
    \ k=std::popcount(mask);\n            if(k<card)continue;\n            std::iota(p.begin(),p.end(),0);\n\
    \            bool valid=true;\n            S::Total total=0;\n            std::vector<std::size_t>\
    \ now;\n            for(std::size_t j=0;j<a.size();j++)if(mask>>j&1){\n      \
    \          const auto& e=edges[a[j]];\n                const int x=root(e.u),y=root(e.v);\n\
    \                if(x==y){valid=false;break;}\n                p[x]=y;total+=*e.weight;now.push_back(j);\n\
    \            }\n            if(valid&&(k>card||total<cost||(total==cost&&now<lex))){\n\
    \                card=k;cost=total;lex=std::move(now);\n            }\n      \
    \  }\n        for(auto j:lex)best.push_back(a[j]);\n        std::sort(best.begin(),best.end());\n\
    \        assert(r.ids==best&&r.state.weight==cost&&r.state.components==n-card);\n\
    \    }\n    return r;\n}\nstatic std::size_t checked=0,enum_checked=0;\nstatic\
    \ void check(int n,std::vector<E> e,const std::vector<U>& u,bool exhaustive){\n\
    \    const auto a=S::solve(n,e,u,true),b=S::solve(n,e,u);\n    assert(a.states==b.states&&a.trace&&!b.trace&&a.states.size()==u.size()+1);\n\
    \    assert(a.trace->changes.size()==u.size());\n    auto known=a.trace->initial_edges;\n\
    \    for(std::size_t t=0;t<=u.size();t++){\n        if(t){\n            e[u[t-1].edge].weight=u[t-1].weight;\n\
    \            const auto change=a.trace->changes[t-1];\n            if(change.removed){\n\
    \                const auto x=std::lower_bound(known.begin(),known.end(),*change.removed);\n\
    \                assert(x!=known.end()&&*x==*change.removed);\n              \
    \  known.erase(x);\n            }\n            if(change.added){\n           \
    \     const auto x=std::lower_bound(known.begin(),known.end(),*change.added);\n\
    \                assert(x==known.end()||*x!=*change.added);\n                known.insert(x,*change.added);\n\
    \            }\n        }\n        auto v=baseline(n,e,exhaustive);\n        assert(a.states[t]==v.state&&known==v.ids);\n\
    \        ++checked;\n        enum_checked+=exhaustive;\n    }\n}\nint main(){\n\
    \    std::mt19937_64 gen(17951347);\n    constexpr I L=std::numeric_limits<I>::min(),R=std::numeric_limits<I>::max();\n\
    \    check(0,{}, {},true);\n    check(5,{{0,1,L},{0,1,L},{1,0,R},{2,2,L},{3,4,std::nullopt}},\n\
    \          {{0,L},{1,L},{0,std::nullopt},{4,R},{2,L},{3,std::nullopt},{2,std::nullopt},{0,L},\n\
    \           {4,std::nullopt},{4,L}},true);\n    for(int z=0;z<4500;z++){\n   \
    \     const int n=z<650?1+int(gen()%7):1+int(gen()%29);\n        const int m=z<650?int(gen()%11):int(gen()%98);\n\
    \        const int q=z<650?int(gen()%21):int(gen()%96);\n        std::vector<E>\
    \ e;\n        std::vector<U> u;\n        const auto weight=[&]()->std::optional<I>{\n\
    \            if(gen()%7==0)return std::nullopt;\n            if(z%9==0&&gen()%3==0)return\
    \ gen()%2?L:R;\n            return I(gen()%13)-6;\n        };\n        for(int\
    \ i=0;i<m;i++)e.push_back({int(gen()%n),int(gen()%n),weight()});\n        for(int\
    \ j=0;j<q&&m;j++)u.push_back({gen()%std::size_t(m),weight()});\n        check(n,e,u,z<650);\n\
    \    }\n    {\n        constexpr std::size_t q=180000;\n        std::vector<U>\
    \ u;\n        for(std::size_t i=0;i<q;i++){\n            if(i%3==0)u.push_back({2,L});\n\
    \            else if(i%3==1)u.push_back({2,R});\n            else u.push_back({2,std::nullopt});\n\
    \        }\n        const std::vector<E> e{{0,1,1},{1,2,2},{0,2,std::nullopt}};\n\
    \        const auto a=S::solve(3,e,u,true);\n        assert(a.states[0].weight==3&&a.trace->initial_edges==std::vector<std::size_t>({0,1}));\n\
    \        for(std::size_t i=0;i<q;i++){\n            assert(a.states[i+1].components==1);\n\
    \            assert(a.states[i+1].weight==(i%3==0?S::Total(L)+1:3));\n       \
    \     if(i%3==0)assert(a.trace->changes[i].added==2&&a.trace->changes[i].removed==1);\n\
    \            if(i%3==1)assert(a.trace->changes[i].added==1&&a.trace->changes[i].removed==2);\n\
    \            if(i%3==2)assert((a.trace->changes[i]==S::Change{}));\n        }\n\
    \    }\n    {\n        const std::vector<E> loops{{149999,149999,0}};\n      \
    \  const std::vector<U> updates(20000,{0,1});\n        const auto a=S::solve(150000,loops,updates,true);\n\
    \        assert(a.states.back().components==150000&&a.states.back().weight==0);\n\
    \        assert(a.trace->initial_edges.empty()&&a.trace->changes.back()==S::Change{});\n\
    \    }\n    bool bad_edge=false,bad_update=false;\n    try{S::solve(1,std::vector<E>{{0,1,0}},{});}catch(const\
    \ std::out_of_range&){bad_edge=true;}\n    try{S::solve(1,{},std::vector<U>{{0,0}});}catch(const\
    \ std::out_of_range&){bad_update=true;}\n    assert(bad_edge&&bad_update);\n \
    \   std::cout<<checked<<\" snapshots with exact canonical membership and \"<<enum_checked<<\"\
    \ exhaustive forest checks\\n\";\n}\n"
  dependsOn:
  - fast/graph/OfflineDynamicSpanningForest.hpp
  - fast/graph/IntervalMSF.hpp
  isVerificationFile: false
  path: tests/offline_dynamic_spanning_forest.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/offline_dynamic_spanning_forest.cpp
layout: document
redirect_from:
- /library/tests/offline_dynamic_spanning_forest.cpp
- /library/tests/offline_dynamic_spanning_forest.cpp.html
title: tests/offline_dynamic_spanning_forest.cpp
---
