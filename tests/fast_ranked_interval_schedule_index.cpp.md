---
data:
  _extendedDependsOn:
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
    #line 3 \"tests/fast_ranked_interval_schedule_index.cpp\"\n#include <cassert>\n\
    #line 5 \"tests/fast_ranked_interval_schedule_index.cpp\"\n#include <functional>\n\
    #include <iostream>\n#line 8 \"tests/fast_ranked_interval_schedule_index.cpp\"\
    \n#include <map>\n#include <numeric>\n#include <random>\n#include <set>\n#line\
    \ 13 \"tests/fast_ranked_interval_schedule_index.cpp\"\n#include <type_traits>\n\
    #line 16 \"tests/fast_ranked_interval_schedule_index.cpp\"\n\nusing Index=eez::fast::RankedIntervalScheduleIndex;\n\
    using Interval=Index::Interval;\nusing Weight=Index::Weight;\nusing Id=std::size_t;\n\
    using Plan=std::vector<Id>;\n\ntemplate<class T>\nconcept RvalueEnumeration =\
    \ requires(T&& t) { std::move(t).enumerate(); };\nstatic_assert(!RvalueEnumeration<Index>);\n\
    static_assert(!std::is_copy_assignable_v<Index>);\nstatic_assert(!std::is_move_assignable_v<Index>);\n\
    static_assert(!std::is_copy_constructible_v<Index::Enumerator>);\nstatic_assert(std::is_move_constructible_v<Index::Enumerator>);\n\
    \nstatic std::map<Plan,Weight> exhaustive(const std::vector<Interval>& jobs) {\n\
    \    assert(jobs.size()<18);\n    std::vector<Id> sorted(jobs.size());\n    std::iota(sorted.begin(),sorted.end(),0);\n\
    \    std::sort(sorted.begin(),sorted.end(),[&](Id a,Id b) {\n        return std::pair{jobs[a].start,a}<std::pair{jobs[b].start,b};\n\
    \    });\n    std::map<Plan,Weight> out;\n    for (std::size_t mask=0;mask<(std::size_t(1)<<jobs.size());++mask)\
    \ {\n        Plan p;\n        Weight w=0;\n        std::int64_t last=std::numeric_limits<std::int64_t>::min();\n\
    \        bool ok=true;\n        for (const auto id:sorted) if ((mask>>id)&1) {\n\
    \            if (jobs[id].start<last) { ok=false; break; }\n            p.push_back(id);\n\
    \            w+=jobs[id].weight;\n            last=jobs[id].end;\n        }\n\
    \        if (ok) out.emplace(std::move(p),w);\n    }\n    return out;\n}\n\nstatic\
    \ std::size_t check(const std::vector<Interval>& jobs,std::size_t cap) {\n   \
    \ const auto feasible=exhaustive(jobs);\n    std::vector<Weight> best;\n    for\
    \ (const auto& [p,w]:feasible) best.push_back(w);\n    std::sort(best.begin(),best.end(),std::greater<>());\n\
    \    const Index index(jobs);\n    assert(index.size()==jobs.size());\n    assert(index.optimal_weight()==best.front());\n\
    \    auto a=index.enumerate();\n    auto b=index.enumerate(Index::WitnessMode::scores_only);\n\
    \    const auto n=std::min(cap,best.size());\n    std::set<Plan> seen;\n    std::vector<std::pair<Id,Plan>>\
    \ issued;\n    for (std::size_t rank=0;rank<n;++rank) {\n        const auto x=a.next(),y=b.next();\n\
    \        assert(x&&y&&x->handle&&!y->handle);\n        assert(x->weight==best[rank]&&y->weight==best[rank]);\n\
    \        auto p=a.indices(*x->handle);\n        assert(feasible.at(p)==x->weight);\n\
    \        assert(seen.insert(p).second);\n        issued.emplace_back(*x->handle,std::move(p));\n\
    \    }\n    if (n==best.size()) {\n        assert(!a.next()&&!a.next()&&!b.next()&&!b.next());\n\
    \    }\n    auto moved=std::move(a);\n    auto peer=index.enumerate();\n    for\
    \ (std::size_t i=0;i<n;++i) {\n        const auto& [h,p]=issued[i];\n        const\
    \ auto x=peer.next();\n        assert(x&&x->handle&&x->weight==best[i]);\n   \
    \     // Canonical ordering and IDs are stable across fresh streams.\n       \
    \ assert(h==*x->handle&&peer.indices(*x->handle)==p&&moved.indices(h)==p);\n \
    \   }\n    if (n<best.size()) {\n        const auto x=moved.next(),y=b.next();\n\
    \        assert(x&&y&&x->weight==best[n]&&y->weight==best[n]);\n    }\n    return\
    \ n;\n}\n\nstatic void api_controls() {\n    const Index empty(std::vector<Interval>{});\n\
    \    auto a=empty.enumerate();\n    try { (void)a.indices(0); assert(false); }\
    \ catch (const std::out_of_range&) {}\n    auto x=a.next();\n    assert(x&&x->weight==0&&x->handle&&a.indices(*x->handle).empty());\n\
    \    assert(!a.next()&&!a.next());\n    auto swap_in=empty.enumerate();\n    auto\
    \ old=swap_in.next();\n    assert(old&&old->handle);\n    auto destination=empty.enumerate(Index::WitnessMode::scores_only);\n\
    \    destination=std::move(swap_in);\n    assert(destination.indices(*old->handle).empty()&&!destination.next());\n\
    \    auto no=empty.enumerate(Index::WitnessMode::scores_only);\n    auto y=no.next();\n\
    \    assert(y&&y->weight==0&&!y->handle);\n    try { (void)no.indices(0); assert(false);\
    \ } catch (const std::logic_error&) {}\n    assert(!no.next()&&!no.next());\n\n\
    \    for (auto bad:std::vector<Interval>{{0,0,0},{0,0,100},{3,2,-100}}) {\n  \
    \      try { const Index bad_index(std::vector<Interval>{bad}); (void)bad_index;\
    \ assert(false); }\n        catch (const std::invalid_argument&) {}\n    }\n \
    \   const auto hi=std::numeric_limits<std::int64_t>::max();\n    const auto lo=std::numeric_limits<std::int64_t>::min();\n\
    \    const std::vector<Interval> wide{{lo,-5,hi},{-5,0,hi},{0,hi,hi}};\n    assert(check(wide,100)==8);\n\
    \    const Index wide_index(wide);\n    assert(wide_index.optimal_weight()==Weight(hi)*3);\n\
    \    const std::vector<Interval> negative{{lo,-5,lo},{-5,0,lo},{0,hi,lo}};\n \
    \   assert(check(negative,100)==8);\n    const std::vector<Interval> duplicate{{0,5,0},{0,5,0},{5,7,0},{5,7,0}};\n\
    \    assert(check(duplicate,100)==9);\n    std::vector<Interval> zero;\n    for\
    \ (int i=0;i<11;++i) zero.push_back({i,i+1,0});\n    assert(check(zero,5000)==2048);\n\
    }\n\nstatic void closed_form_stress() {\n    constexpr int n=35000;\n    std::vector<Interval>\
    \ a;\n    std::vector<Weight> wanted{0};\n    std::mt19937_64 rng(112215);\n \
    \   for (int i=0;i<n;++i) {\n        const auto w=static_cast<std::int64_t>(rng()%5001)-2500;\n\
    \        a.push_back({-3,1+static_cast<std::int64_t>(rng()%10000),w});\n     \
    \   wanted.push_back(w);\n    }\n    std::sort(wanted.begin(),wanted.end(),std::greater<>());\n\
    \    const Index x(a);\n    auto s=x.enumerate();\n    std::vector<bool> seen(n);\n\
    \    bool empty=false;\n    for (auto val:wanted) {\n        const auto x=s.next();\n\
    \        assert(x&&x->handle&&val==x->weight);\n        const auto p=s.indices(*x->handle);\n\
    \        assert(p.size()<=1);\n        if (p.empty()) { assert(!empty&&val==0);\
    \ empty=true; }\n        else { assert(!seen[p[0]]&&a[p[0]].weight==val); seen[p[0]]=true;\
    \ }\n    }\n    assert(!s.next()&&empty);\n}\n\nint main() {\n    api_controls();\n\
    \    std::size_t tests=0,ranked=0;\n    std::mt19937_64 rng(221215);\n    for\
    \ (int rep=0;rep<3600;++rep) {\n        const auto n=rng()%12;\n        const\
    \ std::int64_t bias=rep%4==0?std::numeric_limits<std::int64_t>::min():\n     \
    \       rep%4==1?std::numeric_limits<std::int64_t>::max()-60:0;\n        std::vector<Interval>\
    \ jobs(n);\n        for (std::size_t i=0;i<n;++i) {\n            const auto l=bias+static_cast<std::int64_t>(rng()%25);\n\
    \            const auto r=l+1+static_cast<std::int64_t>(rng()%20);\n         \
    \   const auto w=rep%8==0?0:rep%8==1?std::numeric_limits<std::int64_t>::max():\n\
    \                rep%8==2?std::numeric_limits<std::int64_t>::min():static_cast<std::int64_t>(rng()%23)-11;\n\
    \            jobs[i]={l,r,w};\n        }\n        ranked+=check(jobs,rep%4==0?0:rep%4==1?1:rep%4==2?40:10000);\n\
    \        ++tests;\n    }\n    closed_form_stress();\n    std::cout<<tests<<\"\
    \ independent inputs, \"<<ranked\n             <<\" ranked score+witness+resume\
    \ comparisons, and 35001 closed-form results passed\"<<std::endl;\n}\n"
  code: "#include \"../fast/optimization/RankedIntervalScheduleIndex.hpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <functional>\n\
    #include <iostream>\n#include <limits>\n#include <map>\n#include <numeric>\n#include\
    \ <random>\n#include <set>\n#include <stdexcept>\n#include <type_traits>\n#include\
    \ <utility>\n#include <vector>\n\nusing Index=eez::fast::RankedIntervalScheduleIndex;\n\
    using Interval=Index::Interval;\nusing Weight=Index::Weight;\nusing Id=std::size_t;\n\
    using Plan=std::vector<Id>;\n\ntemplate<class T>\nconcept RvalueEnumeration =\
    \ requires(T&& t) { std::move(t).enumerate(); };\nstatic_assert(!RvalueEnumeration<Index>);\n\
    static_assert(!std::is_copy_assignable_v<Index>);\nstatic_assert(!std::is_move_assignable_v<Index>);\n\
    static_assert(!std::is_copy_constructible_v<Index::Enumerator>);\nstatic_assert(std::is_move_constructible_v<Index::Enumerator>);\n\
    \nstatic std::map<Plan,Weight> exhaustive(const std::vector<Interval>& jobs) {\n\
    \    assert(jobs.size()<18);\n    std::vector<Id> sorted(jobs.size());\n    std::iota(sorted.begin(),sorted.end(),0);\n\
    \    std::sort(sorted.begin(),sorted.end(),[&](Id a,Id b) {\n        return std::pair{jobs[a].start,a}<std::pair{jobs[b].start,b};\n\
    \    });\n    std::map<Plan,Weight> out;\n    for (std::size_t mask=0;mask<(std::size_t(1)<<jobs.size());++mask)\
    \ {\n        Plan p;\n        Weight w=0;\n        std::int64_t last=std::numeric_limits<std::int64_t>::min();\n\
    \        bool ok=true;\n        for (const auto id:sorted) if ((mask>>id)&1) {\n\
    \            if (jobs[id].start<last) { ok=false; break; }\n            p.push_back(id);\n\
    \            w+=jobs[id].weight;\n            last=jobs[id].end;\n        }\n\
    \        if (ok) out.emplace(std::move(p),w);\n    }\n    return out;\n}\n\nstatic\
    \ std::size_t check(const std::vector<Interval>& jobs,std::size_t cap) {\n   \
    \ const auto feasible=exhaustive(jobs);\n    std::vector<Weight> best;\n    for\
    \ (const auto& [p,w]:feasible) best.push_back(w);\n    std::sort(best.begin(),best.end(),std::greater<>());\n\
    \    const Index index(jobs);\n    assert(index.size()==jobs.size());\n    assert(index.optimal_weight()==best.front());\n\
    \    auto a=index.enumerate();\n    auto b=index.enumerate(Index::WitnessMode::scores_only);\n\
    \    const auto n=std::min(cap,best.size());\n    std::set<Plan> seen;\n    std::vector<std::pair<Id,Plan>>\
    \ issued;\n    for (std::size_t rank=0;rank<n;++rank) {\n        const auto x=a.next(),y=b.next();\n\
    \        assert(x&&y&&x->handle&&!y->handle);\n        assert(x->weight==best[rank]&&y->weight==best[rank]);\n\
    \        auto p=a.indices(*x->handle);\n        assert(feasible.at(p)==x->weight);\n\
    \        assert(seen.insert(p).second);\n        issued.emplace_back(*x->handle,std::move(p));\n\
    \    }\n    if (n==best.size()) {\n        assert(!a.next()&&!a.next()&&!b.next()&&!b.next());\n\
    \    }\n    auto moved=std::move(a);\n    auto peer=index.enumerate();\n    for\
    \ (std::size_t i=0;i<n;++i) {\n        const auto& [h,p]=issued[i];\n        const\
    \ auto x=peer.next();\n        assert(x&&x->handle&&x->weight==best[i]);\n   \
    \     // Canonical ordering and IDs are stable across fresh streams.\n       \
    \ assert(h==*x->handle&&peer.indices(*x->handle)==p&&moved.indices(h)==p);\n \
    \   }\n    if (n<best.size()) {\n        const auto x=moved.next(),y=b.next();\n\
    \        assert(x&&y&&x->weight==best[n]&&y->weight==best[n]);\n    }\n    return\
    \ n;\n}\n\nstatic void api_controls() {\n    const Index empty(std::vector<Interval>{});\n\
    \    auto a=empty.enumerate();\n    try { (void)a.indices(0); assert(false); }\
    \ catch (const std::out_of_range&) {}\n    auto x=a.next();\n    assert(x&&x->weight==0&&x->handle&&a.indices(*x->handle).empty());\n\
    \    assert(!a.next()&&!a.next());\n    auto swap_in=empty.enumerate();\n    auto\
    \ old=swap_in.next();\n    assert(old&&old->handle);\n    auto destination=empty.enumerate(Index::WitnessMode::scores_only);\n\
    \    destination=std::move(swap_in);\n    assert(destination.indices(*old->handle).empty()&&!destination.next());\n\
    \    auto no=empty.enumerate(Index::WitnessMode::scores_only);\n    auto y=no.next();\n\
    \    assert(y&&y->weight==0&&!y->handle);\n    try { (void)no.indices(0); assert(false);\
    \ } catch (const std::logic_error&) {}\n    assert(!no.next()&&!no.next());\n\n\
    \    for (auto bad:std::vector<Interval>{{0,0,0},{0,0,100},{3,2,-100}}) {\n  \
    \      try { const Index bad_index(std::vector<Interval>{bad}); (void)bad_index;\
    \ assert(false); }\n        catch (const std::invalid_argument&) {}\n    }\n \
    \   const auto hi=std::numeric_limits<std::int64_t>::max();\n    const auto lo=std::numeric_limits<std::int64_t>::min();\n\
    \    const std::vector<Interval> wide{{lo,-5,hi},{-5,0,hi},{0,hi,hi}};\n    assert(check(wide,100)==8);\n\
    \    const Index wide_index(wide);\n    assert(wide_index.optimal_weight()==Weight(hi)*3);\n\
    \    const std::vector<Interval> negative{{lo,-5,lo},{-5,0,lo},{0,hi,lo}};\n \
    \   assert(check(negative,100)==8);\n    const std::vector<Interval> duplicate{{0,5,0},{0,5,0},{5,7,0},{5,7,0}};\n\
    \    assert(check(duplicate,100)==9);\n    std::vector<Interval> zero;\n    for\
    \ (int i=0;i<11;++i) zero.push_back({i,i+1,0});\n    assert(check(zero,5000)==2048);\n\
    }\n\nstatic void closed_form_stress() {\n    constexpr int n=35000;\n    std::vector<Interval>\
    \ a;\n    std::vector<Weight> wanted{0};\n    std::mt19937_64 rng(112215);\n \
    \   for (int i=0;i<n;++i) {\n        const auto w=static_cast<std::int64_t>(rng()%5001)-2500;\n\
    \        a.push_back({-3,1+static_cast<std::int64_t>(rng()%10000),w});\n     \
    \   wanted.push_back(w);\n    }\n    std::sort(wanted.begin(),wanted.end(),std::greater<>());\n\
    \    const Index x(a);\n    auto s=x.enumerate();\n    std::vector<bool> seen(n);\n\
    \    bool empty=false;\n    for (auto val:wanted) {\n        const auto x=s.next();\n\
    \        assert(x&&x->handle&&val==x->weight);\n        const auto p=s.indices(*x->handle);\n\
    \        assert(p.size()<=1);\n        if (p.empty()) { assert(!empty&&val==0);\
    \ empty=true; }\n        else { assert(!seen[p[0]]&&a[p[0]].weight==val); seen[p[0]]=true;\
    \ }\n    }\n    assert(!s.next()&&empty);\n}\n\nint main() {\n    api_controls();\n\
    \    std::size_t tests=0,ranked=0;\n    std::mt19937_64 rng(221215);\n    for\
    \ (int rep=0;rep<3600;++rep) {\n        const auto n=rng()%12;\n        const\
    \ std::int64_t bias=rep%4==0?std::numeric_limits<std::int64_t>::min():\n     \
    \       rep%4==1?std::numeric_limits<std::int64_t>::max()-60:0;\n        std::vector<Interval>\
    \ jobs(n);\n        for (std::size_t i=0;i<n;++i) {\n            const auto l=bias+static_cast<std::int64_t>(rng()%25);\n\
    \            const auto r=l+1+static_cast<std::int64_t>(rng()%20);\n         \
    \   const auto w=rep%8==0?0:rep%8==1?std::numeric_limits<std::int64_t>::max():\n\
    \                rep%8==2?std::numeric_limits<std::int64_t>::min():static_cast<std::int64_t>(rng()%23)-11;\n\
    \            jobs[i]={l,r,w};\n        }\n        ranked+=check(jobs,rep%4==0?0:rep%4==1?1:rep%4==2?40:10000);\n\
    \        ++tests;\n    }\n    closed_form_stress();\n    std::cout<<tests<<\"\
    \ independent inputs, \"<<ranked\n             <<\" ranked score+witness+resume\
    \ comparisons, and 35001 closed-form results passed\"<<std::endl;\n}\n"
  dependsOn:
  - fast/optimization/RankedIntervalScheduleIndex.hpp
  - daily/optimization/KBestIntervalSchedules.hpp
  isVerificationFile: false
  path: tests/fast_ranked_interval_schedule_index.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:09:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fast_ranked_interval_schedule_index.cpp
layout: document
redirect_from:
- /library/tests/fast_ranked_interval_schedule_index.cpp
- /library/tests/fast_ranked_interval_schedule_index.cpp.html
title: tests/fast_ranked_interval_schedule_index.cpp
---
