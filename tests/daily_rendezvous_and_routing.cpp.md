---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/FuelPriceRouting.hpp
    title: "\u9802\u70B9\u3067\u306E\u8CC7\u6E90\u8FFD\u52A0\u8CBB\u7528\u30FB\u8FBA\
      \u3067\u306E\u8CC7\u6E90\u6D88\u8CBB\u4ED8\u304D\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/graph/FunctionalGraph.hpp
    title: "\u95A2\u6570\u30B0\u30E9\u30D5\u306E\u9589\u8DEF\u5206\u89E3\u30FB\u30B8\
      \u30E3\u30F3\u30D7\u30FB\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/graph/FunctionalRendezvous.hpp
    title: "\u95A2\u6570\u30B0\u30E9\u30D5\u306E\u56FA\u5B9A\u6B69\u5E45\u306B\u3088\
      \u308B\u6700\u5C0F\u540C\u6642\u5230\u9054\u6642\u523B"
  - icon: ':warning:'
    path: daily/tree/MinimumTreePathStabbing.hpp
    title: "\u68EE\u306E\u6307\u5B9A\u30D1\u30B9\u3092\u8986\u3046\u6700\u5C0F\u9802\
      \u70B9\u96C6\u5408 (MinimumTreePathStabbing)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/FunctionalRendezvous.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/FunctionalRendezvous.hpp.html\n\
    #line 2 \"daily/graph/FunctionalGraph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/FunctionalGraph.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    class FunctionalGraph {\n    template<class, class> friend class FunctionalGraphFold;\n\
    \    using U = std::uint64_t;\n    using Size = std::size_t;\n    struct Vertex\
    \ { int depth = 0, jump = 0, cycle = -1, pos = 0; };\n    std::vector<int> next_,\
    \ cyclic_;\n    std::vector<Vertex> data_;\n    std::vector<std::pair<int, int>>\
    \ cycles_; // (offset, length) in successor order.\n    void check(int v) const\
    \ {\n        if (v < 0 || static_cast<Size>(v) >= next_.size())\n            throw\
    \ std::out_of_range(\"functional graph vertex outside graph\");\n    }\n\n   \
    \ template<class Visit>\n    int tail(int v, int target, Visit visit) const {\n\
    \        while (data_[v].depth > target) {\n            const int up = data_[v].jump;\n\
    \            bool block = data_[up].depth >= target;\n            visit(v, block);\n\
    \            v = block ? up : next_[v];\n        }\n        return v;\n    }\n\
    \    template<class BuildBlock>\n    FunctionalGraph(std::span<const int> successor,\
    \ BuildBlock build) {\n        if (successor.size() > static_cast<Size>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many functional graph vertices\");\n\
    \        const int n = static_cast<int>(successor.size());\n        next_.assign(successor.begin(),\
    \ successor.end());\n        data_.resize(n);\n        std::vector<int> indegree(n),\
    \ peeled;\n        peeled.reserve(n);\n        for (int w : successor) { check(w);\
    \ ++indegree[w]; }\n        for (int v = 0; v < n; ++v) if (!indegree[v]) peeled.push_back(v);\n\
    \        for (Size i = 0; i < peeled.size(); ++i) {\n            const int w =\
    \ next_[peeled[i]];\n            if (--indegree[w] == 0) peeled.push_back(w);\n\
    \        }\n        for (int v = 0; v < n; ++v) {\n            if (!indegree[v]\
    \ || data_[v].cycle != -1) continue;\n            const int c = static_cast<int>(cycles_.size()),\
    \ off = static_cast<int>(cyclic_.size());\n            int w = v;\n          \
    \  do {\n                data_[w] = {0, w, c, static_cast<int>(cyclic_.size())\
    \ - off};\n                cyclic_.push_back(w);\n                w = next_[w];\n\
    \            } while (w != v);\n            cycles_.emplace_back(off, static_cast<int>(cyclic_.size())\
    \ - off);\n        }\n        for (auto it = peeled.rbegin(); it != peeled.rend();\
    \ ++it) {\n            const int v = *it, p = next_[v], a = data_[p].jump, b =\
    \ data_[a].jump;\n            data_[v] = {data_[p].depth + 1, p, data_[p].cycle,\
    \ data_[p].pos};\n            // Merge equal adjacent tail blocks (lengths 1,\
    \ 3, 7, ...).\n            if (data_[p].depth - data_[a].depth == data_[a].depth\
    \ - data_[b].depth) {\n                data_[v].jump = b;\n                build(v,\
    \ p, a, true);\n            } else build(v, p, a, false);\n        }\n    }\n\
    public:\n    explicit FunctionalGraph(std::span<const int> successor)\n      \
    \  : FunctionalGraph(successor, [](int,int,int,bool){}) {}\n    int size() const\
    \ { return static_cast<int>(next_.size()); }\n    int cycle_count() const { return\
    \ static_cast<int>(cycles_.size()); }\n    int cycle_id(int v) const { check(v);\
    \ return data_[v].cycle; }\n    int depth(int v) const { check(v); return data_[v].depth;\
    \ }\n    int entry(int v) const {\n        check(v); const auto& d = data_[v];\n\
    \        return cyclic_[cycles_[d.cycle].first + d.pos];\n    }\n    std::span<const\
    \ int> cycle(int id) const {\n        const auto [off,len] = cycles_.at(id);\n\
    \        return std::span<const int>(cyclic_).subspan(off,len);\n    }\n    int\
    \ jump(int v, U steps) const {\n        check(v);\n        const U depth = data_[v].depth;\n\
    \        if (steps < depth) return tail(v, static_cast<int>(depth - steps), [](int,bool){});\n\
    \        const auto& d = data_[v];\n        const auto [start, length] = cycles_[d.cycle];\n\
    \        return cyclic_[start + (U(d.pos) + (steps - depth) % length) % length];\n\
    \    }\n\n    // First time at target; -1 if unreachable.\n    int distance(int\
    \ from, int target) const {\n        check(from); check(target);\n        const\
    \ auto& a = data_[from]; const auto& b = data_[target];\n        if (a.cycle !=\
    \ b.cycle) return -1;\n        if (b.depth) {\n            if (a.depth < b.depth\
    \ || tail(from, b.depth, [](int,bool){}) != target) return -1;\n            return\
    \ a.depth - b.depth;\n        }\n        const U len = cycles_[a.cycle].second;\n\
    \        return static_cast<int>(U(a.depth) + (U(b.pos) + len - a.pos) % len);\n\
    \    }\n};\n} // namespace eez::daily\n#line 4 \"daily/graph/FunctionalRendezvous.hpp\"\
    \n#include <algorithm>\n#line 6 \"daily/graph/FunctionalRendezvous.hpp\"\n#include\
    \ <numeric>\n#include <optional>\n#line 11 \"daily/graph/FunctionalRendezvous.hpp\"\
    \n\nnamespace eez::daily {\nstruct RendezvousMeeting { std::uint64_t round; int\
    \ vertex; };\n\nclass FunctionalRendezvous {\n    using U=std::uint64_t;\n   \
    \ using I=std::int64_t;\n    FunctionalGraph graph_;\n    std::vector<int> phase_;\n\
    \    static I mod(I x,I m) { x%=m;return x<0?x+m:x; }\n    static I inverse(I\
    \ x,I m) {\n        I a=1,b=0,n=m;\n        while(n) {\n            const I q=x/n,\
    \ t=x-q*n,c=a-q*b;\n            x=n;n=t;a=b;b=c;\n        }\n        return mod(a,m);\n\
    \    }\npublic:\n    explicit FunctionalRendezvous(std::span<const int> successor):graph_(successor),phase_(graph_.size())\
    \ {\n        for(int c=0;c<graph_.cycle_count();++c) {\n            const auto\
    \ cycle=graph_.cycle(c);\n            for(std::size_t i=0;i<cycle.size();++i)\
    \ phase_[cycle[i]]=static_cast<int>(i);\n        }\n    }\n    // Return the first\
    \ simultaneous meeting at an integer round; both strides are positive.\n    std::optional<RendezvousMeeting>\
    \ first_meeting(int u,int v,U a=1,U b=1) const {\n        if(!a||!b) throw std::invalid_argument(\"\
    functional rendezvous requires positive strides\");\n        const U du=graph_.depth(u),dv=graph_.depth(v);\n\
    \        if(u==v) return RendezvousMeeting{0,u};\n        const int cid=graph_.cycle_id(u);\n\
    \        if(cid!=graph_.cycle_id(v)) return std::nullopt;\n        const U enter_u=du/a+U(du%a!=0),enter_v=dv/b+U(dv%b!=0);\n\
    \        if(a==b && du==dv && graph_.entry(u)==graph_.entry(v)) {\n          \
    \  U lo=0,hi=enter_u;\n            while(hi-lo>1) {\n                const U mid=lo+(hi-lo)/2;\n\
    \                if(graph_.jump(u,a*mid)==graph_.jump(v,b*mid)) hi=mid;\n    \
    \            else lo=mid;\n            }\n            if(hi<enter_u) return RendezvousMeeting{hi,graph_.jump(u,a*hi)};\n\
    \        } else if(a!=b) {\n            if(a<b) return first_meeting(v,u,b,a);\n\
    \            if(du>=dv && (du-dv)%(a-b)==0) {\n                const U t=(du-dv)/(a-b);\n\
    \                if(t<enter_u && t<enter_v) {\n                    const int pos=graph_.jump(u,a*t);\n\
    \                    if(pos==graph_.jump(v,b*t)) return RendezvousMeeting{t,pos};\n\
    \                }\n            }\n        }\n        const auto cycle=graph_.cycle(cid);\n\
    \        const I l=static_cast<I>(cycle.size());\n        const I pu=I(phase_[graph_.entry(u)])-I(du),pv=I(phase_[graph_.entry(v)])-I(dv);\n\
    \        const I aa=I(a%U(l)),bb=I(b%U(l)),diff=mod(aa-bb,l),rhs=mod(pv-pu,l);\n\
    \        const I divisor=std::gcd(diff,l);\n        if(rhs%divisor) return std::nullopt;\n\
    \        const I period=l/divisor;\n        const I t0=period==1?0:(rhs/divisor*inverse(diff/divisor,period))%period;\n\
    \        const I lower=static_cast<I>(std::max(enter_u,enter_v));\n        const\
    \ I t=lower+mod(t0-lower,period);\n        const I pos=mod(mod(pu,l)+aa*(t%l),l);\n\
    \        return RendezvousMeeting{U(t),cycle[static_cast<std::size_t>(pos)]};\n\
    \    }\n};\n}  // namespace eez::daily\n#line 2 \"daily/graph/FuelPriceRouting.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/FuelPriceRouting.hpp.html\n\
    #line 6 \"daily/graph/FuelPriceRouting.hpp\"\n#include <functional>\n#line 9 \"\
    daily/graph/FuelPriceRouting.hpp\"\n#include <queue>\n#line 14 \"daily/graph/FuelPriceRouting.hpp\"\
    \n\nnamespace eez::daily {\nstruct FuelRoad { int source,target; std::size_t consumption;\
    \ };\nstruct FuelAction {\n    enum Kind { Buy, Travel };\n    Kind kind;\n  \
    \  int vertex; // Vertex at which the action begins.\n    std::size_t road; //\
    \ Input ID for Travel; road_count for Buy.\n    std::size_t amount; // Quantity\
    \ bought or consumed.\n};\nstruct FuelRoute {\n    std::uint64_t cost;\n    std::size_t\
    \ final_fuel;\n    std::vector<FuelAction> actions;\n};\n\ninline std::optional<FuelRoute>\
    \ minimum_fuel_route(std::span<const std::uint64_t> price,\n    std::span<const\
    \ FuelRoad> roads,std::size_t capacity,int source,int target,\n    std::size_t\
    \ initial_fuel=0,std::size_t required_fuel=0) {\n    using Id=std::size_t;\n \
    \   using Cost=std::uint64_t;\n    const Id n=price.size(), bound=std::numeric_limits<Id>::max();\n\
    \    if(n>static_cast<Id>(std::numeric_limits<int>::max()) || capacity==bound\
    \ || (n && capacity+1>bound/n))\n        throw std::length_error(\"too many fuel\
    \ states\");\n    auto check=[&](int v) {\n        if(v<0 || static_cast<Id>(v)>=n)\
    \ throw std::out_of_range(\"fuel route vertex\");\n    };\n    check(source);check(target);\n\
    \    if(initial_fuel>capacity || required_fuel>capacity) throw std::invalid_argument(\"\
    fuel outside tank\");\n    const Id width=capacity+1,missing=roads.size(),states=n*width;\n\
    \    std::vector<std::vector<Id>> out(n);\n    for(Id i=0;i<roads.size();++i)\
    \ {\n        auto [u,v,w]=roads[i];check(u);check(v);\n        if(w<=capacity)\
    \ out[u].push_back(i);\n    }\n    using Item=std::pair<Cost,Id>;\n    std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ queue;\n    struct Pred { Id state,road; };\n    std::vector<Pred> pred(states,{states,missing});\n\
    \    std::vector<Cost> dist(states);\n    const Id start=Id(source)*width+initial_fuel;\n\
    \    pred[start].state=start;queue.emplace(0,start);\n    while(!queue.empty())\
    \ {\n        const auto [cost,s]=queue.top();queue.pop();\n        if(cost!=dist[s])\
    \ continue;\n        const int v=static_cast<int>(s/width);\n        const Id\
    \ load=s%width;\n        if(v==target && load>=required_fuel) {\n            FuelRoute\
    \ result{cost,load,{}};\n            for(Id x=s;x!=start;) {\n               \
    \ const auto [prev,road]=pred[x];\n                if(road==missing) {\n     \
    \               const int p=static_cast<int>(prev/width);\n                  \
    \  if(!result.actions.empty() && result.actions.back().kind==FuelAction::Buy &&\n\
    \                       result.actions.back().vertex==p) ++result.actions.back().amount;\n\
    \                    else result.actions.push_back({FuelAction::Buy,p,missing,1});\n\
    \                } else result.actions.push_back({FuelAction::Travel,roads[road].source,road,roads[road].consumption});\n\
    \                x=prev;\n            }\n            std::reverse(result.actions.begin(),result.actions.end());\n\
    \            return result;\n        }\n        auto relax=[&](Id t,Cost next,Id\
    \ road) {\n            if(pred[t].state==states || next<dist[t]) {\n         \
    \       pred[t]={s,road};dist[t]=next;queue.emplace(next,t);\n            }\n\
    \        };\n        if(load<capacity && price[v]<=std::numeric_limits<Cost>::max()-cost)\n\
    \            relax(s+1,cost+price[v],missing);\n        for(Id i:out[v]) {\n \
    \           const auto [u,to,w]=roads[i];(void)u;\n            if(w<=load) relax(Id(to)*width+load-w,cost,i);\n\
    \        }\n    }\n    return std::nullopt;\n}\n}  // namespace eez::daily\n#line\
    \ 2 \"daily/tree/MinimumTreePathStabbing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/MinimumTreePathStabbing.hpp.html\n\
    #line 4 \"daily/tree/MinimumTreePathStabbing.hpp\"\n#include <bit>\n#line 13 \"\
    daily/tree/MinimumTreePathStabbing.hpp\"\n\nnamespace eez::daily {\nstruct TreePathStabbing\
    \ {\n    std::vector<int> vertices;\n    std::vector<std::size_t> disjoint_paths;\n\
    };\n\ninline TreePathStabbing minimum_tree_path_stabbing(int n,std::span<const\
    \ std::pair<int,int>> edges,\n                                               \
    \   std::span<const std::pair<int,int>> paths) {\n    using Id=std::size_t;\n\
    \    if(n<0 || n==std::numeric_limits<int>::max()) throw std::invalid_argument(\"\
    invalid path-stabbing size\");\n    auto check=[&](int u){if(u<0||u>=n)throw std::out_of_range(\"\
    path-stabbing vertex\");};\n    std::vector<std::vector<std::pair<int,Id>>> adj(n);\n\
    \    for(Id i=0;i<edges.size();++i) {\n        const auto [u,v]=edges[i];check(u);check(v);\n\
    \        adj[u].emplace_back(v,i);adj[v].emplace_back(u,i);\n    }\n    std::vector<int>\
    \ root(n,-1),parent(n),depth(n),tin(n),tout(n);\n    std::vector<Id> incoming(n,edges.size());\n\
    \    int timer=0;\n    std::vector<std::pair<int,Id>> stack;\n    for(int s=0;s<n;++s)\
    \ if(root[s]==-1) {\n        root[s]=parent[s]=s;tin[s]=timer++;stack.emplace_back(s,0);\n\
    \        while(!stack.empty()) {\n            auto& [u,i]=stack.back();\n    \
    \        if(i==adj[u].size()) { tout[u]=timer;stack.pop_back();continue; }\n \
    \           const auto [v,e]=adj[u][i++];\n            if(e==incoming[u]) continue;\n\
    \            if(root[v]!=-1) throw std::invalid_argument(\"path stabbing requires\
    \ a forest\");\n            root[v]=s;parent[v]=u;depth[v]=depth[u]+1;incoming[v]=e;tin[v]=timer++;\n\
    \            stack.emplace_back(v,0);\n        }\n    }\n    const unsigned height=std::bit_width(static_cast<unsigned>(n));\n\
    \    std::vector<std::vector<int>> up(height,parent);\n    for(unsigned k=1;k<height;++k)\
    \ for(int u=0;u<n;++u) up[k][u]=up[k-1][up[k-1][u]];\n    auto lca=[&](int a,int\
    \ b) {\n        if(depth[a]<depth[b]) std::swap(a,b);\n        for(unsigned k=0,d=static_cast<unsigned>(depth[a]-depth[b]);d;++k,d>>=1)\n\
    \            if(d&1U) a=up[k][a];\n        if(a==b) return a;\n        for(unsigned\
    \ k=height;k-->0;) if(up[k][a]!=up[k][b]) {a=up[k][a];b=up[k][b];}\n        return\
    \ parent[a];\n    };\n    std::vector<int> tops(paths.size());\n    std::vector<Id>\
    \ order(paths.size());std::iota(order.begin(),order.end(),Id{0});\n    for(Id\
    \ i=0;i<paths.size();++i) {\n        const auto [a,b]=paths[i];check(a);check(b);\n\
    \        if(root[a]!=root[b]) throw std::invalid_argument(\"path endpoints in\
    \ different trees\");\n        tops[i]=lca(a,b);\n    }\n    std::stable_sort(order.begin(),order.end(),[&](Id\
    \ a,Id b){return depth[tops[a]]>depth[tops[b]];});\n    // Mark each selected\
    \ vertex's descendant interval. A point read counts marked ancestors.\n    std::vector<int>\
    \ bit(static_cast<Id>(n)+1);\n    auto add=[&](Id p,int d){for(++p;p<bit.size();p+=p&-p)\
    \ bit[p]+=d;};\n    auto prefix=[&](int u) {\n        std::int64_t ans=0;\n  \
    \      for(Id p=static_cast<Id>(tin[u])+1;p;p-=p&-p) ans+=bit[p];\n        return\
    \ ans;\n    };\n    TreePathStabbing result;\n    for(Id i:order) {\n        auto\
    \ [a,b]=paths[i];\n        const int z=tops[i];\n        if(prefix(a)+prefix(b)==prefix(z)+(parent[z]==z?0:prefix(parent[z])))\
    \ {\n            result.vertices.push_back(z);result.disjoint_paths.push_back(i);\n\
    \            add(tin[z],1);add(tout[z],-1);\n        }\n    }\n    return result;\n\
    }\n}  // namespace eez::daily\n#line 6 \"tests/daily_rendezvous_and_routing.cpp\"\
    \n#include <cassert>\n#line 10 \"tests/daily_rendezvous_and_routing.cpp\"\n#include\
    \ <random>\n#line 12 \"tests/daily_rendezvous_and_routing.cpp\"\nusing namespace\
    \ eez::daily;\nusing U=std::uint64_t;\nint main() {\n    std::mt19937_64 rng(49273);\n\
    \    auto r=[&](unsigned n){return static_cast<int>(rng()%n);};\n    for(int it=0;it<2800;++it)\
    \ {\n        const int n=1+r(20);\n        std::vector<int> next(n);\n       \
    \ for(int& x:next) x=r(n);\n        FunctionalRendezvous g(next);\n        auto\
    \ build=[&](U steps) {\n            std::vector<int> out(n);\n            for(int\
    \ s=0;s<n;++s) {\n                std::vector<int> seen(n,-1),orbit;\n       \
    \         int x=s;\n                for(;seen[x]==-1;x=next[x]) { seen[x]=static_cast<int>(orbit.size());orbit.push_back(x);\
    \ }\n                const U head=seen[x],len=orbit.size();\n                out[s]=orbit[steps<len?steps:head+(steps-head)%(len-head)];\n\
    \            }\n            return out;\n        };\n        const U a=it%4?1+r(37):rng()|1U,\
    \ b=it%5?1+r(37):rng()|1U;\n        for(auto [sa,sb]:{std::pair{a,b},std::pair{a,a},std::pair{U{1},U{1}},\n\
    \                          std::pair{std::numeric_limits<U>::max(),U{1}}}) {\n\
    \            const auto f=build(sa),h=build(sb);\n            for(int q=0;q<12;++q)\
    \ {\n                const int s=r(n),t=r(n);\n                std::vector<bool>\
    \ seen(n*n);\n                int u=s,v=t;U j=0;\n                while(u!=v &&\
    \ !seen[u*n+v]) {seen[u*n+v]=true;u=f[u];v=h[v];++j;}\n                const auto\
    \ ans=g.first_meeting(s,t,sa,sb);\n                assert(bool(ans)==(u==v));\n\
    \                if(ans) assert(ans->round==j && ans->vertex==u);\n          \
    \  }\n        }\n    }\n    for(int it=0;it<2400;++it) {\n        const int n=1+r(8),cap=r(8),m=r(24);\n\
    \        const int s=r(n),t=r(n),init=r(cap+1),required=r(cap+1);\n        std::vector<U>\
    \ price(n);\n        for(U& x:price) x=r(13);\n        std::vector<FuelRoad> roads;\n\
    \        for(int j=0;j<m;++j) roads.push_back({r(n),r(n),static_cast<std::size_t>(r(cap+3))});\n\
    \        const int width=cap+1,states=n*width;\n        std::vector<U> dist(states,1000000);\n\
    \        dist[s*width+init]=0;\n        for(int j=0;j<states;++j) {\n        \
    \    for(int u=0;u<n;++u) for(int f=0;f<cap;++f)\n                dist[u*width+f+1]=std::min(dist[u*width+f+1],dist[u*width+f]+price[u]);\n\
    \            for(auto [u,v,w]:roads) for(int f=static_cast<int>(w);f<=cap;++f)\n\
    \                dist[v*width+f-w]=std::min(dist[v*width+f-w],dist[u*width+f]);\n\
    \        }\n        U best=*std::min_element(dist.begin()+t*width+required,dist.begin()+(t+1)*width);\n\
    \        const auto got=minimum_fuel_route(price,roads,cap,s,t,init,required);\n\
    \        assert(bool(got)==(best<1000000));\n        if(got) {\n            int\
    \ now=s;std::size_t f=init;U value=0;\n            for(auto [kind,v,e,a]:got->actions)\
    \ {\n                assert(now==v);\n                if(kind==FuelAction::Buy)\
    \ { f+=a;value+=a*price[v];assert(f<=static_cast<U>(cap)); }\n               \
    \ else {\n                    auto edge=roads.at(e);\n                    assert(edge.source==now\
    \ && edge.consumption==a && a<=f);\n                    now=edge.target;f-=a;\n\
    \                }\n            }\n            assert(now==t && f>=static_cast<U>(required)\
    \ && f==got->final_fuel &&\n                   best==got->cost && value==best);\n\
    \        }\n    }\n    for(int it=0;it<2600;++it) {\n        const int n=1+r(10);\n\
    \        std::vector<std::pair<int,int>> edges,paths;\n        std::vector<std::vector<int>>\
    \ adj(n);\n        for(int i=1;i<n;++i) if(r(4)) {\n            const int p=r(i);\n\
    \            edges.emplace_back(i,p);adj[i].push_back(p);adj[p].push_back(i);\n\
    \        }\n        std::vector<unsigned> masks;\n        for(int j=r(13);j>0;--j)\
    \ {\n            const int s=r(n),t=r(n);\n            auto dfs=[&](auto self,int\
    \ u,int p,unsigned mask)->unsigned {\n                mask|=1U<<u;\n         \
    \       if(u==t) return mask;\n                for(int v:adj[u]) if(v!=p) if(unsigned\
    \ found=self(self,v,u,mask))return found;\n                return 0;\n       \
    \     };\n            const unsigned mask=dfs(dfs,s,-1,0);\n            if(mask)\
    \ { masks.push_back(mask);paths.emplace_back(s,t); }\n        }\n        auto\
    \ covers=[&](unsigned mask){return std::all_of(masks.begin(),masks.end(),[&](unsigned\
    \ a){return a&mask;});};\n        int best=n;\n        for(unsigned mask=0;mask<1U<<n;++mask)\
    \ if(covers(mask)) best=std::min(best,std::popcount(mask));\n        const auto\
    \ got=minimum_tree_path_stabbing(n,edges,paths);\n        assert(got.vertices.size()==static_cast<std::size_t>(best)\
    \ && got.disjoint_paths.size()==got.vertices.size());\n        unsigned chosen=0,covered=0;\n\
    \        for(int u:got.vertices) {assert(!(chosen>>u&1U));chosen|=1U<<u;}\n  \
    \      for(auto i:got.disjoint_paths) {\n            const auto mask=masks.at(i);assert(!(covered&mask));covered|=mask;\n\
    \        }\n        assert(covers(chosen));\n    }\n    constexpr U high=std::numeric_limits<U>::max();\n\
    \    const std::vector<U> price{high,0};\n    const std::vector<FuelRoad> roads{\
    \ {0,1,1}, {0,1,2} };\n    assert(minimum_fuel_route(price,roads,2,0,1)->cost==high);\n\
    \    assert(minimum_fuel_route(price,roads,2,0,1,0,2)->cost==high);\n    assert(!minimum_fuel_route(price,std::span<const\
    \ FuelRoad>(roads).subspan(1),2,0,1));\n    constexpr int N=120000;\n    std::vector<int>\
    \ chain(N);\n    std::iota(chain.begin(),chain.end(),1); chain.back()=N-1;\n \
    \   FunctionalRendezvous g(chain);\n    assert(g.first_meeting(0,1,1,1)->round==N-1);\n\
    \    assert(g.first_meeting(0,1,2,1)->round==1);\n    std::vector<std::pair<int,int>>\
    \ edges(N-1),paths(N/3);\n    for(int i=0;i<N-1;++i) edges[i]={i,i+1};\n    for(int\
    \ i=0;i<N/3;++i) paths[i]={3*i,3*i+2};\n    assert(minimum_tree_path_stabbing(N,edges,paths).vertices.size()==paths.size());\n\
    }\n"
  code: "#include \"../daily/graph/FunctionalRendezvous.hpp\"\n#include \"../daily/graph/FuelPriceRouting.hpp\"\
    \n#include \"../daily/tree/MinimumTreePathStabbing.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n#include\
    \ <numeric>\n#include <random>\n#include <vector>\nusing namespace eez::daily;\n\
    using U=std::uint64_t;\nint main() {\n    std::mt19937_64 rng(49273);\n    auto\
    \ r=[&](unsigned n){return static_cast<int>(rng()%n);};\n    for(int it=0;it<2800;++it)\
    \ {\n        const int n=1+r(20);\n        std::vector<int> next(n);\n       \
    \ for(int& x:next) x=r(n);\n        FunctionalRendezvous g(next);\n        auto\
    \ build=[&](U steps) {\n            std::vector<int> out(n);\n            for(int\
    \ s=0;s<n;++s) {\n                std::vector<int> seen(n,-1),orbit;\n       \
    \         int x=s;\n                for(;seen[x]==-1;x=next[x]) { seen[x]=static_cast<int>(orbit.size());orbit.push_back(x);\
    \ }\n                const U head=seen[x],len=orbit.size();\n                out[s]=orbit[steps<len?steps:head+(steps-head)%(len-head)];\n\
    \            }\n            return out;\n        };\n        const U a=it%4?1+r(37):rng()|1U,\
    \ b=it%5?1+r(37):rng()|1U;\n        for(auto [sa,sb]:{std::pair{a,b},std::pair{a,a},std::pair{U{1},U{1}},\n\
    \                          std::pair{std::numeric_limits<U>::max(),U{1}}}) {\n\
    \            const auto f=build(sa),h=build(sb);\n            for(int q=0;q<12;++q)\
    \ {\n                const int s=r(n),t=r(n);\n                std::vector<bool>\
    \ seen(n*n);\n                int u=s,v=t;U j=0;\n                while(u!=v &&\
    \ !seen[u*n+v]) {seen[u*n+v]=true;u=f[u];v=h[v];++j;}\n                const auto\
    \ ans=g.first_meeting(s,t,sa,sb);\n                assert(bool(ans)==(u==v));\n\
    \                if(ans) assert(ans->round==j && ans->vertex==u);\n          \
    \  }\n        }\n    }\n    for(int it=0;it<2400;++it) {\n        const int n=1+r(8),cap=r(8),m=r(24);\n\
    \        const int s=r(n),t=r(n),init=r(cap+1),required=r(cap+1);\n        std::vector<U>\
    \ price(n);\n        for(U& x:price) x=r(13);\n        std::vector<FuelRoad> roads;\n\
    \        for(int j=0;j<m;++j) roads.push_back({r(n),r(n),static_cast<std::size_t>(r(cap+3))});\n\
    \        const int width=cap+1,states=n*width;\n        std::vector<U> dist(states,1000000);\n\
    \        dist[s*width+init]=0;\n        for(int j=0;j<states;++j) {\n        \
    \    for(int u=0;u<n;++u) for(int f=0;f<cap;++f)\n                dist[u*width+f+1]=std::min(dist[u*width+f+1],dist[u*width+f]+price[u]);\n\
    \            for(auto [u,v,w]:roads) for(int f=static_cast<int>(w);f<=cap;++f)\n\
    \                dist[v*width+f-w]=std::min(dist[v*width+f-w],dist[u*width+f]);\n\
    \        }\n        U best=*std::min_element(dist.begin()+t*width+required,dist.begin()+(t+1)*width);\n\
    \        const auto got=minimum_fuel_route(price,roads,cap,s,t,init,required);\n\
    \        assert(bool(got)==(best<1000000));\n        if(got) {\n            int\
    \ now=s;std::size_t f=init;U value=0;\n            for(auto [kind,v,e,a]:got->actions)\
    \ {\n                assert(now==v);\n                if(kind==FuelAction::Buy)\
    \ { f+=a;value+=a*price[v];assert(f<=static_cast<U>(cap)); }\n               \
    \ else {\n                    auto edge=roads.at(e);\n                    assert(edge.source==now\
    \ && edge.consumption==a && a<=f);\n                    now=edge.target;f-=a;\n\
    \                }\n            }\n            assert(now==t && f>=static_cast<U>(required)\
    \ && f==got->final_fuel &&\n                   best==got->cost && value==best);\n\
    \        }\n    }\n    for(int it=0;it<2600;++it) {\n        const int n=1+r(10);\n\
    \        std::vector<std::pair<int,int>> edges,paths;\n        std::vector<std::vector<int>>\
    \ adj(n);\n        for(int i=1;i<n;++i) if(r(4)) {\n            const int p=r(i);\n\
    \            edges.emplace_back(i,p);adj[i].push_back(p);adj[p].push_back(i);\n\
    \        }\n        std::vector<unsigned> masks;\n        for(int j=r(13);j>0;--j)\
    \ {\n            const int s=r(n),t=r(n);\n            auto dfs=[&](auto self,int\
    \ u,int p,unsigned mask)->unsigned {\n                mask|=1U<<u;\n         \
    \       if(u==t) return mask;\n                for(int v:adj[u]) if(v!=p) if(unsigned\
    \ found=self(self,v,u,mask))return found;\n                return 0;\n       \
    \     };\n            const unsigned mask=dfs(dfs,s,-1,0);\n            if(mask)\
    \ { masks.push_back(mask);paths.emplace_back(s,t); }\n        }\n        auto\
    \ covers=[&](unsigned mask){return std::all_of(masks.begin(),masks.end(),[&](unsigned\
    \ a){return a&mask;});};\n        int best=n;\n        for(unsigned mask=0;mask<1U<<n;++mask)\
    \ if(covers(mask)) best=std::min(best,std::popcount(mask));\n        const auto\
    \ got=minimum_tree_path_stabbing(n,edges,paths);\n        assert(got.vertices.size()==static_cast<std::size_t>(best)\
    \ && got.disjoint_paths.size()==got.vertices.size());\n        unsigned chosen=0,covered=0;\n\
    \        for(int u:got.vertices) {assert(!(chosen>>u&1U));chosen|=1U<<u;}\n  \
    \      for(auto i:got.disjoint_paths) {\n            const auto mask=masks.at(i);assert(!(covered&mask));covered|=mask;\n\
    \        }\n        assert(covers(chosen));\n    }\n    constexpr U high=std::numeric_limits<U>::max();\n\
    \    const std::vector<U> price{high,0};\n    const std::vector<FuelRoad> roads{\
    \ {0,1,1}, {0,1,2} };\n    assert(minimum_fuel_route(price,roads,2,0,1)->cost==high);\n\
    \    assert(minimum_fuel_route(price,roads,2,0,1,0,2)->cost==high);\n    assert(!minimum_fuel_route(price,std::span<const\
    \ FuelRoad>(roads).subspan(1),2,0,1));\n    constexpr int N=120000;\n    std::vector<int>\
    \ chain(N);\n    std::iota(chain.begin(),chain.end(),1); chain.back()=N-1;\n \
    \   FunctionalRendezvous g(chain);\n    assert(g.first_meeting(0,1,1,1)->round==N-1);\n\
    \    assert(g.first_meeting(0,1,2,1)->round==1);\n    std::vector<std::pair<int,int>>\
    \ edges(N-1),paths(N/3);\n    for(int i=0;i<N-1;++i) edges[i]={i,i+1};\n    for(int\
    \ i=0;i<N/3;++i) paths[i]={3*i,3*i+2};\n    assert(minimum_tree_path_stabbing(N,edges,paths).vertices.size()==paths.size());\n\
    }\n"
  dependsOn:
  - daily/graph/FunctionalRendezvous.hpp
  - daily/graph/FunctionalGraph.hpp
  - daily/graph/FuelPriceRouting.hpp
  - daily/tree/MinimumTreePathStabbing.hpp
  isVerificationFile: false
  path: tests/daily_rendezvous_and_routing.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_rendezvous_and_routing.cpp
layout: document
redirect_from:
- /library/tests/daily_rendezvous_and_routing.cpp
- /library/tests/daily_rendezvous_and_routing.cpp.html
title: tests/daily_rendezvous_and_routing.cpp
---
