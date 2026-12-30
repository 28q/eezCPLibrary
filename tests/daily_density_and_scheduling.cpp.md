---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/dp/StockTradePlan.hpp
    title: "\u4FA1\u683C\u5217\u306E\u6700\u5927\u53D6\u5F15\u76CA DP\uFF08\u56DE\u6570\
      \u4E0A\u9650\u30FB\u624B\u6570\u6599\u30FB\u58F2\u5374\u5F8C\u5F85\u6A5F\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  - icon: ':warning:'
    path: daily/optimization/BottleneckAssignment.hpp
    title: "\u6700\u5927\u8FBA\u8CBB\u7528\u3092\u6700\u5C0F\u5316\u3059\u308B\u5272\
      \u5F53"
  - icon: ':warning:'
    path: daily/optimization/MaxCoverageByIntervals.hpp
    title: "K\u533A\u9593\u306E\u91CD\u307F\u4ED8\u304D\u6700\u5927\u88AB\u8986"
  - icon: ':warning:'
    path: daily/optimization/MaximumDensitySegment.hpp
    title: "\u6700\u5C0F\u9577\u3064\u304D\u6700\u5927\u5E73\u5747\u533A\u9593"
  - icon: ':warning:'
    path: daily/optimization/PreemptiveDeadlineSchedule.hpp
    title: "\u4E2D\u65AD\u53EF\u80FD\u306A\u4ED5\u4E8B\u306E\u6700\u5927\u9045\u308C\
      \u3092\u6700\u5C0F\u5316"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/dp/StockTradePlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/StockTradePlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct StockTradePlanResult {\n\
    \    std::int64_t profit;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ trades;\n};\n\n// A completed trade pays fee. After selling on d the next buy\
    \ is at least d+cooldown+1.\ninline StockTradePlanResult stock_trade_plan(\n \
    \   std::span<const std::int64_t> price,std::size_t k,std::int64_t fee,std::size_t\
    \ cooldown=0) {\n    using I=std::int64_t;\n    if (fee<0) throw std::invalid_argument(\"\
    negative trade fee\");\n    for (auto x:price) if (x<0) throw std::invalid_argument(\"\
    negative trade price\");\n    const auto n=price.size();\n    k=std::min(k,n/2);\n\
    \    if (!k) return {0,{}};\n    k=std::min(k,1+(cooldown>n-2?std::size_t{0}:(n-2)/(cooldown+2)));\n\
    \    struct State {\n        std::optional<I> profit;\n        bool advanced=false;\n\
    \    };\n    std::vector<std::vector<State>> cash(k+1,std::vector<State>(n+1)),hold=cash;\n\
    \    cash[0][0].profit=0;\n    const auto previous=[&](std::size_t d) {return\
    \ d-1>cooldown?d-1-cooldown:0;};\n    for (std::size_t t=0;t<=k;++t) {\n     \
    \   for (std::size_t d=1;d<=n;++d) {\n            const auto p=price[d-1];\n \
    \           cash[t][d]={cash[t][d-1].profit,false};\n            hold[t][d]={hold[t][d-1].profit,false};\n\
    \            if (t && hold[t-1][d-1].profit) {\n                const auto x=*hold[t-1][d-1].profit,\
    \ y=p-fee;\n                if (x>0 && y>std::numeric_limits<I>::max()-x)\n  \
    \                  throw std::overflow_error(\"optimal trading profit\");\n  \
    \              // Negative cash states can be ignored: their entire closed prefix\
    \ can be omitted.\n                if (x>=-y) {\n                    const auto\
    \ value=x+y;\n                    if (!cash[t][d].profit || value>*cash[t][d].profit)\
    \ cash[t][d]={value,true};\n                }\n            }\n            if (cash[t][previous(d)].profit)\
    \ {\n                const auto value=*cash[t][previous(d)].profit-p;\n      \
    \          if (!hold[t][d].profit || value>*hold[t][d].profit) hold[t][d]={value,true};\n\
    \            }\n        }\n    }\n    std::size_t best=0;\n    for (std::size_t\
    \ t=1;t<=k;++t)\n        if (cash[t][n].profit && *cash[t][n].profit>*cash[best][n].profit)\
    \ best=t;\n    StockTradePlanResult out{*cash[best][n].profit,{}};\n    for (auto\
    \ t=best,d=n;t;) {\n        while (!cash[t][d].advanced) --d;\n        const auto\
    \ sale=d;\n        for (--t,--d;!hold[t][d].advanced;--d) {}\n        out.trades.emplace_back(d-1,sale-1);\n\
    \        d=previous(d);\n    }\n    std::reverse(out.trades.begin(),out.trades.end());\n\
    \    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/optimization/BottleneckAssignment.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/BottleneckAssignment.hpp.html\n\
    #line 2 \"daily/graph/BipartiteMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatching.hpp.html\n\
    \n#line 11 \"daily/graph/BipartiteMatching.hpp\"\n\nnamespace eez::daily {\n\n\
    struct BipartiteMatching {\n    // Edge ID at each vertex, or -1 if it is unmatched.\n\
    \    std::vector<int> left_edge, right_edge;\n    std::vector<int> edge_ids, left_cover,\
    \ right_cover;\n};\n\ninline BipartiteMatching bipartite_matching(\n    int nl,int\
    \ nr,std::span<const std::pair<int,int>> edges) {\n    constexpr int inf=std::numeric_limits<int>::max();\n\
    \    if(nl<0 || nr<0) throw std::invalid_argument(\"negative bipartite size\"\
    );\n    if (nl==inf || edges.size()>std::size_t(inf))\n        throw std::length_error(\"\
    bipartite graph too large\");\n    std::vector<std::vector<int>> adj(nl);\n  \
    \  for(int id=0;id<int(edges.size());++id) {\n        auto [u,v]=edges[id];\n\
    \        if(u<0 || u>=nl || v<0 || v>=nr)\n            throw std::out_of_range(\"\
    invalid bipartite endpoint\");\n        adj[u].push_back(id);\n    }\n\n    std::vector<int>\
    \ left(nl,-1),right(nr,-1),dist(nl),queue,stack,path;\n    std::vector<std::size_t>\
    \ cursor(nl);\n    // Hopcroft-Karp; find the shortest augmenting length in left-vertex\
    \ layers.\n    for (;;) {\n        std::fill(dist.begin(),dist.end(),inf);\n \
    \       queue.clear();\n        for(int u=0;u<nl;++u) if(left[u]==-1) {dist[u]=0;queue.push_back(u);}\n\
    \        int limit=inf;\n        for(std::size_t i=0;i<queue.size();++i) {\n \
    \           int u=queue[i];\n            if(dist[u]>=limit) break;\n         \
    \   for(int id:adj[u]) {\n                int other=right[edges[id].second];\n\
    \                if(other==-1) limit=dist[u]+1;\n                else {\n    \
    \                int w=edges[other].first;\n                    if(dist[w]==inf)\
    \ {dist[w]=dist[u]+1;queue.push_back(w);}\n                }\n            }\n\
    \        }\n        if(limit==inf) break;\n        std::fill(cursor.begin(),cursor.end(),0);\n\
    \        for(int start=0;start<nl;++start) if(left[start]==-1 && dist[start]==0)\
    \ {\n            stack.clear(); path.clear(); stack.push_back(start);\n      \
    \      while(!stack.empty()) {\n                int u=stack.back();\n        \
    \        if(cursor[u]==adj[u].size()) {\n                    dist[u]=inf;\n  \
    \                  stack.pop_back();\n                    if(!path.empty()) path.pop_back();\n\
    \                    continue;\n                }\n                int id=adj[u][cursor[u]++],\
    \ other=right[edges[id].second];\n                if(other==-1) {\n          \
    \          if(dist[u]+1!=limit) continue;\n                    path.push_back(id);\n\
    \                    for(int e:path) {\n                        auto [a,b]=edges[e];\n\
    \                        left[a]=right[b]=e;\n                    }\n        \
    \            break;\n                }\n                const int w=edges[other].first;\n\
    \                if(dist[u]+1<limit && dist[w]==dist[u]+1) {\n               \
    \     path.push_back(id);\n                    stack.push_back(w);\n         \
    \       }\n            }\n        }\n    }\n\n    // From free left vertices,\
    \ traverse unmatched L->R and matched R->L arcs.\n    std::vector<bool> reach_l(nl),\
    \ reach_r(nr);\n    queue.clear();\n    for (int u=0;u<nl;++u) if (left[u]==-1)\
    \ {\n        reach_l[u]=true;\n        queue.push_back(u);\n    }\n    for (std::size_t\
    \ i=0;i<queue.size();++i) {\n        int u=queue[i];\n        for (int e:adj[u])\
    \ {\n            int v=edges[e].second;\n            if (e==left[u] || reach_r[v])\
    \ continue;\n            reach_r[v]=true;\n            if (right[v]!=-1) {\n \
    \               int w=edges[right[v]].first;\n                if (!reach_l[w])\
    \ { reach_l[w]=true; queue.push_back(w); }\n            }\n        }\n    }\n\
    \    BipartiteMatching result{std::move(left), std::move(right), {}, {}, {}};\n\
    \    for (int u=0;u<nl;++u) {\n        if (result.left_edge[u]!=-1) result.edge_ids.push_back(result.left_edge[u]);\n\
    \        if (!reach_l[u]) result.left_cover.push_back(u);\n    }\n    for (int\
    \ v=0;v<nr;++v) if (reach_r[v]) result.right_cover.push_back(v);\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 13 \"daily/optimization/BottleneckAssignment.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct BottleneckAssignmentEdge { int row,column;std::int64_t\
    \ cost; };\nstruct BottleneckAssignmentResult {\n    std::optional<std::int64_t>\
    \ maximum_cost;\n    std::vector<std::size_t> edge;\n};\n\ninline std::optional<BottleneckAssignmentResult>\
    \ bottleneck_assignment(\n    int rows,int cols,std::span<const BottleneckAssignmentEdge>\
    \ edges) {\n    if (rows<0 || cols<0) throw std::invalid_argument(\"negative bottleneck\
    \ assignment size\");\n    if (rows==std::numeric_limits<int>::max() ||\n    \
    \    edges.size()>std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"bottleneck assignment is too large\");\n    std::vector<std::int64_t>\
    \ costs;\n    for (auto e:edges) {\n        if (e.row<0 || e.row>=rows || e.column<0\
    \ || e.column>=cols)\n            throw std::out_of_range(\"bottleneck assignment\
    \ endpoint\");\n        costs.push_back(e.cost);\n    }\n    if (!rows) return\
    \ BottleneckAssignmentResult{};\n    if (rows>cols || costs.empty()) return std::nullopt;\n\
    \    std::sort(costs.begin(),costs.end());\n    costs.erase(std::unique(costs.begin(),costs.end()),costs.end());\n\
    \    const auto try_cost=[&](std::int64_t cost, bool want_witness) -> std::optional<BottleneckAssignmentResult>\
    \ {\n        std::vector<std::pair<int,int>> allowed;\n        std::vector<std::size_t>\
    \ from;\n        for (std::size_t i=0;i<edges.size();++i) if (edges[i].cost<=cost)\
    \ {\n            allowed.emplace_back(edges[i].row,edges[i].column);\n       \
    \     if (want_witness) from.push_back(i);\n        }\n        auto match=bipartite_matching(rows,cols,allowed);\n\
    \        if (match.edge_ids.size()!=std::size_t(rows)) return std::nullopt;\n\
    \        BottleneckAssignmentResult result{cost,{}};\n        if (want_witness)\
    \ for (auto i:match.left_edge) result.edge.push_back(from[i]);\n        return\
    \ result;\n    };\n    std::size_t lo=0,hi=costs.size();\n    while (lo<hi) {\n\
    \        const auto m=lo+(hi-lo)/2;\n        if (try_cost(costs[m],false)) hi=m;\n\
    \        else lo=m+1;\n    }\n    return lo==costs.size()?std::nullopt:try_cost(costs[lo],true);\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/optimization/MaxCoverageByIntervals.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/MaxCoverageByIntervals.hpp.html\n\
    #line 6 \"daily/optimization/MaxCoverageByIntervals.hpp\"\n#include <deque>\n\
    #line 13 \"daily/optimization/MaxCoverageByIntervals.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct IntervalCoverageChoice {\n    std::uint64_t weight;\n    std::vector<std::size_t>\
    \ indices;\n};\n\ninline IntervalCoverageChoice max_coverage_by_intervals(\n \
    \   std::span<const std::uint64_t> weights,\n    std::span<const std::pair<std::size_t,std::size_t>>\
    \ intervals, std::size_t k) {\n    using U=std::uint64_t;\n    struct Interval\
    \ { std::size_t l,r,id; };\n    std::vector<Interval> a;\n    for (std::size_t\
    \ i=0;i<intervals.size();++i) {\n        const auto [l,r]=intervals[i];\n    \
    \    if (l>r || r>weights.size()) throw std::out_of_range(\"coverage interval\"\
    );\n        if (l<r) a.push_back({l,r,i});\n    }\n    std::sort(a.begin(),a.end(),[](auto\
    \ x,auto y) {\n        if (x.l!=y.l) return x.l<y.l;\n        if (x.r!=y.r) return\
    \ x.r>y.r;\n        return x.id<y.id;\n    });\n    std::size_t n=0;\n    for\
    \ (auto x:a) if (!n || x.r>a[n-1].r) a[n++]=x;\n    a.resize(n);\n    k=std::min(k,n);\n\
    \    if (!k) return {0,{}};\n    std::vector<U> p{0};\n    for (auto v:weights)\
    \ {\n        if (v>std::numeric_limits<U>::max()-p.back()) throw std::overflow_error(\"\
    coverage weight\");\n        p.push_back(p.back()+v);\n    }\n    std::vector<std::vector<std::size_t>>\
    \ parent(k,std::vector<std::size_t>(n,n));\n    std::vector<std::optional<U>>\
    \ dp(n),next(n);\n    U best=0;\n    std::size_t layer=0,last=n;\n    for (std::size_t\
    \ i=0;i<n;++i) {\n        dp[i]=p[a[i].r]-p[a[i].l];\n        if (*dp[i]>best)\
    \ {best=*dp[i];last=i;}\n    }\n    for (std::size_t t=1;t<k;++t) {\n        std::deque<std::size_t>\
    \ overlap;\n        std::size_t split=0,disjoint=n;\n        const auto slack=[&](std::size_t\
    \ j) {return p[a[j].r]-*dp[j];};\n        for (std::size_t i=0;i<n;++i) {\n  \
    \          if (i && dp[i-1]) {\n                while (!overlap.empty() && slack(overlap.back())>slack(i-1))\
    \ overlap.pop_back();\n                overlap.push_back(i-1);\n            }\n\
    \            while (split<i && a[split].r<=a[i].l) {\n                if (dp[split]\
    \ && (disjoint==n || *dp[disjoint]<*dp[split])) disjoint=split;\n            \
    \    ++split;\n            }\n            while (!overlap.empty() && overlap.front()<split)\
    \ overlap.pop_front();\n            next[i]=std::nullopt;\n            if (disjoint!=n)\
    \ {\n                next[i]=*dp[disjoint]+(p[a[i].r]-p[a[i].l]);\n          \
    \      parent[t][i]=disjoint;\n            }\n            if (!overlap.empty())\
    \ {\n                auto j=overlap.front();\n                auto value=p[a[i].r]-slack(j);\n\
    \                if (!next[i] || *next[i]<value) { next[i]=value;parent[t][i]=j;\
    \ }\n            }\n            if (next[i] && *next[i]>best) {best=*next[i];layer=t;last=i;}\n\
    \        }\n        dp.swap(next);\n    }\n    IntervalCoverageChoice result{best,{}};\n\
    \    while (last!=n) {\n        result.indices.push_back(a[last].id);\n      \
    \  last=parent[layer][last];\n        if (layer) --layer;\n    }\n    std::reverse(result.indices.begin(),result.indices.end());\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/optimization/MaximumDensitySegment.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/MaximumDensitySegment.hpp.html\n\
    #line 8 \"daily/optimization/MaximumDensitySegment.hpp\"\n#include <tuple>\n#line\
    \ 10 \"daily/optimization/MaximumDensitySegment.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct DensitySegment {\n    std::int64_t numerator, denominator;\n   \
    \ std::size_t left,right;\n};\n\ninline std::optional<DensitySegment> maximum_density_segment(\n\
    \    std::span<const std::int64_t> a, std::size_t minimum_length) {\n    using\
    \ I=std::int64_t;\n    if (!minimum_length) throw std::invalid_argument(\"empty\
    \ density segment\");\n    if (a.size()>1'000'000) throw std::length_error(\"\
    density segment size\");\n    if (minimum_length>a.size()) return std::nullopt;\n\
    \    const I n=a.size();\n    std::vector<I> p(n+1);\n    for (I i=0;i<n;++i)\
    \ {\n        if (a[i]<-1'000'000 || a[i]>1'000'000)\n            throw std::out_of_range(\"\
    density segment value\");\n        p[i+1]=p[i]+a[i];\n    }\n    const auto cross=[&](I\
    \ x,I y,I z) {\n        return (y-x)*(p[z]-p[y])-(z-y)*(p[y]-p[x]);\n    };\n\
    \    const auto less=[&](I x,I y,I r) {\n        return (p[r]-p[x])*(r-y)<(p[r]-p[y])*(r-x);\n\
    \    };\n    std::vector<I> hull;\n    std::optional<DensitySegment> ans;\n  \
    \  for (I r=I(minimum_length);r<=n;++r) {\n        const I l=r-I(minimum_length);\n\
    \        while (hull.size()>1 && cross(hull[hull.size()-2],hull.back(),l)<=0)\
    \ hull.pop_back();\n        hull.push_back(l);\n        std::size_t lo=0,hi=hull.size()-1;\n\
    \        while (lo<hi) {\n            const auto m=(lo+hi)/2;\n            if\
    \ (less(hull[m],hull[m+1],r)) lo=m+1;\n            else hi=m;\n        }\n   \
    \     const I v=hull[lo];\n        DensitySegment c{p[r]-p[v],r-v,std::size_t(v),std::size_t(r)};\n\
    \        if (!ans || c.numerator*ans->denominator>ans->numerator*c.denominator\
    \ ||\n            (c.numerator*ans->denominator==ans->numerator*c.denominator\
    \ &&\n             std::tie(c.left,c.right)<std::tie(ans->left,ans->right))) ans=c;\n\
    \    }\n    return ans;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/optimization/PreemptiveDeadlineSchedule.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/PreemptiveDeadlineSchedule.hpp.html\n\
    #line 6 \"daily/optimization/PreemptiveDeadlineSchedule.hpp\"\n#include <functional>\n\
    #line 8 \"daily/optimization/PreemptiveDeadlineSchedule.hpp\"\n#include <numeric>\n\
    #line 10 \"daily/optimization/PreemptiveDeadlineSchedule.hpp\"\n#include <queue>\n\
    #line 15 \"daily/optimization/PreemptiveDeadlineSchedule.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct PreemptiveDeadlineJob { std::int64_t release,duration,deadline;\
    \ };\nstruct PreemptiveSchedulePiece { std::size_t job;std::int64_t start,end;\
    \ };\nstruct PreemptiveDeadlineResult {\n    std::optional<std::int64_t> max_lateness;\n\
    \    std::vector<std::int64_t> completion;\n    std::vector<PreemptiveSchedulePiece>\
    \ pieces;\n};\n\ninline PreemptiveDeadlineResult preemptive_deadline_schedule(\n\
    \    std::span<const PreemptiveDeadlineJob> jobs) {\n    using I=std::int64_t;\n\
    \    const auto n=jobs.size();\n    std::vector<I> rem,completion(n);\n    std::vector<std::size_t>\
    \ order(n);\n    for (auto j:jobs) {\n        if (j.release<0 || j.duration<0\
    \ || j.deadline<0)\n            throw std::invalid_argument(\"negative scheduling\
    \ time\");\n        rem.push_back(j.duration);\n    }\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto a,auto b) {\n        return\
    \ jobs[a].release<jobs[b].release;\n    });\n    using Entry=std::pair<I,std::size_t>;\n\
    \    std::priority_queue<Entry,std::vector<Entry>,std::greater<>> pending;\n \
    \   std::vector<PreemptiveSchedulePiece> pieces;\n    I now=0;\n    std::size_t\
    \ next=0;\n    while (next<n || !pending.empty()) {\n        if (pending.empty())\
    \ now=std::max(now,jobs[order[next]].release);\n        while (next<n && jobs[order[next]].release<=now)\
    \ {\n            const auto i=order[next++];\n            if (rem[i]) pending.emplace(jobs[i].deadline,i);\n\
    \            else completion[i]=jobs[i].release;\n        }\n        if (pending.empty())\
    \ continue;\n        const auto i=pending.top().second;\n        I run=rem[i];\n\
    \        if (next<n) run=std::min(run,jobs[order[next]].release-now);\n      \
    \  if (run>std::numeric_limits<I>::max()-now)\n            throw std::overflow_error(\"\
    preemptive schedule completion\");\n        const auto end=now+run;\n        if\
    \ (!pieces.empty() && pieces.back().job==i && pieces.back().end==now)\n      \
    \      pieces.back().end=end;\n        else pieces.push_back({i,now,end});\n \
    \       rem[i]-=run;\n        now=end;\n        if (!rem[i]) {pending.pop();completion[i]=end;}\n\
    \    }\n    std::optional<I> lateness;\n    for (std::size_t i=0;i<n;++i) {\n\
    \        auto x=completion[i]-jobs[i].deadline;\n        if (!lateness || x>*lateness)\
    \ lateness=x;\n    }\n    return {lateness,std::move(completion),std::move(pieces)};\n\
    }\n\n} // namespace eez::daily\n#line 7 \"tests/daily_density_and_scheduling.cpp\"\
    \n#include <bit>\n#include <cassert>\n#line 12 \"tests/daily_density_and_scheduling.cpp\"\
    \n#include <random>\n#include <set>\n#line 18 \"tests/daily_density_and_scheduling.cpp\"\
    \n\nusing namespace eez::daily;\nusing I=std::int64_t;\nusing U=std::uint64_t;\n\
    \nint main(){\n    std::mt19937 rng(23198543);\n    for(int z=0;z<1850;++z) {\n\
    \        const std::size_t n=rng()%25,L=1+rng()%26;\n        std::vector<I> a(n);\n\
    \        for(auto& x:a)x=I(rng()%65)-32;\n        std::optional<DensitySegment>\
    \ best;\n        for(std::size_t l=0;l<n;++l) {\n            I x=0;\n        \
    \    for(std::size_t r=l+1;r<=n;++r) {\n                x+=a[r-1];\n         \
    \       const I d=r-l;\n                if(r-l>=L && (!best || x*best->denominator>best->numerator*d))\n\
    \                    best=DensitySegment{x,d,l,r};\n            }\n        }\n\
    \        const auto got=maximum_density_segment(a,L);\n        assert(bool(got)==bool(best));\n\
    \        if(got) assert(std::tie(got->numerator,got->denominator,got->left,got->right)==\n\
    \                       std::tie(best->numerator,best->denominator,best->left,best->right));\n\
    \    }\n    for(int z=0;z<950;++z){\n        const std::size_t n=rng()%15,m=rng()%11;\n\
    \        const unsigned k=rng()%12;\n        std::vector<U> weights(n);\n    \
    \    for(auto& w:weights)w=rng()%14;\n        std::vector<std::pair<std::size_t,std::size_t>>\
    \ a;\n        for(std::size_t i=0;i<m;++i){\n            const auto l=rng()%(n+1),r=rng()%(n+1);\n\
    \            a.emplace_back(std::min(l,r),std::max(l,r));\n        }\n       \
    \ const auto calc=[&](unsigned mask){\n            U sum=0;\n            for(std::size_t\
    \ i=0;i<n;++i)for(std::size_t j=0;j<m;++j)\n                if((mask&(1U<<j))&&a[j].first<=i&&i<a[j].second){sum+=weights[i];break;}\n\
    \            return sum;\n        };\n        U want=0;\n        for(unsigned\
    \ mask=0;mask<(1U<<m);++mask)\n            if(unsigned(std::popcount(mask))<=k)want=std::max(want,calc(mask));\n\
    \        const auto r=max_coverage_by_intervals(weights,a,k);\n        unsigned\
    \ mask=0;\n        for(auto i:r.indices){assert(i<m&&!(mask&(1U<<i)));mask|=1U<<i;}\n\
    \        assert(r.indices.size()<=k&&r.weight==want&&calc(mask)==want);\n    }\n\
    \    for(int z=0;z<1300;++z){\n        const int n=rng()%6,m=rng()%7;\n      \
    \  std::vector<BottleneckAssignmentEdge> a;\n        for(int i=0;i<n;++i)for(int\
    \ j=0;j<m;++j) for(unsigned t=0,e=rng()%3;t<e;++t)\n            a.push_back({i,j,I(rng()%25)-12});\n\
    \        std::optional<I> best;\n        const auto rec=[&](auto&& self,int r,int\
    \ mask,I mx)->void{\n            if(r==n){if(!best||mx<*best)best=mx;return;}\n\
    \            for(auto e:a)if(e.row==r&&!(mask&(1<<e.column)))\n              \
    \  self(self,r+1,mask|(1<<e.column),std::max(mx,e.cost));\n        };\n      \
    \  rec(rec,0,0,std::numeric_limits<I>::min());\n        const auto ans=bottleneck_assignment(n,m,a);\n\
    \        assert(bool(ans)==bool(best));\n        if(!ans)continue;\n        if(!n){assert(!ans->maximum_cost);continue;}\n\
    \        assert(ans->maximum_cost==best&&ans->edge.size()==std::size_t(n));\n\
    \        std::set<int> cols;\n        for(int i=0;i<n;++i){\n            const\
    \ auto e=a[ans->edge[i]];\n            assert(e.row==i&&e.cost<=*best&&cols.insert(e.column).second);\n\
    \        }\n    }\n    for(int z=0;z<370;++z){\n        const auto n=rng()%5;\n\
    \        std::vector<PreemptiveDeadlineJob> jobs;\n        std::vector<I> rem,completion(n);\n\
    \        for(std::size_t i=0;i<n;++i){\n            jobs.push_back({I(rng()%6),I(rng()%3),I(rng()%10)});\n\
    \            rem.push_back(jobs.back().duration);\n            completion[i]=jobs[i].release;\n\
    \        }\n        std::optional<I> best;\n        const auto rec=[&](auto&&\
    \ self,I now)->void{\n            bool work=false,unfinished=false;\n        \
    \    for(std::size_t i=0;i<n;++i)if(rem[i]){\n                unfinished=true;\n\
    \                if(jobs[i].release<=now){\n                    work=true;\n \
    \                   const auto old=completion[i];\n                    if(!--rem[i])completion[i]=now+1;\n\
    \                    self(self,now+1);\n                    ++rem[i];completion[i]=old;\n\
    \                }\n            }\n            if(!unfinished){\n            \
    \    I x=std::numeric_limits<I>::min();\n                for(std::size_t i=0;i<n;++i)x=std::max(x,completion[i]-jobs[i].deadline);\n\
    \                if(n&&(!best||x<*best))best=x;\n            }else if(!work)self(self,now+1);\n\
    \        };\n        rec(rec,0);\n        const auto got=preemptive_deadline_schedule(jobs);\n\
    \        assert(got.max_lateness==best);\n        I prev=0;\n        std::vector<I>\
    \ elapsed(n),finish(n);\n        for(std::size_t i=0;i<n;++i)finish[i]=jobs[i].release;\n\
    \        for(auto p:got.pieces){\n            assert(p.job<n&&p.start>=prev&&p.start>=jobs[p.job].release&&p.end>p.start);\n\
    \            prev=p.end;elapsed[p.job]+=p.end-p.start;finish[p.job]=p.end;\n \
    \       }\n        assert(elapsed==rem&&finish==got.completion);\n    }\n    for(int\
    \ z=0;z<1350;++z){\n        const std::size_t n=rng()%11,k=rng()%10,c=rng()%8;\n\
    \        const I fee=rng()%12;\n        std::vector<I> a(n);\n        for(auto&\
    \ x:a)x=rng()%21;\n        const auto rec=[&](auto&& self,std::size_t start,std::size_t\
    \ remaining)->I{\n            I best=0;\n            if(!remaining)return best;\n\
    \            for(auto i=start;i<n;++i)for(auto j=i+1;j<n;++j)\n              \
    \  best=std::max(best,a[j]-a[i]-fee+self(self,j+c+1,remaining-1));\n         \
    \   return best;\n        };\n        const auto want=rec(rec,0,k);\n        const\
    \ auto got=stock_trade_plan(a,k,fee,c);\n        assert(got.profit==want&&got.trades.size()<=k);\n\
    \        I sum=0;\n        std::size_t next=0;\n        for(auto [i,j]:got.trades){\n\
    \            assert(next<=i&&i<j&&j<n);sum+=a[j]-a[i]-fee;next=j+c+1;\n      \
    \  }\n        assert(sum==want);\n    }\n    constexpr auto mx=std::numeric_limits<I>::max();\n\
    \    const std::vector<I> big{0,mx,0,mx};\n    assert(stock_trade_plan(big,2,mx).profit==0);\n\
    \    assert(stock_trade_plan(big,2,0,std::numeric_limits<std::size_t>::max()).profit==mx);\n\
    \    bool hit=false;\n    try{(void)stock_trade_plan(big,2,0);}catch(const std::overflow_error&){hit=true;}\n\
    \    assert(hit);\n    const std::vector<I> ties(100000, -1'000'000);\n    const\
    \ auto avg=maximum_density_segment(ties,13);\n    assert(avg && avg->left==0 &&\
    \ avg->right==13);\n    const PreemptiveDeadlineJob late[]{{mx-1,1,0},{0,0,mx}};\n\
    \    assert(preemptive_deadline_schedule(late).max_lateness==mx);\n    const U\
    \ full[]{std::numeric_limits<U>::max(),0,0};\n    const std::pair<std::size_t,std::size_t>\
    \ iv[]{{0,2},{1,3}};\n    assert(max_coverage_by_intervals(full,iv,2).weight==std::numeric_limits<U>::max());\n\
    }\n"
  code: "#include \"../daily/dp/StockTradePlan.hpp\"\n#include \"../daily/optimization/BottleneckAssignment.hpp\"\
    \n#include \"../daily/optimization/MaxCoverageByIntervals.hpp\"\n#include \"../daily/optimization/MaximumDensitySegment.hpp\"\
    \n#include \"../daily/optimization/PreemptiveDeadlineSchedule.hpp\"\n#include\
    \ <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <random>\n#include <set>\n#include <stdexcept>\n\
    #include <tuple>\n#include <utility>\n#include <vector>\n\nusing namespace eez::daily;\n\
    using I=std::int64_t;\nusing U=std::uint64_t;\n\nint main(){\n    std::mt19937\
    \ rng(23198543);\n    for(int z=0;z<1850;++z) {\n        const std::size_t n=rng()%25,L=1+rng()%26;\n\
    \        std::vector<I> a(n);\n        for(auto& x:a)x=I(rng()%65)-32;\n     \
    \   std::optional<DensitySegment> best;\n        for(std::size_t l=0;l<n;++l)\
    \ {\n            I x=0;\n            for(std::size_t r=l+1;r<=n;++r) {\n     \
    \           x+=a[r-1];\n                const I d=r-l;\n                if(r-l>=L\
    \ && (!best || x*best->denominator>best->numerator*d))\n                    best=DensitySegment{x,d,l,r};\n\
    \            }\n        }\n        const auto got=maximum_density_segment(a,L);\n\
    \        assert(bool(got)==bool(best));\n        if(got) assert(std::tie(got->numerator,got->denominator,got->left,got->right)==\n\
    \                       std::tie(best->numerator,best->denominator,best->left,best->right));\n\
    \    }\n    for(int z=0;z<950;++z){\n        const std::size_t n=rng()%15,m=rng()%11;\n\
    \        const unsigned k=rng()%12;\n        std::vector<U> weights(n);\n    \
    \    for(auto& w:weights)w=rng()%14;\n        std::vector<std::pair<std::size_t,std::size_t>>\
    \ a;\n        for(std::size_t i=0;i<m;++i){\n            const auto l=rng()%(n+1),r=rng()%(n+1);\n\
    \            a.emplace_back(std::min(l,r),std::max(l,r));\n        }\n       \
    \ const auto calc=[&](unsigned mask){\n            U sum=0;\n            for(std::size_t\
    \ i=0;i<n;++i)for(std::size_t j=0;j<m;++j)\n                if((mask&(1U<<j))&&a[j].first<=i&&i<a[j].second){sum+=weights[i];break;}\n\
    \            return sum;\n        };\n        U want=0;\n        for(unsigned\
    \ mask=0;mask<(1U<<m);++mask)\n            if(unsigned(std::popcount(mask))<=k)want=std::max(want,calc(mask));\n\
    \        const auto r=max_coverage_by_intervals(weights,a,k);\n        unsigned\
    \ mask=0;\n        for(auto i:r.indices){assert(i<m&&!(mask&(1U<<i)));mask|=1U<<i;}\n\
    \        assert(r.indices.size()<=k&&r.weight==want&&calc(mask)==want);\n    }\n\
    \    for(int z=0;z<1300;++z){\n        const int n=rng()%6,m=rng()%7;\n      \
    \  std::vector<BottleneckAssignmentEdge> a;\n        for(int i=0;i<n;++i)for(int\
    \ j=0;j<m;++j) for(unsigned t=0,e=rng()%3;t<e;++t)\n            a.push_back({i,j,I(rng()%25)-12});\n\
    \        std::optional<I> best;\n        const auto rec=[&](auto&& self,int r,int\
    \ mask,I mx)->void{\n            if(r==n){if(!best||mx<*best)best=mx;return;}\n\
    \            for(auto e:a)if(e.row==r&&!(mask&(1<<e.column)))\n              \
    \  self(self,r+1,mask|(1<<e.column),std::max(mx,e.cost));\n        };\n      \
    \  rec(rec,0,0,std::numeric_limits<I>::min());\n        const auto ans=bottleneck_assignment(n,m,a);\n\
    \        assert(bool(ans)==bool(best));\n        if(!ans)continue;\n        if(!n){assert(!ans->maximum_cost);continue;}\n\
    \        assert(ans->maximum_cost==best&&ans->edge.size()==std::size_t(n));\n\
    \        std::set<int> cols;\n        for(int i=0;i<n;++i){\n            const\
    \ auto e=a[ans->edge[i]];\n            assert(e.row==i&&e.cost<=*best&&cols.insert(e.column).second);\n\
    \        }\n    }\n    for(int z=0;z<370;++z){\n        const auto n=rng()%5;\n\
    \        std::vector<PreemptiveDeadlineJob> jobs;\n        std::vector<I> rem,completion(n);\n\
    \        for(std::size_t i=0;i<n;++i){\n            jobs.push_back({I(rng()%6),I(rng()%3),I(rng()%10)});\n\
    \            rem.push_back(jobs.back().duration);\n            completion[i]=jobs[i].release;\n\
    \        }\n        std::optional<I> best;\n        const auto rec=[&](auto&&\
    \ self,I now)->void{\n            bool work=false,unfinished=false;\n        \
    \    for(std::size_t i=0;i<n;++i)if(rem[i]){\n                unfinished=true;\n\
    \                if(jobs[i].release<=now){\n                    work=true;\n \
    \                   const auto old=completion[i];\n                    if(!--rem[i])completion[i]=now+1;\n\
    \                    self(self,now+1);\n                    ++rem[i];completion[i]=old;\n\
    \                }\n            }\n            if(!unfinished){\n            \
    \    I x=std::numeric_limits<I>::min();\n                for(std::size_t i=0;i<n;++i)x=std::max(x,completion[i]-jobs[i].deadline);\n\
    \                if(n&&(!best||x<*best))best=x;\n            }else if(!work)self(self,now+1);\n\
    \        };\n        rec(rec,0);\n        const auto got=preemptive_deadline_schedule(jobs);\n\
    \        assert(got.max_lateness==best);\n        I prev=0;\n        std::vector<I>\
    \ elapsed(n),finish(n);\n        for(std::size_t i=0;i<n;++i)finish[i]=jobs[i].release;\n\
    \        for(auto p:got.pieces){\n            assert(p.job<n&&p.start>=prev&&p.start>=jobs[p.job].release&&p.end>p.start);\n\
    \            prev=p.end;elapsed[p.job]+=p.end-p.start;finish[p.job]=p.end;\n \
    \       }\n        assert(elapsed==rem&&finish==got.completion);\n    }\n    for(int\
    \ z=0;z<1350;++z){\n        const std::size_t n=rng()%11,k=rng()%10,c=rng()%8;\n\
    \        const I fee=rng()%12;\n        std::vector<I> a(n);\n        for(auto&\
    \ x:a)x=rng()%21;\n        const auto rec=[&](auto&& self,std::size_t start,std::size_t\
    \ remaining)->I{\n            I best=0;\n            if(!remaining)return best;\n\
    \            for(auto i=start;i<n;++i)for(auto j=i+1;j<n;++j)\n              \
    \  best=std::max(best,a[j]-a[i]-fee+self(self,j+c+1,remaining-1));\n         \
    \   return best;\n        };\n        const auto want=rec(rec,0,k);\n        const\
    \ auto got=stock_trade_plan(a,k,fee,c);\n        assert(got.profit==want&&got.trades.size()<=k);\n\
    \        I sum=0;\n        std::size_t next=0;\n        for(auto [i,j]:got.trades){\n\
    \            assert(next<=i&&i<j&&j<n);sum+=a[j]-a[i]-fee;next=j+c+1;\n      \
    \  }\n        assert(sum==want);\n    }\n    constexpr auto mx=std::numeric_limits<I>::max();\n\
    \    const std::vector<I> big{0,mx,0,mx};\n    assert(stock_trade_plan(big,2,mx).profit==0);\n\
    \    assert(stock_trade_plan(big,2,0,std::numeric_limits<std::size_t>::max()).profit==mx);\n\
    \    bool hit=false;\n    try{(void)stock_trade_plan(big,2,0);}catch(const std::overflow_error&){hit=true;}\n\
    \    assert(hit);\n    const std::vector<I> ties(100000, -1'000'000);\n    const\
    \ auto avg=maximum_density_segment(ties,13);\n    assert(avg && avg->left==0 &&\
    \ avg->right==13);\n    const PreemptiveDeadlineJob late[]{{mx-1,1,0},{0,0,mx}};\n\
    \    assert(preemptive_deadline_schedule(late).max_lateness==mx);\n    const U\
    \ full[]{std::numeric_limits<U>::max(),0,0};\n    const std::pair<std::size_t,std::size_t>\
    \ iv[]{{0,2},{1,3}};\n    assert(max_coverage_by_intervals(full,iv,2).weight==std::numeric_limits<U>::max());\n\
    }\n"
  dependsOn:
  - daily/dp/StockTradePlan.hpp
  - daily/optimization/BottleneckAssignment.hpp
  - daily/graph/BipartiteMatching.hpp
  - daily/optimization/MaxCoverageByIntervals.hpp
  - daily/optimization/MaximumDensitySegment.hpp
  - daily/optimization/PreemptiveDeadlineSchedule.hpp
  isVerificationFile: false
  path: tests/daily_density_and_scheduling.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_density_and_scheduling.cpp
layout: document
redirect_from:
- /library/tests/daily_density_and_scheduling.cpp
- /library/tests/daily_density_and_scheduling.cpp.html
title: tests/daily_density_and_scheduling.cpp
---
