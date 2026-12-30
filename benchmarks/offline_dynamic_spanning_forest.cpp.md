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
    \  return out;\n    }\n};\n\n} // namespace eez::fast\n#line 4 \"benchmarks/offline_dynamic_spanning_forest.cpp\"\
    \n#include <array>\n#include <cassert>\n#include <chrono>\n#line 9 \"benchmarks/offline_dynamic_spanning_forest.cpp\"\
    \n#include <iostream>\n#line 11 \"benchmarks/offline_dynamic_spanning_forest.cpp\"\
    \n#include <random>\n#include <set>\n#include <tuple>\n#line 16 \"benchmarks/offline_dynamic_spanning_forest.cpp\"\
    \nusing S=eez::fast::OfflineDynamicSpanningForest;\nusing E=S::Edge;\nusing U=S::Update;\n\
    using I=S::Weight;\nusing C=std::chrono::steady_clock;\n\nstatic S::Result ordered(int\
    \ n,std::vector<E> e,const std::vector<U>& updates){\n    std::set<std::pair<I,std::size_t>>\
    \ active;\n    for(std::size_t i=0;i<e.size();i++)\n        if(e[i].weight&&e[i].u!=e[i].v)active.emplace(*e[i].weight,i);\n\
    \    S::Result out{std::vector<S::State>(updates.size()+1),S::Trace{}};\n    auto&\
    \ trace=*out.trace;\n    trace.changes.resize(updates.size());\n    std::vector<int>\
    \ dsu(n);\n    const auto find=[&](int x){\n        while(dsu[x]>=0){\n      \
    \      if(dsu[dsu[x]]>=0)dsu[x]=dsu[dsu[x]];\n            x=dsu[x];\n        }\n\
    \        return x;\n    };\n    std::vector<std::size_t> stamp(e.size()),prev,now;\n\
    \    std::size_t serial=0;\n    for(std::size_t t=0;t<=updates.size();t++){\n\
    \        if(t){\n            const auto u=updates[t-1];\n            auto& a=e[u.edge];\n\
    \            if(a.weight==u.weight||a.u==a.v){\n                a.weight=u.weight;\n\
    \                out.states[t]=out.states[t-1];\n                continue;\n \
    \           }\n            if(a.weight)active.erase({*a.weight,u.edge});\n   \
    \         if(u.weight)active.emplace(*u.weight,u.edge);\n            a.weight=u.weight;\n\
    \        }\n        std::fill(dsu.begin(),dsu.end(),-1);\n        auto state=S::State{0,n};\n\
    \        now.clear();\n        for(auto[w,i]:active){\n            int x=find(e[i].u),y=find(e[i].v);\n\
    \            if(x==y)continue;\n            if(dsu[x]>dsu[y])std::swap(x,y);\n\
    \            dsu[x]+=dsu[y];dsu[y]=x;\n            --state.components;state.weight+=w;\n\
    \            if(t&&stamp[i]!=serial)trace.changes[t-1].added=i;\n            stamp[i]=serial+1;\n\
    \            now.push_back(i);\n            if(state.components==1)break;\n  \
    \      }\n        if(t){\n            for(auto id:prev)if(stamp[id]!=serial+1)trace.changes[t-1].removed=id;\n\
    \        }else{\n            trace.initial_edges=now;\n            std::sort(trace.initial_edges.begin(),trace.initial_edges.end());\n\
    \        }\n        prev.swap(now);\n        ++serial;\n        out.states[t]=state;\n\
    \    }\n    return out;\n}\n// Equivalent use of the existing fixed-weight lifetime\
    \ solver:\n// group all versions by logical edge ID to preserve the original tie\
    \ rule.\nstatic S::Result lifetimes(int n,const std::vector<E>& e,const std::vector<U>&\
    \ updates){\n    using namespace eez::fast::interval_msf;\n    std::vector<std::vector<Edge>>\
    \ versions(e.size());\n    std::vector<int> start(e.size());\n    std::vector<std::optional<I>>\
    \ w;\n    w.reserve(e.size());\n    for(auto a:e)w.push_back(a.weight);\n    for(std::size_t\
    \ j=0;j<updates.size();j++){\n        const auto u=updates[j];\n        const\
    \ auto i=u.edge;\n        const auto a=e[i];\n        const int t=int(j+1);\n\
    \        if(w[i]==u.weight||a.u==a.v)continue;\n        if(w[i])versions[i].push_back({a.u,a.v,*w[i],start[i],t});\n\
    \        start[i]=t;\n        w[i]=u.weight;\n    }\n    const int finish=int(updates.size()+1);\n\
    \    std::vector<Edge> flat;\n    std::vector<std::size_t> end;\n    for(std::size_t\
    \ i=0;i<e.size();i++){\n        const auto a=e[i];\n        if(w[i]&&a.u!=a.v)versions[i].push_back({a.u,a.v,*w[i],start[i],finish});\n\
    \        for(auto b:versions[i])flat.push_back(b);\n        end.push_back(flat.size());\n\
    \    }\n    const auto raw=solve(n,finish,flat);\n    S::Result out{{},S::Trace{}};\n\
    \    out.states.reserve(raw.at.size());\n    for(auto c:raw.at)out.states.push_back({c.weight,c.components});\n\
    \    out.trace->changes.resize(updates.size());\n    std::size_t b=0;\n    for(std::size_t\
    \ i=0;i<e.size();i++){\n        int l=-1,r=-1;\n        const auto emit=[&](){\n\
    \            if(l==0)out.trace->initial_edges.push_back(i);\n            else\
    \ if(l>0)out.trace->changes[l-1].added=i;\n            if(r>0&&r<finish)out.trace->changes[r-1].removed=i;\n\
    \        };\n        while(b<end[i])for(auto [x,y]:raw.active[b++]){\n       \
    \     if(x==r)r=y;\n            else {emit();l=x;r=y;}\n        }\n        emit();\n\
    \    }\n    return out;\n}\nint main(){\n    std::mt19937_64 rng(230547113);\n\
    \    for(auto[n,m,q,mode]:{std::tuple{4200,18500,4000,0},{3600,16000,5200,1},\n\
    \                          {2800,2800,3000,2},{95,220,3,3},{1800,7200,3000,4}}){\n\
    \        std::vector<E> edges;\n        std::vector<U> updates;\n        const\
    \ auto weight=[&]()->I{return I(rng()%2000001)-1000000;};\n        for(int i=1;i<n;i++)edges.push_back({i,i-1,weight()});\n\
    \        while(int(edges.size())<m)edges.push_back({int(rng()%n),int(rng()%n),weight()});\n\
    \        if(mode==0)for(std::size_t i=n-1;i<edges.size();i++)if(i%4==0)edges[i].weight.reset();\n\
    \        if(mode==2)edges.back()={0,n-1,0};\n        for(int i=0;i<q;i++){\n \
    \           if(mode==4){const auto j=rng()%std::size_t(m);updates.push_back({j,edges[j].weight});}\n\
    \            else{\n                const auto j=mode==1?rng()%16:mode==2?std::size_t(m-1):rng()%std::size_t(m);\n\
    \                updates.push_back({j,(i%7==0||(mode==2&&i%2==0))?std::nullopt:std::optional<I>{weight()}});\n\
    \            }\n        }\n        std::array<std::vector<double>,3> ms;\n   \
    \     const auto expected=ordered(n,edges,updates);\n        for(int i=0;i<5;i++)for(int\
    \ j=0;j<3;j++){\n            const int approach=(i+j)%3;\n            const auto\
    \ start=C::now();\n            const auto got=approach==0?ordered(n,edges,updates):approach==1?S::solve(n,edges,updates,true):lifetimes(n,edges,updates);\n\
    \            const auto finish=C::now();\n            assert(got==expected);\n\
    \            ms[approach].push_back(std::chrono::duration<double,std::milli>(finish-start).count());\n\
    \        }\n        for(auto& a:ms)std::sort(a.begin(),a.end());\n        std::cout<<\"\
    mode=\"<<mode<<\" n=\"<<n<<\" m=\"<<m<<\" q=\"<<q<<\" ordered/adapter/manual-versions\
    \ \"\n                 <<ms[0][2]<<\"/\"<<ms[1][2]<<\"/\"<<ms[2][2]<<\"ms\\n\"\
    <<std::flush;\n    }\n}\n"
  code: "#include \"../fast/graph/OfflineDynamicSpanningForest.hpp\"\n#include \"\
    ../fast/graph/IntervalMSF.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cassert>\n#include <chrono>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <iostream>\n#include <optional>\n#include <random>\n#include <set>\n#include\
    \ <tuple>\n#include <utility>\n#include <vector>\nusing S=eez::fast::OfflineDynamicSpanningForest;\n\
    using E=S::Edge;\nusing U=S::Update;\nusing I=S::Weight;\nusing C=std::chrono::steady_clock;\n\
    \nstatic S::Result ordered(int n,std::vector<E> e,const std::vector<U>& updates){\n\
    \    std::set<std::pair<I,std::size_t>> active;\n    for(std::size_t i=0;i<e.size();i++)\n\
    \        if(e[i].weight&&e[i].u!=e[i].v)active.emplace(*e[i].weight,i);\n    S::Result\
    \ out{std::vector<S::State>(updates.size()+1),S::Trace{}};\n    auto& trace=*out.trace;\n\
    \    trace.changes.resize(updates.size());\n    std::vector<int> dsu(n);\n   \
    \ const auto find=[&](int x){\n        while(dsu[x]>=0){\n            if(dsu[dsu[x]]>=0)dsu[x]=dsu[dsu[x]];\n\
    \            x=dsu[x];\n        }\n        return x;\n    };\n    std::vector<std::size_t>\
    \ stamp(e.size()),prev,now;\n    std::size_t serial=0;\n    for(std::size_t t=0;t<=updates.size();t++){\n\
    \        if(t){\n            const auto u=updates[t-1];\n            auto& a=e[u.edge];\n\
    \            if(a.weight==u.weight||a.u==a.v){\n                a.weight=u.weight;\n\
    \                out.states[t]=out.states[t-1];\n                continue;\n \
    \           }\n            if(a.weight)active.erase({*a.weight,u.edge});\n   \
    \         if(u.weight)active.emplace(*u.weight,u.edge);\n            a.weight=u.weight;\n\
    \        }\n        std::fill(dsu.begin(),dsu.end(),-1);\n        auto state=S::State{0,n};\n\
    \        now.clear();\n        for(auto[w,i]:active){\n            int x=find(e[i].u),y=find(e[i].v);\n\
    \            if(x==y)continue;\n            if(dsu[x]>dsu[y])std::swap(x,y);\n\
    \            dsu[x]+=dsu[y];dsu[y]=x;\n            --state.components;state.weight+=w;\n\
    \            if(t&&stamp[i]!=serial)trace.changes[t-1].added=i;\n            stamp[i]=serial+1;\n\
    \            now.push_back(i);\n            if(state.components==1)break;\n  \
    \      }\n        if(t){\n            for(auto id:prev)if(stamp[id]!=serial+1)trace.changes[t-1].removed=id;\n\
    \        }else{\n            trace.initial_edges=now;\n            std::sort(trace.initial_edges.begin(),trace.initial_edges.end());\n\
    \        }\n        prev.swap(now);\n        ++serial;\n        out.states[t]=state;\n\
    \    }\n    return out;\n}\n// Equivalent use of the existing fixed-weight lifetime\
    \ solver:\n// group all versions by logical edge ID to preserve the original tie\
    \ rule.\nstatic S::Result lifetimes(int n,const std::vector<E>& e,const std::vector<U>&\
    \ updates){\n    using namespace eez::fast::interval_msf;\n    std::vector<std::vector<Edge>>\
    \ versions(e.size());\n    std::vector<int> start(e.size());\n    std::vector<std::optional<I>>\
    \ w;\n    w.reserve(e.size());\n    for(auto a:e)w.push_back(a.weight);\n    for(std::size_t\
    \ j=0;j<updates.size();j++){\n        const auto u=updates[j];\n        const\
    \ auto i=u.edge;\n        const auto a=e[i];\n        const int t=int(j+1);\n\
    \        if(w[i]==u.weight||a.u==a.v)continue;\n        if(w[i])versions[i].push_back({a.u,a.v,*w[i],start[i],t});\n\
    \        start[i]=t;\n        w[i]=u.weight;\n    }\n    const int finish=int(updates.size()+1);\n\
    \    std::vector<Edge> flat;\n    std::vector<std::size_t> end;\n    for(std::size_t\
    \ i=0;i<e.size();i++){\n        const auto a=e[i];\n        if(w[i]&&a.u!=a.v)versions[i].push_back({a.u,a.v,*w[i],start[i],finish});\n\
    \        for(auto b:versions[i])flat.push_back(b);\n        end.push_back(flat.size());\n\
    \    }\n    const auto raw=solve(n,finish,flat);\n    S::Result out{{},S::Trace{}};\n\
    \    out.states.reserve(raw.at.size());\n    for(auto c:raw.at)out.states.push_back({c.weight,c.components});\n\
    \    out.trace->changes.resize(updates.size());\n    std::size_t b=0;\n    for(std::size_t\
    \ i=0;i<e.size();i++){\n        int l=-1,r=-1;\n        const auto emit=[&](){\n\
    \            if(l==0)out.trace->initial_edges.push_back(i);\n            else\
    \ if(l>0)out.trace->changes[l-1].added=i;\n            if(r>0&&r<finish)out.trace->changes[r-1].removed=i;\n\
    \        };\n        while(b<end[i])for(auto [x,y]:raw.active[b++]){\n       \
    \     if(x==r)r=y;\n            else {emit();l=x;r=y;}\n        }\n        emit();\n\
    \    }\n    return out;\n}\nint main(){\n    std::mt19937_64 rng(230547113);\n\
    \    for(auto[n,m,q,mode]:{std::tuple{4200,18500,4000,0},{3600,16000,5200,1},\n\
    \                          {2800,2800,3000,2},{95,220,3,3},{1800,7200,3000,4}}){\n\
    \        std::vector<E> edges;\n        std::vector<U> updates;\n        const\
    \ auto weight=[&]()->I{return I(rng()%2000001)-1000000;};\n        for(int i=1;i<n;i++)edges.push_back({i,i-1,weight()});\n\
    \        while(int(edges.size())<m)edges.push_back({int(rng()%n),int(rng()%n),weight()});\n\
    \        if(mode==0)for(std::size_t i=n-1;i<edges.size();i++)if(i%4==0)edges[i].weight.reset();\n\
    \        if(mode==2)edges.back()={0,n-1,0};\n        for(int i=0;i<q;i++){\n \
    \           if(mode==4){const auto j=rng()%std::size_t(m);updates.push_back({j,edges[j].weight});}\n\
    \            else{\n                const auto j=mode==1?rng()%16:mode==2?std::size_t(m-1):rng()%std::size_t(m);\n\
    \                updates.push_back({j,(i%7==0||(mode==2&&i%2==0))?std::nullopt:std::optional<I>{weight()}});\n\
    \            }\n        }\n        std::array<std::vector<double>,3> ms;\n   \
    \     const auto expected=ordered(n,edges,updates);\n        for(int i=0;i<5;i++)for(int\
    \ j=0;j<3;j++){\n            const int approach=(i+j)%3;\n            const auto\
    \ start=C::now();\n            const auto got=approach==0?ordered(n,edges,updates):approach==1?S::solve(n,edges,updates,true):lifetimes(n,edges,updates);\n\
    \            const auto finish=C::now();\n            assert(got==expected);\n\
    \            ms[approach].push_back(std::chrono::duration<double,std::milli>(finish-start).count());\n\
    \        }\n        for(auto& a:ms)std::sort(a.begin(),a.end());\n        std::cout<<\"\
    mode=\"<<mode<<\" n=\"<<n<<\" m=\"<<m<<\" q=\"<<q<<\" ordered/adapter/manual-versions\
    \ \"\n                 <<ms[0][2]<<\"/\"<<ms[1][2]<<\"/\"<<ms[2][2]<<\"ms\\n\"\
    <<std::flush;\n    }\n}\n"
  dependsOn:
  - fast/graph/OfflineDynamicSpanningForest.hpp
  - fast/graph/IntervalMSF.hpp
  isVerificationFile: false
  path: benchmarks/offline_dynamic_spanning_forest.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/offline_dynamic_spanning_forest.cpp
layout: document
redirect_from:
- /library/benchmarks/offline_dynamic_spanning_forest.cpp
- /library/benchmarks/offline_dynamic_spanning_forest.cpp.html
title: benchmarks/offline_dynamic_spanning_forest.cpp
---
