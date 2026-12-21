---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/RationalCompare.hpp
    title: "\u6709\u7406\u6570\u306E\u53B3\u5BC6\u6BD4\u8F03"
  - icon: ':warning:'
    path: daily/optimization/KBestIntervalSchedules.hpp
    title: "\u91CD\u307F\u306E\u5927\u304D\u3044\u9806\u306B\u5217\u6319\u3059\u308B\
      \u533A\u9593\u30B9\u30B1\u30B8\u30E5\u30FC\u30EB"
  - icon: ':warning:'
    path: daily/optimization/WeightedCompletionSchedule.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u5B8C\u4E86\u6642\u523B\u306E\u7DCF\u548C\u3092\
      \u6700\u5C0F\u306B\u3059\u308B\u9806\u5E8F"
  - icon: ':warning:'
    path: daily/optimization/WeightedMatroidGreedy.hpp
    title: "\u72EC\u7ACB\u6027\u30AA\u30E9\u30AF\u30EB\u306B\u3088\u308B\u6700\u5927\
      \u91CD\u307F\u30DE\u30C8\u30ED\u30A4\u30C9\u8CAA\u6B32\u6CD5"
  - icon: ':warning:'
    path: daily/optimization/WeightedParallelUnitJobs.hpp
    title: "\u4E26\u5217\u6A5F\u68B0\u3067\u7DE0\u5207\u5185\u306B\u7D42\u3048\u308B\
      \u5358\u4F4D\u9577\u30B8\u30E7\u30D6\u306E\u6700\u5927\u7DCF\u91CD\u307F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/optimization/KBestIntervalSchedules.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/KBestIntervalSchedules.hpp.html\n\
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
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/optimization/WeightedCompletionSchedule.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedCompletionSchedule.hpp.html\n\
    #line 2 \"daily/math/RationalCompare.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/RationalCompare.hpp.html\n\
    #line 5 \"daily/math/RationalCompare.hpp\"\n\nnamespace eez::daily {\n\n// Compare\
    \ a/b and c/d without forming cross-products. Denominators must be nonzero.\n\
    constexpr int rational_compare(std::int64_t a, std::int64_t b,\n             \
    \                  std::int64_t c, std::int64_t d) {\n    using U = std::uint64_t;\n\
    \    if (!b || !d) throw std::invalid_argument(\"zero rational denominator\");\n\
    \    const auto magnitude = [](std::int64_t x) {\n        const auto y = static_cast<U>(x);\n\
    \        return x < 0 ? U{0} - y : y;\n    };\n    const bool na = a != 0 && ((a\
    \ < 0) != (b < 0));\n    const bool nc = c != 0 && ((c < 0) != (d < 0));\n   \
    \ if (na != nc) return na ? -1 : 1;\n    int sign = na ? -1 : 1;\n    U p = magnitude(a),\
    \ q = magnitude(b), r = magnitude(c), s = magnitude(d);\n    while (true) {\n\
    \        const U i = p / q, j = r / s;\n        if (i != j) return i < j ? -sign\
    \ : sign;\n        const U x = p % q, y = r % s;\n        if (!x || !y) return\
    \ x == y ? 0 : (!x ? -sign : sign);\n        p = q; q = x;\n        r = s; s =\
    \ y;\n        sign = -sign;\n    }\n}\n\n} // namespace eez::daily\n#line 8 \"\
    daily/optimization/WeightedCompletionSchedule.hpp\"\n#include <numeric>\n#line\
    \ 12 \"daily/optimization/WeightedCompletionSchedule.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct WeightedCompletionJob { std::int64_t duration,weight; };\nstruct\
    \ WeightedCompletionResult {\n    std::uint64_t cost;\n    std::vector<std::size_t>\
    \ order;\n    std::vector<std::uint64_t> completion;\n};\n\n// Smith's rule for\
    \ one machine with all jobs available at time 0.\ninline WeightedCompletionResult\
    \ weighted_completion_schedule(\n    std::span<const WeightedCompletionJob> jobs)\
    \ {\n    using U=std::uint64_t;\n    constexpr U max=std::numeric_limits<U>::max();\n\
    \    for(auto j:jobs)if(j.duration<0 || j.weight<0)\n        throw std::invalid_argument(\"\
    negative scheduling duration or weight\");\n    WeightedCompletionResult result{0,std::vector<std::size_t>(jobs.size()),std::vector<U>(jobs.size())};\n\
    \    std::iota(result.order.begin(),result.order.end(),std::size_t{0});\n    std::sort(result.order.begin(),result.order.end(),[&](auto\
    \ i,auto j){\n        const auto a=jobs[i],b=jobs[j];\n        if (!a.weight ||\
    \ !b.weight) return !a.weight&&!b.weight?i<j:bool(a.weight);\n        const auto\
    \ cmp=rational_compare(a.duration,a.weight,b.duration,b.weight);\n        return\
    \ cmp==0?i<j:cmp<0;\n    });\n    U now=0;\n    for (auto i:result.order) {\n\
    \        auto j=jobs[i];\n        if (U(j.duration)>max-now) throw std::overflow_error(\"\
    weighted schedule completion\");\n        now+=U(j.duration);\n        result.completion[i]=now;\n\
    \        if (now && U(j.weight)>(max-result.cost)/now)\n            throw std::overflow_error(\"\
    weighted completion objective\");\n        result.cost+=now*U(j.weight);\n   \
    \ }\n    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/optimization/WeightedMatroidGreedy.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedMatroidGreedy.hpp.html\n\
    #line 7 \"daily/optimization/WeightedMatroidGreedy.hpp\"\n#include <optional>\n\
    #line 10 \"daily/optimization/WeightedMatroidGreedy.hpp\"\n\nnamespace eez::daily\
    \ {\n\nenum class MatroidGreedyMode { positive_only, basis };\nstruct MatroidGreedyStep\
    \ {\n    std::size_t element;\n    std::size_t prefix_rank;\n    bool accepted;\n\
    };\nstruct MatroidGreedyResult {\n    std::vector<std::size_t> selected;\n   \
    \ std::vector<MatroidGreedyStep> trace;\n    bool attained_requested_rank;\n};\n\
    \n// try_add(i) must add i to its internal independent set iff the addition is\n\
    // feasible; on rejection its independent set must remain unchanged.\ntemplate<class\
    \ Oracle>\nMatroidGreedyResult weighted_matroid_greedy(\n    std::span<const std::int64_t>\
    \ weights,Oracle&& try_add,\n    MatroidGreedyMode mode=MatroidGreedyMode::positive_only,\n\
    \    std::optional<std::size_t> target_rank=std::nullopt,bool trace=false) {\n\
    \    std::vector<std::size_t> order(weights.size());\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){\n        return weights[i]==weights[j]?i<j:weights[i]>weights[j];\n\
    \    });\n    MatroidGreedyResult result{{},{},false};\n    for (auto i:order)\
    \ {\n        if (target_rank && result.selected.size()==*target_rank) break;\n\
    \        if (!target_rank && mode==MatroidGreedyMode::positive_only && weights[i]<=0)\
    \ break;\n        const bool accepted=try_add(i);\n        if (accepted) result.selected.push_back(i);\n\
    \        if (trace) result.trace.push_back({i,result.selected.size(),accepted});\n\
    \    }\n    result.attained_requested_rank=!target_rank || result.selected.size()==*target_rank;\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/optimization/WeightedParallelUnitJobs.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedParallelUnitJobs.hpp.html\n\
    #line 11 \"daily/optimization/WeightedParallelUnitJobs.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct WeightedParallelUnitJob { std::int64_t release,deadline,weight;\
    \ };\nstruct WeightedScheduledUnitJob { std::size_t id,machine;std::int64_t start;\
    \ };\nstruct WeightedParallelUnitSchedule {\n    std::uint64_t weight;\n    std::vector<WeightedScheduledUnitJob>\
    \ jobs;\n};\n\ninline WeightedParallelUnitSchedule weighted_parallel_unit_jobs(\n\
    \    std::span<const WeightedParallelUnitJob> jobs,std::size_t machines) {\n \
    \   using I=std::int64_t;\n    using U=std::uint64_t;\n    const auto n=jobs.size(),none=std::numeric_limits<std::size_t>::max();\n\
    \    if (n>std::size_t(std::numeric_limits<std::int32_t>::max()))\n        throw\
    \ std::length_error(\"too many weighted unit jobs\");\n    std::vector<I> time,weights;\n\
    \    for (auto j:jobs) {\n        if (j.release>j.deadline) throw std::invalid_argument(\"\
    reversed job interval\");\n        weights.push_back(j.weight);\n        if (j.release<j.deadline)\
    \ {time.push_back(j.release);time.push_back(j.deadline);}\n    }\n    if (!machines\
    \ || time.empty()) return {0,{}};\n    std::sort(time.begin(),time.end());\n \
    \   time.erase(std::unique(time.begin(),time.end()),time.end());\n    const auto\
    \ m=time.size()-1;\n    std::vector<std::pair<std::size_t,std::size_t>> range(n);\n\
    \    for (std::size_t i=0;i<n;++i) if (jobs[i].release<jobs[i].deadline)\n   \
    \     range[i]={std::size_t(std::lower_bound(time.begin(),time.end(),jobs[i].release)-time.begin()),\n\
    \                  std::size_t(std::lower_bound(time.begin(),time.end(),jobs[i].deadline)-time.begin())};\n\
    \    std::vector<std::size_t> capacity(m),where(n,none),index(n);\n    std::vector<std::vector<std::size_t>>\
    \ owned(m);\n    for (std::size_t i=0;i<m;++i) {\n        const auto length=U(time[i+1])-U(time[i]);\n\
    \        capacity[i]=length>n/machines?n:std::size_t(length)*machines;\n    }\n\
    \    const auto try_add=[&](std::size_t root) {\n        auto [l,r]=range[root];\n\
    \        if (l==r) return false;\n        std::vector<std::size_t> via(m,none),q{root};\n\
    \        std::size_t free=none;\n        for (std::size_t t=0;t<q.size() && free==none;++t)\
    \ {\n            const auto i=q[t];\n            auto [a,b]=range[i];\n      \
    \      for(auto s=a;s<b;++s) if(via[s]==none) {\n                via[s]=i;\n \
    \               if (owned[s].size()<capacity[s]) {free=s;break;}\n           \
    \     for (auto j:owned[s]) q.push_back(j);\n            }\n        }\n      \
    \  if (free==none) return false;\n        while (free!=none) {\n            const\
    \ auto i=via[free],old=where[i];\n            if (old!=none) {\n             \
    \   auto& bag=owned[old];\n                const auto j=bag.back();\n        \
    \        bag[index[i]]=j;index[j]=index[i];bag.pop_back();\n            }\n  \
    \          auto& target=owned[free];\n            where[i]=free;index[i]=target.size();\n\
    \            target.push_back(i);\n            free=old;\n        }\n        return\
    \ true;\n    };\n    const auto chosen=weighted_matroid_greedy(weights,try_add);\n\
    \    WeightedParallelUnitSchedule out{0,{}};\n    for (auto i:chosen.selected)\
    \ {\n        const U w=U(weights[i]);\n        if (w>std::numeric_limits<U>::max()-out.weight)\n\
    \            throw std::overflow_error(\"weighted unit schedule objective\");\n\
    \        out.weight+=w;\n    }\n    for (std::size_t i=0;i<m;++i)\n        for\
    \ (std::size_t j=0;j<owned[i].size();++j)\n            out.jobs.push_back({owned[i][j],j%machines,time[i]+I(j/machines)});\n\
    \    return out;\n}\n\n} // namespace eez::daily\n#line 6 \"tests/daily_ranked_schedules_and_matroids.cpp\"\
    \n#include <bit>\n#include <cassert>\n#line 12 \"tests/daily_ranked_schedules_and_matroids.cpp\"\
    \n#include <random>\n#include <set>\n#include <tuple>\n#line 17 \"tests/daily_ranked_schedules_and_matroids.cpp\"\
    \n\nusing namespace eez::daily;\nusing I=std::int64_t;\nusing U=std::uint64_t;\n\
    \nint main(){\n    std::mt19937 rng(7117014);\n    for(int z=0;z<800;++z){\n \
    \       const int n=1+int(rng()%7),m=int(rng()%10);\n        std::vector<std::pair<int,int>>\
    \ edges;\n        std::vector<I> w;\n        for(int j=0;j<m;++j){edges.emplace_back(rng()%n,rng()%n);w.push_back(I(rng()%19)-9);}\n\
    \        const auto setup=[&](){\n            std::vector<int> which(n);\n   \
    \         std::iota(which.begin(),which.end(),0);\n            return [&,which](std::size_t\
    \ i) mutable {\n                auto [a,b]=edges[i];\n                if(which[a]==which[b])return\
    \ false;\n                const auto x=which[a],y=which[b];\n                for(auto&\
    \ p:which)if(p==x)p=y;\n                return true;\n            };\n       \
    \ };\n        std::vector<std::optional<I>> best(m+1);\n        int rank=0;\n\
    \        std::vector<unsigned> forests;\n        for(unsigned s=0;s<(1U<<m);++s){\n\
    \            // Acyclic iff each nonempty component of the selected multigraph\
    \ is a tree.\n            std::vector<std::vector<int>> graph(n);\n          \
    \  I value=0;\n            for(int i=0;i<m;++i)if(s&(1U<<i)){\n              \
    \  const auto [a,b]=edges[i];\n                graph[a].push_back(b);graph[b].push_back(a);value+=w[i];\n\
    \            }\n            std::vector<bool> seen(n);\n            bool ok=true;\n\
    \            for(int r=0;r<n;++r)if(!seen[r]){\n                std::vector<int>\
    \ q{r};seen[r]=true;\n                std::size_t deg=0;\n                for(std::size_t\
    \ j=0;j<q.size();++j){\n                    deg+=graph[q[j]].size();\n       \
    \             for(int u:graph[q[j]])if(!seen[u]){seen[u]=true;q.push_back(u);}\n\
    \                }\n                if(deg!=2*(q.size()-1)){ok=false;break;}\n\
    \            }\n            if(!ok)continue;\n            const int k=std::popcount(s);\n\
    \            rank=std::max(rank,k);forests.push_back(s);\n            if(!best[k]||value>*best[k])best[k]=value;\n\
    \        }\n        auto got=weighted_matroid_greedy(w,setup(),MatroidGreedyMode::basis,std::nullopt,true);\n\
    \        I value=0;\n        assert(got.selected.size()==std::size_t(rank));\n\
    \        for(auto i:got.selected)value+=w[i];\n        assert(value==best[rank]&&got.trace.size()==std::size_t(m));\n\
    \        unsigned prefix=0;\n        for(auto step:got.trace){\n            prefix|=1U<<step.element;\n\
    \            int want=0;\n            for(auto f:forests)if((f&prefix)==f)want=std::max(want,std::popcount(f));\n\
    \            assert(step.prefix_rank==std::size_t(want));\n        }\n       \
    \ const std::size_t k=rng()%(m+2);\n        auto t=weighted_matroid_greedy(w,setup(),MatroidGreedyMode::positive_only,k);\n\
    \        assert(t.attained_requested_rank==(k<=std::size_t(rank)));\n        if(t.attained_requested_rank){\n\
    \            value=0;for(auto i:t.selected)value+=w[i];\n            assert(value==best[k]);\n\
    \        }\n        auto optional=weighted_matroid_greedy(w,setup());\n      \
    \  value=0;for(auto i:optional.selected)value+=w[i];\n        assert(value==**std::max_element(best.begin(),best.end()));\n\
    \    }\n    for(int z=0;z<1500;++z){\n        const auto n=rng()%9,m=rng()%4;\n\
    \        std::vector<WeightedParallelUnitJob> a;\n        for(std::size_t i=0;i<n;++i){\n\
    \            auto x=I(rng()%8)-4,y=I(rng()%8)-4;\n            a.push_back({std::min(x,y),std::max(x,y),I(rng()%21)-7});\n\
    \        }\n        U best=0;\n        std::vector<U> load(8);\n        const\
    \ auto rec=[&](auto&& self,std::size_t i,U value)->void{\n            if(i==n){best=std::max(best,value);return;}\n\
    \            self(self,i+1,value);\n            if(a[i].weight<=0)return;\n  \
    \          for(I t=a[i].release;t<a[i].deadline;++t)if(load[t+4]<m){\n       \
    \         ++load[t+4];self(self,i+1,value+U(a[i].weight));--load[t+4];\n     \
    \       }\n        };\n        rec(rec,0,0);\n        const auto got=weighted_parallel_unit_jobs(a,m);\n\
    \        assert(got.weight==best);\n        U weight=0;\n        std::set<std::pair<I,std::size_t>>\
    \ slots;\n        std::set<std::size_t> used;\n        for(auto q:got.jobs){\n\
    \            assert(q.id<n&&q.machine<m&&used.insert(q.id).second&&slots.emplace(q.start,q.machine).second);\n\
    \            assert(a[q.id].release<=q.start&&q.start<a[q.id].deadline);\n   \
    \         assert(a[q.id].weight>0);\n            weight+=U(a[q.id].weight);\n\
    \        }\n        assert(weight==best);\n    }\n    for(int z=0;z<1250;++z){\n\
    \        const unsigned n=rng()%12,k=rng()%40;\n        std::vector<RankedScheduleInterval>\
    \ a;\n        for(unsigned j=0;j<n;++j){const I l=I(rng()%15)-7;a.push_back({l,l+1+I(rng()%5),I(rng()%23)-11});}\n\
    \        std::vector<I> want;\n        for(unsigned s=0;s<(1U<<n);++s){\n    \
    \        bool ok=true;I v=0;\n            for(unsigned i=0;i<n;++i)if(s&(1U<<i)){\n\
    \                v+=a[i].weight;\n                for(unsigned j=0;j<i;++j)if((s&(1U<<j))&&a[i].start<a[j].end&&a[j].start<a[i].end)ok=false;\n\
    \            }\n            if(ok)want.push_back(v);\n        }\n        std::sort(want.rbegin(),want.rend());\n\
    \        const auto got=k_best_interval_schedules(a,k);\n        assert(got.size()==std::min(std::size_t(k),want.size()));\n\
    \        std::set<unsigned> seen;\n        for(std::size_t i=0;i<got.size();++i){\n\
    \            assert(got[i].weight==want[i]);\n            unsigned mask=0;I weight=0;\n\
    \            std::optional<I> end;\n            for(auto j:got[i].indices){\n\
    \                assert(j<n&&!(mask&(1U<<j))&&(!end||a[j].start>=*end));\n   \
    \             mask|=1U<<j;end=a[j].end;weight+=a[j].weight;\n            }\n \
    \           assert(weight==want[i]&&seen.insert(mask).second);\n        }\n  \
    \  }\n    for(int z=0;z<600;++z){\n        const auto n=rng()%8;\n        std::vector<WeightedCompletionJob>\
    \ a;\n        for(std::size_t i=0;i<n;++i)a.push_back({I(rng()%20),I(rng()%20)});\n\
    \        std::vector<std::size_t> p(n);\n        std::iota(p.begin(),p.end(),0);\n\
    \        const auto cost=[&](const auto& order){\n            U now=0,weight=0;\n\
    \            for(auto i:order){now+=a[i].duration;weight+=now*a[i].weight;}\n\
    \            return weight;\n        };\n        U best=std::numeric_limits<U>::max();\n\
    \        do {best=std::min(best,cost(p));}while(std::next_permutation(p.begin(),p.end()));\n\
    \        const auto got=weighted_completion_schedule(a);\n        assert(got.cost==best&&cost(got.order)==best);\n\
    \        auto ids=got.order;\n        std::sort(ids.begin(),ids.end());\n    \
    \    for(std::size_t i=0;i<n;++i)assert(ids[i]==i);\n        U now=0;\n      \
    \  for(auto i:got.order){now+=a[i].duration;assert(got.completion[i]==now);}\n\
    \    }\n    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    const WeightedParallelUnitJob ext[]{{lo,hi,hi},{lo,lo+1,1},{hi-1,hi,-1}};\n\
    \    const auto huge=weighted_parallel_unit_jobs(ext,1);\n    assert(huge.jobs.size()==2&&huge.weight==U(hi)+1);\n\
    \    const WeightedCompletionJob tail[]{{hi,0},{hi,0},{1,1}};\n    const auto\
    \ time=weighted_completion_schedule(tail);\n    assert(time.cost==1&&time.completion[1]==std::numeric_limits<U>::max());\n\
    }\n"
  code: "#include \"../daily/optimization/KBestIntervalSchedules.hpp\"\n#include \"\
    ../daily/optimization/WeightedCompletionSchedule.hpp\"\n#include \"../daily/optimization/WeightedMatroidGreedy.hpp\"\
    \n#include \"../daily/optimization/WeightedParallelUnitJobs.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n#include\
    \ <numeric>\n#include <optional>\n#include <random>\n#include <set>\n#include\
    \ <tuple>\n#include <utility>\n#include <vector>\n\nusing namespace eez::daily;\n\
    using I=std::int64_t;\nusing U=std::uint64_t;\n\nint main(){\n    std::mt19937\
    \ rng(7117014);\n    for(int z=0;z<800;++z){\n        const int n=1+int(rng()%7),m=int(rng()%10);\n\
    \        std::vector<std::pair<int,int>> edges;\n        std::vector<I> w;\n \
    \       for(int j=0;j<m;++j){edges.emplace_back(rng()%n,rng()%n);w.push_back(I(rng()%19)-9);}\n\
    \        const auto setup=[&](){\n            std::vector<int> which(n);\n   \
    \         std::iota(which.begin(),which.end(),0);\n            return [&,which](std::size_t\
    \ i) mutable {\n                auto [a,b]=edges[i];\n                if(which[a]==which[b])return\
    \ false;\n                const auto x=which[a],y=which[b];\n                for(auto&\
    \ p:which)if(p==x)p=y;\n                return true;\n            };\n       \
    \ };\n        std::vector<std::optional<I>> best(m+1);\n        int rank=0;\n\
    \        std::vector<unsigned> forests;\n        for(unsigned s=0;s<(1U<<m);++s){\n\
    \            // Acyclic iff each nonempty component of the selected multigraph\
    \ is a tree.\n            std::vector<std::vector<int>> graph(n);\n          \
    \  I value=0;\n            for(int i=0;i<m;++i)if(s&(1U<<i)){\n              \
    \  const auto [a,b]=edges[i];\n                graph[a].push_back(b);graph[b].push_back(a);value+=w[i];\n\
    \            }\n            std::vector<bool> seen(n);\n            bool ok=true;\n\
    \            for(int r=0;r<n;++r)if(!seen[r]){\n                std::vector<int>\
    \ q{r};seen[r]=true;\n                std::size_t deg=0;\n                for(std::size_t\
    \ j=0;j<q.size();++j){\n                    deg+=graph[q[j]].size();\n       \
    \             for(int u:graph[q[j]])if(!seen[u]){seen[u]=true;q.push_back(u);}\n\
    \                }\n                if(deg!=2*(q.size()-1)){ok=false;break;}\n\
    \            }\n            if(!ok)continue;\n            const int k=std::popcount(s);\n\
    \            rank=std::max(rank,k);forests.push_back(s);\n            if(!best[k]||value>*best[k])best[k]=value;\n\
    \        }\n        auto got=weighted_matroid_greedy(w,setup(),MatroidGreedyMode::basis,std::nullopt,true);\n\
    \        I value=0;\n        assert(got.selected.size()==std::size_t(rank));\n\
    \        for(auto i:got.selected)value+=w[i];\n        assert(value==best[rank]&&got.trace.size()==std::size_t(m));\n\
    \        unsigned prefix=0;\n        for(auto step:got.trace){\n            prefix|=1U<<step.element;\n\
    \            int want=0;\n            for(auto f:forests)if((f&prefix)==f)want=std::max(want,std::popcount(f));\n\
    \            assert(step.prefix_rank==std::size_t(want));\n        }\n       \
    \ const std::size_t k=rng()%(m+2);\n        auto t=weighted_matroid_greedy(w,setup(),MatroidGreedyMode::positive_only,k);\n\
    \        assert(t.attained_requested_rank==(k<=std::size_t(rank)));\n        if(t.attained_requested_rank){\n\
    \            value=0;for(auto i:t.selected)value+=w[i];\n            assert(value==best[k]);\n\
    \        }\n        auto optional=weighted_matroid_greedy(w,setup());\n      \
    \  value=0;for(auto i:optional.selected)value+=w[i];\n        assert(value==**std::max_element(best.begin(),best.end()));\n\
    \    }\n    for(int z=0;z<1500;++z){\n        const auto n=rng()%9,m=rng()%4;\n\
    \        std::vector<WeightedParallelUnitJob> a;\n        for(std::size_t i=0;i<n;++i){\n\
    \            auto x=I(rng()%8)-4,y=I(rng()%8)-4;\n            a.push_back({std::min(x,y),std::max(x,y),I(rng()%21)-7});\n\
    \        }\n        U best=0;\n        std::vector<U> load(8);\n        const\
    \ auto rec=[&](auto&& self,std::size_t i,U value)->void{\n            if(i==n){best=std::max(best,value);return;}\n\
    \            self(self,i+1,value);\n            if(a[i].weight<=0)return;\n  \
    \          for(I t=a[i].release;t<a[i].deadline;++t)if(load[t+4]<m){\n       \
    \         ++load[t+4];self(self,i+1,value+U(a[i].weight));--load[t+4];\n     \
    \       }\n        };\n        rec(rec,0,0);\n        const auto got=weighted_parallel_unit_jobs(a,m);\n\
    \        assert(got.weight==best);\n        U weight=0;\n        std::set<std::pair<I,std::size_t>>\
    \ slots;\n        std::set<std::size_t> used;\n        for(auto q:got.jobs){\n\
    \            assert(q.id<n&&q.machine<m&&used.insert(q.id).second&&slots.emplace(q.start,q.machine).second);\n\
    \            assert(a[q.id].release<=q.start&&q.start<a[q.id].deadline);\n   \
    \         assert(a[q.id].weight>0);\n            weight+=U(a[q.id].weight);\n\
    \        }\n        assert(weight==best);\n    }\n    for(int z=0;z<1250;++z){\n\
    \        const unsigned n=rng()%12,k=rng()%40;\n        std::vector<RankedScheduleInterval>\
    \ a;\n        for(unsigned j=0;j<n;++j){const I l=I(rng()%15)-7;a.push_back({l,l+1+I(rng()%5),I(rng()%23)-11});}\n\
    \        std::vector<I> want;\n        for(unsigned s=0;s<(1U<<n);++s){\n    \
    \        bool ok=true;I v=0;\n            for(unsigned i=0;i<n;++i)if(s&(1U<<i)){\n\
    \                v+=a[i].weight;\n                for(unsigned j=0;j<i;++j)if((s&(1U<<j))&&a[i].start<a[j].end&&a[j].start<a[i].end)ok=false;\n\
    \            }\n            if(ok)want.push_back(v);\n        }\n        std::sort(want.rbegin(),want.rend());\n\
    \        const auto got=k_best_interval_schedules(a,k);\n        assert(got.size()==std::min(std::size_t(k),want.size()));\n\
    \        std::set<unsigned> seen;\n        for(std::size_t i=0;i<got.size();++i){\n\
    \            assert(got[i].weight==want[i]);\n            unsigned mask=0;I weight=0;\n\
    \            std::optional<I> end;\n            for(auto j:got[i].indices){\n\
    \                assert(j<n&&!(mask&(1U<<j))&&(!end||a[j].start>=*end));\n   \
    \             mask|=1U<<j;end=a[j].end;weight+=a[j].weight;\n            }\n \
    \           assert(weight==want[i]&&seen.insert(mask).second);\n        }\n  \
    \  }\n    for(int z=0;z<600;++z){\n        const auto n=rng()%8;\n        std::vector<WeightedCompletionJob>\
    \ a;\n        for(std::size_t i=0;i<n;++i)a.push_back({I(rng()%20),I(rng()%20)});\n\
    \        std::vector<std::size_t> p(n);\n        std::iota(p.begin(),p.end(),0);\n\
    \        const auto cost=[&](const auto& order){\n            U now=0,weight=0;\n\
    \            for(auto i:order){now+=a[i].duration;weight+=now*a[i].weight;}\n\
    \            return weight;\n        };\n        U best=std::numeric_limits<U>::max();\n\
    \        do {best=std::min(best,cost(p));}while(std::next_permutation(p.begin(),p.end()));\n\
    \        const auto got=weighted_completion_schedule(a);\n        assert(got.cost==best&&cost(got.order)==best);\n\
    \        auto ids=got.order;\n        std::sort(ids.begin(),ids.end());\n    \
    \    for(std::size_t i=0;i<n;++i)assert(ids[i]==i);\n        U now=0;\n      \
    \  for(auto i:got.order){now+=a[i].duration;assert(got.completion[i]==now);}\n\
    \    }\n    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    const WeightedParallelUnitJob ext[]{{lo,hi,hi},{lo,lo+1,1},{hi-1,hi,-1}};\n\
    \    const auto huge=weighted_parallel_unit_jobs(ext,1);\n    assert(huge.jobs.size()==2&&huge.weight==U(hi)+1);\n\
    \    const WeightedCompletionJob tail[]{{hi,0},{hi,0},{1,1}};\n    const auto\
    \ time=weighted_completion_schedule(tail);\n    assert(time.cost==1&&time.completion[1]==std::numeric_limits<U>::max());\n\
    }\n"
  dependsOn:
  - daily/optimization/KBestIntervalSchedules.hpp
  - daily/optimization/WeightedCompletionSchedule.hpp
  - daily/math/RationalCompare.hpp
  - daily/optimization/WeightedMatroidGreedy.hpp
  - daily/optimization/WeightedParallelUnitJobs.hpp
  isVerificationFile: false
  path: tests/daily_ranked_schedules_and_matroids.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_ranked_schedules_and_matroids.cpp
layout: document
redirect_from:
- /library/tests/daily_ranked_schedules_and_matroids.cpp
- /library/tests/daily_ranked_schedules_and_matroids.cpp.html
title: tests/daily_ranked_schedules_and_matroids.cpp
---
