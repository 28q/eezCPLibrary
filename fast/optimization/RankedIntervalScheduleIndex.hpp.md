---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/optimization/KBestIntervalSchedules.hpp
    title: "\u91CD\u307F\u306E\u5927\u304D\u3044\u9806\u306B\u5217\u6319\u3059\u308B\
      \u533A\u9593\u30B9\u30B1\u30B8\u30E5\u30FC\u30EB"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/ranked_interval_schedule_index.cpp
    title: benchmarks/ranked_interval_schedule_index.cpp
  - icon: ':warning:'
    path: tests/fast_ranked_interval_schedule_index.cpp
    title: tests/fast_ranked_interval_schedule_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/optimization/RankedIntervalScheduleIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/RankedIntervalScheduleIndex.hpp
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
    \ mode=WitnessMode::keep) const && =delete;\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/RankedIntervalScheduleIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/optimization/RankedIntervalScheduleIndex.hpp.html\n\
    #include \"../../daily/optimization/KBestIntervalSchedules.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::fast {\n\nclass RankedIntervalScheduleIndex {\npublic:\n\
    \    using Interval = eez::daily::RankedScheduleInterval;\n    using Weight =\
    \ __int128_t;\n\n    enum class WitnessMode { keep, scores_only };\n    struct\
    \ Result {\n        Weight weight;\n        std::optional<std::size_t> handle;\n\
    \    };\n\nprivate:\n    struct Job {\n        std::int64_t start,end,weight;\n\
    \        std::size_t id;\n    };\n    struct State {\n        Weight best=0,gap=0;\n\
    \        int next=0,alternate=0,depth=0,first_take=0,root_minimum=0;\n       \
    \ bool take=false;\n    };\n    struct Jump { int ancestor=0,minimum=0; };\n\n\
    \    std::vector<std::size_t> ids_; // State i uses input job ids_[i-1].\n   \
    \ std::vector<State> state_;\n    std::vector<std::vector<Jump>> jump_;\n\n  \
    \  int root() const { return static_cast<int>(ids_.size()); }\n    int preferred(int\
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
    \ mode=WitnessMode::keep) const && =delete;\n};\n\n} // namespace eez::fast\n"
  dependsOn:
  - daily/optimization/KBestIntervalSchedules.hpp
  isVerificationFile: false
  path: fast/optimization/RankedIntervalScheduleIndex.hpp
  requiredBy:
  - benchmarks/ranked_interval_schedule_index.cpp
  - tests/fast_ranked_interval_schedule_index.cpp
  timestamp: '2026-12-22 14:09:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/optimization/RankedIntervalScheduleIndex.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u533A\u9593\u30B9\u30B1\u30B8\u30E5\u30FC\u30EA\u30F3\
  \u30B0\u306E\u9078\u629E\u96C6\u5408\u3092\u7DCF\u91CD\u307F\u9806\u306B\u5217\u6319"
---

## 問題

重みつきの非空半開区間が与えられる。互いに交わらない区間の選び方を、重みの総和の降順に求める。
端点だけを共有する区間は同時に選べる。重みは負でもよく、空の選択も候補に含める。
座標・重みが同じ区間でも、入力番号が違えば別の区間として扱う。

同じ区間列から列挙をやり直せる。列挙を途中で止めたり、得点だけを受け取って必要な選び方だけを復元したりできる。

## API

名前空間は `eez::fast`。

- `RankedIntervalScheduleIndex(intervals)`：重みつき区間を前処理する。`Interval` は
  `eez::daily::RankedScheduleInterval` と同じ `{start,end,weight}`。座標・重みは符号付き64ビット。
  `start >= end` は `invalid_argument`。区間数は `INT_MAX` 未満。
- `size()` は入力区間数、`optimal_weight()` は最大総重みを返す。
  最大総重みと列挙結果の重みは符号付き128ビット。
- `enumerate(mode = WitnessMode::keep)`：先頭から始まる独立した列挙器を返す。索引への再代入は不可。列挙器がある間は索引を破棄・移動しない。
- `next()`：次の `{weight,handle}` を返す。すべて出力した後は `nullopt`。
  入力が空なら、重み $0$ の空スケジュールを一度だけ返す。
