---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/StockedRangeChminPlan.hpp
    title: "\u5728\u5EAB\u4ED8\u304D\u533A\u9593 chmin\u30FBchmax \u3067\u5217\u3092\
      \u4E00\u81F4\u3055\u305B\u308B\u6700\u5C0F\u56DE\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/StockedRangeChminPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StockedRangeChminPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <numeric>\n\
    #include <optional>\n#include <vector>\n\nnamespace eez::daily {\n\n// An interval\
    \ [l,r) needs one tool of value Q[l]. These intervals commute.\nstruct RangeClampRequirement\
    \ { std::size_t l, r; };\nstruct StockedRangeClampStep { std::size_t l, r, tool_id;\
    \ };\nstruct RangeClampStockLevel {\n    std::size_t target_index; // Q[target_index]\
    \ is this required value\n    std::size_t required, available;\n};\nenum class\
    \ RangeClampStatus { reachable, length_mismatch, wrong_direction, insufficient_stock\
    \ };\nstruct StockedRangeClampPlan {\n    RangeClampStatus status = RangeClampStatus::reachable;\n\
    \    std::optional<std::size_t> wrong_index;\n    std::vector<RangeClampStockLevel>\
    \ levels; // required thresholds only\n    std::vector<StockedRangeClampStep>\
    \ steps; // complete optimum or empty\n    bool reachable() const { return status\
    \ == RangeClampStatus::reachable; }\n    std::optional<std::size_t> minimum_operations()\
    \ const {\n        if (!reachable()) return std::nullopt;\n        return steps.size();\n\
    \    }\n};\n\nnamespace stocked_range_clamp_detail {\ntemplate<class P, class\
    \ Q, class Less>\nRangeClampStatus demand(const P& p, const Q& q, Less less,\n\
    \                        std::vector<RangeClampRequirement>& out, std::optional<std::size_t>&\
    \ bad) {\n    if (p.size() != q.size()) return RangeClampStatus::length_mismatch;\n\
    \    std::vector<std::size_t> open;\n    for (std::size_t i=0; i<p.size(); ++i)\
    \ {\n        if (less(p[i],q[i])) { bad=i; out.clear(); return RangeClampStatus::wrong_direction;\
    \ }\n        // If Q[i] is above a tool's threshold, that tool cannot cross position\
    \ i.\n        while (!open.empty() && less(q[out[open.back()].l],q[i])) open.pop_back();\n\
    \        if (!less(q[i],p[i])) continue;\n        if (!open.empty() && !less(q[i],q[out[open.back()].l]))\
    \ out[open.back()].r=i+1;\n        else {\n            open.push_back(out.size());\n\
    \            out.push_back({i,i+1});\n        }\n    }\n    return RangeClampStatus::reachable;\n\
    }\ntemplate<class P, class Q, class Less>\nstd::optional<std::vector<RangeClampRequirement>>\
    \ requirements(const P& p,const Q& q,Less less) {\n    std::vector<RangeClampRequirement>\
    \ r; std::optional<std::size_t> bad;\n    if (demand(p,q,less,r,bad) != RangeClampStatus::reachable)\
    \ return std::nullopt;\n    return r;\n}\ntemplate<class P, class Q, class Stock,\
    \ class Less>\nStockedRangeClampPlan solve(const P& p, const Q& q, const Stock&\
    \ stock, Less less) {\n    StockedRangeClampPlan h;\n    std::vector<RangeClampRequirement>\
    \ req;\n    h.status=demand(p,q,less,req,h.wrong_index);\n    if (!h.reachable()\
    \ || req.empty()) return h;\n\n    std::vector<std::size_t> rid(req.size()), sid(stock.size()),\
    \ chosen(req.size());\n    std::iota(rid.begin(),rid.end(),std::size_t(0));\n\
    \    std::iota(sid.begin(),sid.end(),std::size_t(0));\n    auto order = [&](const\
    \ auto& a,const auto& b,std::size_t i,std::size_t j) {\n        return less(a,b)\
    \ || (!less(b,a) && i<j);\n    };\n    std::sort(rid.begin(),rid.end(),[&](auto\
    \ i,auto j) {\n        return order(q[req[i].l],q[req[j].l],i,j);\n    });\n \
    \   std::sort(sid.begin(),sid.end(),[&](auto i,auto j) {\n        return order(stock[i],stock[j],i,j);\n\
    \    });\n\n    std::size_t s=0;\n    for (std::size_t i=0; i<rid.size();) {\n\
    \        const auto target=req[rid[i]].l;\n        std::size_t j=i+1;\n      \
    \  while (j<rid.size() && !less(q[target],q[req[rid[j]].l])) ++j;\n        while\
    \ (s<sid.size() && less(stock[sid[s]],q[target])) ++s;\n        const auto start=s;\n\
    \        while (s<sid.size() && !less(q[target],stock[sid[s]])) ++s;\n       \
    \ h.levels.push_back({target,j-i,s-start});\n        if (s-start<j-i) h.status=RangeClampStatus::insufficient_stock;\n\
    \        else for (std::size_t k=0; k<j-i; ++k) chosen[rid[i+k]]=sid[start+k];\n\
    \        i=j;\n    }\n    if (h.reachable()) {\n        h.steps.reserve(req.size());\n\
    \        for (std::size_t i=0; i<req.size(); ++i) h.steps.push_back({req[i].l,req[i].r,chosen[i]});\n\
    \    }\n    return h;\n}\n} // namespace stocked_range_clamp_detail\n\n// Requirements\
    \ without a supplied stock; nullopt for a length or direction mismatch.\ntemplate<class\
    \ P, class Q>\nauto range_chmin_requirements(const P& p,const Q& q) {\n    return\
    \ stocked_range_clamp_detail::requirements(p,q,std::less<>{});\n}\ntemplate<class\
    \ P, class Q>\nauto range_chmax_requirements(const P& p,const Q& q) {\n    return\
    \ stocked_range_clamp_detail::requirements(p,q,std::greater<>{});\n}\ntemplate<class\
    \ P, class Q, class Stock>\nauto stocked_range_chmin_plan(const P& p,const Q&\
    \ q,const Stock& stock) {\n    return stocked_range_clamp_detail::solve(p,q,stock,std::less<>{});\n\
    }\ntemplate<class P, class Q, class Stock>\nauto stocked_range_chmax_plan(const\
    \ P& p,const Q& q,const Stock& stock) {\n    return stocked_range_clamp_detail::solve(p,q,stock,std::greater<>{});\n\
    }\n\n} // namespace eez::daily\n#line 3 \"tests/daily_stocked_range_chmin_plan.cpp\"\
    \n#include <array>\n#include <cassert>\n#include <cstdint>\n#include <deque>\n\
    #include <iostream>\n#include <limits>\n#line 10 \"tests/daily_stocked_range_chmin_plan.cpp\"\
    \n#include <queue>\n#line 12 \"tests/daily_stocked_range_chmin_plan.cpp\"\n\n\
    using namespace eez::daily;\nusing V=std::vector<int>;\nusing S=std::size_t;\n\
    using Ar=std::array<int,3>;\n\nstruct StateGraph {\n    S n;\n    int states=1;\n\
    \    std::vector<V> words;\n    std::vector<std::array<V,3>> next;\n    StateGraph(S\
    \ len,bool up): n(len) {\n        for(S i=0;i<n;++i)states*=3;\n        words.assign(S(states),V(n));next.resize(S(states));\n\
    \        for(int k=0;k<states;k++) {\n            auto& a=words[S(k)];int x=k;\n\
    \            for(auto& y:a){y=x%3;x/=3;}\n            for(int h=0;h<3;++h){\n\
    \                auto& out=next[S(k)][S(h)];\n                for(S l=0;l<n;++l){\n\
    \                    V b=a;\n                    for(S r=l;r<n;++r){\n       \
    \                 b[r]=up?std::max(b[r],h):std::min(b[r],h);\n               \
    \         int z=0;for(S i=n;i>0;--i)z=3*z+b[i-1];\n                        if(z!=k)out.push_back(z);\n\
    \                    }\n                }\n                std::sort(out.begin(),out.end());out.erase(std::unique(out.begin(),out.end()),out.end());\n\
    \            }\n        }\n    }\n    // A state is (current physical array, unspent\
    \ stock). All nonempty intervals and unused\n    // stock copies can be tried\
    \ next, in any order. No threshold-component/stack assumptions.\n    V exact(int\
    \ start,const Ar& stock) const {\n        int inventories=(stock[0]+1)*(stock[1]+1)*(stock[2]+1);\n\
    \        Ar mul{1,stock[0]+1,(stock[0]+1)*(stock[1]+1)};\n        V best(S(states),-1),d(S(states*inventories),-1);std::queue<int>b;\n\
    \        int st=(inventories-1)*states+start;d[S(st)]=0;b.push(st);\n        while(!b.empty()){\n\
    \            int id=b.front();b.pop();int v=id%states,s=id/states;\n         \
    \   if(best[S(v)]<0)best[S(v)]=d[S(id)];\n            for(int h=0;h<3;h++)if(s/mul[S(h)]%(stock[S(h)]+1)>0)for(int\
    \ z:next[S(v)][S(h)]){\n                int dst=(s-mul[S(h)])*states+z;if(d[S(dst)]>=0)continue;\n\
    \                b.push(dst);d[S(dst)]=d[S(id)]+1;\n            }\n        }\n\
    \        return best;\n    }\n    // Independent unlimited-stock oracle: 0-1 BFS\
    \ charging ONLY uses of the chosen height.\n    V minimum_for_height(int st,int\
    \ height) const {\n        V d(S(states),1000000);std::deque<int>b;d[S(st)]=0;b.push_front(st);\n\
    \        while(!b.empty()){\n            int v=b.front();b.pop_front();for(int\
    \ h=0;h<3;h++)for(int z:next[S(v)][S(h)]){\n                int cost=(h==height);if(d[S(z)]<=d[S(v)]+cost)continue;\n\
    \                d[S(z)]=d[S(v)]+cost;if(cost)b.push_back(z);else b.push_front(z);\n\
    \            }\n        }\n        return d;\n    }\n};\nint main(){\n    std::uint64_t\
    \ pairs=0,witnesses=0,levelchecks=0;\n    for(bool up:{false,true})for(S n=0;n<=4;n++){\n\
    \        StateGraph g(n,up);\n        for(int s=0;s<g.states;s++){\n         \
    \   auto& p=g.words[S(s)];std::array<V,3>demand;\n            for(int h=0;h<3;h++)demand[S(h)]=g.minimum_for_height(s,h);\n\
    \            for(int t=0;t<g.states;t++){\n                auto& q=g.words[S(t)];\n\
    \                auto req=up?range_chmax_requirements(p,q):range_chmin_requirements(p,q);\n\
    \                assert(bool(req)==(demand[0][S(t)]<1000000));if(!req)continue;\n\
    \                V a=p;Ar counts{};\n                for(auto [l,r]:*req){\n \
    \                   assert(l<r && r<=n);int h=q[l];counts[S(h)]++;\n         \
    \           for(S i=l;i<r;i++)a[i]=up?std::max(a[i],h):std::min(a[i],h);\n   \
    \             }\n                assert(a==q);\n                for(S h=0;h<3;h++){assert(counts[h]==demand[h][S(t)]);++levelchecks;}\n\
    \            }\n            for(int stock=0;stock<27;stock++){\n             \
    \   Ar cnt{stock%3,stock/3%3,stock/9}; V tools;for(int d=1;d<=2;d++)for(int h:{2,0,1})if(cnt[S(h)]>=d)tools.push_back(h);\n\
    \                V best=g.exact(s,cnt);\n                for(int t=0;t<g.states;t++){\n\
    \                    auto& q=g.words[S(t)];\n                    auto a=up?stocked_range_chmax_plan(p,q,tools):stocked_range_chmin_plan(p,q,tools);\n\
    \                    ++pairs;assert(a.reachable()==(best[S(t)]>=0));\n       \
    \             if(demand[0][S(t)]==1000000){\n                        assert(a.status==RangeClampStatus::wrong_direction\
    \ && a.wrong_index && *a.wrong_index<n);\n                        auto i=*a.wrong_index;assert(up\
    \ ? p[i]>q[i]:p[i]<q[i]);assert(a.levels.empty());\n                    } else\
    \ {\n                        assert(!a.wrong_index);Ar rec{};\n              \
    \          for(auto x:a.levels){\n                            S h=S(q[x.target_index]);assert(!rec[h]\
    \ && x.available==S(cnt[h]));\n                            assert(x.required==S(demand[h][S(t)])\
    \ && x.required>0);rec[h]=int(x.required);\n                        }\n      \
    \                  for(S h=0;h<3;++h)assert(rec[h]==demand[h][S(t)]);\n      \
    \              }\n                    if(best[S(t)]<0){assert(a.steps.empty()\
    \ && !a.minimum_operations());continue;}\n                    assert(*a.minimum_operations()==S(best[S(t)]));++witnesses;V\
    \ b=p;std::vector<bool> used(tools.size(),false);\n                    for(auto\
    \ [l,r,id]:a.steps){assert(l<r && r<=n && id<tools.size() && !used[id]);used[id]=true;\n\
    \                        for(S i=l;i<r;i++)b[i]=up?std::max(b[i],tools[id]):std::min(b[i],tools[id]);}\n\
    \                    assert(b==q);\n                }\n            }\n       \
    \ }\n    }\n    using I=std::int64_t;const auto lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    std::array<I,3> p{lo,lo,lo},q{hi,0,hi};std::array<I,2> tool{hi,0};\n    auto\
    \ c=stocked_range_chmax_plan(p,q,tool);assert(c.minimum_operations()==std::nullopt);\n\
    \    std::array<I,3> t2{hi,hi,0};assert(stocked_range_chmax_plan(p,q,t2).minimum_operations()==3);\n\
    \    auto d=stocked_range_chmin_plan(q,p,std::array<I,1>{lo});assert(d.minimum_operations()==1);\n\
    \    assert(stocked_range_chmin_plan(q,std::array<I,0>{},tool).status==RangeClampStatus::length_mismatch);\n\
    \    {\n        // Deep nesting: 100000 operations with a total of 10^10 addressed\
    \ cells. Replay\n        // independently by sweeping the minimum of all active\
    \ segment caps instead of expanding.\n        constexpr S n=200000,m=n/2;V a(n,int(n)),b(n),stock(m);std::iota(stock.rbegin(),stock.rend(),1);\n\
    \        for(S i=0;i<m;i++){b[i]=int(m-i);b[n-1-i]=b[i];}\n        auto plan=stocked_range_chmin_plan(a,b,stock);assert(plan.minimum_operations()==m);\n\
    \        std::vector<std::vector<std::pair<int,S>>> starts(n);std::vector<bool>\
    \ used(m,false);std::uint64_t span=0;\n        for(auto [l,r,id]:plan.steps){\n\
    \            assert(l<r && r<=n && id<m && !used[id]);used[id]=true;span+=r-l;starts[l].push_back({stock[id],r});\n\
    \        }\n        assert(span==std::uint64_t(m)*(m+1));\n        std::priority_queue<std::pair<int,S>,std::vector<std::pair<int,S>>,std::greater<>>\
    \ live;\n        for(S i=0;i<n;i++){for(auto s:starts[i])live.push(s);while(!live.empty()\
    \ && live.top().second<=i)live.pop();\n            assert(!live.empty() && std::min(a[i],live.top().first)==b[i]);}\n\
    \    }\n    std::cout<<pairs<<\" stocked-state BFS pairs, \"<<witnesses<<\" optimal\
    \ unit-ID replays, \"\n             <<levelchecks<<\" per-height 0-1 BFS checks,\
    \ 200k nested stress\\n\";\n}\n"
  code: "#include \"../daily/algorithm/StockedRangeChminPlan.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <cstdint>\n#include <deque>\n#include\
    \ <iostream>\n#include <limits>\n#include <numeric>\n#include <queue>\n#include\
    \ <vector>\n\nusing namespace eez::daily;\nusing V=std::vector<int>;\nusing S=std::size_t;\n\
    using Ar=std::array<int,3>;\n\nstruct StateGraph {\n    S n;\n    int states=1;\n\
    \    std::vector<V> words;\n    std::vector<std::array<V,3>> next;\n    StateGraph(S\
    \ len,bool up): n(len) {\n        for(S i=0;i<n;++i)states*=3;\n        words.assign(S(states),V(n));next.resize(S(states));\n\
    \        for(int k=0;k<states;k++) {\n            auto& a=words[S(k)];int x=k;\n\
    \            for(auto& y:a){y=x%3;x/=3;}\n            for(int h=0;h<3;++h){\n\
    \                auto& out=next[S(k)][S(h)];\n                for(S l=0;l<n;++l){\n\
    \                    V b=a;\n                    for(S r=l;r<n;++r){\n       \
    \                 b[r]=up?std::max(b[r],h):std::min(b[r],h);\n               \
    \         int z=0;for(S i=n;i>0;--i)z=3*z+b[i-1];\n                        if(z!=k)out.push_back(z);\n\
    \                    }\n                }\n                std::sort(out.begin(),out.end());out.erase(std::unique(out.begin(),out.end()),out.end());\n\
    \            }\n        }\n    }\n    // A state is (current physical array, unspent\
    \ stock). All nonempty intervals and unused\n    // stock copies can be tried\
    \ next, in any order. No threshold-component/stack assumptions.\n    V exact(int\
    \ start,const Ar& stock) const {\n        int inventories=(stock[0]+1)*(stock[1]+1)*(stock[2]+1);\n\
    \        Ar mul{1,stock[0]+1,(stock[0]+1)*(stock[1]+1)};\n        V best(S(states),-1),d(S(states*inventories),-1);std::queue<int>b;\n\
    \        int st=(inventories-1)*states+start;d[S(st)]=0;b.push(st);\n        while(!b.empty()){\n\
    \            int id=b.front();b.pop();int v=id%states,s=id/states;\n         \
    \   if(best[S(v)]<0)best[S(v)]=d[S(id)];\n            for(int h=0;h<3;h++)if(s/mul[S(h)]%(stock[S(h)]+1)>0)for(int\
    \ z:next[S(v)][S(h)]){\n                int dst=(s-mul[S(h)])*states+z;if(d[S(dst)]>=0)continue;\n\
    \                b.push(dst);d[S(dst)]=d[S(id)]+1;\n            }\n        }\n\
    \        return best;\n    }\n    // Independent unlimited-stock oracle: 0-1 BFS\
    \ charging ONLY uses of the chosen height.\n    V minimum_for_height(int st,int\
    \ height) const {\n        V d(S(states),1000000);std::deque<int>b;d[S(st)]=0;b.push_front(st);\n\
    \        while(!b.empty()){\n            int v=b.front();b.pop_front();for(int\
    \ h=0;h<3;h++)for(int z:next[S(v)][S(h)]){\n                int cost=(h==height);if(d[S(z)]<=d[S(v)]+cost)continue;\n\
    \                d[S(z)]=d[S(v)]+cost;if(cost)b.push_back(z);else b.push_front(z);\n\
    \            }\n        }\n        return d;\n    }\n};\nint main(){\n    std::uint64_t\
    \ pairs=0,witnesses=0,levelchecks=0;\n    for(bool up:{false,true})for(S n=0;n<=4;n++){\n\
    \        StateGraph g(n,up);\n        for(int s=0;s<g.states;s++){\n         \
    \   auto& p=g.words[S(s)];std::array<V,3>demand;\n            for(int h=0;h<3;h++)demand[S(h)]=g.minimum_for_height(s,h);\n\
    \            for(int t=0;t<g.states;t++){\n                auto& q=g.words[S(t)];\n\
    \                auto req=up?range_chmax_requirements(p,q):range_chmin_requirements(p,q);\n\
    \                assert(bool(req)==(demand[0][S(t)]<1000000));if(!req)continue;\n\
    \                V a=p;Ar counts{};\n                for(auto [l,r]:*req){\n \
    \                   assert(l<r && r<=n);int h=q[l];counts[S(h)]++;\n         \
    \           for(S i=l;i<r;i++)a[i]=up?std::max(a[i],h):std::min(a[i],h);\n   \
    \             }\n                assert(a==q);\n                for(S h=0;h<3;h++){assert(counts[h]==demand[h][S(t)]);++levelchecks;}\n\
    \            }\n            for(int stock=0;stock<27;stock++){\n             \
    \   Ar cnt{stock%3,stock/3%3,stock/9}; V tools;for(int d=1;d<=2;d++)for(int h:{2,0,1})if(cnt[S(h)]>=d)tools.push_back(h);\n\
    \                V best=g.exact(s,cnt);\n                for(int t=0;t<g.states;t++){\n\
    \                    auto& q=g.words[S(t)];\n                    auto a=up?stocked_range_chmax_plan(p,q,tools):stocked_range_chmin_plan(p,q,tools);\n\
    \                    ++pairs;assert(a.reachable()==(best[S(t)]>=0));\n       \
    \             if(demand[0][S(t)]==1000000){\n                        assert(a.status==RangeClampStatus::wrong_direction\
    \ && a.wrong_index && *a.wrong_index<n);\n                        auto i=*a.wrong_index;assert(up\
    \ ? p[i]>q[i]:p[i]<q[i]);assert(a.levels.empty());\n                    } else\
    \ {\n                        assert(!a.wrong_index);Ar rec{};\n              \
    \          for(auto x:a.levels){\n                            S h=S(q[x.target_index]);assert(!rec[h]\
    \ && x.available==S(cnt[h]));\n                            assert(x.required==S(demand[h][S(t)])\
    \ && x.required>0);rec[h]=int(x.required);\n                        }\n      \
    \                  for(S h=0;h<3;++h)assert(rec[h]==demand[h][S(t)]);\n      \
    \              }\n                    if(best[S(t)]<0){assert(a.steps.empty()\
    \ && !a.minimum_operations());continue;}\n                    assert(*a.minimum_operations()==S(best[S(t)]));++witnesses;V\
    \ b=p;std::vector<bool> used(tools.size(),false);\n                    for(auto\
    \ [l,r,id]:a.steps){assert(l<r && r<=n && id<tools.size() && !used[id]);used[id]=true;\n\
    \                        for(S i=l;i<r;i++)b[i]=up?std::max(b[i],tools[id]):std::min(b[i],tools[id]);}\n\
    \                    assert(b==q);\n                }\n            }\n       \
    \ }\n    }\n    using I=std::int64_t;const auto lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    std::array<I,3> p{lo,lo,lo},q{hi,0,hi};std::array<I,2> tool{hi,0};\n    auto\
    \ c=stocked_range_chmax_plan(p,q,tool);assert(c.minimum_operations()==std::nullopt);\n\
    \    std::array<I,3> t2{hi,hi,0};assert(stocked_range_chmax_plan(p,q,t2).minimum_operations()==3);\n\
    \    auto d=stocked_range_chmin_plan(q,p,std::array<I,1>{lo});assert(d.minimum_operations()==1);\n\
    \    assert(stocked_range_chmin_plan(q,std::array<I,0>{},tool).status==RangeClampStatus::length_mismatch);\n\
    \    {\n        // Deep nesting: 100000 operations with a total of 10^10 addressed\
    \ cells. Replay\n        // independently by sweeping the minimum of all active\
    \ segment caps instead of expanding.\n        constexpr S n=200000,m=n/2;V a(n,int(n)),b(n),stock(m);std::iota(stock.rbegin(),stock.rend(),1);\n\
    \        for(S i=0;i<m;i++){b[i]=int(m-i);b[n-1-i]=b[i];}\n        auto plan=stocked_range_chmin_plan(a,b,stock);assert(plan.minimum_operations()==m);\n\
    \        std::vector<std::vector<std::pair<int,S>>> starts(n);std::vector<bool>\
    \ used(m,false);std::uint64_t span=0;\n        for(auto [l,r,id]:plan.steps){\n\
    \            assert(l<r && r<=n && id<m && !used[id]);used[id]=true;span+=r-l;starts[l].push_back({stock[id],r});\n\
    \        }\n        assert(span==std::uint64_t(m)*(m+1));\n        std::priority_queue<std::pair<int,S>,std::vector<std::pair<int,S>>,std::greater<>>\
    \ live;\n        for(S i=0;i<n;i++){for(auto s:starts[i])live.push(s);while(!live.empty()\
    \ && live.top().second<=i)live.pop();\n            assert(!live.empty() && std::min(a[i],live.top().first)==b[i]);}\n\
    \    }\n    std::cout<<pairs<<\" stocked-state BFS pairs, \"<<witnesses<<\" optimal\
    \ unit-ID replays, \"\n             <<levelchecks<<\" per-height 0-1 BFS checks,\
    \ 200k nested stress\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/StockedRangeChminPlan.hpp
  isVerificationFile: false
  path: tests/daily_stocked_range_chmin_plan.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:28:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_stocked_range_chmin_plan.cpp
layout: document
redirect_from:
- /library/tests/daily_stocked_range_chmin_plan.cpp
- /library/tests/daily_stocked_range_chmin_plan.cpp.html
title: tests/daily_stocked_range_chmin_plan.cpp
---
