---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/dp/FunctionalGraphIndependentSet.hpp
    title: "\u95A2\u6570\u30B0\u30E9\u30D5\u306E\u6700\u5927\u91CD\u307F\u72EC\u7ACB\
      \u96C6\u5408"
  - icon: ':warning:'
    path: daily/optimization/IsotonicL1.hpp
    title: "\u7D76\u5BFE\u8AA4\u5DEE\u3092\u6700\u5C0F\u306B\u3059\u308B\u5358\u8ABF\
      \u56DE\u5E30"
  - icon: ':warning:'
    path: daily/optimization/MaximumSumRectangle.hpp
    title: "\u6700\u5927\u548C\u306E\u975E\u7A7A\u9577\u65B9\u5F62"
  - icon: ':warning:'
    path: daily/optimization/MinimumCapitalSchedule.hpp
    title: "\u53D6\u5F15\u3092\u5B8C\u9042\u3059\u308B\u305F\u3081\u306E\u6700\u5C0F\
      \u521D\u671F\u8CC7\u91D1"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/dp/FunctionalGraphIndependentSet.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/FunctionalGraphIndependentSet.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct FunctionalIndependentSetResult\
    \ {\n    std::uint64_t weight;\n    std::vector<bool> selected;\n};\n\n// Each\
    \ arc (i,to[i]) forbids selecting both endpoints; self-loops forbid i.\ninline\
    \ FunctionalIndependentSetResult functional_graph_independent_set(\n    std::span<const\
    \ std::size_t> to, std::span<const std::int64_t> weights) {\n    using U = std::uint64_t;\n\
    \    const auto n=to.size();\n    if (n!=weights.size()) throw std::invalid_argument(\"\
    functional graph weight size\");\n    std::vector<std::size_t> indegree(n);\n\
    \    std::vector<U> out(n),in(n);\n    U positive_total=0;\n    for (std::size_t\
    \ i=0;i<n;++i) {\n        if (to[i]>=n) throw std::out_of_range(\"functional graph\
    \ successor\");\n        ++indegree[to[i]];\n        in[i]=weights[i]>0?U(weights[i]):0;\n\
    \        if (in[i]>std::numeric_limits<U>::max()-positive_total)\n           \
    \ throw std::overflow_error(\"sum of positive independent-set weights\");\n  \
    \      positive_total+=in[i];\n    }\n    std::vector<std::size_t> peeled;\n \
    \   for (std::size_t i=0;i<n;++i) if (!indegree[i]) peeled.push_back(i);\n   \
    \ for (std::size_t i=0;i<peeled.size();++i) {\n        const auto v=peeled[i],p=to[v];\n\
    \        out[p]+=std::max(out[v],in[v]);\n        in[p]+=out[v];\n        if (!--indegree[p])\
    \ peeled.push_back(p);\n    }\n\n    std::vector<bool> selected(n);\n    U total=0;\n\
    \    for (std::size_t r=0;r<n;++r) if (indegree[r]) {\n        if (to[r]==r) {\
    \ total+=out[r];indegree[r]=0;continue; }\n        std::vector<std::size_t> cycle;\n\
    \        auto v=r;\n        do {\n            cycle.push_back(v);\n          \
    \  indegree[v]=0;\n            v=to[v];\n        } while (v!=r);\n        const\
    \ auto size=cycle.size();\n\n        U best=0;\n        std::vector<bool> choice(size);\n\
    \        for (bool first:{false,true}) {\n            std::vector<std::array<bool,2>>\
    \ parent(size);\n            std::optional<U> no, yes;\n            if (first)\
    \ yes=in[r];\n            else no=out[r];\n            for (std::size_t i=1;i<size;++i)\
    \ {\n                v=cycle[i];\n                const bool take_prev=yes &&\
    \ (!no || *yes>*no);\n                parent[i][0]=take_prev;\n              \
    \  auto next_yes=no?std::optional<U>{*no+in[v]}:std::nullopt;\n              \
    \  no=*(take_prev?yes:no)+out[v];\n                yes=next_yes;\n           \
    \ }\n            bool state=!first && yes && *yes>*no;\n            const auto\
    \ value=*(state?yes:no);\n            if (first && value<=best) continue;\n  \
    \          best=value;\n            for (auto i=size;i--;) {\n               \
    \ choice[i]=state;\n                state=parent[i][state];\n            }\n \
    \       }\n        for (std::size_t i=0;i<size;++i) selected[cycle[i]]=choice[i];\n\
    \        total+=best;\n    }\n    for (auto i=peeled.size();i--;) {\n        const\
    \ auto v=peeled[i];\n        selected[v]=!selected[to[v]] && in[v]>out[v] && weights[v]>0;\n\
    \    }\n    // Negative roots are never needed: dropping one can only increase\
    \ the objective.\n    for (std::size_t i=0;i<n;++i) if (weights[i]<0) selected[i]=false;\n\
    \    return {total,std::move(selected)};\n}\n\n} // namespace eez::daily\n#line\
    \ 2 \"daily/optimization/IsotonicL1.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/IsotonicL1.hpp.html\n\
    #line 7 \"daily/optimization/IsotonicL1.hpp\"\n#include <queue>\n#line 11 \"daily/optimization/IsotonicL1.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct IsotonicL1Result {\n    std::uint64_t cost;\n\
    \    std::vector<std::int64_t> values;\n};\n\ninline IsotonicL1Result isotonic_l1(std::span<const\
    \ std::int64_t> a) {\n    using U = std::uint64_t;\n    IsotonicL1Result result{0,{}};\n\
    \    std::priority_queue<std::int64_t> left;\n    result.values.reserve(a.size());\n\
    \    for (auto x:a) {\n        left.push(x);\n        if (left.top()>x) {left.pop();left.push(x);}\n\
    \        result.values.push_back(left.top());\n    }\n    for (auto i=a.size();i>1;--i)\n\
    \        result.values[i-2]=std::min(result.values[i-2],result.values[i-1]);\n\
    \    for (std::size_t i=0;i<a.size();++i) {\n        const auto y=result.values[i];\n\
    \        const U d=a[i]<y?U(y)-U(a[i]):U(a[i])-U(y);\n        if (d>std::numeric_limits<U>::max()-result.cost)\n\
    \            throw std::overflow_error(\"isotonic L1 distance\");\n        result.cost+=d;\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/optimization/MaximumSumRectangle.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/MaximumSumRectangle.hpp.html\n\
    #line 9 \"daily/optimization/MaximumSumRectangle.hpp\"\n#include <tuple>\n#line\
    \ 11 \"daily/optimization/MaximumSumRectangle.hpp\"\n\nnamespace eez::daily {\n\
    \nstruct SumRectangle {\n    std::int64_t sum;\n    std::size_t top, left, bottom,\
    \ right; // half-open\n};\n\ninline std::optional<SumRectangle> maximum_sum_rectangle(\n\
    \    const std::vector<std::vector<std::int64_t>>& a) {\n    if (a.empty()) return\
    \ std::nullopt;\n    const auto h=a.size(), w=a.front().size();\n    for (const\
    \ auto& row:a)\n        if (row.size()!=w) throw std::invalid_argument(\"ragged\
    \ sum rectangle grid\");\n    if (!w) return std::nullopt;\n    const bool flipped=h>w;\n\
    \    const auto short_axis=std::min(h,w), long_axis=std::max(h,w);\n    using\
    \ I = std::int64_t;\n    const auto add=[](I x,I y) {\n        if ((y>0 && x>std::numeric_limits<I>::max()-y)\
    \ ||\n            (y<0 && x<std::numeric_limits<I>::min()-y))\n            throw\
    \ std::overflow_error(\"rectangle sum\");\n        return x+y;\n    };\n    std::vector<I>\
    \ line(long_axis);\n    std::optional<SumRectangle> best;\n    const auto tie=[](const\
    \ SumRectangle& b) { return std::tie(b.top,b.left,b.bottom,b.right); };\n    for\
    \ (std::size_t l=0;l<short_axis;++l) {\n        std::fill(line.begin(),line.end(),0);\n\
    \        for (std::size_t r=l;r<short_axis;++r) {\n            I sum=0;\n    \
    \        std::size_t from=0;\n            for (std::size_t i=0;i<long_axis;++i)\
    \ {\n                line[i]=add(line[i],flipped?a[i][r]:a[r][i]);\n         \
    \       if (sum<0) { from=i;sum=0; }\n                sum=add(sum,line[i]);\n\
    \                const auto c=flipped?SumRectangle{sum,from,l,i+1,r+1}\n     \
    \                               :SumRectangle{sum,l,from,r+1,i+1};\n         \
    \       if (!best || best->sum<sum || (best->sum==sum && tie(c)<tie(*best))) best=c;\n\
    \            }\n        }\n    }\n    return best;\n}\n\n} // namespace eez::daily\n\
    #line 2 \"daily/optimization/MinimumCapitalSchedule.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/MinimumCapitalSchedule.hpp.html\n\
    #line 7 \"daily/optimization/MinimumCapitalSchedule.hpp\"\n#include <numeric>\n\
    #line 11 \"daily/optimization/MinimumCapitalSchedule.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct CapitalTransaction { std::uint64_t payment, cashback; };\nstruct\
    \ MinimumCapitalResult {\n    std::uint64_t capital;\n    std::vector<std::size_t>\
    \ order;\n};\n\ninline MinimumCapitalResult minimum_capital_schedule(\n    std::span<const\
    \ CapitalTransaction> transactions) {\n    using U = std::uint64_t;\n    U payments=0;\n\
    \    for (auto t:transactions) {\n        if (t.payment>std::numeric_limits<U>::max()-payments)\n\
    \            throw std::overflow_error(\"transaction payment sum\");\n       \
    \ payments+=t.payment;\n    }\n    MinimumCapitalResult result{0,std::vector<std::size_t>(transactions.size())};\n\
    \    std::iota(result.order.begin(),result.order.end(),std::size_t{0});\n    std::sort(result.order.begin(),result.order.end(),[&](auto\
    \ i,auto j){\n        const auto a=transactions[i],b=transactions[j];\n      \
    \  const bool gain=a.payment<=a.cashback, gain_b=b.payment<=b.cashback;\n    \
    \    if (gain!=gain_b) return gain;\n        const U x=gain?a.payment:a.cashback,\
    \ y=gain?b.payment:b.cashback;\n        if (x==y) return i<j;\n        return\
    \ gain?x<y:x>y;\n    });\n    for (auto i=result.order.size();i--;) {\n      \
    \  const auto t=transactions[result.order[i]];\n        result.capital=t.payment+(result.capital>t.cashback?result.capital-t.cashback:0);\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n#line 6 \"tests/daily_geometric_and_sequence_optimization.cpp\"\
    \n#include <cassert>\n#line 8 \"tests/daily_geometric_and_sequence_optimization.cpp\"\
    \n#include <cstdlib>\n#line 12 \"tests/daily_geometric_and_sequence_optimization.cpp\"\
    \n#include <random>\n#line 16 \"tests/daily_geometric_and_sequence_optimization.cpp\"\
    \n\nusing namespace eez::daily;\nusing I=std::int64_t;\nusing U=std::uint64_t;\n\
    \nint main() {\n    std::mt19937 rng(216777);\n    for (int z=0;z<1000;++z) {\n\
    \        const unsigned h=rng()%8,w=rng()%8;\n        std::vector<std::vector<I>>\
    \ a(h,std::vector<I>(w));\n        for (auto& r:a) for (auto& x:r) x=I(rng()%15)-7;\n\
    \        std::optional<std::tuple<I,unsigned,unsigned,unsigned,unsigned>> best;\n\
    \        for (unsigned i=0;i<h;++i) for (unsigned j=0;j<w;++j)\n            for\
    \ (unsigned r=i+1;r<=h;++r) for (unsigned c=j+1;c<=w;++c) {\n                I\
    \ x=0;\n                for (unsigned k=i;k<r;++k) for (unsigned p=j;p<c;++p)\
    \ x+=a[k][p];\n                const auto choice=std::tuple{-x,i,j,r,c};\n   \
    \             if (!best || choice<*best) best=choice;\n            }\n       \
    \ const auto got=maximum_sum_rectangle(a);\n        assert(bool(got)==bool(best));\n\
    \        if (got) {\n            const auto b=*got;\n            assert((std::tuple{-b.sum,b.top,b.left,b.bottom,b.right}\
    \ == *best));\n        }\n    }\n    for (int z=0;z<850;++z) {\n        const\
    \ unsigned n=rng()%9;\n        std::vector<I> a(n);\n        for (auto& x:a) x=I(rng()%7)-3;\n\
    \        U best=std::numeric_limits<U>::max();\n        const auto rec=[&](auto&&\
    \ self,unsigned i,I bound,U d)->void {\n            if (i==n) {best=std::min(best,d);return;}\n\
    \            for (I j=bound;j<=3;++j) self(self,i+1,j,d+std::llabs(j-a[i]));\n\
    \        };\n        rec(rec,0,-3,0);\n        const auto got=isotonic_l1(a);\n\
    \        assert(got.cost==best && got.values.size()==n && std::is_sorted(got.values.begin(),got.values.end()));\n\
    \        U total=0;\n        for (unsigned i=0;i<n;++i) total+=std::llabs(a[i]-got.values[i]);\n\
    \        assert(total==best);\n    }\n    for (int z=0;z<1700;++z) {\n       \
    \ const unsigned n=rng()%13;\n        std::vector<std::size_t> to(n);\n      \
    \  std::vector<I> weight(n);\n        for (unsigned i=0;i<n;++i) {\n         \
    \   to[i]=rng()%n;\n            weight[i]=I(rng()%21)-9;\n        }\n        I\
    \ best=0;\n        for (unsigned mask=0;mask<(1U<<n);++mask) {\n            I\
    \ val=0;bool ok=true;\n            for (unsigned i=0;i<n;++i) if (mask&(1U<<i))\
    \ {\n                if (mask&(1U<<to[i])) {ok=false;break;}\n               \
    \ val+=weight[i];\n            }\n            if (ok) best=std::max(best,val);\n\
    \        }\n        const auto got=functional_graph_independent_set(to,weight);\n\
    \        assert(got.weight==U(best) && got.selected.size()==n);\n        I sum=0;\n\
    \        for (unsigned i=0;i<n;++i) if (got.selected[i]) {\n            assert(!got.selected[to[i]]);\n\
    \            sum+=weight[i];\n        }\n        assert(sum==best);\n    }\n \
    \   for (int z=0;z<650;++z) {\n        const unsigned n=rng()%8;\n        std::vector<CapitalTransaction>\
    \ t(n);\n        for (auto& x:t) x={rng()%17,rng()%17};\n        const auto need=[&](const\
    \ auto& p) {\n            I cash=0,lowest=0;\n            for (auto i:p) {\n \
    \               cash-=I(t[i].payment);\n                lowest=std::min(lowest,cash);\n\
    \                cash+=I(t[i].cashback);\n            }\n            return U(-lowest);\n\
    \        };\n        std::vector<unsigned> perm(n);\n        std::iota(perm.begin(),perm.end(),0);\n\
    \        U best=std::numeric_limits<U>::max();\n        do {best=std::min(best,need(perm));}\
    \ while(std::next_permutation(perm.begin(),perm.end()));\n        const auto got=minimum_capital_schedule(t);\n\
    \        assert(got.capital==best && need(got.order)==best);\n        auto order=got.order;\n\
    \        std::sort(order.begin(),order.end());\n        for (unsigned i=0;i<n;++i)\
    \ assert(order[i]==i);\n    }\n    constexpr I hi=std::numeric_limits<I>::max(),lo=std::numeric_limits<I>::min();\n\
    \    constexpr U umax=std::numeric_limits<U>::max();\n    assert(maximum_sum_rectangle({{lo}})->sum==lo);\n\
    \    assert(maximum_sum_rectangle({{0,-2,0},{0,-2,0}})->left==0);\n    const I\
    \ fit[]{hi,lo};\n    assert(isotonic_l1(fit).cost==umax);\n    const CapitalTransaction\
    \ extreme[]{{1,umax},{umax-1,0}};\n    assert(minimum_capital_schedule(extreme).capital==1);\n\
    \    std::vector<std::size_t> path(210000);\n    std::vector<I> weight(path.size(),1);\n\
    \    for (std::size_t i=0;i<path.size();++i) path[i]=std::min(i+1,path.size()-1);\n\
    \    assert(functional_graph_independent_set(path,weight).weight==105000);\n \
    \   path.back()=0;\n    assert(functional_graph_independent_set(path,weight).weight==105000);\n\
    }\n"
  code: "#include \"../daily/dp/FunctionalGraphIndependentSet.hpp\"\n#include \"../daily/optimization/IsotonicL1.hpp\"\
    \n#include \"../daily/optimization/MaximumSumRectangle.hpp\"\n#include \"../daily/optimization/MinimumCapitalSchedule.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <cstdlib>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <random>\n\
    #include <tuple>\n#include <utility>\n#include <vector>\n\nusing namespace eez::daily;\n\
    using I=std::int64_t;\nusing U=std::uint64_t;\n\nint main() {\n    std::mt19937\
    \ rng(216777);\n    for (int z=0;z<1000;++z) {\n        const unsigned h=rng()%8,w=rng()%8;\n\
    \        std::vector<std::vector<I>> a(h,std::vector<I>(w));\n        for (auto&\
    \ r:a) for (auto& x:r) x=I(rng()%15)-7;\n        std::optional<std::tuple<I,unsigned,unsigned,unsigned,unsigned>>\
    \ best;\n        for (unsigned i=0;i<h;++i) for (unsigned j=0;j<w;++j)\n     \
    \       for (unsigned r=i+1;r<=h;++r) for (unsigned c=j+1;c<=w;++c) {\n      \
    \          I x=0;\n                for (unsigned k=i;k<r;++k) for (unsigned p=j;p<c;++p)\
    \ x+=a[k][p];\n                const auto choice=std::tuple{-x,i,j,r,c};\n   \
    \             if (!best || choice<*best) best=choice;\n            }\n       \
    \ const auto got=maximum_sum_rectangle(a);\n        assert(bool(got)==bool(best));\n\
    \        if (got) {\n            const auto b=*got;\n            assert((std::tuple{-b.sum,b.top,b.left,b.bottom,b.right}\
    \ == *best));\n        }\n    }\n    for (int z=0;z<850;++z) {\n        const\
    \ unsigned n=rng()%9;\n        std::vector<I> a(n);\n        for (auto& x:a) x=I(rng()%7)-3;\n\
    \        U best=std::numeric_limits<U>::max();\n        const auto rec=[&](auto&&\
    \ self,unsigned i,I bound,U d)->void {\n            if (i==n) {best=std::min(best,d);return;}\n\
    \            for (I j=bound;j<=3;++j) self(self,i+1,j,d+std::llabs(j-a[i]));\n\
    \        };\n        rec(rec,0,-3,0);\n        const auto got=isotonic_l1(a);\n\
    \        assert(got.cost==best && got.values.size()==n && std::is_sorted(got.values.begin(),got.values.end()));\n\
    \        U total=0;\n        for (unsigned i=0;i<n;++i) total+=std::llabs(a[i]-got.values[i]);\n\
    \        assert(total==best);\n    }\n    for (int z=0;z<1700;++z) {\n       \
    \ const unsigned n=rng()%13;\n        std::vector<std::size_t> to(n);\n      \
    \  std::vector<I> weight(n);\n        for (unsigned i=0;i<n;++i) {\n         \
    \   to[i]=rng()%n;\n            weight[i]=I(rng()%21)-9;\n        }\n        I\
    \ best=0;\n        for (unsigned mask=0;mask<(1U<<n);++mask) {\n            I\
    \ val=0;bool ok=true;\n            for (unsigned i=0;i<n;++i) if (mask&(1U<<i))\
    \ {\n                if (mask&(1U<<to[i])) {ok=false;break;}\n               \
    \ val+=weight[i];\n            }\n            if (ok) best=std::max(best,val);\n\
    \        }\n        const auto got=functional_graph_independent_set(to,weight);\n\
    \        assert(got.weight==U(best) && got.selected.size()==n);\n        I sum=0;\n\
    \        for (unsigned i=0;i<n;++i) if (got.selected[i]) {\n            assert(!got.selected[to[i]]);\n\
    \            sum+=weight[i];\n        }\n        assert(sum==best);\n    }\n \
    \   for (int z=0;z<650;++z) {\n        const unsigned n=rng()%8;\n        std::vector<CapitalTransaction>\
    \ t(n);\n        for (auto& x:t) x={rng()%17,rng()%17};\n        const auto need=[&](const\
    \ auto& p) {\n            I cash=0,lowest=0;\n            for (auto i:p) {\n \
    \               cash-=I(t[i].payment);\n                lowest=std::min(lowest,cash);\n\
    \                cash+=I(t[i].cashback);\n            }\n            return U(-lowest);\n\
    \        };\n        std::vector<unsigned> perm(n);\n        std::iota(perm.begin(),perm.end(),0);\n\
    \        U best=std::numeric_limits<U>::max();\n        do {best=std::min(best,need(perm));}\
    \ while(std::next_permutation(perm.begin(),perm.end()));\n        const auto got=minimum_capital_schedule(t);\n\
    \        assert(got.capital==best && need(got.order)==best);\n        auto order=got.order;\n\
    \        std::sort(order.begin(),order.end());\n        for (unsigned i=0;i<n;++i)\
    \ assert(order[i]==i);\n    }\n    constexpr I hi=std::numeric_limits<I>::max(),lo=std::numeric_limits<I>::min();\n\
    \    constexpr U umax=std::numeric_limits<U>::max();\n    assert(maximum_sum_rectangle({{lo}})->sum==lo);\n\
    \    assert(maximum_sum_rectangle({{0,-2,0},{0,-2,0}})->left==0);\n    const I\
    \ fit[]{hi,lo};\n    assert(isotonic_l1(fit).cost==umax);\n    const CapitalTransaction\
    \ extreme[]{{1,umax},{umax-1,0}};\n    assert(minimum_capital_schedule(extreme).capital==1);\n\
    \    std::vector<std::size_t> path(210000);\n    std::vector<I> weight(path.size(),1);\n\
    \    for (std::size_t i=0;i<path.size();++i) path[i]=std::min(i+1,path.size()-1);\n\
    \    assert(functional_graph_independent_set(path,weight).weight==105000);\n \
    \   path.back()=0;\n    assert(functional_graph_independent_set(path,weight).weight==105000);\n\
    }\n"
  dependsOn:
  - daily/dp/FunctionalGraphIndependentSet.hpp
  - daily/optimization/IsotonicL1.hpp
  - daily/optimization/MaximumSumRectangle.hpp
  - daily/optimization/MinimumCapitalSchedule.hpp
  isVerificationFile: false
  path: tests/daily_geometric_and_sequence_optimization.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_geometric_and_sequence_optimization.cpp
layout: document
redirect_from:
- /library/tests/daily_geometric_and_sequence_optimization.cpp
- /library/tests/daily_geometric_and_sequence_optimization.cpp.html
title: tests/daily_geometric_and_sequence_optimization.cpp
---
