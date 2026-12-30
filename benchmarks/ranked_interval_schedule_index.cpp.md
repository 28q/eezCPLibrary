---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/KShortestWalk.hpp
    title: "\u59CB\u70B9\u304B\u3089\u7D42\u70B9\u3078\u306E\u77ED\u3044\u30A6\u30A9\
      \u30FC\u30AF K \u672C\u306E\u5217\u6319\uFF08\u518D\u8A2A\u53EF\uFF09"
  - icon: ':warning:'
    path: daily/optimization/KBestIntervalSchedules.hpp
    title: "\u91CD\u307F\u306E\u5927\u304D\u3044\u9806\u306B\u5217\u6319\u3059\u308B\
      \u533A\u9593\u30B9\u30B1\u30B8\u30E5\u30FC\u30EB"
  - icon: ':warning:'
    path: fast/optimization/RankedIntervalScheduleIndex.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u533A\u9593\u30B9\u30B1\u30B8\u30E5\u30FC\u30EA\
      \u30F3\u30B0\u306E\u9078\u629E\u96C6\u5408\u3092\u7DCF\u91CD\u307F\u9806\u306B\
      \u5217\u6319"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/optimization/RankedIntervalScheduleIndex.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/fast/optimization/RankedIntervalScheduleIndex.hpp.html\n\
    #line 2 \"daily/optimization/KBestIntervalSchedules.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/KBestIntervalSchedules.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct RankedScheduleInterval { std::int64_t start,end,weight;\
    \ };\nstruct RankedIntervalSchedule {\n    std::int64_t weight;\n    std::vector<std::size_t>\
    \ indices;\n};\n\ninline std::vector<RankedIntervalSchedule> k_best_interval_schedules(\n\
    \    std::span<const RankedScheduleInterval> intervals,std::size_t k) {\n    using\
    \ I=std::int64_t;\n    if (!k) return {};\n    struct Job { I start,end,weight;std::size_t\
    \ id; };\n    std::vector<Job> a;\n    for (std::size_t i=0;i<intervals.size();++i)\
    \ {\n        auto [l,r,w]=intervals[i];\n        if (l>=r) throw std::invalid_argument(\"\
    empty ranked schedule interval\");\n        a.push_back({l,r,w,i});\n    }\n \
    \   std::sort(a.begin(),a.end(),[](auto l,auto r) {return l.end==r.end?l.id<r.id:l.end<r.end;});\n\
    \    std::vector<I> ends;\n    for(auto x:a)ends.push_back(x.end);\n    struct\
    \ Chain { std::size_t item,prev; };\n    struct Entry { I weight;std::size_t path;\
    \ };\n    std::vector<Chain> pool{{0,0}};\n    std::vector<std::vector<Entry>>\
    \ dp(a.size()+1);\n    dp[0].push_back({0,0});\n    const auto add=[](I x,I y)\
    \ {\n        if ((y>0&&x>std::numeric_limits<I>::max()-y) ||\n            (y<0&&x<std::numeric_limits<I>::min()-y))\n\
    \            throw std::overflow_error(\"ranked schedule weight\");\n        return\
    \ x+y;\n    };\n    for (std::size_t i=0;i<a.size();++i) {\n        const auto\
    \ x=a[i];\n        const auto p=std::upper_bound(ends.begin(),ends.end(),x.start)-ends.begin();\n\
    \        const auto& skip=dp[i];const auto& compatible=dp[p];\n        auto& cur=dp[i+1];\n\
    \        std::size_t j=0,t=0;\n        while(cur.size()<k && (j<skip.size()||t<compatible.size())){\n\
    \            if(t==compatible.size() || (j<skip.size()&&skip[j].weight>=add(compatible[t].weight,x.weight))){\n\
    \                cur.push_back(skip[j++]);continue;\n            }\n         \
    \   const auto other=compatible[t++];\n            pool.push_back({x.id,other.path});\n\
    \            cur.push_back({add(other.weight,x.weight),pool.size()-1});\n    \
    \    }\n    }\n    std::vector<RankedIntervalSchedule> result;\n    for(auto e:dp.back()){\n\
    \        RankedIntervalSchedule x{e.weight,{}};\n        for(auto t=e.path;t;t=pool[t].prev)x.indices.push_back(pool[t].item);\n\
    \        std::reverse(x.indices.begin(),x.indices.end());\n        result.push_back(std::move(x));\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n#line 5 \"fast/optimization/RankedIntervalScheduleIndex.hpp\"\
    \n#include <bit>\n#line 9 \"fast/optimization/RankedIntervalScheduleIndex.hpp\"\
    \n#include <optional>\n#line 14 \"fast/optimization/RankedIntervalScheduleIndex.hpp\"\
    \n\nnamespace eez::fast {\n\nclass RankedIntervalScheduleIndex {\npublic:\n  \
    \  using Interval = eez::daily::RankedScheduleInterval;\n    using Weight = __int128_t;\n\
    \n    enum class WitnessMode { keep, scores_only };\n    struct Result {\n   \
    \     Weight weight;\n        std::optional<std::size_t> handle;\n    };\n\nprivate:\n\
    \    struct Job {\n        std::int64_t start,end,weight;\n        std::size_t\
    \ id;\n    };\n    struct State {\n        Weight best=0,gap=0;\n        int next=0,alternate=0,depth=0,first_take=0,root_minimum=0;\n\
    \        bool take=false;\n    };\n    struct Jump { int ancestor=0,minimum=0;\
    \ };\n\n    std::vector<std::size_t> ids_; // State i uses input job ids_[i-1].\n\
    \    std::vector<State> state_;\n    std::vector<std::vector<Jump>> jump_;\n\n\
    \    int root() const { return static_cast<int>(ids_.size()); }\n    int preferred(int\
    \ a,int b) const {\n        if (!a) return b;\n        if (!b) return a;\n   \
    \     return std::pair{state_[a].gap,a}<std::pair{state_[b].gap,b} ? a : b;\n\
    \    }\n\n    // The slice starts at v and contains len non-root policy-tree vertices.\n\
    \    int argmin(int v,int len) const {\n        if (len==state_[v].depth) return\
    \ state_[v].root_minimum;\n        int answer=0;\n        for (unsigned rest=static_cast<unsigned>(len);rest;rest&=rest-1)\
    \ {\n            const auto x=jump_[std::countr_zero(rest)][v];\n            answer=preferred(answer,x.minimum);\n\
    \            v=x.ancestor;\n        }\n        return answer;\n    }\n\npublic:\n\
    \    explicit RankedIntervalScheduleIndex(std::span<const Interval> intervals)\
    \ {\n        if (intervals.size()>=static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"ranked schedule index size\");\n      \
    \  const int n=static_cast<int>(intervals.size());\n        ids_.resize(n);\n\
    \        state_.resize(intervals.size()+1);\n        {\n            std::vector<Job>\
    \ sorted;\n            sorted.reserve(n);\n            for (int i=0;i<n;++i) {\n\
    \                const auto [l,r,w]=intervals[i];\n                if (l>=r) throw\
    \ std::invalid_argument(\"empty ranked schedule interval\");\n               \
    \ sorted.push_back({l,r,w,static_cast<std::size_t>(i)});\n            }\n    \
    \        std::sort(sorted.begin(),sorted.end(),[](auto x,auto y) {\n         \
    \       return std::pair{x.end,x.id}<std::pair{y.end,y.id};\n            });\n\
    \            std::vector<std::int64_t> ends;\n            ends.reserve(n);\n \
    \           for (const auto& x:sorted) ends.push_back(x.end);\n            for\
    \ (int i=1;i<=n;++i) {\n                const auto& x=sorted[i-1];\n         \
    \       ids_[i-1]=x.id;\n                const int p=static_cast<int>(std::upper_bound(ends.begin(),ends.end(),x.start)-ends.begin());\n\
    \                const Weight take=state_[p].best+x.weight,skip=state_[i-1].best;\n\
    \                auto& s=state_[i];\n                s.take=take>skip; // Default\
    \ to skip on a tie.\n                s.best=s.take?take:skip;\n              \
    \  s.gap=s.best-(s.take?skip:take);\n                s.next=s.take?p:i-1;\n  \
    \              s.alternate=s.take?i-1:p;\n                s.depth=state_[s.next].depth+1;\n\
    \                s.first_take=s.take?i:state_[s.next].first_take;\n          \
    \      s.root_minimum=preferred(i,state_[s.next].root_minimum);\n            }\n\
    \        }\n        if (!n) return;\n\n        const int levels=static_cast<int>(std::bit_width(static_cast<unsigned>(n)));\n\
    \        jump_.resize(levels);\n        for (auto& layer:jump_) layer.resize(intervals.size()+1);\n\
    \        for (int i=1;i<=n;++i) jump_[0][i]={state_[i].next,i};\n        for (int\
    \ j=1;j<levels;++j)\n            for (int i=1;i<=n;++i) {\n                const\
    \ auto x=jump_[j-1][i],y=jump_[j-1][x.ancestor];\n                jump_[j][i]={y.ancestor,preferred(x.minimum,y.minimum)};\n\
    \            }\n    }\n\n    RankedIntervalScheduleIndex(const RankedIntervalScheduleIndex&)=default;\n\
    \    RankedIntervalScheduleIndex(RankedIntervalScheduleIndex&&) noexcept=default;\n\
    \    RankedIntervalScheduleIndex& operator=(const RankedIntervalScheduleIndex&)=delete;\n\
    \    RankedIntervalScheduleIndex& operator=(RankedIntervalScheduleIndex&&)=delete;\n\
    \n    std::size_t size() const { return ids_.size(); }\n    Weight optimal_weight()\
    \ const { return state_.back().best; }\n\n    class Enumerator {\n        friend\
    \ class RankedIntervalScheduleIndex;\n        const RankedIntervalScheduleIndex*\
    \ index_;\n        WitnessMode mode_;\n        bool started_=false;\n        struct\
    \ Path { std::size_t previous; int state; };\n        // Handle 0 is the all-policy\
    \ path. Score-only enumerators keep no history.\n        std::vector<Path> history_;\n\
    \        struct Task {\n            Weight loss;\n            std::size_t serial,previous;\n\
    \            int begin,length,selected;\n        };\n        struct Later {\n\
    \            bool operator()(const Task& a,const Task& b) const {\n          \
    \      return a.loss!=b.loss ? a.loss>b.loss : a.serial>b.serial;\n          \
    \  }\n        };\n        std::vector<Task> pending_;\n        std::size_t serial_=0;\n\
    \n        Enumerator(const RankedIntervalScheduleIndex& index,WitnessMode mode)\n\
    \            : index_(&index),mode_(mode) {}\n\n        template<class T>\n  \
    \      static void reserve_extra(std::vector<T>& list,std::size_t count) {\n \
    \           const auto limit=list.max_size();\n            if (count>limit-list.size())\n\
    \                throw std::length_error(\"ranked schedule enumeration size\"\
    );\n            const auto needed=list.size()+count;\n            if (needed<=list.capacity())\
    \ return;\n            const auto current=list.capacity();\n            const\
    \ auto growth=std::min(current/2,limit-current);\n            list.reserve(std::max(needed,current+growth));\n\
    \        }\n\n        void prepare(std::size_t offers,bool keep) {\n         \
    \   if (offers>std::numeric_limits<std::size_t>::max()-serial_)\n            \
    \    throw std::length_error(\"ranked schedule enumeration size\");\n        \
    \    // Allocate before consuming a queue item so a failed allocation\n      \
    \      // does not skip a result or issue a handle.\n            reserve_extra(pending_,offers);\n\
    \            if (keep) reserve_extra(history_,1);\n        }\n\n        void offer(Weight\
    \ base,int v,int len,std::size_t previous) {\n            if (!len) return;\n\
    \            const int x=index_->argmin(v,len);\n            pending_.push_back({base+index_->state_[x].gap,serial_++,previous,v,len,x});\n\
    \            std::push_heap(pending_.begin(),pending_.end(),Later{});\n      \
    \  }\n\n    public:\n        Enumerator(const Enumerator&)=delete;\n        Enumerator&\
    \ operator=(const Enumerator&)=delete;\n        Enumerator(Enumerator&&) noexcept=default;\n\
    \        Enumerator& operator=(Enumerator&&) noexcept=default;\n\n        std::optional<Result>\
    \ next() {\n            const bool keep=mode_==WitnessMode::keep;\n          \
    \  if (!started_) {\n                const int v=index_->root();\n           \
    \     prepare(v!=0,keep);\n                started_=true;\n                if\
    \ (keep) history_.push_back({0,0});\n                offer(0,v,index_->state_[v].depth,0);\n\
    \                return Result{index_->optimal_weight(),keep ? std::optional<std::size_t>{0}\
    \ : std::nullopt};\n            }\n            if (pending_.empty()) return std::nullopt;\n\
    \            const auto task=pending_.front();\n            const int x=task.selected;\n\
    \            const auto& s=index_->state_[x];\n            const int before=index_->state_[task.begin].depth-s.depth;\n\
    \            const int after=task.length-before-1;\n            prepare(std::size_t(before!=0)+(after!=0)+(s.alternate!=0),keep);\n\
    \            std::pop_heap(pending_.begin(),pending_.end(),Later{});\n       \
    \     pending_.pop_back();\n            const Weight base=task.loss-s.gap;\n \
    \           const auto handle=history_.size();\n            if (keep) history_.push_back({task.previous,x});\n\
    \            // Partition the unused next-alternative choices around x.\n    \
    \        offer(base,task.begin,before,task.previous);\n            offer(base,s.next,after,task.previous);\n\
    \            // Choose one further alternative after taking x's non-policy edge.\n\
    \            offer(task.loss,s.alternate,index_->state_[s.alternate].depth,keep\
    \ ? handle : 0);\n            return Result{index_->optimal_weight()-task.loss,\n\
    \                          keep ? std::optional<std::size_t>{handle} : std::nullopt};\n\
    \        }\n\n        std::vector<std::size_t> indices(std::size_t handle) const\
    \ {\n            if (mode_!=WitnessMode::keep) throw std::logic_error(\"scores-only\
    \ ranked schedule enumerator\");\n            if (handle>=history_.size()) throw\
    \ std::out_of_range(\"ranked schedule handle\");\n            std::vector<int>\
    \ alternatives;\n            while (handle) {\n                const auto x=history_[handle];\n\
    \                alternatives.push_back(x.state);\n                handle=x.previous;\n\
    \            }\n            std::vector<std::size_t> ids;\n            int v=index_->root();\n\
    \            const auto follow=[&](int stop) {\n                // All state IDs\
    \ decrease along one best-policy path.\n                while (index_->state_[v].first_take>stop)\
    \ {\n                    const int x=index_->state_[v].first_take;\n         \
    \           ids.push_back(index_->ids_[x-1]);\n                    v=index_->state_[x].next;\n\
    \                }\n            };\n            for (auto it=alternatives.rbegin();it!=alternatives.rend();++it)\
    \ {\n                const int x=*it;\n                follow(x);\n          \
    \      const auto& s=index_->state_[x];\n                if (!s.take) ids.push_back(index_->ids_[x-1]);\n\
    \                v=s.alternate;\n            }\n            follow(0);\n     \
    \       std::reverse(ids.begin(),ids.end());\n            return ids;\n      \
    \  }\n    };\n\n    // Keep the immutable index alive and unmoved while using\
    \ its enumerators.\n    Enumerator enumerate(WitnessMode mode=WitnessMode::keep)\
    \ const & { return Enumerator(*this,mode); }\n    Enumerator enumerate(WitnessMode\
    \ mode=WitnessMode::keep) const && =delete;\n};\n\n} // namespace eez::fast\n\
    #line 2 \"daily/graph/KShortestWalk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/KShortestWalk.hpp.html\n\
    \n#line 6 \"daily/graph/KShortestWalk.hpp\"\n#include <functional>\n#line 9 \"\
    daily/graph/KShortestWalk.hpp\"\n#include <queue>\n#line 11 \"daily/graph/KShortestWalk.hpp\"\
    \n#include <tuple>\n#line 14 \"daily/graph/KShortestWalk.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Eppstein sidetracks, with lazy sorted enumeration for any source.\n\
    class KShortestWalk {\npublic:\n    using Cost=std::uint64_t;\n    struct Edge\
    \ { int from,to; Cost weight; };\n    struct Walk { Cost cost; std::size_t handle;\
    \ };\n\nprivate:\n    struct Node { Cost extra; int edge,left,right,rank; };\n\
    \    std::vector<Edge> edges;\n    int target;\n    std::vector<Cost> dist;\n\
    \    std::vector<bool> reached;\n    std::vector<int> successor,root;\n    std::vector<Node>\
    \ arena{{0,-1,0,0,0}};\n\n    static bool fits(Cost a,Cost b) {\n        return\
    \ a<=std::numeric_limits<Cost>::max()-b;\n    }\n    int new_node(Node h) {\n\
    \        if(arena.size()>=std::size_t(std::numeric_limits<int>::max()))\n    \
    \        throw std::length_error(\"sidetrack heap exceeds int index\");\n    \
    \    const int i=int(arena.size());\n        arena.push_back(h);\n        return\
    \ i;\n    }\n    int meld(int a,int b,bool persistent) {\n        if (!a || !b)\
    \ return a?a:b;\n        if (std::pair{arena[b].extra,arena[b].edge}<std::pair{arena[a].extra,arena[a].edge})\n\
    \            std::swap(a,b);\n        Node h=arena[a]; // recursive meld may grow\
    \ the arena\n        h.right=meld(h.right,b,persistent);\n        if (arena[h.left].rank<arena[h.right].rank)\
    \ std::swap(h.left,h.right);\n        h.rank=arena[h.right].rank+1;\n        if\
    \ (persistent) return new_node(h);\n        arena[a]=h;\n        return a;\n \
    \   }\n\npublic:\n    KShortestWalk(int n,std::vector<Edge> input,int t)\n   \
    \     : edges(std::move(input)),target(t) {\n        if (t<0 || t>=n) throw std::invalid_argument(\"\
    invalid walk target\");\n        if (edges.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many walk edges\");\n        dist.resize(n);\n\
    \        reached.resize(n);\n        successor.assign(n,-1);\n        root.resize(n);\n\
    \        std::vector<int> order;\n        {\n            std::vector<std::vector<int>>\
    \ incoming(n);\n            for(int i=0;i<int(edges.size());++i) {\n         \
    \       auto [u,v,w]=edges[i];\n                if(u<0 || u>=n || v<0 || v>=n)\n\
    \                    throw std::out_of_range(\"invalid edge endpoint\");\n   \
    \             incoming[v].push_back(i);\n            }\n            using Item=std::pair<Cost,int>;\n\
    \            std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;\n\
    \            q.emplace(0,t);\n            reached[t]=true;\n            while(!q.empty())\
    \ {\n                auto [d,v]=q.top(); q.pop();\n                if(d!=dist[v])\
    \ continue;\n                order.push_back(v);\n                for(int id:incoming[v])\
    \ {\n                    auto [u,unused,w]=edges[id];\n                    if(!fits(d,w))\
    \ continue;\n                    const Cost nd=d+w;\n                    if(reached[u]\
    \ && nd>=dist[u]) continue;\n                    reached[u]=true;\n          \
    \          dist[u]=nd;\n                    successor[u]=id; // the head finalized\
    \ strictly before u\n                    q.emplace(nd,u);\n                }\n\
    \            }\n        }\n        arena.reserve(edges.size()+1);\n        for(int\
    \ id=0;id<int(edges.size());++id) {\n            auto [u,v,w]=edges[id];\n   \
    \         if(!reached[u] || !reached[v] || successor[u]==id || !fits(w,dist[v]))\n\
    \                continue;\n            int p=new_node({w+dist[v]-dist[u],id,0,0,1});\n\
    \            root[u]=meld(root[u],p,false);\n        }\n        for(int u:order)\
    \ if(successor[u]!=-1)\n            root[u]=meld(root[u],root[edges[successor[u]].to],true);\n\
    \    }\n\n    class Enumerator {\n        friend class KShortestWalk;\n      \
    \  const KShortestWalk* index;\n        int source;\n        bool started=false;\n\
    \        struct Path { std::size_t previous; int edge; };\n        std::vector<Path>\
    \ emitted;\n        // order breaks equal-cost ties without imposing a path-length\
    \ bound.\n        using Item=std::tuple<Cost,std::size_t,int,std::size_t>;\n \
    \       std::priority_queue<Item,std::vector<Item>,std::greater<Item>> pending;\n\
    \        std::size_t order=0;\n\n        Enumerator(const KShortestWalk& graph,int\
    \ s) : index(&graph),source(s) {}\n        void offer(Cost base,int node,std::size_t\
    \ previous,Cost subtract=0) {\n            if(node && fits(base-subtract,index->arena[node].extra))\n\
    \                pending.emplace(base-subtract+index->arena[node].extra,\n   \
    \                             order++,node,previous);\n        }\n\n    public:\n\
    \        std::optional<Walk> next() {\n            if(!index->reached[source])\
    \ return std::nullopt;\n            if(!started) {\n                started=true;\n\
    \                emitted.push_back({0,-1});\n                Cost shortest=index->dist[source];\n\
    \                offer(shortest,index->root[source],0);\n                return\
    \ Walk{shortest,0};\n            }\n            if(pending.empty()) return std::nullopt;\n\
    \            auto [cost,unused,node,previous]=pending.top();\n            pending.pop();\n\
    \            auto h=index->arena[node];\n            const std::size_t handle=emitted.size();\n\
    \            emitted.push_back({previous,h.edge});\n            offer(cost,h.left,previous,h.extra);\n\
    \            offer(cost,h.right,previous,h.extra);\n            offer(cost,index->root[index->edges[h.edge].to],handle);\n\
    \            return Walk{cost,handle};\n        }\n\n        // A handle belongs\
    \ to this enumerator; witness storage is allocated\n        // only for this call,\
    \ not for every emitted walk.\n        std::vector<int> edge_ids(std::size_t handle)\
    \ const {\n            if(handle>=emitted.size()) throw std::out_of_range(\"invalid\
    \ walk handle\");\n            std::vector<int> detours,answer;\n            for(std::size_t\
    \ h=handle;h;h=emitted[h].previous)\n                detours.push_back(emitted[h].edge);\n\
    \            int u=source;\n            auto follow=[&](int v) {\n           \
    \     while(u!=v) {\n                    int id=index->successor[u];\n       \
    \             answer.push_back(id);\n                    u=index->edges[id].to;\n\
    \                }\n            };\n            for(auto i=detours.rbegin();i!=detours.rend();++i)\
    \ {\n                auto edge=index->edges[*i];\n                follow(edge.from);\n\
    \                answer.push_back(*i);\n                u=edge.to;\n         \
    \   }\n            follow(index->target);\n            return answer;\n      \
    \  }\n    };\n\n    Enumerator enumerate(int source) const & {\n        if(source<0\
    \ || source>=int(dist.size())) throw std::out_of_range(\"invalid walk source\"\
    );\n        return Enumerator(*this,source);\n    }\n    Enumerator enumerate(int)\
    \ const && = delete;\n};\n\n} // namespace eez::daily\n#line 4 \"benchmarks/ranked_interval_schedule_index.cpp\"\
    \n#include <array>\n#include <chrono>\n#line 7 \"benchmarks/ranked_interval_schedule_index.cpp\"\
    \n#include <cstdlib>\n#include <iostream>\n#line 10 \"benchmarks/ranked_interval_schedule_index.cpp\"\
    \n#include <random>\n#line 14 \"benchmarks/ranked_interval_schedule_index.cpp\"\
    \n\nusing Index=eez::fast::RankedIntervalScheduleIndex;\nusing Interval=Index::Interval;\n\
    using Weight=Index::Weight;\n\nstruct Run {\n    std::vector<Weight> scores;\n\
    \    std::size_t visited_jobs=0;\n};\n\nstatic Run legacy(const std::vector<Interval>&\
    \ a,int k,bool) {\n    Run out;\n    for (const auto& s:eez::daily::k_best_interval_schedules(a,k))\
    \ {\n        out.scores.push_back(s.weight);\n        out.visited_jobs+=s.indices.size();\n\
    \    }\n    return out;\n}\n\nstatic Run specialized(const std::vector<Interval>&\
    \ a,int k,bool witness) {\n    const Index index(a);\n    auto it=index.enumerate(witness?Index::WitnessMode::keep:Index::WitnessMode::scores_only);\n\
    \    Run out;\n    for (int i=0;i<k;++i) {\n        const auto x=it.next();\n\
    \        if (!x) break;\n        out.scores.push_back(x->weight);\n        if\
    \ (x->handle) out.visited_jobs+=it.indices(*x->handle).size();\n    }\n    return\
    \ out;\n}\n\nstatic Run generic(const std::vector<Interval>& input,int k,bool\
    \ witness) {\n    const int n=static_cast<int>(input.size());\n    auto a=input;\n\
    \    std::stable_sort(a.begin(),a.end(),[](auto x,auto y){return x.end<y.end;});\n\
    \    std::vector<std::int64_t> ends;\n    for (const auto x:a) ends.push_back(x.end);\n\
    \    using G=eez::daily::KShortestWalk;\n    std::vector<G::Edge> edges;\n   \
    \ std::vector<Weight> best(n+1);\n    const auto checked=[](Weight x) {\n    \
    \    if (x<0||x>std::numeric_limits<G::Cost>::max()) std::abort();\n        return\
    \ static_cast<G::Cost>(x);\n    };\n    for (int i=1;i<=n;++i) {\n        const\
    \ auto x=a[i-1];\n        const int j=static_cast<int>(std::upper_bound(ends.begin(),ends.end(),x.start)-ends.begin());\n\
    \        best[i]=std::max(best[i-1],best[j]+x.weight);\n        edges.push_back({i,i-1,checked(best[i]-best[i-1])});\n\
    \        edges.push_back({i,j,checked(best[i]-best[j]-x.weight)});\n    }\n  \
    \  const G graph(n+1,std::move(edges),0);\n    auto it=graph.enumerate(n);\n \
    \   Run out;\n    for (int i=0;i<k;++i) {\n        const auto x=it.next();\n \
    \       if (!x) break;\n        out.scores.push_back(best[n]-x->cost);\n     \
    \   if (witness)\n            for (int id:it.edge_ids(x->handle)) out.visited_jobs+=id%2;\n\
    \    }\n    return out;\n}\n\nint main() {\n    std::mt19937_64 rng(221215);\n\
    \    const auto methods=std::array{legacy,specialized,generic};\n    for (auto\
    \ [n,k,shape,witness]:std::vector<std::tuple<int,int,int,bool>>{\n           \
    \ {2000,2800,0,true},{2000,2800,0,false},{4300,1700,1,true},\n            {4300,1700,2,true},{9000,3,0,true},{9000,1,2,true}})\
    \ {\n        std::vector<Interval> a(n);\n        for (int i=0;i<n;++i) {\n  \
    \          const auto l=shape==2?0:shape==1?3*i:static_cast<std::int64_t>(rng()%4000);\n\
    \            a[i]={l,l+(shape==1?1:shape==2?1+static_cast<std::int64_t>(rng()%1100):\n\
    \                                         10+static_cast<std::int64_t>(rng()%250)),\n\
    \                  static_cast<std::int64_t>(rng()%2001)-1000};\n        }\n \
    \       const auto expected=legacy(a,k,true);\n        std::vector<double> times[3];\n\
    \        std::size_t checksum=0;\n        for (int i=0;i<5;++i) for (int j=0;j<3;++j)\
    \ {\n            const int p=(i+j)%3;\n            const auto start=std::chrono::steady_clock::now();\n\
    \            const auto got=methods[p](a,k,witness);\n            times[p].push_back(std::chrono::duration<double,std::milli>(\n\
    \                                   std::chrono::steady_clock::now()-start).count());\n\
    \            if (got.scores!=expected.scores) std::abort();\n            checksum+=got.visited_jobs;\n\
    \        }\n        for (auto& t:times) std::sort(t.begin(),t.end());\n      \
    \  std::cout<<\"N=\"<<n<<\" K=\"<<k<<\" shape=\"<<shape<<\" witness=\"<<witness\n\
    \                 <<\" legacy-eager/index/generic median ms: \"<<times[0][2]<<\"\
    \ / \"\n                 <<times[1][2]<<\" / \"<<times[2][2]<<\" (witness visits\
    \ \"<<checksum<<\")\"<<std::endl;\n    }\n}\n"
  code: "#include \"../fast/optimization/RankedIntervalScheduleIndex.hpp\"\n#include\
    \ \"../daily/graph/KShortestWalk.hpp\"\n#include <algorithm>\n#include <array>\n\
    #include <chrono>\n#include <cstdint>\n#include <cstdlib>\n#include <iostream>\n\
    #include <limits>\n#include <random>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nusing Index=eez::fast::RankedIntervalScheduleIndex;\nusing Interval=Index::Interval;\n\
    using Weight=Index::Weight;\n\nstruct Run {\n    std::vector<Weight> scores;\n\
    \    std::size_t visited_jobs=0;\n};\n\nstatic Run legacy(const std::vector<Interval>&\
    \ a,int k,bool) {\n    Run out;\n    for (const auto& s:eez::daily::k_best_interval_schedules(a,k))\
    \ {\n        out.scores.push_back(s.weight);\n        out.visited_jobs+=s.indices.size();\n\
    \    }\n    return out;\n}\n\nstatic Run specialized(const std::vector<Interval>&\
    \ a,int k,bool witness) {\n    const Index index(a);\n    auto it=index.enumerate(witness?Index::WitnessMode::keep:Index::WitnessMode::scores_only);\n\
    \    Run out;\n    for (int i=0;i<k;++i) {\n        const auto x=it.next();\n\
    \        if (!x) break;\n        out.scores.push_back(x->weight);\n        if\
    \ (x->handle) out.visited_jobs+=it.indices(*x->handle).size();\n    }\n    return\
    \ out;\n}\n\nstatic Run generic(const std::vector<Interval>& input,int k,bool\
    \ witness) {\n    const int n=static_cast<int>(input.size());\n    auto a=input;\n\
    \    std::stable_sort(a.begin(),a.end(),[](auto x,auto y){return x.end<y.end;});\n\
    \    std::vector<std::int64_t> ends;\n    for (const auto x:a) ends.push_back(x.end);\n\
    \    using G=eez::daily::KShortestWalk;\n    std::vector<G::Edge> edges;\n   \
    \ std::vector<Weight> best(n+1);\n    const auto checked=[](Weight x) {\n    \
    \    if (x<0||x>std::numeric_limits<G::Cost>::max()) std::abort();\n        return\
    \ static_cast<G::Cost>(x);\n    };\n    for (int i=1;i<=n;++i) {\n        const\
    \ auto x=a[i-1];\n        const int j=static_cast<int>(std::upper_bound(ends.begin(),ends.end(),x.start)-ends.begin());\n\
    \        best[i]=std::max(best[i-1],best[j]+x.weight);\n        edges.push_back({i,i-1,checked(best[i]-best[i-1])});\n\
    \        edges.push_back({i,j,checked(best[i]-best[j]-x.weight)});\n    }\n  \
    \  const G graph(n+1,std::move(edges),0);\n    auto it=graph.enumerate(n);\n \
    \   Run out;\n    for (int i=0;i<k;++i) {\n        const auto x=it.next();\n \
    \       if (!x) break;\n        out.scores.push_back(best[n]-x->cost);\n     \
    \   if (witness)\n            for (int id:it.edge_ids(x->handle)) out.visited_jobs+=id%2;\n\
    \    }\n    return out;\n}\n\nint main() {\n    std::mt19937_64 rng(221215);\n\
    \    const auto methods=std::array{legacy,specialized,generic};\n    for (auto\
    \ [n,k,shape,witness]:std::vector<std::tuple<int,int,int,bool>>{\n           \
    \ {2000,2800,0,true},{2000,2800,0,false},{4300,1700,1,true},\n            {4300,1700,2,true},{9000,3,0,true},{9000,1,2,true}})\
    \ {\n        std::vector<Interval> a(n);\n        for (int i=0;i<n;++i) {\n  \
    \          const auto l=shape==2?0:shape==1?3*i:static_cast<std::int64_t>(rng()%4000);\n\
    \            a[i]={l,l+(shape==1?1:shape==2?1+static_cast<std::int64_t>(rng()%1100):\n\
    \                                         10+static_cast<std::int64_t>(rng()%250)),\n\
    \                  static_cast<std::int64_t>(rng()%2001)-1000};\n        }\n \
    \       const auto expected=legacy(a,k,true);\n        std::vector<double> times[3];\n\
    \        std::size_t checksum=0;\n        for (int i=0;i<5;++i) for (int j=0;j<3;++j)\
    \ {\n            const int p=(i+j)%3;\n            const auto start=std::chrono::steady_clock::now();\n\
    \            const auto got=methods[p](a,k,witness);\n            times[p].push_back(std::chrono::duration<double,std::milli>(\n\
    \                                   std::chrono::steady_clock::now()-start).count());\n\
    \            if (got.scores!=expected.scores) std::abort();\n            checksum+=got.visited_jobs;\n\
    \        }\n        for (auto& t:times) std::sort(t.begin(),t.end());\n      \
    \  std::cout<<\"N=\"<<n<<\" K=\"<<k<<\" shape=\"<<shape<<\" witness=\"<<witness\n\
    \                 <<\" legacy-eager/index/generic median ms: \"<<times[0][2]<<\"\
    \ / \"\n                 <<times[1][2]<<\" / \"<<times[2][2]<<\" (witness visits\
    \ \"<<checksum<<\")\"<<std::endl;\n    }\n}\n"
  dependsOn:
  - fast/optimization/RankedIntervalScheduleIndex.hpp
  - daily/optimization/KBestIntervalSchedules.hpp
  - daily/graph/KShortestWalk.hpp
  isVerificationFile: false
  path: benchmarks/ranked_interval_schedule_index.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:09:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/ranked_interval_schedule_index.cpp
layout: document
redirect_from:
- /library/benchmarks/ranked_interval_schedule_index.cpp
- /library/benchmarks/ranked_interval_schedule_index.cpp.html
title: benchmarks/ranked_interval_schedule_index.cpp
---