- `indices(handle)`：その列挙器が発行したハンドルから、選んだ区間の入力番号を実施順に復元する。番号は $0$ 始まり。
  ハンドルは別の列挙器には渡さない。列挙器を移動するとそのハンドルは移動先に引き継がれ、代入前の移動先のハンドルは無効。移動元は破棄または再代入のみ可能。未発行の番号は `out_of_range`。
- `WitnessMode::scores_only`：復元履歴を保存しない。`next()` の `handle` は空になり、`indices()` は `logic_error`。

同じ入力の同点順は決定的だが、区間番号列の辞書順ではない。同点の選び方は重複除去しない。

~~~cpp
#include "fast/optimization/RankedIntervalScheduleIndex.hpp"
#include <cassert>
#include <vector>

int main() {
    using I = eez::fast::RankedIntervalScheduleIndex;
    const I::Interval jobs[] = {
        {0, 2, 5},
        {2, 4, 4},
        {1, 3, 7},
    };
    const I index(jobs);
    auto ranking = index.enumerate();
    const auto a = ranking.next();
    assert(a && a->weight == 9 && a->handle);
    assert((ranking.indices(*a->handle) == std::vector<std::size_t>{0, 1}));
    const auto b = ranking.next();
    assert(b && b->weight == 7);
    auto scores = index.enumerate(I::WitnessMode::scores_only);
    const auto first = scores.next();
    assert(first && first->weight == 9 && !first->handle);
}
~~~

## 計算量

区間数を $N$、列挙した件数を $K$ とする。前処理は時間・空間ともに $O(N\log N)$。
優先度付きキューで次の候補を求めるため、$K$ 件の列挙時間は $O(K(\log N+\log K))$、列挙器の領域は $O(K)$。
1件の復元は、最適な既定の遷移から外れた回数を $D$、選んだ区間数を $L$ として $O(D+L)$。
選ばない区間をすべて走査する必要はない。単独の最良解や少数件だけなら、
既存の [重み順の区間スケジュール](https://28q.github.io/eezCPLibrary/daily/optimization/KBestIntervalSchedules.hpp.html) のほうが軽い場合がある。

終了時刻順の動的計画法で、各状態からの最適な遷移と、もう一方を選んだときの損失を求める。
最適な遷移をたどる祖先区間の最小損失を二分累積で取り、その候補を出力したら残りの候補区間を分割する。
この列挙は [Eppstein の最短路列挙](https://www.ics.uci.edu/~eppstein/pubs/p-kpath.html) と同様に、最適経路から外れる遷移を管理する。

## 実測

`benchmarks/ranked_interval_schedule_index.cpp`。GCC 14、`-O3 -mno-avx -mno-avx2`、固定シード、前処理を含む交互実行5回の中央値。
汎用経路列挙は、最適値との差を非負辺重みに変換して `KShortestWalk` を使う。
復元ありの行では汎用版も全経路を取得するが、区間番号列は別途保存しない。

| 区間数・列挙数・条件 | 従来の一括列挙 | この索引 | 汎用経路列挙 |
| --- | ---: | ---: | ---: |
| 2,000・2,800・復元あり | 81.73 ms | 3.14 ms | 17.43 ms |
| 2,000・2,800・得点のみ | 80.74 ms（復元も行う） | 1.02 ms | 1.64 ms |
| 4,300・1,700・全区間が重なる、復元あり | 69.60 ms | 1.20 ms | 22.96 ms |
| 4,300・1,700・区間同士が交わらない、復元あり | 326.75 ms | 43.42 ms | 45.09 ms |
| 9,000・1・全区間が重なる | 1.29 ms | 1.36 ms | 3.63 ms |

特に復元する区間が少ない場合に、通過するだけの状態を省く効果が大きい。
出力する区間が多い場合や $K$ が小さい場合に同じ倍率は期待できない。

検索例：上位K通り、重み付き区間スケジューリング、遅延順位列挙、k-best weighted interval scheduling。
