---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/optimization/ConvexResourceAllocation.hpp
    title: "\u51F8\u8CBB\u7528\u306E\u6574\u6570\u8CC7\u6E90\u914D\u5206"
  - icon: ':warning:'
    path: daily/optimization/PrecedenceMaxCostSchedule.hpp
    title: "\u5148\u884C\u5236\u7D04\u3064\u304D\u30B9\u30B1\u30B8\u30E5\u30FC\u30EB\
      \u306E\u6700\u5927\u8CBB\u7528\u6700\u5C0F\u5316"
  - icon: ':heavy_check_mark:'
    path: daily/optimization/RectangularAssignment.hpp
    title: "\u9577\u65B9\u5F62\u306E\u6700\u5C0F\u8CBB\u7528\u5272\u5F53"
  - icon: ':warning:'
    path: daily/optimization/WeightedTardiness.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u9045\u308C\u6642\u9593\u306E\u6700\u5C0F\u5316"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/optimization/ConvexResourceAllocation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/ConvexResourceAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct ResourceBounds\
    \ { std::uint64_t lower, upper; };\nstruct ConvexResourceAllocationResult {\n\
    \    std::vector<std::uint64_t> amount;\n    std::optional<std::int64_t> last_marginal;\n\
    };\n\n// marginal(i,j) is the gain in cost from increasing amount i from j to\
    \ j+1,\n// and must be nondecreasing in j. Exact total amount is required.\ntemplate<class\
    \ Marginal>\nstd::optional<ConvexResourceAllocationResult> convex_resource_allocation(\n\
    \    std::span<const ResourceBounds> bounds, std::uint64_t total, Marginal marginal)\
    \ {\n    using U = std::uint64_t;\n    using I = std::int64_t;\n    ConvexResourceAllocationResult\
    \ result;\n    for (auto b : bounds)\n        if (b.upper < b.lower) throw std::invalid_argument(\"\
    resource bounds\");\n    U need = total;\n    for (auto b : bounds) {\n      \
    \  if (b.lower > need) return std::nullopt;\n        need -= b.lower;\n      \
    \  result.amount.push_back(b.lower);\n    }\n    if (!need) return result;\n \
    \   U capacity = 0;\n    for (auto b : bounds) capacity += std::min(need - capacity,\
    \ b.upper - b.lower);\n    if (capacity < need) return std::nullopt;\n    const\
    \ auto prefix = [&](std::size_t i, I threshold, bool strict) {\n        auto [a,b]\
    \ = bounds[i];\n        while (a < b) {\n            const auto m = std::midpoint(a,b);\n\
    \            const I x = marginal(i,m);\n            if (x < threshold || (!strict\
    \ && x == threshold)) a = m + 1;\n            else b = m;\n        }\n       \
    \ return a - bounds[i].lower;\n    };\n    I lo = std::numeric_limits<I>::min(),\
    \ hi = std::numeric_limits<I>::max();\n    while (lo < hi) {\n        const I\
    \ mid = std::midpoint(lo,hi);\n        U count = 0;\n        for (std::size_t\
    \ i=0;i<bounds.size() && count<need;++i)\n            count += std::min(need-count,prefix(i,mid,false));\n\
    \        if (count >= need) hi = mid;\n        else lo = mid + 1;\n    }\n   \
    \ result.last_marginal = lo;\n    for (std::size_t i=0;i<bounds.size();++i) {\n\
    \        const auto amount = prefix(i,lo,true);\n        result.amount[i] += amount;\n\
    \        need -= amount; // The minimal threshold guarantees sum(strictly cheaper)\
    \ < original need.\n    }\n    for (std::size_t i=0;i<bounds.size() && need;++i)\
    \ {\n        const auto extra = std::min(need, prefix(i,lo,false) - (result.amount[i]-bounds[i].lower));\n\
    \        result.amount[i] += extra;\n        need -= extra;\n    }\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/optimization/PrecedenceMaxCostSchedule.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/PrecedenceMaxCostSchedule.hpp.html\n\
    #line 12 \"daily/optimization/PrecedenceMaxCostSchedule.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct PrecedenceScheduleResult {\n    std::optional<std::int64_t> maximum_cost;\
    \ // empty iff there are no jobs\n    std::vector<std::size_t> order;\n    std::vector<std::uint64_t>\
    \ completion;\n};\n\n// A precedence edge (a,b) requires a to precede b. penalty(i,t)\
    \ is nondecreasing in t.\ntemplate<class Penalty>\nstd::optional<PrecedenceScheduleResult>\
    \ precedence_max_cost_schedule(\n    std::span<const std::uint64_t> duration,\n\
    \    std::span<const std::pair<std::size_t,std::size_t>> precedence, Penalty penalty)\
    \ {\n    const auto n = duration.size();\n    using U = std::uint64_t;\n    U\
    \ now = 0;\n    for (auto v : duration) {\n        if (v > std::numeric_limits<U>::max()\
    \ - now)\n            throw std::overflow_error(\"precedence schedule duration\"\
    );\n        now += v;\n    }\n    std::vector<std::vector<std::size_t>> predecessors(n);\n\
    \    std::vector<std::size_t> outdegree(n);\n    for (auto [a,b] : precedence)\
    \ {\n        if (a >= n || b >= n) throw std::out_of_range(\"precedence schedule\
    \ vertex\");\n        predecessors[b].push_back(a);\n        ++outdegree[a];\n\
    \    }\n    std::vector<std::size_t> sinks;\n    for (std::size_t i=0;i<n;++i)\
    \ if (!outdegree[i]) sinks.push_back(i);\n    PrecedenceScheduleResult result;\n\
    \    result.order.resize(n);\n    result.completion.resize(n);\n    for (std::size_t\
    \ t=n;t--;) {\n        if (sinks.empty()) return std::nullopt;\n        std::size_t\
    \ id=0;\n        std::int64_t best=penalty(sinks.front(),now);\n        for (std::size_t\
    \ j=1;j<sinks.size();++j) {\n            const std::int64_t x=penalty(sinks[j],now);\n\
    \            if (x<best || (x==best && sinks[j]<sinks[id])) {best=x; id=j;}\n\
    \        }\n        const auto i=sinks[id];\n        sinks[id]=sinks.back();\n\
    \        sinks.pop_back();\n        result.order[t]=i;\n        result.completion[i]=now;\n\
    \        if (!result.maximum_cost || *result.maximum_cost<best) result.maximum_cost=best;\n\
    \        now-=duration[i];\n        for (auto p : predecessors[i]) if (!--outdegree[p])\
    \ sinks.push_back(p);\n    }\n    return result;\n}\n\n} // namespace eez::daily\n\
    #line 2 \"daily/optimization/RectangularAssignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/RectangularAssignment.hpp.html\n\
    #line 9 \"daily/optimization/RectangularAssignment.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct RectangularAssignmentResult {\n    std::int64_t cost = 0;\n    std::vector<std::size_t>\
    \ column;\n    std::vector<std::int64_t> row_dual, column_dual;\n};\n\n// Complete\
    \ N\xD7M cost matrix (N<=M): choose distinct columns, one per row.\ninline RectangularAssignmentResult\
    \ rectangular_assignment(\n    const std::vector<std::vector<std::int64_t>>& cost)\
    \ {\n    using I = std::int64_t;\n    const auto n=cost.size();\n    if (!n) return\
    \ {};\n    const auto m=cost.front().size();\n    if (n>m) throw std::invalid_argument(\"\
    assignment has more rows than columns\");\n    constexpr auto inf = std::numeric_limits<I>::max();\n\
    \    const auto lim = n <= static_cast<std::uint64_t>(inf/8)-1 ? inf/8/(I(n)+1)\
    \ : 0;\n    std::vector<I> u(n+1),v(m+1);\n    for (std::size_t i=0;i<n;++i) {\n\
    \        if (cost[i].size()!=m) throw std::invalid_argument(\"ragged cost matrix\"\
    );\n        for (auto x:cost[i]) if (x < -lim || x > lim)\n            throw std::overflow_error(\"\
    assignment cost bound\");\n        u[i+1]=*std::min_element(cost[i].begin(),cost[i].end());\n\
    \    }\n    std::vector<std::size_t> owner(m+1),from(m+1);\n    for (std::size_t\
    \ i=1;i<=n;++i) {\n        owner[0]=i;\n        std::size_t j=0;\n        std::vector<I>\
    \ slack(m+1,inf);\n        std::vector<bool> seen(m+1);\n        do {\n      \
    \      seen[j]=true;\n            const auto row=owner[j];\n            auto delta=inf;\n\
    \            std::size_t k=0;\n            for (std::size_t b=1;b<=m;++b) if (!seen[b])\
    \ {\n                const I d=cost[row-1][b-1]-u[row]-v[b];\n               \
    \ if (d<slack[b]) {slack[b]=d;from[b]=j;}\n                if (slack[b]<delta)\
    \ {delta=slack[b];k=b;}\n            }\n            for (std::size_t b=0;b<=m;++b)\
    \ {\n                if (seen[b]) {\n                    u[owner[b]]+=delta;\n\
    \                    if (b) v[b]-=delta;\n                } else slack[b]-=delta;\n\
    \            }\n            j=k;\n        } while (owner[j]);\n        while (j)\
    \ {\n            const auto k=from[j];\n            owner[j]=owner[k];\n     \
    \       j=k;\n        }\n    }\n    RectangularAssignmentResult result;\n    result.column.resize(n);\n\
    \    for (std::size_t j=1;j<=m;++j) if (owner[j]) {\n        const auto i=owner[j]-1;\n\
    \        result.column[i]=j-1;\n        result.cost+=cost[i][j-1];\n    }\n  \
    \  result.row_dual.assign(u.begin()+1,u.end());\n    result.column_dual.assign(v.begin()+1,v.end());\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/optimization/WeightedTardiness.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedTardiness.hpp.html\n\
    #line 4 \"daily/optimization/WeightedTardiness.hpp\"\n#include <bit>\n#line 12\
    \ \"daily/optimization/WeightedTardiness.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ TardinessJob { std::uint64_t duration, due, weight; };\nstruct WeightedTardinessResult\
    \ {\n    std::uint64_t cost;\n    std::vector<std::size_t> order;\n};\n\ninline\
    \ WeightedTardinessResult weighted_tardiness(std::span<const TardinessJob> jobs)\
    \ {\n    using U = std::uint64_t;\n    constexpr auto max = std::numeric_limits<U>::max();\n\
    \    if (jobs.size() > 20) throw std::length_error(\"weighted tardiness job count\"\
    );\n    U total = 0;\n    for (auto j : jobs) {\n        if (j.duration > max-total)\
    \ throw std::overflow_error(\"weighted tardiness duration\");\n        total +=\
    \ j.duration;\n    }\n    const auto count = std::size_t{1} << jobs.size();\n\
    \    std::vector<U> time(count);\n    std::vector<std::optional<U>> dp(count);\n\
    \    std::vector<std::uint8_t> last(count);\n    dp[0] = 0;\n    for (std::size_t\
    \ s=1;s<count;++s) {\n        const auto bit = s & (std::size_t{0}-s);\n     \
    \   time[s] = time[s^bit] + jobs[std::countr_zero(bit)].duration;\n        for\
    \ (auto t=s;t;t&=t-1) {\n            const auto i = std::countr_zero(t);\n   \
    \         const auto prev = s ^ (std::size_t{1} << i);\n            if (!dp[prev])\
    \ continue;\n            const auto j = jobs[i];\n            const auto late\
    \ = time[s] > j.due ? time[s]-j.due : 0;\n            if (j.weight && late > (max-*dp[prev])/j.weight)\
    \ continue;\n            const auto cost = *dp[prev] + late*j.weight;\n      \
    \      if (!dp[s] || cost < *dp[s]) {\n                dp[s] = cost;\n       \
    \         last[s] = static_cast<std::uint8_t>(i);\n            }\n        }\n\
    \    }\n    if (!dp.back()) throw std::overflow_error(\"weighted tardiness cost\"\
    );\n    WeightedTardinessResult result{*dp.back(),{}};\n    for (auto s=count-1;s;)\
    \ {\n        const auto i = last[s];\n        result.order.push_back(i);\n   \
    \     s ^= std::size_t{1} << i;\n    }\n    std::reverse(result.order.begin(),result.order.end());\n\
    \    return result;\n}\n} // namespace eez::daily\n#line 6 \"tests/daily_assignment_and_schedules.cpp\"\
    \n#include <cassert>\n#line 11 \"tests/daily_assignment_and_schedules.cpp\"\n\
    #include <random>\n#line 15 \"tests/daily_assignment_and_schedules.cpp\"\n\nusing\
    \ namespace eez::daily;\nusing U=std::uint64_t;\nusing I=std::int64_t;\n\nint\
    \ main() {\n    std::mt19937 rng(269170);\n    for (int z=0;z<750;++z) {\n   \
    \     unsigned m=rng()%8, n=rng()%(m+1);\n        std::vector<std::vector<I>>\
    \ a(n,std::vector<I>(m));\n        for (auto& r:a) for (auto& x:r) x=I(rng()%123)-61;\n\
    \        auto got=rectangular_assignment(a);\n        assert(got.column.size()==n);\n\
    \        I best=std::numeric_limits<I>::max();\n        std::vector<unsigned>\
    \ perm(m);\n        std::iota(perm.begin(),perm.end(),0);\n        do {\n    \
    \        I sum=0;\n            for (unsigned i=0;i<n;++i) sum+=a[i][perm[i]];\n\
    \            best=std::min(best,sum);\n        } while(std::next_permutation(perm.begin(),perm.end()));\n\
    \        assert(got.cost==best);\n        if (!n) continue;\n        assert(got.row_dual.size()==n\
    \ && got.column_dual.size()==m);\n        std::vector<bool> used(m);\n       \
    \ I sum=0;\n        for (unsigned i=0;i<n;++i) {\n            const auto j=got.column[i];\n\
    \            assert(j<m && !used[j]);\n            used[j]=true;\n           \
    \ sum+=a[i][j];\n            assert(got.row_dual[i]+got.column_dual[j]==a[i][j]);\n\
    \            for (unsigned k=0;k<m;++k) assert(got.row_dual[i]+got.column_dual[k]<=a[i][k]);\n\
    \        }\n        for (unsigned j=0;j<m;++j) {\n            assert(got.column_dual[j]<=0);\n\
    \            if (!used[j]) assert(got.column_dual[j]==0);\n        }\n       \
    \ assert(sum==best);\n    }\n    for (int z=0;z<540;++z) {\n        unsigned n=rng()%8;\n\
    \        std::vector<TardinessJob> jobs(n);\n        std::vector<U> d(n);\n  \
    \      std::vector<I> offset(n);\n        for (unsigned i=0;i<n;++i) {\n     \
    \       jobs[i]={rng()%7,rng()%23,rng()%20};\n            d[i]=jobs[i].duration;\n\
    \            offset[i]=I(rng()%29)-14;\n        }\n        std::vector<std::pair<std::size_t,std::size_t>>\
    \ edges;\n        std::vector<unsigned> perm(n);\n        std::iota(perm.begin(),perm.end(),0);\n\
    \        std::shuffle(perm.begin(),perm.end(),rng);\n        for (unsigned i=0;i<n;++i)\
    \ for (unsigned j=i+1;j<n;++j)\n            if (rng()%4==0) edges.emplace_back(perm[i],perm[j]);\n\
    \        const auto f=[&](std::size_t i,U t) {return I(t*jobs[i].weight)+offset[i];};\n\
    \        const auto eval=[&](const auto& order,bool precedence) -> std::optional<I>\
    \ {\n            std::vector<std::size_t> pos(n);\n            U now=0,sum=0;\n\
    \            std::optional<I> maximum;\n            for (std::size_t k=0;k<n;++k)\
    \ {\n                auto i=order[k];\n                pos[i]=k;\n           \
    \     now+=d[i];\n                if (now>jobs[i].due) sum+=(now-jobs[i].due)*jobs[i].weight;\n\
    \                auto c=f(i,now);\n                if (!maximum || c>*maximum)\
    \ maximum=c;\n            }\n            if (!precedence) return I(sum);\n   \
    \         for (auto [i,j]:edges) if (pos[i]>=pos[j]) return std::nullopt;\n  \
    \          return maximum;\n        };\n        std::optional<I> a,b;\n      \
    \  std::sort(perm.begin(),perm.end());\n        do {\n            const auto x=eval(perm,false),y=eval(perm,true);\n\
    \            if (x && (!a || *x<*a)) a=x;\n            if (y && (!b || *y<*b))\
    \ b=y;\n        } while(std::next_permutation(perm.begin(),perm.end()));\n   \
    \     const auto got_a=weighted_tardiness(jobs);\n        const auto got_b=precedence_max_cost_schedule(d,edges,f);\n\
    \        assert(got_a.cost==U(*a) && eval(got_a.order,false)==a);\n        assert(got_b\
    \ && got_b->maximum_cost==b && eval(got_b->order,true)==b);\n        U now=0;\n\
    \        for (auto i:got_b->order) {now+=d[i];assert(got_b->completion[i]==now);}\n\
    \    }\n    for (int z=0;z<1250;++z) {\n        const unsigned n=rng()%7;\n  \
    \      const U total=rng()%25;\n        std::vector<ResourceBounds> b(n);\n  \
    \      std::vector<std::vector<I>> marg(n);\n        for (unsigned i=0;i<n;++i)\
    \ {\n            b[i].lower=rng()%4;\n            b[i].upper=b[i].lower+rng()%6;\n\
    \            for (U k=0;k<b[i].upper;++k) marg[i].push_back(I(rng()%24)-12);\n\
    \            std::sort(marg[i].begin(),marg[i].end());\n        }\n        std::optional<I>\
    \ best;\n        const auto recur=[&](auto&& self,unsigned i,U need,I cost)->void\
    \ {\n            if (i==n) {\n                if (!need && (!best || cost<*best))\
    \ best=cost;\n                return;\n            }\n            I sum=0;\n \
    \           for (U j=b[i].lower;j<=b[i].upper && j<=need;++j) {\n            \
    \    self(self,i+1,need-j,cost+sum);\n                if (j<b[i].upper) sum+=marg[i][j];\n\
    \            }\n        };\n        recur(recur,0,total,0);\n        auto result=convex_resource_allocation(b,total,[&](std::size_t\
    \ i,U j) {return marg[i][j];});\n        assert(bool(result)==bool(best));\n \
    \       if (!result) continue;\n        U sum=0;\n        I cost=0;\n        std::optional<I>\
    \ threshold;\n        for (unsigned i=0;i<n;++i) {\n            const auto x=result->amount[i];\n\
    \            assert(b[i].lower<=x && x<=b[i].upper);\n            sum+=x;\n  \
    \          for (U j=b[i].lower;j<x;++j) {\n                cost+=marg[i][j];\n\
    \                if (!threshold || *threshold<marg[i][j]) threshold=marg[i][j];\n\
    \            }\n        }\n        assert(sum==total && cost==*best && threshold==result->last_marginal);\n\
    \    }\n\n    constexpr U umax=std::numeric_limits<U>::max();\n    constexpr I\
    \ lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n    const\
    \ ResourceBounds huge[]{{0,umax},{0,umax}};\n    const auto cut=umax/2;\n    const\
    \ auto alloc=convex_resource_allocation(huge,umax,[&](std::size_t i,U x){return\
    \ i==0 && x<cut ? lo : hi;});\n    assert(alloc && alloc->amount[0]==umax && alloc->amount[1]==0\
    \ && alloc->last_marginal==hi);\n    const ResourceBounds lower[]{{umax,umax},{1,1}};\n\
    \    assert(!convex_resource_allocation(lower,umax,[](std::size_t,U){return 0;}));\n\
    \    const TardinessJob severe[]{{0,0,0},{1,0,umax}};\n    assert(weighted_tardiness(severe).cost==umax);\n\
    \    // The ordering ending in the second job overflows; the opposite order fits.\n\
    \    const TardinessJob alternative[]{{1,1,1},{1,0,umax-1}};\n    assert(weighted_tardiness(alternative).cost==umax);\n\
    \    const std::pair<std::size_t,std::size_t> loop[]{{0,1},{1,0}};\n    const\
    \ U zero[]{0,0};\n    assert(!precedence_max_cost_schedule(zero,loop,[](auto,auto){return\
    \ 0;}));\n    const I lim=hi/8/3;\n    const auto high=rectangular_assignment({{lim,-lim,lim},{-lim,lim,lim}});\n\
    \    assert(high.cost==-2*lim);\n}\n"
  code: "#include \"../daily/optimization/ConvexResourceAllocation.hpp\"\n#include\
    \ \"../daily/optimization/PrecedenceMaxCostSchedule.hpp\"\n#include \"../daily/optimization/RectangularAssignment.hpp\"\
    \n#include \"../daily/optimization/WeightedTardiness.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <random>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nusing namespace eez::daily;\nusing U=std::uint64_t;\nusing\
    \ I=std::int64_t;\n\nint main() {\n    std::mt19937 rng(269170);\n    for (int\
    \ z=0;z<750;++z) {\n        unsigned m=rng()%8, n=rng()%(m+1);\n        std::vector<std::vector<I>>\
    \ a(n,std::vector<I>(m));\n        for (auto& r:a) for (auto& x:r) x=I(rng()%123)-61;\n\
    \        auto got=rectangular_assignment(a);\n        assert(got.column.size()==n);\n\
    \        I best=std::numeric_limits<I>::max();\n        std::vector<unsigned>\
    \ perm(m);\n        std::iota(perm.begin(),perm.end(),0);\n        do {\n    \
    \        I sum=0;\n            for (unsigned i=0;i<n;++i) sum+=a[i][perm[i]];\n\
    \            best=std::min(best,sum);\n        } while(std::next_permutation(perm.begin(),perm.end()));\n\
    \        assert(got.cost==best);\n        if (!n) continue;\n        assert(got.row_dual.size()==n\
    \ && got.column_dual.size()==m);\n        std::vector<bool> used(m);\n       \
    \ I sum=0;\n        for (unsigned i=0;i<n;++i) {\n            const auto j=got.column[i];\n\
    \            assert(j<m && !used[j]);\n            used[j]=true;\n           \
    \ sum+=a[i][j];\n            assert(got.row_dual[i]+got.column_dual[j]==a[i][j]);\n\
    \            for (unsigned k=0;k<m;++k) assert(got.row_dual[i]+got.column_dual[k]<=a[i][k]);\n\
    \        }\n        for (unsigned j=0;j<m;++j) {\n            assert(got.column_dual[j]<=0);\n\
    \            if (!used[j]) assert(got.column_dual[j]==0);\n        }\n       \
    \ assert(sum==best);\n    }\n    for (int z=0;z<540;++z) {\n        unsigned n=rng()%8;\n\
    \        std::vector<TardinessJob> jobs(n);\n        std::vector<U> d(n);\n  \
    \      std::vector<I> offset(n);\n        for (unsigned i=0;i<n;++i) {\n     \
    \       jobs[i]={rng()%7,rng()%23,rng()%20};\n            d[i]=jobs[i].duration;\n\
    \            offset[i]=I(rng()%29)-14;\n        }\n        std::vector<std::pair<std::size_t,std::size_t>>\
    \ edges;\n        std::vector<unsigned> perm(n);\n        std::iota(perm.begin(),perm.end(),0);\n\
    \        std::shuffle(perm.begin(),perm.end(),rng);\n        for (unsigned i=0;i<n;++i)\
    \ for (unsigned j=i+1;j<n;++j)\n            if (rng()%4==0) edges.emplace_back(perm[i],perm[j]);\n\
    \        const auto f=[&](std::size_t i,U t) {return I(t*jobs[i].weight)+offset[i];};\n\
    \        const auto eval=[&](const auto& order,bool precedence) -> std::optional<I>\
    \ {\n            std::vector<std::size_t> pos(n);\n            U now=0,sum=0;\n\
    \            std::optional<I> maximum;\n            for (std::size_t k=0;k<n;++k)\
    \ {\n                auto i=order[k];\n                pos[i]=k;\n           \
    \     now+=d[i];\n                if (now>jobs[i].due) sum+=(now-jobs[i].due)*jobs[i].weight;\n\
    \                auto c=f(i,now);\n                if (!maximum || c>*maximum)\
    \ maximum=c;\n            }\n            if (!precedence) return I(sum);\n   \
    \         for (auto [i,j]:edges) if (pos[i]>=pos[j]) return std::nullopt;\n  \
    \          return maximum;\n        };\n        std::optional<I> a,b;\n      \
    \  std::sort(perm.begin(),perm.end());\n        do {\n            const auto x=eval(perm,false),y=eval(perm,true);\n\
    \            if (x && (!a || *x<*a)) a=x;\n            if (y && (!b || *y<*b))\
    \ b=y;\n        } while(std::next_permutation(perm.begin(),perm.end()));\n   \
    \     const auto got_a=weighted_tardiness(jobs);\n        const auto got_b=precedence_max_cost_schedule(d,edges,f);\n\
    \        assert(got_a.cost==U(*a) && eval(got_a.order,false)==a);\n        assert(got_b\
    \ && got_b->maximum_cost==b && eval(got_b->order,true)==b);\n        U now=0;\n\
    \        for (auto i:got_b->order) {now+=d[i];assert(got_b->completion[i]==now);}\n\
    \    }\n    for (int z=0;z<1250;++z) {\n        const unsigned n=rng()%7;\n  \
    \      const U total=rng()%25;\n        std::vector<ResourceBounds> b(n);\n  \
    \      std::vector<std::vector<I>> marg(n);\n        for (unsigned i=0;i<n;++i)\
    \ {\n            b[i].lower=rng()%4;\n            b[i].upper=b[i].lower+rng()%6;\n\
    \            for (U k=0;k<b[i].upper;++k) marg[i].push_back(I(rng()%24)-12);\n\
    \            std::sort(marg[i].begin(),marg[i].end());\n        }\n        std::optional<I>\
    \ best;\n        const auto recur=[&](auto&& self,unsigned i,U need,I cost)->void\
    \ {\n            if (i==n) {\n                if (!need && (!best || cost<*best))\
    \ best=cost;\n                return;\n            }\n            I sum=0;\n \
    \           for (U j=b[i].lower;j<=b[i].upper && j<=need;++j) {\n            \
    \    self(self,i+1,need-j,cost+sum);\n                if (j<b[i].upper) sum+=marg[i][j];\n\
    \            }\n        };\n        recur(recur,0,total,0);\n        auto result=convex_resource_allocation(b,total,[&](std::size_t\
    \ i,U j) {return marg[i][j];});\n        assert(bool(result)==bool(best));\n \
    \       if (!result) continue;\n        U sum=0;\n        I cost=0;\n        std::optional<I>\
    \ threshold;\n        for (unsigned i=0;i<n;++i) {\n            const auto x=result->amount[i];\n\
    \            assert(b[i].lower<=x && x<=b[i].upper);\n            sum+=x;\n  \
    \          for (U j=b[i].lower;j<x;++j) {\n                cost+=marg[i][j];\n\
    \                if (!threshold || *threshold<marg[i][j]) threshold=marg[i][j];\n\
    \            }\n        }\n        assert(sum==total && cost==*best && threshold==result->last_marginal);\n\
    \    }\n\n    constexpr U umax=std::numeric_limits<U>::max();\n    constexpr I\
    \ lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n    const\
    \ ResourceBounds huge[]{{0,umax},{0,umax}};\n    const auto cut=umax/2;\n    const\
    \ auto alloc=convex_resource_allocation(huge,umax,[&](std::size_t i,U x){return\
    \ i==0 && x<cut ? lo : hi;});\n    assert(alloc && alloc->amount[0]==umax && alloc->amount[1]==0\
    \ && alloc->last_marginal==hi);\n    const ResourceBounds lower[]{{umax,umax},{1,1}};\n\
    \    assert(!convex_resource_allocation(lower,umax,[](std::size_t,U){return 0;}));\n\
    \    const TardinessJob severe[]{{0,0,0},{1,0,umax}};\n    assert(weighted_tardiness(severe).cost==umax);\n\
    \    // The ordering ending in the second job overflows; the opposite order fits.\n\
    \    const TardinessJob alternative[]{{1,1,1},{1,0,umax-1}};\n    assert(weighted_tardiness(alternative).cost==umax);\n\
    \    const std::pair<std::size_t,std::size_t> loop[]{{0,1},{1,0}};\n    const\
    \ U zero[]{0,0};\n    assert(!precedence_max_cost_schedule(zero,loop,[](auto,auto){return\
    \ 0;}));\n    const I lim=hi/8/3;\n    const auto high=rectangular_assignment({{lim,-lim,lim},{-lim,lim,lim}});\n\
    \    assert(high.cost==-2*lim);\n}\n"
  dependsOn:
  - daily/optimization/ConvexResourceAllocation.hpp
  - daily/optimization/PrecedenceMaxCostSchedule.hpp
  - daily/optimization/RectangularAssignment.hpp
  - daily/optimization/WeightedTardiness.hpp
  isVerificationFile: false
  path: tests/daily_assignment_and_schedules.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_assignment_and_schedules.cpp
layout: document
redirect_from:
- /library/tests/daily_assignment_and_schedules.cpp
- /library/tests/daily_assignment_and_schedules.cpp.html
title: tests/daily_assignment_and_schedules.cpp
---
