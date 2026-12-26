---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AbsorbOrEditMotes.hpp
    title: "\u5C0F\u3055\u3044\u7C92\u3092\u5438\u53CE\u3057\u3001\u5168\u7C92\u3092\
      \u51E6\u7406\u3059\u308B\u6700\u5C0F\u7DE8\u96C6\u56DE\u6570\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/CededBerryBaskets.hpp
    title: "\u679C\u5B9F\u3092\u7C60\u306B\u5206\u3051\u3001\u5927\u304D\u3044\u534A\
      \u5206\u3092\u8B72\u3063\u305F\u5F8C\u306E\u53CE\u7A6B\u3092\u6700\u5927\u306B\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/GuestHeightPairing.hpp
    title: "\u30B2\u30B9\u30C8\u4E00\u4EBA\u3092\u8DB3\u3057\u3066\u8EAB\u9577\u5DEE\
      \u306E\u7DCF\u548C\u304C\u6700\u5C0F\u306E\u30DA\u30A2\u3092\u7D44\u3080"
  - icon: ':warning:'
    path: daily/algorithm/LargestMidpointSplits.hpp
    title: "\u6700\u5927\u306E\u7A7A\u533A\u9593\u304B\u3089\u4E2D\u592E\u3092\u4F7F\
      \u3046\u7B2C K \u56DE\u306E\u5DE6\u53F3\u9577\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PairedOrSingleIncrements.hpp
    title: "\u5358\u72EC\u3068\u4E8C\u4EBA\u540C\u6642\u306E\u52A0\u7B97\u3092\u4F7F\
      \u3044\u6700\u5C0F\u8CBB\u7528\u3067\u5168\u5024\u3092\u305D\u308D\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PerishableLotConsumption.hpp
    title: "\u5931\u52B9\u6642\u523B\u306E\u9055\u3046\u5165\u8377\u30ED\u30C3\u30C8\
      \u3092\u65E5\u3005\u3067\u304D\u308B\u3060\u3051\u6D88\u8CBB\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoStarUnlockCompletion.hpp
    title: "\u4E8C\u6BB5\u968E\u306E\u661F\u6761\u4EF6\u3092\u6E80\u305F\u3057\u3066\
      \u5168\u30B9\u30C6\u30FC\u30B8\u3092\u6700\u5C11\u624B\u6570\u3067\u5B8C\u4E86\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/UniformPlateDepletion.hpp
    title: "\u7A7A\u76BF\u3082\u542B\u3081\u305F\u4E00\u69D8\u62BD\u9078\u3067\u5168\
      \u76BF\u3092\u7A7A\u306B\u3059\u308B\u671F\u5F85\u56DE\u6570\u3092\u6C42\u3081\
      \u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/GuestHeightPairing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GuestHeightPairing.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::pair<std::uint64_t,std::size_t>>\
    \ best_guest_height_pair(std::span<const std::int32_t> heights,std::span<const\
    \ std::int32_t> guests){\n    const auto n=heights.size();if(n%2!=1)throw std::invalid_argument(\"\
    odd original group required\");\n    std::vector<std::int32_t> a(heights.begin(),heights.end());std::sort(a.begin(),a.end());\n\
    \    std::vector<std::uint64_t> l(n/2+1),r(n/2+1);\n    for(std::size_t i=0;i<n/2;++i)l[i+1]=l[i]+(std::int64_t(a[2*i+1])-a[2*i]);\n\
    \    for(std::size_t i=n/2;i>0;--i)r[i-1]=r[i]+(std::int64_t(a[2*i])-a[2*i-1]);\n\
    \    std::optional<std::pair<std::uint64_t,std::size_t>> best;\n    for(std::size_t\
    \ j=0;j<guests.size();++j){const auto p=std::size_t(std::lower_bound(a.begin(),a.end(),guests[j])-a.begin())/2;\n\
    \        auto d=std::int64_t(a[2*p])-guests[j];std::uint64_t cost=l[p]+r[p]+(d<0?-d:d);\n\
    \        if(!best || cost<best->first)best=std::pair{cost,j};}\n    return best;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PerishableLotConsumption.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PerishableLotConsumption.hpp.html\n\
    #line 6 \"daily/algorithm/PerishableLotConsumption.hpp\"\n#include <functional>\n\
    #include <limits>\n#include <queue>\n#line 12 \"daily/algorithm/PerishableLotConsumption.hpp\"\
    \n\nnamespace eez::daily {\nstruct PerishableLot{std::uint64_t arrival,expires,units;};\n\
    inline std::uint64_t consume_perishable_lots(std::span<const PerishableLot> lots){\n\
    \    using U=std::uint64_t;using Node=std::pair<U,U>;std::vector<PerishableLot>\
    \ sorted(lots.begin(),lots.end());\n    std::sort(sorted.begin(),sorted.end(),[](auto\
    \ a,auto b){return a.arrival<b.arrival;});\n    std::priority_queue<Node,std::vector<Node>,std::greater<>>\
    \ q;std::size_t i=0;U time=0,eaten=0;\n    while(i<sorted.size()||!q.empty()){\n\
    \        if(q.empty())time=std::max(time,sorted[i].arrival);\n        while(i<sorted.size()\
    \ && sorted[i].arrival<=time){auto x=sorted[i++];if(x.expires>time && x.units)q.emplace(x.expires,x.units);}\n\
    \        if(q.empty())continue;\n        auto [end,count]=q.top();q.pop();if(end<=time)continue;\n\
    \        auto stop=i<sorted.size()?std::min(end,sorted[i].arrival):end;\n    \
    \    auto take=std::min(count,stop-time);time+=take;eaten+=take;\n        if(count>take\
    \ && time<end)q.emplace(end,count-take);\n    }return eaten;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/CededBerryBaskets.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CededBerryBaskets.hpp.html\n\
    #line 10 \"daily/algorithm/CededBerryBaskets.hpp\"\n\nnamespace eez::daily {\n\
    inline std::uint64_t after_ceding_largest_baskets(std::span<const std::uint32_t>\
    \ trees,std::uint32_t k){\n    if(!k || k%2)throw std::invalid_argument(\"positive\
    \ even basket count required\");\n    if(trees.empty())return 0;\n    using U=std::uint64_t;U\
    \ best=0,max=*std::max_element(trees.begin(),trees.end());std::vector<std::uint32_t>\
    \ rem;\n    for(U t=1;t<=max;++t){\n        U full=0;rem.clear();for(auto v:trees){full=std::min<U>(k,full+v/t);rem.push_back(std::uint32_t(v%t));}\n\
    \        if(full<k/2)break;\n        U score=(full-k/2)*t;\n        if(full<k){std::sort(rem.begin(),rem.end(),std::greater<>{});for(std::size_t\
    \ i=0;i<rem.size() && i<k-full;++i)score+=rem[i];}\n        best=std::max(best,score);\n\
    \    }\n    return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/UniformPlateDepletion.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformPlateDepletion.hpp.html\n\
    #line 4 \"daily/algorithm/UniformPlateDepletion.hpp\"\n#include <array>\n#line\
    \ 10 \"daily/algorithm/UniformPlateDepletion.hpp\"\n\nnamespace eez::daily {\n\
    inline long double expected_plate_draws(std::span<const std::uint8_t> plates,std::size_t\
    \ max_nonempty=350){\n    std::array<std::size_t,4> count{};for(auto x:plates){if(x>3)throw\
    \ std::invalid_argument(\"at most three per plate\");++count[x];}\n    const auto\
    \ m=plates.size()-count[0];if(!m)return 0;\n    if(m>max_nonempty || m>=std::vector<long\
    \ double>().max_size() || m+1>std::vector<long double>().max_size()/(m+1))throw\
    \ std::length_error(\"plate states\");\n    const auto stride=m+1;std::vector<long\
    \ double> prev(stride*stride),cur(prev);\n    for(std::size_t c=0;c<=count[3];++c){\n\
    \        for(std::size_t b=0;b<=m-c;++b)for(std::size_t a=0;a<=m-b-c;++a){\n \
    \           const auto t=b*stride+a;auto num=static_cast<long double>(plates.size());\n\
    \            if(a)num+=a*cur[t-1];\n            if(b)num+=b*cur[t-stride+1];\n\
    \            if(c)num+=c*prev[t+stride];\n            cur[t]=a+b+c?num/(a+b+c):0;\n\
    \        }\n        prev.swap(cur);\n    }\n    return prev[count[2]*stride+count[1]];\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PairedOrSingleIncrements.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairedOrSingleIncrements.hpp.html\n\
    #line 10 \"daily/algorithm/PairedOrSingleIncrements.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::uint64_t,std::uint64_t> paired_increment_equalization(std::span<const\
    \ std::uint32_t> values,std::uint32_t one,std::uint32_t two){\n    using U=std::uint64_t;constexpr\
    \ U lim=std::numeric_limits<U>::max();\n    if(values.empty())return {0,0};\n\
    \    const U n=values.size();if(n>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"too many values\");\n    const auto [mn_it,mx_it]=std::minmax_element(values.begin(),values.end());const\
    \ U mn=*mn_it,mx=*mx_it;\n    U sum=0;for(auto x:values)sum+=x;const U base=n*mx-sum;\n\
    \    std::optional<std::pair<U,U>> best;\n    auto consider=[&](U target){\n \
    \       U need=base+n*(target-mx),high=target-mn,pairs=two<2*U(one)?std::min(need/2,need-high):0;\n\
    \        U singles=need-2*pairs;if((pairs && two>lim/pairs)||(singles && one>(lim-pairs*two)/singles))return;\n\
    \        auto entry=std::pair{pairs*two+singles*one,target};if(!best||entry<*best)best=entry;\n\
    \    };\n    consider(mx);\n    if(n>2 && two<2*U(one)){\n        U threshold=(sum-2*mn)/(n-2)+((sum-2*mn)%(n-2)!=0);\n\
    \        U t=std::max(mx,threshold);if(t>mx)consider(t-1);consider(t);consider(t+1);\n\
    \    }\n    if(!best)throw std::overflow_error(\"equalization cost\");\n    return\
    \ *best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LargestMidpointSplits.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestMidpointSplits.hpp.html\n\
    #line 6 \"daily/algorithm/LargestMidpointSplits.hpp\"\n#include <map>\n#line 11\
    \ \"daily/algorithm/LargestMidpointSplits.hpp\"\n\nnamespace eez::daily {\ninline\
    \ std::optional<std::pair<std::uint64_t,std::uint64_t>> kth_largest_midpoint_split(std::span<const\
    \ std::uint64_t> lengths,std::uint64_t k){\n    using U=std::uint64_t;if(!k)throw\
    \ std::invalid_argument(\"one-based rank\");\n    std::map<U,U,std::greater<>>\
    \ groups;\n    auto add=[&](U len,U n){if(!len)return;auto& c=groups[len];c+=std::min(n,k-std::min(k,c));};\n\
    \    for(auto x:lengths)add(x,1);\n    while(!groups.empty()){\n        auto [x,c]=*groups.begin();groups.erase(groups.begin());const\
    \ U a=x/2,b=(x-1)/2;\n        if(k<=c)return std::pair{a,b};\n        k-=c;add(a,c);add(b,c);\n\
    \    }return std::nullopt;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TwoStarUnlockCompletion.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoStarUnlockCompletion.hpp.html\n\
    #line 6 \"daily/algorithm/TwoStarUnlockCompletion.hpp\"\n#include <numeric>\n\
    #line 12 \"daily/algorithm/TwoStarUnlockCompletion.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::pair<std::size_t,unsigned>>> two_star_route(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> levels){\n    const auto n=levels.size();std::vector<std::size_t>\
    \ one(n),two(n);std::iota(one.begin(),one.end(),std::size_t{0});two=one;\n   \
    \ std::sort(one.begin(),one.end(),[&](auto i,auto j){return levels[i].first<levels[j].first;});\n\
    \    std::sort(two.begin(),two.end(),[&](auto i,auto j){return levels[i].second<levels[j].second;});\n\
    \    std::vector<unsigned> state(n);std::vector<std::pair<std::size_t,unsigned>>\
    \ seq;\n    std::priority_queue<std::pair<std::uint32_t,std::size_t>> q;std::size_t\
    \ i=0,j=0;std::uint64_t stars=0;\n    while(j<n){\n        if(levels[two[j]].second<=stars){auto\
    \ h=two[j++];stars+=2-state[h];state[h]=2;seq.emplace_back(h,2);continue;}\n \
    \       while(i<n && levels[one[i]].first<=stars){auto h=one[i++];if(!state[h])q.emplace(levels[h].second,h);}\n\
    \        while(!q.empty() && state[q.top().second])q.pop();\n        if(q.empty())return\
    \ std::nullopt;\n        auto h=q.top().second;q.pop();state[h]=1;++stars;seq.emplace_back(h,1);\n\
    \    }return seq;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AbsorbOrEditMotes.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/AbsorbOrEditMotes.hpp.html\n\
    #line 9 \"daily/algorithm/AbsorbOrEditMotes.hpp\"\n\nnamespace eez::daily {\n\
    inline std::size_t mote_edit_count(std::uint32_t initial,std::span<const std::uint32_t>\
    \ motes){\n    if(!initial)throw std::invalid_argument(\"positive initial mote\"\
    );\n    std::vector<std::uint32_t> a(motes.begin(),motes.end());for(auto x:a)if(!x)throw\
    \ std::invalid_argument(\"positive mote\");\n    if(initial==1 || a.empty())return\
    \ a.size();\n    std::sort(a.begin(),a.end());const std::uint64_t cap=std::uint64_t(a.back())+1;std::uint64_t\
    \ size=initial;\n    std::size_t added=0,best=a.size();\n    for(std::size_t i=0;i<a.size();++i){\n\
    \        // Saturating comparison: avoid overflow when the input container is\
    \ very large.\n        if(a.size()-i<best && added<best-(a.size()-i))best=added+(a.size()-i);\n\
    \        while(size<=a[i]){size=std::min(cap,2*size-1);++added;}\n        size=std::min(cap,size+a[i]);\n\
    \    }return std::min(best,added);\n}\n} // namespace eez::daily\n#line 10 \"\
    tests/multiset_expansion_04.cpp\"\n#include <bit>\n#include <cassert>\n#include\
    \ <cmath>\n#include <iostream>\n#line 17 \"tests/multiset_expansion_04.cpp\"\n\
    #include <random>\n#include <set>\n#include <tuple>\nusing namespace eez::daily;\n\
    using U=std::uint32_t;using L=std::uint64_t;\nint main(){\n    int checks=0;auto\
    \ ck=[&](bool s){assert(s);++checks;};std::mt19937 gen(711077);\n    auto rnd=[&](unsigned\
    \ b){return static_cast<unsigned>(gen()%b);};\n    for(unsigned rep=0;rep<460;++rep){\n\
    \        unsigned n=2*rnd(4)+1,m=1+rnd(4);std::vector<std::int32_t> heights(n),guests(m);\n\
    \        for(auto&x:heights)x=int(rnd(22))-10;\n        for(auto&x:guests)x=int(rnd(22))-10;\n\
    \        auto result=best_guest_height_pair(heights,guests);int best=10000;\n\
    \        std::vector<int> guest_cost;\n        for(auto g:guests){\n         \
    \   auto extended=heights;extended.push_back(g);auto solve=[&](auto&rec,unsigned\
    \ mask)->int{\n                if(!mask)return 0;\n                auto first=std::countr_zero(mask);mask^=1u<<first;int\
    \ optimum=10000;\n                for(unsigned j=0;j<extended.size();++j)if(mask>>j&1)optimum=std::min(optimum,rec(rec,mask^(1u<<j))+std::abs(extended[first]-extended[j]));\n\
    \                return optimum;\n            };\n            auto x=solve(solve,(1u<<(n+1))-1);guest_cost.push_back(x);best=std::min(best,x);\n\
    \        }ck(result && int(result->first)==best && guest_cost[result->second]==best);\n\
    \        std::vector<PerishableLot> lots;std::vector<std::pair<U,U>> apples;\n\
    \        for(unsigned i=0,c=rnd(5);i<c;++i){U s=rnd(6),e=s+rnd(4),v=rnd(3);lots.push_back({s,e,v});for(U\
    \ j=0;j<v;++j)apples.emplace_back(s,e);}\n        auto eat=[&](auto&rec,unsigned\
    \ day,unsigned active)->unsigned{\n            if(day==9)return 0;\n         \
    \   auto b=rec(rec,day+1,active);\n            for(unsigned i=0;i<apples.size();++i)if(!(active>>i&1)&&apples[i].first<=day&&day<apples[i].second)b=std::max(b,1+rec(rec,day+1,active|(1u<<i)));\n\
    \            return b;\n        };\n        ck(consume_perishable_lots(lots)==eat(eat,0,0));\n\
    \        std::vector<U> trees(1+rnd(3));for(auto& x:trees)x=rnd(7);unsigned k=2+2*rnd(3);\n\
    \        // Assign every unit berry to a basket of its own tree, or leave it,\
    \ then take the lower half.\n        std::vector<int> owner(k,-1);std::vector<U>\
    \ baskets(k);U top=0;\n        auto pack=[&](auto&rec,unsigned j,unsigned pos)->void{\n\
    \            if(j==trees.size()){auto sorted=baskets;std::sort(sorted.begin(),sorted.end());top=std::max(top,std::accumulate(sorted.begin(),sorted.begin()+k/2,0u));return;}\n\
    \            if(pos==k){rec(rec,j+1,0);return;}\n            if(owner[pos]!=-1){rec(rec,j,pos+1);return;}\n\
    \            U remain=trees[j];for(unsigned i=0;i<pos;++i)if(owner[i]==int(j))remain-=baskets[i];\n\
    \            rec(rec,j,pos+1);\n            for(U z=1;z<=remain;++z){owner[pos]=int(j);baskets[pos]=z;rec(rec,j,pos+1);}\n\
    \            owner[pos]=-1;baskets[pos]=0;\n        };\n        if(rep<140){pack(pack,0,0);ck(after_ceding_largest_baskets(trees,k)==top);}\n\
    \        std::vector<std::uint8_t> plates(rnd(5));for(auto& x:plates)x=rnd(4);\n\
    \        std::map<std::vector<std::uint8_t>,long double> memo;\n        auto expect=[&](auto&rec,std::vector<std::uint8_t>\
    \ v)->long double{\n            if(auto it=memo.find(v);it!=memo.end())return\
    \ it->second;\n            unsigned active=0;long double s=v.size();auto old=v;\n\
    \            for(auto& x:v)if(x){++active;--x;s+=rec(rec,v);++x;}\n          \
    \  return memo[old]=active?s/active:0;\n        };\n        ck(std::abs(expected_plate_draws(plates)-expect(expect,plates))<1e-12L);\n\
    \        std::vector<U> a(1+rnd(5));for(auto& x:a)x=rnd(6);U c1=rnd(7),c2=rnd(7);\n\
    \        auto actual=paired_increment_equalization(a,c1,c2);\n        // For each\
    \ target, enumerate all distinct pairings of the outstanding unit increments.\n\
    \        L ans=~L(0);std::map<std::vector<U>,L> prices;\n        auto pay=[&](auto&rec,std::vector<U>\
    \ need)->L{\n            std::sort(need.begin(),need.end());if(!need.back())return\
    \ 0;\n            if(auto it=prices.find(need);it!=prices.end())return it->second;\n\
    \            auto saved=need;--need.back();L b=c1+rec(rec,need);\n           \
    \ for(unsigned i=0;i+1<need.size();++i)if(need[i] && (i==0 || need[i]!=need[i-1])){--need[i];b=std::min(b,c2+rec(rec,need));++need[i];}\n\
    \            return prices[saved]=b;\n        };\n        // Small values: after\
    \ T=2*max(a)+2, either all deficits are balanced or n<=2.\n        unsigned mx=*std::max_element(a.begin(),a.end());\n\
    \        for(unsigned t=mx;t<=2*mx+2;++t){auto deficits=a;for(auto& x:deficits)x=t-x;ans=std::min(ans,pay(pay,deficits));}\n\
    \        ck(actual.first==ans && actual.second>=mx);\n        auto deficits=a;for(auto&\
    \ x:deficits)x=static_cast<U>(actual.second)-x;\n        ck(pay(pay,deficits)==actual.first);\n\
    \        std::vector<L> len(rnd(5));for(auto& x:len)x=rnd(13);\n        auto vals=len;vals.erase(std::remove(vals.begin(),vals.end(),0),vals.end());\n\
    \        for(U step=1;!vals.empty();++step){auto it=std::max_element(vals.begin(),vals.end());auto\
    \ left=(*it-1)/2,right=*it/2;vals.erase(it);if(left)vals.push_back(left);if(right)vals.push_back(right);\n\
    \            ck(kth_largest_midpoint_split(len,step)==std::pair{right,left});\n\
    \        }ck(!kth_largest_midpoint_split(len,std::accumulate(len.begin(),len.end(),L{1})));\n\
    \        n=1+rnd(6);std::vector<std::pair<U,U>> levels(n);for(auto& [x,y]:levels){x=rnd(2*n+1);y=rnd(2*n+1);}\n\
    \        std::vector<U> power(n+1,1);for(U i=0;i<n;++i)power[i+1]=3*power[i];\n\
    \        std::vector<int> distance(power[n],-1);std::queue<U> qu;qu.push(0);distance[0]=0;\n\
    \        while(!qu.empty()){auto t=qu.front();qu.pop();unsigned s=0;for(unsigned\
    \ i=0;i<n;++i)s+=t/power[i]%3;\n            for(unsigned i=0;i<n;++i)for(unsigned\
    \ mode=1;mode<=2;++mode){U before=t/power[i]%3,gate=mode==1?levels[i].first:levels[i].second;\n\
    \                if(before>=mode||s<gate)continue;\n                auto to=t+(mode-before)*power[i];if(distance[to]==-1){distance[to]=distance[t]+1;qu.push(to);}\n\
    \            }\n        }auto plan=two_star_route(levels);ck(bool(plan)==(distance.back()>=0));\n\
    \        if(plan){ck(int(plan->size())==distance.back());U stars=0;std::vector<U>\
    \ state(n);for(auto [j,mode]:*plan){ck(j<n && (mode==1 || mode==2) && state[j]<mode\
    \ && stars>=(mode==1?levels[j].first:levels[j].second));stars+=mode-state[j];state[j]=mode;}ck(stars==2*n);}\n\
    \        n=rnd(5);std::vector<U> motes(n);for(auto& x:motes)x=1+rnd(6);U initial=1+rnd(5);\n\
    \        // Shortest-path closure on masses and explicit unabsorbed-index subsets;\n\
    \        // added particles need only be considered in [1,s), one edge per mass.\n\
    \        U limit=7;std::vector<int> costs((1u<<n)*(limit+1),9999);\n        using\
    \ S=std::tuple<int,U,U>;std::priority_queue<S,std::vector<S>,std::greater<>> pq;\n\
    \        auto put=[&](int d,U mask,U mass){mass=std::min(mass,limit);auto& old=costs[mask*(limit+1)+mass];if(d<old){old=d;pq.emplace(d,mask,mass);}};\n\
    \        put(0,(1u<<n)-1,initial);unsigned exact=~0u;\n        while(!pq.empty()){auto\
    \ [d,mask,s]=pq.top();pq.pop();if(d!=costs[mask*(limit+1)+s])continue;if(!mask){exact=d;break;}\n\
    \            for(unsigned i=0;i<n;++i)if(mask>>i&1){auto t=mask^(1u<<i);put(d+1,t,s);if(motes[i]<s)put(d,t,s+motes[i]);}\n\
    \            for(U x=1;x<s;++x)put(d+1,mask,s+x);\n        }ck(mote_edit_count(initial,motes)==exact);\n\
    \    }\n    std::vector<PerishableLot> huge{ {0,UINT64_MAX,UINT64_MAX},{UINT64_MAX,UINT64_MAX,1}\
    \ };ck(consume_perishable_lots(huge)==UINT64_MAX);\n    std::vector<U> a{0,UINT32_MAX,UINT32_MAX};auto\
    \ [price,target]=paired_increment_equalization(a,100,1);ck(target==2*L(UINT32_MAX)&&price==2*L(UINT32_MAX));\n\
    \    std::vector<L> l{UINT64_MAX};auto split=kth_largest_midpoint_split(l,UINT64_MAX);ck(split\
    \ && split->first==0 && split->second==0);\n    std::vector<std::uint8_t> big(300,3);auto\
    \ expected=expected_plate_draws(big);ck(expected>900 && expected<5000);\n    std::cout<<checks<<\"\
    \ independent and boundary checks passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/GuestHeightPairing.hpp\"\n#include \"daily/algorithm/PerishableLotConsumption.hpp\"\
    \n#include \"daily/algorithm/CededBerryBaskets.hpp\"\n#include \"daily/algorithm/UniformPlateDepletion.hpp\"\
    \n#include \"daily/algorithm/PairedOrSingleIncrements.hpp\"\n#include \"daily/algorithm/LargestMidpointSplits.hpp\"\
    \n#include \"daily/algorithm/TwoStarUnlockCompletion.hpp\"\n#include \"daily/algorithm/AbsorbOrEditMotes.hpp\"\
    \n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cmath>\n\
    #include <iostream>\n#include <map>\n#include <numeric>\n#include <queue>\n#include\
    \ <random>\n#include <set>\n#include <tuple>\nusing namespace eez::daily;\nusing\
    \ U=std::uint32_t;using L=std::uint64_t;\nint main(){\n    int checks=0;auto ck=[&](bool\
    \ s){assert(s);++checks;};std::mt19937 gen(711077);\n    auto rnd=[&](unsigned\
    \ b){return static_cast<unsigned>(gen()%b);};\n    for(unsigned rep=0;rep<460;++rep){\n\
    \        unsigned n=2*rnd(4)+1,m=1+rnd(4);std::vector<std::int32_t> heights(n),guests(m);\n\
    \        for(auto&x:heights)x=int(rnd(22))-10;\n        for(auto&x:guests)x=int(rnd(22))-10;\n\
    \        auto result=best_guest_height_pair(heights,guests);int best=10000;\n\
    \        std::vector<int> guest_cost;\n        for(auto g:guests){\n         \
    \   auto extended=heights;extended.push_back(g);auto solve=[&](auto&rec,unsigned\
    \ mask)->int{\n                if(!mask)return 0;\n                auto first=std::countr_zero(mask);mask^=1u<<first;int\
    \ optimum=10000;\n                for(unsigned j=0;j<extended.size();++j)if(mask>>j&1)optimum=std::min(optimum,rec(rec,mask^(1u<<j))+std::abs(extended[first]-extended[j]));\n\
    \                return optimum;\n            };\n            auto x=solve(solve,(1u<<(n+1))-1);guest_cost.push_back(x);best=std::min(best,x);\n\
    \        }ck(result && int(result->first)==best && guest_cost[result->second]==best);\n\
    \        std::vector<PerishableLot> lots;std::vector<std::pair<U,U>> apples;\n\
    \        for(unsigned i=0,c=rnd(5);i<c;++i){U s=rnd(6),e=s+rnd(4),v=rnd(3);lots.push_back({s,e,v});for(U\
    \ j=0;j<v;++j)apples.emplace_back(s,e);}\n        auto eat=[&](auto&rec,unsigned\
    \ day,unsigned active)->unsigned{\n            if(day==9)return 0;\n         \
    \   auto b=rec(rec,day+1,active);\n            for(unsigned i=0;i<apples.size();++i)if(!(active>>i&1)&&apples[i].first<=day&&day<apples[i].second)b=std::max(b,1+rec(rec,day+1,active|(1u<<i)));\n\
    \            return b;\n        };\n        ck(consume_perishable_lots(lots)==eat(eat,0,0));\n\
    \        std::vector<U> trees(1+rnd(3));for(auto& x:trees)x=rnd(7);unsigned k=2+2*rnd(3);\n\
    \        // Assign every unit berry to a basket of its own tree, or leave it,\
    \ then take the lower half.\n        std::vector<int> owner(k,-1);std::vector<U>\
    \ baskets(k);U top=0;\n        auto pack=[&](auto&rec,unsigned j,unsigned pos)->void{\n\
    \            if(j==trees.size()){auto sorted=baskets;std::sort(sorted.begin(),sorted.end());top=std::max(top,std::accumulate(sorted.begin(),sorted.begin()+k/2,0u));return;}\n\
    \            if(pos==k){rec(rec,j+1,0);return;}\n            if(owner[pos]!=-1){rec(rec,j,pos+1);return;}\n\
    \            U remain=trees[j];for(unsigned i=0;i<pos;++i)if(owner[i]==int(j))remain-=baskets[i];\n\
    \            rec(rec,j,pos+1);\n            for(U z=1;z<=remain;++z){owner[pos]=int(j);baskets[pos]=z;rec(rec,j,pos+1);}\n\
    \            owner[pos]=-1;baskets[pos]=0;\n        };\n        if(rep<140){pack(pack,0,0);ck(after_ceding_largest_baskets(trees,k)==top);}\n\
    \        std::vector<std::uint8_t> plates(rnd(5));for(auto& x:plates)x=rnd(4);\n\
    \        std::map<std::vector<std::uint8_t>,long double> memo;\n        auto expect=[&](auto&rec,std::vector<std::uint8_t>\
    \ v)->long double{\n            if(auto it=memo.find(v);it!=memo.end())return\
    \ it->second;\n            unsigned active=0;long double s=v.size();auto old=v;\n\
    \            for(auto& x:v)if(x){++active;--x;s+=rec(rec,v);++x;}\n          \
    \  return memo[old]=active?s/active:0;\n        };\n        ck(std::abs(expected_plate_draws(plates)-expect(expect,plates))<1e-12L);\n\
    \        std::vector<U> a(1+rnd(5));for(auto& x:a)x=rnd(6);U c1=rnd(7),c2=rnd(7);\n\
    \        auto actual=paired_increment_equalization(a,c1,c2);\n        // For each\
    \ target, enumerate all distinct pairings of the outstanding unit increments.\n\
    \        L ans=~L(0);std::map<std::vector<U>,L> prices;\n        auto pay=[&](auto&rec,std::vector<U>\
    \ need)->L{\n            std::sort(need.begin(),need.end());if(!need.back())return\
    \ 0;\n            if(auto it=prices.find(need);it!=prices.end())return it->second;\n\
    \            auto saved=need;--need.back();L b=c1+rec(rec,need);\n           \
    \ for(unsigned i=0;i+1<need.size();++i)if(need[i] && (i==0 || need[i]!=need[i-1])){--need[i];b=std::min(b,c2+rec(rec,need));++need[i];}\n\
    \            return prices[saved]=b;\n        };\n        // Small values: after\
    \ T=2*max(a)+2, either all deficits are balanced or n<=2.\n        unsigned mx=*std::max_element(a.begin(),a.end());\n\
    \        for(unsigned t=mx;t<=2*mx+2;++t){auto deficits=a;for(auto& x:deficits)x=t-x;ans=std::min(ans,pay(pay,deficits));}\n\
    \        ck(actual.first==ans && actual.second>=mx);\n        auto deficits=a;for(auto&\
    \ x:deficits)x=static_cast<U>(actual.second)-x;\n        ck(pay(pay,deficits)==actual.first);\n\
    \        std::vector<L> len(rnd(5));for(auto& x:len)x=rnd(13);\n        auto vals=len;vals.erase(std::remove(vals.begin(),vals.end(),0),vals.end());\n\
    \        for(U step=1;!vals.empty();++step){auto it=std::max_element(vals.begin(),vals.end());auto\
    \ left=(*it-1)/2,right=*it/2;vals.erase(it);if(left)vals.push_back(left);if(right)vals.push_back(right);\n\
    \            ck(kth_largest_midpoint_split(len,step)==std::pair{right,left});\n\
    \        }ck(!kth_largest_midpoint_split(len,std::accumulate(len.begin(),len.end(),L{1})));\n\
    \        n=1+rnd(6);std::vector<std::pair<U,U>> levels(n);for(auto& [x,y]:levels){x=rnd(2*n+1);y=rnd(2*n+1);}\n\
    \        std::vector<U> power(n+1,1);for(U i=0;i<n;++i)power[i+1]=3*power[i];\n\
    \        std::vector<int> distance(power[n],-1);std::queue<U> qu;qu.push(0);distance[0]=0;\n\
    \        while(!qu.empty()){auto t=qu.front();qu.pop();unsigned s=0;for(unsigned\
    \ i=0;i<n;++i)s+=t/power[i]%3;\n            for(unsigned i=0;i<n;++i)for(unsigned\
    \ mode=1;mode<=2;++mode){U before=t/power[i]%3,gate=mode==1?levels[i].first:levels[i].second;\n\
    \                if(before>=mode||s<gate)continue;\n                auto to=t+(mode-before)*power[i];if(distance[to]==-1){distance[to]=distance[t]+1;qu.push(to);}\n\
    \            }\n        }auto plan=two_star_route(levels);ck(bool(plan)==(distance.back()>=0));\n\
    \        if(plan){ck(int(plan->size())==distance.back());U stars=0;std::vector<U>\
    \ state(n);for(auto [j,mode]:*plan){ck(j<n && (mode==1 || mode==2) && state[j]<mode\
    \ && stars>=(mode==1?levels[j].first:levels[j].second));stars+=mode-state[j];state[j]=mode;}ck(stars==2*n);}\n\
    \        n=rnd(5);std::vector<U> motes(n);for(auto& x:motes)x=1+rnd(6);U initial=1+rnd(5);\n\
    \        // Shortest-path closure on masses and explicit unabsorbed-index subsets;\n\
    \        // added particles need only be considered in [1,s), one edge per mass.\n\
    \        U limit=7;std::vector<int> costs((1u<<n)*(limit+1),9999);\n        using\
    \ S=std::tuple<int,U,U>;std::priority_queue<S,std::vector<S>,std::greater<>> pq;\n\
    \        auto put=[&](int d,U mask,U mass){mass=std::min(mass,limit);auto& old=costs[mask*(limit+1)+mass];if(d<old){old=d;pq.emplace(d,mask,mass);}};\n\
    \        put(0,(1u<<n)-1,initial);unsigned exact=~0u;\n        while(!pq.empty()){auto\
    \ [d,mask,s]=pq.top();pq.pop();if(d!=costs[mask*(limit+1)+s])continue;if(!mask){exact=d;break;}\n\
    \            for(unsigned i=0;i<n;++i)if(mask>>i&1){auto t=mask^(1u<<i);put(d+1,t,s);if(motes[i]<s)put(d,t,s+motes[i]);}\n\
    \            for(U x=1;x<s;++x)put(d+1,mask,s+x);\n        }ck(mote_edit_count(initial,motes)==exact);\n\
    \    }\n    std::vector<PerishableLot> huge{ {0,UINT64_MAX,UINT64_MAX},{UINT64_MAX,UINT64_MAX,1}\
    \ };ck(consume_perishable_lots(huge)==UINT64_MAX);\n    std::vector<U> a{0,UINT32_MAX,UINT32_MAX};auto\
    \ [price,target]=paired_increment_equalization(a,100,1);ck(target==2*L(UINT32_MAX)&&price==2*L(UINT32_MAX));\n\
    \    std::vector<L> l{UINT64_MAX};auto split=kth_largest_midpoint_split(l,UINT64_MAX);ck(split\
    \ && split->first==0 && split->second==0);\n    std::vector<std::uint8_t> big(300,3);auto\
    \ expected=expected_plate_draws(big);ck(expected>900 && expected<5000);\n    std::cout<<checks<<\"\
    \ independent and boundary checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/GuestHeightPairing.hpp
  - daily/algorithm/PerishableLotConsumption.hpp
  - daily/algorithm/CededBerryBaskets.hpp
  - daily/algorithm/UniformPlateDepletion.hpp
  - daily/algorithm/PairedOrSingleIncrements.hpp
  - daily/algorithm/LargestMidpointSplits.hpp
  - daily/algorithm/TwoStarUnlockCompletion.hpp
  - daily/algorithm/AbsorbOrEditMotes.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_04.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_04.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_04.cpp
- /library/tests/multiset_expansion_04.cpp.html
title: tests/multiset_expansion_04.cpp
---
