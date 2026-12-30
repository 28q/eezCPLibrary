---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AppendCopyUnitEdit.hpp
    title: "\u9014\u4E2D\u306E\u5024\u3092\u4E00\u5EA6\u30B3\u30D4\u30FC\u3057\u3066\
      \u672B\u5C3E\u306B\u8FFD\u52A0\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BandedWalkCornerFlips.hpp
    title: "\u96A3\u63A5\u5DEE\xB11\u30FB\u5404\u70B9\u4E0A\u4E0B\u9650\u4ED8\u304D\
      \u306E\u5C40\u6240\u6975\u5024\u53CD\u8EE2\u306B\u3088\u308B\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/CircularUnitArcIncrements.hpp
    title: "\u5186\u74B0\u4E0A\u306E\u4EFB\u610F\u306E\u9023\u7D9A\u5F27\u306B 1 \u3092\
      \u52A0\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DecimalThreeWindowTurns.hpp
    title: "\u9577\u30551\u301C3\u306E\u533A\u9593\u3078\u306E mod 10 \u306E\u540C\
      \u6642\xB11\u306B\u3088\u308B\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/DifferentNeighborsBitFlip.hpp
    title: "\u5DE6\u53F3\u306E\u5024\u304C\u7570\u306A\u308B\u3068\u304D\u3060\u3051\
      \u4E2D\u592E\u3092\u53CD\u8EE2\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EnclosedRunInversion.hpp
    title: "\u4E21\u7AEF\u306B\u89E6\u308C\u306A\u3044\u6975\u5927\u540C\u5024\u533A\
      \u9593\u306E\u30D3\u30C3\u30C8\u53CD\u8EE2\u306B\u3088\u308B\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/FixedRampWindowStamps.hpp
    title: "\u56FA\u5B9A\u5E45\u306E\u533A\u9593\u306B 1,2,\u2026,K \u3092\u8DB3\u3059"
  - icon: ':warning:'
    path: daily/algorithm/MultiseedLineBroadcast.hpp
    title: "\u8907\u6570\u521D\u671F1\u304B\u3089\u96A3\u63A50\u3092\u540C\u6642\u306B\
      1\u306B\u3059\u308B\u6700\u5C0F\u64CD\u4F5C\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/NeighborSupportedGrowth.hpp
    title: "\u96A3\u63A5\u3059\u308B\u5024\u304C\u81EA\u8EAB\u4EE5\u4E0A\u306E\u4F4D\
      \u7F6E\u3060\u3051\u306B1\u3092\u52A0\u7B97\u3059\u308B\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/SaturatingAdjacentAbsorption.hpp
    title: "\u96A3\u63A5\u3059\u308B (x,y) \u306E max(0,x\u2212y) \u307E\u305F\u306F\
      \ max(0,y\u2212x) \u3078\u306E\u7E2E\u7D04"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/AppendCopyUnitEdit.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AppendCopyUnitEdit.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nstruct AppendCopyEditAnswer{std::int64_t moves;std::size_t source;int value_when_copied;};\n\
    // One appended copy is compulsory; all other moves +/-1 at one position.\ninline\
    \ std::optional<AppendCopyEditAnswer> append_copy_unit_edit(\n        std::span<const\
    \ int> p,std::span<const int> q){\n    const auto n=p.size();if(!n || q.empty()\
    \ || q.size()-1!=n)return std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    auto dist=[](int a,int b){return\
    \ a>b?std::int64_t(a)-b:std::int64_t(b)-a;};\n    std::int64_t sum=1,extra=std::numeric_limits<std::int64_t>::max();std::size_t\
    \ id=0;int value=0;\n    for(std::size_t i=0;i<n;++i){\n        sum+=dist(p[i],q[i]);\n\
    \        const auto x=std::clamp(q.back(),std::min(p[i],q[i]),std::max(p[i],q[i]));\n\
    \        if(auto c=dist(x,q.back());c<extra){extra=c;id=i;value=x;}\n    }\n \
    \   // n<=INT_MAX; even 1+(n+1)*UINT32_MAX fits int64_t for 32-bit int.\n    return\
    \ AppendCopyEditAnswer{sum+extra,id,value};\n}\n}  // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/BandedWalkCornerFlips.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BandedWalkCornerFlips.hpp.html\n\
    #line 10 \"daily/algorithm/BandedWalkCornerFlips.hpp\"\n\nnamespace eez::daily\
    \ {\n// A corner height between equal neighbors is reflected by +/-2; all heights\n\
    // must stay within the closed per-position corridor [low[i],high[i]].\ninline\
    \ std::optional<std::int64_t> banded_walk_corner_flip_distance(\n        std::span<const\
    \ int> p,std::span<const int> q,std::span<const int> low,std::span<const int>\
    \ high){\n    const auto n=p.size();if(n!=q.size() || n!=low.size() || n!=high.size())return\
    \ std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    if(n && (p.front()!=q.front() || p.back()!=q.back()))return\
    \ std::nullopt;\n    auto absdiff=[](int a,int b){return a>b?std::int64_t(a)-b:std::int64_t(b)-a;};\n\
    \    std::int64_t moves=0;\n    for(std::size_t i=0;i<n;++i){\n        if(std::min(p[i],q[i])<low[i]\
    \ || std::max(p[i],q[i])>high[i])return std::nullopt;\n        if(i && (absdiff(p[i],p[i-1])!=1\
    \ || absdiff(q[i],q[i-1])!=1))return std::nullopt;\n        moves+=absdiff(p[i],q[i])/2;\n\
    \    }\n    return moves;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/CircularUnitArcIncrements.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularUnitArcIncrements.hpp.html\n\
    #line 10 \"daily/algorithm/CircularUnitArcIncrements.hpp\"\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct CircularUnitArc {std::size_t\
    \ start,length;std::int64_t times;};\nstruct CircularUnitArcAnswer {std::int64_t\
    \ moves;std::vector<CircularUnitArc> arcs;};\n// A move increments one contiguous\
    \ nonempty circular arc, visiting no site twice.\ninline std::optional<CircularUnitArcAnswer>\
    \ circular_unit_arc_increments(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    const auto n=p.size();if(q.size()!=n)return std::nullopt;\n  \
    \  if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    CircularUnitArcAnswer ans{0,{}};if(!n)return ans;\n\
    \    std::vector<std::pair<std::size_t,std::int64_t>> starts,ends;\n    const\
    \ auto last=std::int64_t(q.back())-p.back();auto prev=last;\n    std::int64_t\
    \ rises=0,peak=0;\n    for(std::size_t i=0;i<n;++i){\n        const auto h=std::int64_t(q[i])-p[i];if(h<0)return\
    \ std::nullopt;\n        peak=std::max(peak,h);const auto diff=h-prev;prev=h;\n\
    \        if(diff>0){rises+=diff;starts.emplace_back(i,diff);}\n        if(diff<0)ends.emplace_back(i,-diff);\n\
    \    }\n    ans.moves=std::max(peak,rises);const auto full=ans.moves-rises;\n\
    \    if(full)ans.arcs.push_back({0,n,full});\n    if(!rises)return ans;\n    //\
    \ Before site zero, the FIFO of currently open arcs has last-full tokens.\n  \
    \  auto skip=(rises-(last-full))%rises;\n    std::size_t j=0;while(skip>=starts[j].second){skip-=starts[j].second;++j;}\n\
    \    auto remaining=starts[j].second-skip;\n    for(auto [end,c]:ends){\n    \
    \    while(c){\n            const auto take=std::min(c,remaining);const auto begin=starts[j].first;\n\
    \            const auto length=end>begin?end-begin:n-(begin-end);\n          \
    \  ans.arcs.push_back({begin,length,take});c-=take;remaining-=take;\n        \
    \    if(!remaining){if(++j==starts.size())j=0;remaining=starts[j].second;}\n \
    \       }\n    }\n    return ans;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/DecimalThreeWindowTurns.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DecimalThreeWindowTurns.hpp.html\n\
    #line 4 \"daily/algorithm/DecimalThreeWindowTurns.hpp\"\n#include <array>\n#line\
    \ 11 \"daily/algorithm/DecimalThreeWindowTurns.hpp\"\n\nnamespace eez::daily {\n\
    // Independently select any interval of length 1, 2, or 3; advance or retreat\n\
    // every palette index on that interval by one modulo ten.\ninline std::optional<std::int64_t>\
    \ decimal_three_window_turns(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    const auto n=p.size();if(n!=q.size())return std::nullopt;\n  \
    \  if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    constexpr auto inf=std::numeric_limits<std::int64_t>::max()/4;\n\
    \    using Table=std::array<std::array<std::int64_t,10>,10>;\n    auto blank=[&](){Table\
    \ x;for(auto& row:x)row.fill(inf);return x;};\n    auto price=[](int r){return\
    \ std::min(r,10-r);};\n    auto dp=blank();dp[0][0]=0;\n    for(std::size_t i=0;i<n;++i){\n\
    \        if(p[i]<0 || p[i]>=10 || q[i]<0 || q[i]>=10)return std::nullopt;\n  \
    \      auto after=blank();\n        // Free the point-turn variable via a distance\
    \ transform on the 10-cycle.\n        auto one=dp;\n        for(int b=0;b<10;++b){\n\
    \            for(int a=0;a<20;++a)one[(a+1)%10][b]=std::min(one[(a+1)%10][b],one[a%10][b]+1);\n\
    \            for(int a=20;a>0;--a)one[(a-1)%10][b]=std::min(one[(a-1)%10][b],one[a%10][b]+1);\n\
    \        }\n        const int d=(q[i]-p[i]+10)%10;\n        for(int b=0;b<10;++b)for(int\
    \ y=0;y<(i+1<n?10:1);++y)for(int z=0;z<(i+2<n?10:1);++z){\n            auto& cell=after[(b+y+z)%10][z];\n\
    \            cell=std::min(cell,one[(d-y-z+20)%10][b]+price(y)+price(z));\n  \
    \      }\n        dp=after;\n    }\n    return dp[0][0];\n}\n}  // namespace eez::daily\n\
    #line 2 \"daily/algorithm/DifferentNeighborsBitFlip.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DifferentNeighborsBitFlip.hpp.html\n\
    #line 9 \"daily/algorithm/DifferentNeighborsBitFlip.hpp\"\n\nnamespace eez::daily\
    \ {\n// An interior bit can be flipped iff its left and right neighbors disagree.\n\
    inline std::optional<std::int64_t> different_neighbors_bit_flip_distance(\n  \
    \      std::span<const int> p,std::span<const int> q){\n    const auto n=p.size();if(n!=q.size())return\
    \ std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    std::int64_t flow=0,ans=0;\n    for(std::size_t i=0;i<n;++i){\n\
    \        if((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1))return std::nullopt;\n\
    \        if(i){flow+=int(p[i]!=p[i-1])-int(q[i]!=q[i-1]);ans+=flow<0?-flow:flow;}\n\
    \    }\n    if(flow || (n && p.front()!=q.front()))return std::nullopt;\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/EnclosedRunInversion.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/EnclosedRunInversion.hpp.html\n\
    #line 8 \"daily/algorithm/EnclosedRunInversion.hpp\"\n\nnamespace eez::daily {\n\
    // Complement an entire maximal binary run only if it has neighbors on both sides.\n\
    inline std::optional<std::vector<std::pair<std::size_t,std::size_t>>> enclosed_run_inversion(\n\
    \        std::span<const int> p,std::span<const int> q){\n    const auto n=p.size();if(q.size()!=n)return\
    \ std::nullopt;\n    for(std::size_t i=0;i<n;++i)if((p[i]!=0 && p[i]!=1)||(q[i]!=0\
    \ && q[i]!=1))return std::nullopt;\n    if(n && (p.front()!=q.front() || p.back()!=q.back()))return\
    \ std::nullopt;\n    std::vector<std::pair<std::size_t,std::size_t>> out;std::size_t\
    \ open=n;\n    for(std::size_t i=1;i<n;++i){\n        const bool a=p[i]!=p[i-1],\
    \ b=q[i]!=q[i-1];\n        if(b){if(!a || open!=n)return std::nullopt;}\n    \
    \    else if(a){\n            if(open==n)open=i;\n            else{out.emplace_back(open,i);open=n;}\n\
    \        }\n    }\n    return open==n?std::optional{out}:std::nullopt;\n}\n} \
    \ // namespace eez::daily\n#line 2 \"daily/algorithm/FixedRampWindowStamps.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedRampWindowStamps.hpp.html\n\
    #line 11 \"daily/algorithm/FixedRampWindowStamps.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RampWindowAnswer {std::int64_t moves;std::vector<std::int64_t> times;};\n\
    enum class RampGoal {exact,at_least};\n// Every full width-k stamp adds [1,2,...,k]\
    \ in that order.\ninline std::optional<RampWindowAnswer> fixed_ramp_window_stamps(\n\
    \        std::span<const int> p,std::span<const int> q,std::size_t k,RampGoal\
    \ goal=RampGoal::exact){\n    const auto n=p.size();if(q.size()!=n || !k)return\
    \ std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    RampWindowAnswer a{0,std::vector<std::int64_t>(n)};\n\
    \    if(k>n){for(std::size_t i=0;i<n;++i)if(goal==RampGoal::exact?p[i]!=q[i]:p[i]<q[i])return\
    \ std::nullopt;return a;}\n    std::int64_t height=0,slope=0;\n    if(goal==RampGoal::exact){\n\
    \        for(std::size_t i=0;i<n;++i){\n            if(i>=k){const auto done=a.times[i-k];height-=done*std::int64_t(k);slope-=done;}\n\
    \            height+=slope;\n            const auto need=std::int64_t(q[i])-p[i]-height;\n\
    \            if(need<0 || (need && i>n-k))return std::nullopt;\n            a.times[i]=need;a.moves+=need;height+=need;slope+=need;\n\
    \        }\n    }else{\n        for(std::size_t i=n;i--;){\n            const\
    \ auto left=i+1>=k?i+1-k:0;const auto width=std::int64_t(i-left+1);\n        \
    \    const auto need=std::int64_t(q[i])-p[i]-height;\n            if(need>0){\n\
    \                const auto count=(need+width-1)/width;a.times[left]+=count;\n\
    \                a.moves+=count;height+=width*count;slope+=count;\n          \
    \  }\n            height-=slope;slope-=a.times[i];\n        }\n    }\n    return\
    \ a;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/MultiseedLineBroadcast.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MultiseedLineBroadcast.hpp.html\n\
    #line 12 \"daily/algorithm/MultiseedLineBroadcast.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct LineBroadcastRoot{std::size_t index,left_cells,right_cells;bool left_first;};\n\
    struct LineBroadcastAnswer{std::size_t rounds;std::vector<LineBroadcastRoot> seeds;};\n\
    // In one round, each previously active site may activate at most one neighbor.\n\
    // No initial seeds can be removed; holes in the target cannot be traversed.\n\
    inline std::optional<LineBroadcastAnswer> multiseed_line_broadcast(\n        std::span<const\
    \ int> p,std::span<const int> q){\n    const auto n=p.size();if(n!=q.size())return\
    \ std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max())/2)throw\
    \ std::length_error(\"sequence too long\");\n    struct Component{std::size_t\
    \ l,r;std::vector<std::size_t> seeds;};\n    std::vector<Component> comps;\n \
    \   for(std::size_t i=0;i<n;++i){\n        if((p[i]!=0 && p[i]!=1)||(q[i]!=0 &&\
    \ q[i]!=1)||p[i]>q[i])return std::nullopt;\n        if(!q[i])continue;\n     \
    \   if(!i || !q[i-1])comps.push_back({i,i+1,{}});\n        comps.back().r=i+1;if(p[i])comps.back().seeds.push_back(i);\n\
    \    }\n    for(const auto& c:comps)if(c.seeds.empty())return std::nullopt;\n\
    \    auto feasible=[&](std::size_t T,std::vector<LineBroadcastRoot>* output){\n\
    \        const auto short_arm=T?T-1:0;\n        auto left=[&](int side){return\
    \ side==0?T:short_arm;};\n        auto right=[&](int side){return side==1?T:short_arm;};\n\
    \        for(const auto& c:comps){\n            const auto& s=c.seeds;const auto\
    \ z=s.size();\n            std::vector<std::array<int,2>> par;\n            if(output)par.resize(z);\n\
    \            std::array<bool,2> can{left(0)>=s[0]-c.l,left(1)>=s[0]-c.l};\n  \
    \          for(std::size_t j=1;j<z;++j){\n                std::array<bool,2> next{};\n\
    \                for(int side:{0,1})for(int old:{0,1}){\n                    if(can[old]\
    \ && right(old)+left(side)>=s[j]-s[j-1]-1){\n                        next[side]=true;if(output)par[j][side]=old;break;\n\
    \                    }\n                }\n                can=next;\n       \
    \     }\n            int last=-1;for(int a:{0,1})if(can[a] && right(a)>=c.r-1-s.back())last=a;\n\
    \            if(last<0)return false;\n            if(!output)continue;\n     \
    \       std::vector<int> side(z);side.back()=last;\n            for(std::size_t\
    \ j=z-1;j>0;--j)side[j-1]=par[j][side[j]];\n            const auto k=output->size();\n\
    \            for(std::size_t j=0;j<z;++j)output->push_back({s[j],0,0,side[j]==0});\n\
    \            (*output)[k].left_cells=s[0]-c.l;(*output)[k+z-1].right_cells=c.r-1-s.back();\n\
    \            for(std::size_t j=1;j<z;++j){\n                const auto gap=s[j]-s[j-1]-1,a=std::min(gap,right(side[j-1]));\n\
    \                (*output)[k+j-1].right_cells=a;(*output)[k+j].left_cells=gap-a;\n\
    \            }\n        }\n        return true;\n    };\n    std::size_t lo=0,hi=n;\n\
    \    while(lo<hi){const auto m=lo+(hi-lo)/2;if(feasible(m,nullptr))hi=m;else lo=m+1;}\n\
    \    LineBroadcastAnswer a{lo,{}};(void)feasible(lo,&a.seeds);return a;\n}\n}\
    \  // namespace eez::daily\n#line 2 \"daily/algorithm/NeighborSupportedGrowth.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSupportedGrowth.hpp.html\n\
    #line 10 \"daily/algorithm/NeighborSupportedGrowth.hpp\"\n\nnamespace eez::daily\
    \ {\n// Increment i iff it has an immediate neighbor j with A[j]>=A[i] at that\
    \ time.\ninline std::optional<std::int64_t> neighbor_supported_growth(\n     \
    \   std::span<const int> p,std::span<const int> q){\n    if(p.size()!=q.size())return\
    \ std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    std::int64_t moves=0;\n    for(std::size_t\
    \ i=0;i<p.size();++i){\n        if(q[i]<p[i])return std::nullopt;\n        if(q[i]==p[i])continue;\n\
    \        const auto floor=std::int64_t(q[i])-1;\n        if((!i || q[i-1]<floor)\
    \ && (i+1==p.size() || q[i+1]<floor))return std::nullopt;\n        moves+=std::int64_t(q[i])-p[i];\n\
    \    }\n    return moves;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/SaturatingAdjacentAbsorption.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SaturatingAdjacentAbsorption.hpp.html\n\
    #line 4 \"daily/algorithm/SaturatingAdjacentAbsorption.hpp\"\n#include <bit>\n\
    #line 12 \"daily/algorithm/SaturatingAdjacentAbsorption.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct SaturatingAbsorbStep{std::size_t left,split,right;bool left_eats;int\
    \ result;};\n// Choose adjacent items x,y; either may eat the other and becomes\
    \ max(0,x-y).\n// Witness indices are ORIGINAL adjacent spans [left,split), [split,right).\n\
    inline std::optional<std::vector<SaturatingAbsorbStep>> saturating_adjacent_absorption(\n\
    \        std::span<const int> p,std::span<const int> q){\n    const auto n=p.size(),m=q.size();\n\
    \    if(n>64)throw std::length_error(\"saturating absorption supports at most\
    \ 64 positions\");\n    for(int v:p){if(v<0)return std::nullopt;if(v>63)throw\
    \ std::length_error(\"initial level exceeds 63\");}\n    for(int v:q)if(v<0 ||\
    \ v>63)return std::nullopt;\n    if(m>n || (!m && n))return std::nullopt;\n  \
    \  using Mask=std::uint64_t;const auto w=n+1;\n    std::vector<Mask> dp(w*w);\n\
    \    auto cell=[&](std::size_t l,std::size_t r)->Mask&{return dp[l*w+r];};\n \
    \   for(std::size_t i=0;i<n;++i)cell(i,i+1)=Mask(1)<<p[i];\n    for(std::size_t\
    \ len=2;len<=n;++len)for(std::size_t l=0;l+len<=n;++l){\n        const auto r=l+len;Mask\
    \ mask=1; // one orientation always clips to 0\n        for(auto k=l+1;k<r;++k){\n\
    \            const auto a=cell(l,k),b=cell(k,r);\n            for(Mask t=a;t;t&=t-1)mask|=b>>std::countr_zero(t);\n\
    \            for(Mask t=b;t;t&=t-1)mask|=a>>std::countr_zero(t);\n        }\n\
    \        cell(l,r)=mask;\n    }\n    std::vector<std::size_t> from((m+1)*w,w);from[0]=0;\n\
    \    for(std::size_t j=0;j<m;++j)for(std::size_t l=0;l<n;++l)if(from[j*w+l]!=w){\n\
    \        for(auto r=l+1;r<=n;++r)if((cell(l,r)>>q[j])&1)from[(j+1)*w+r]=l;\n \
    \   }\n    if(from[m*w+n]==w)return std::nullopt;\n    std::vector<SaturatingAbsorbStep>\
    \ out;\n    auto build=[&](auto&& self,std::size_t l,std::size_t r,int val)->void{\n\
    \        if(r-l==1)return;\n        for(auto k=l+1;k<r;++k){\n            const\
    \ auto a=cell(l,k),b=cell(k,r);\n            for(Mask x=a;x;x&=x-1)for(Mask y=b;y;y&=y-1){\n\
    \                const int s=std::countr_zero(x),t=std::countr_zero(y);\n    \
    \            const bool left=std::max(0,s-t)==val;\n                if(!left &&\
    \ std::max(0,t-s)!=val)continue;\n                self(self,l,k,s);self(self,k,r,t);out.push_back({l,k,r,left,val});return;\n\
    \            }\n        }\n    };\n    std::size_t r=n;for(std::size_t j=m;j--;){const\
    \ auto l=from[(j+1)*w+r];build(build,l,r,q[j]);r=l;}\n    return out;\n}\n}  //\
    \ namespace eez::daily\n#line 12 \"tests/sequence_transforms/range_03.cpp\"\n\
    #include <cassert>\n#include <climits>\n#include <iostream>\n#include <map>\n\
    #include <queue>\n#include <random>\n#include <set>\nusing V=std::vector<int>;using\
    \ U=std::size_t;using namespace eez::daily;\nstatic int power(int b,int n){int\
    \ s=1;while(n--)s*=b;return s;}\nstatic V dec(int x,int n,int b){V v(n);for(auto\
    \ &s:v){s=x%b;x/=b;}return v;}\nstatic int enc(const V&v,int b){int s=0;for(U\
    \ i=v.size();i--;)s=s*b+v[i];return s;}\nstatic long long checked;\ntemplate<class\
    \ F>static V bfs(int start,int n,F edges){\n    V d(n,-1);std::queue<int> q;q.push(start);d[start]=0;\n\
    \    while(!q.empty()){auto u=q.front();q.pop();edges(u,[&](int v){if(d[v]<0){d[v]=d[u]+1;q.push(v);}});}return\
    \ d;\n}\nstatic void binary(){\n    for(int n=0;n<=7;++n)for(int a=0;a<(1<<n);++a){\n\
    \        const auto p=dec(a,n,2);\n        auto run=bfs(a,1<<n,[&](int b,auto\
    \ next){auto v=dec(b,n,2);for(int i=0;i<n;){\n            int j=i+1;while(j<n\
    \ && v[j]==v[i])++j;\n            if(i>0 && j<n)next(b^(((1<<(j-i))-1)<<i));\n\
    \            i=j;\n        }});\n        auto flip=bfs(a,1<<n,[&](int b,auto next){auto\
    \ v=dec(b,n,2);\n            for(int i=1;i+1<n;++i)if(v[i-1]!=v[i+1])next(b^(1<<i));\n\
    \        });\n        auto broad=bfs(a,1<<n,[&](int b,auto next){\n          \
    \  auto visit=[&](auto&& self,int i,int x)->void{\n                if(i==n){next(x);return;}self(self,i+1,x);\n\
    \                if(b>>i&1){\n                    if(i && !(b>>(i-1)&1))self(self,i+1,x|(1<<(i-1)));\n\
    \                    if(i+1<n && !(b>>(i+1)&1))self(self,i+1,x|(1<<(i+1)));\n\
    \                }\n            };\n            visit(visit,0,b);\n        });\n\
    \        for(int b=0;b<(1<<n);++b){auto q=dec(b,n,2);\n            auto x=enclosed_run_inversion(p,q);assert((x?int(x->size()):-1)==run[b]);\n\
    \            if(x){\n                auto z=p;for(auto [l,r]:*x){\n          \
    \          assert(l>0 && l<r && r<z.size() && z[l-1]!=z[l] && z[r-1]!=z[r]);\n\
    \                    assert(std::all_of(z.begin()+l,z.begin()+r,[&](int t){return\
    \ t==z[l];}));\n                    for(U i=l;i<r;++i)z[i]^=1;\n             \
    \   }assert(z==q);\n            }\n            auto y=different_neighbors_bit_flip_distance(p,q);assert((y?*y:-1)==flip[b]);\n\
    \            auto t=multiseed_line_broadcast(p,q);assert((t?int(t->rounds):-1)==broad[b]);\n\
    \            if(t){\n                V cur=p;\n                for(U round=1;round<=t->rounds;++round){\n\
    \                    V out=cur,used(n);\n                    auto fire=[&](U from,U\
    \ to){assert(cur[from] && !cur[to] && !used[from]);used[from]=1;out[to]=1;};\n\
    \                    for(auto [i,l,r,lf]:t->seeds){\n                        const\
    \ U left_delay=lf?0:1,right_delay=lf?1:0;\n                        if(round>left_delay\
    \ && round-left_delay<=l){const auto step=round-left_delay;fire(i-step+1,i-step);}\n\
    \                        if(round>right_delay && round-right_delay<=r){const auto\
    \ step=round-right_delay;fire(i+step-1,i+step);}\n                    }\n    \
    \                cur.swap(out);\n                }\n                assert(cur==q);\n\
    \            }\n            checked+=3;\n        }\n    }\n}\nstatic void numeric(){\n\
    \    for(int n=0;n<=5;++n){\n        const int states=power(3,n);V zero(n);\n\
    \        auto ring=bfs(0,states,[&](int s,auto next){\n            auto u=dec(s,n,3);for(int\
    \ i=0;i<n;++i){auto v=u;for(int k=0;k<n;++k){\n                if(++v[(i+k)%n]>2)break;\n\
    \                next(enc(v,3));\n            }}\n        });\n        for(int\
    \ b=0;b<states;++b){\n            auto q=dec(b,n,3);auto a=circular_unit_arc_increments(zero,q);assert(a\
    \ && a->moves==ring[b]);\n            V v(n);std::int64_t cnt=0;for(auto [i,k,t]:a->arcs){\n\
    \                assert(i<v.size() && k && k<=v.size() && t>0);cnt+=t;\n     \
    \           for(U j=0;j<k;++j)v[(i+j)%v.size()]+=int(t);\n            }\n    \
    \        assert(cnt==a->moves && v==q);++checked;\n        }\n        for(int\
    \ a=0;a<states;++a){\n            const auto p=dec(a,n,3);\n            auto d=bfs(a,states,[&](int\
    \ s,auto next){\n                auto u=dec(s,n,3);for(int i=0;i<n;++i)if(u[i]<2\
    \ && ((i>0 && u[i-1]>=u[i]) || (i+1<n && u[i+1]>=u[i]))){\n                  \
    \  auto v=u;++v[i];next(enc(v,3));\n                }\n            });\n     \
    \       for(int b=0;b<states;++b){\n                auto ans=neighbor_supported_growth(p,dec(b,n,3));assert((ans?*ans:-1)==d[b]);++checked;\n\
    \            }\n        }\n    }\n    for(int n=0;n<=4;++n)for(int k=1;k<=n+1;++k){\n\
    \        const int states=power(4,n);\n        auto exact=bfs(0,states,[&](int\
    \ s,auto next){\n            auto u=dec(s,n,4);for(int l=0;l+k<=n;++l){\n    \
    \            auto v=u;bool ok=true;for(int i=l;i<l+k;++i){v[i]+=i-l+1;if(v[i]>3)ok=false;}\n\
    \                if(ok)next(enc(v,4));\n            }\n        });\n        for(int\
    \ b=0;b<states;++b){\n            const auto q=dec(b,n,4);\n            auto ge=bfs(0,states,[&](int\
    \ s,auto next){\n                auto u=dec(s,n,4);for(int l=0;l+k<=n;++l){\n\
    \                    auto v=u;for(int i=l;i<l+k;++i)v[i]=std::min(q[i],v[i]+i-l+1);\n\
    \                    next(enc(v,4));\n                }\n            });\n   \
    \         for(auto mode:{RampGoal::exact,RampGoal::at_least}){\n             \
    \   auto a=fixed_ramp_window_stamps(V(n),q,k,mode);\n                assert((a?a->moves:-1)==(mode==RampGoal::exact?exact[b]:ge[b]));\n\
    \                if(a){\n                    V v(n);std::int64_t cnt=0;for(int\
    \ i=0;i<n;++i)if(a->times[i]){\n                        assert(i+k<=n);cnt+=a->times[i];for(int\
    \ j=0;j<k;++j)v[i+j]+=int(a->times[i])*(j+1);\n                    }\n       \
    \             for(int i=0;i<n;++i){assert(mode==RampGoal::exact?v[i]==q[i]:v[i]>=q[i]);}\n\
    \                    assert(cnt==a->moves);\n                }\n             \
    \   ++checked;\n            }\n        }\n    }\n}\nstatic void copy(){\n    for(int\
    \ n=1;n<=3;++n){\n        const int s=power(3,n),t=power(3,n+1);\n        for(int\
    \ a=0;a<s;++a){\n            const V p=dec(a,n,3);\n            auto d=bfs(a,s+t,[&](int\
    \ state,auto next){\n                bool longer=state>=s;V u=dec(longer?state-s:state,n+int(longer),3);\n\
    \                if(!longer)for(auto y:u){auto v=u;v.push_back(y);next(s+enc(v,3));}\n\
    \                for(U i=0;i<u.size();++i)for(int dir:{-1,1})if(u[i]+dir>=0 &&\
    \ u[i]+dir<3){\n                    auto v=u;v[i]+=dir;next((longer?s:0)+enc(v,3));\n\
    \                }\n            });\n            for(int b=0;b<t;++b){auto q=dec(b,n+1,3);auto\
    \ x=append_copy_unit_edit(p,q);\n                assert(x && x->moves==d[s+b]\
    \ && x->source<p.size());\n                auto v=p;auto diff=[](int a,int b){return\
    \ std::abs(a-b);};int steps=1+diff(v[x->source],x->value_when_copied);\n     \
    \           v[x->source]=x->value_when_copied;v.push_back(v[x->source]);\n   \
    \             for(U i=0;i<v.size();++i){steps+=diff(v[i],q[i]);}assert(steps==x->moves);++checked;\n\
    \            }\n        }\n    }\n}\nstatic void palette(){\n    for(int n=0;n<=4;++n){\n\
    \        int states=power(10,n);\n        auto d=bfs(0,states,[&](int s,auto next){auto\
    \ u=dec(s,n,10);\n            for(int l=0;l<n;++l)for(int h:{1,9}){auto v=u;for(int\
    \ i=l;i<n && i<l+3;++i){\n                v[i]=(v[i]+h)%10;next(enc(v,10));\n\
    \            }}\n        });\n        for(int b=0;b<states;++b){\n           \
    \ if(n==4 && b%17)continue;\n            assert(decimal_three_window_turns(V(n),dec(b,n,10))==d[b]);++checked;\n\
    \        }\n    }\n}\nstatic void walk(){\n    std::mt19937 rng(123);\n    for(int\
    \ n=1;n<=9;++n)for(int it=0;it<15;++it){\n        V low(n,-n),high(n,n);for(int\
    \ i=0;i<n;++i){\n            if(rng()%4==0)low[i]=-int(rng()%(n+1));\n       \
    \     if(rng()%4==0)high[i]=int(rng()%(n+1));\n        }\n        std::vector<V>\
    \ paths;std::map<V,int> index;\n        for(int b=0;b<(1<<(n-1));++b){\n     \
    \       V v(n);bool ok=true;for(int i=1;i<n;++i){v[i]=v[i-1]+((b>>(i-1)&1)?1:-1);if(v[i]<low[i]\
    \ || v[i]>high[i])ok=false;}\n            if(ok){index.emplace(v,int(paths.size()));paths.push_back(v);}\n\
    \        }\n        for(U a=0;a<paths.size();a+=std::max<U>(1,paths.size()/6)){\n\
    \            auto d=bfs(int(a),int(paths.size()),[&](int s,auto next){auto u=paths[s];\n\
    \                for(int i=1;i+1<n;++i)if(u[i-1]==u[i+1]){\n                 \
    \   auto v=u;v[i]=2*v[i-1]-u[i];if(index.count(v))next(index.at(v));\n       \
    \         }\n            });\n            for(U b=0;b<paths.size();++b){auto x=banded_walk_corner_flip_distance(paths[a],paths[b],low,high);\n\
    \                assert((x?*x:-1)==d[b]);++checked;\n            }\n        }\n\
    \    }\n}\nstatic void absorb(){\n    for(int n=0;n<=5;++n)for(int a=0;a<power(4,n);++a){\n\
    \        auto p=dec(a,n,4);std::set<V> seen{p};std::queue<V>w;w.push(p);\n   \
    \     while(!w.empty()){\n            auto u=w.front();w.pop();for(U i=0;i+1<u.size();++i)for(int\
    \ dir:{-1,1}){\n                auto v=u;v[i]=std::max(0,(u[i]-u[i+1])*dir);v.erase(v.begin()+int(i+1));\n\
    \                if(seen.insert(v).second)w.push(v);\n            }\n        }\n\
    \        std::vector<V> targets(seen.begin(),seen.end());\n        for(int m=0;m<=std::min(2,n);++m)for(int\
    \ b=0;b<power(4,m);++b)targets.push_back(dec(b,m,4));\n        for(auto& q:targets){\n\
    \            auto ans=saturating_adjacent_absorption(p,q);assert(bool(ans)==seen.contains(q));\n\
    \            if(ans){\n                std::map<std::pair<U,U>,int> live;\n  \
    \              for(U i=0;i<p.size();++i)live[{i,i+1}]=p[i];\n                for(auto\
    \ [l,k,r,left,h]:*ans){\n                    int x=live.at({l,k}),y=live.at({k,r});assert(h==std::max(0,left?x-y:y-x));\n\
    \                    live.erase({l,k});live.erase({k,r});live[{l,r}]=h;\n    \
    \            }\n                V got;for(auto [interval,h]:live){(void)interval;got.push_back(h);}assert(got==q);\n\
    \            }++checked;\n        }\n    }\n}\nint main(){\n    binary();numeric();copy();palette();walk();absorb();\n\
    \    assert(!neighbor_supported_growth(V{0},V{1}));\n    assert(!multiseed_line_broadcast(V{0,0,0},V{1,1,1}));\n\
    \    assert(circular_unit_arc_increments(V{INT_MIN},V{INT_MAX})->moves==4294967295LL);\n\
    \    assert(!fixed_ramp_window_stamps(V{0},V{1},0));\n    assert(!different_neighbors_bit_flip_distance(V{1},V{2}));\n\
    \    assert(!enclosed_run_inversion(V{0},V{1}));\n    assert(!decimal_three_window_turns(V{0},V{10}));\n\
    \    assert(!banded_walk_corner_flip_distance(V{0,0},V{0,0},V(2,-2),V(2,2)));\n\
    \    assert(!append_copy_unit_edit(V{},V{1}));\n    bool limit=false;try{(void)saturating_adjacent_absorption(V{64},V{0});}catch(const\
    \ std::length_error&){limit=true;}assert(limit);\n    std::cout<<checked<<\" independent\
    \ oracle and replay checks passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/AppendCopyUnitEdit.hpp\"\n#include \"daily/algorithm/BandedWalkCornerFlips.hpp\"\
    \n#include \"daily/algorithm/CircularUnitArcIncrements.hpp\"\n#include \"daily/algorithm/DecimalThreeWindowTurns.hpp\"\
    \n#include \"daily/algorithm/DifferentNeighborsBitFlip.hpp\"\n#include \"daily/algorithm/EnclosedRunInversion.hpp\"\
    \n#include \"daily/algorithm/FixedRampWindowStamps.hpp\"\n#include \"daily/algorithm/MultiseedLineBroadcast.hpp\"\
    \n#include \"daily/algorithm/NeighborSupportedGrowth.hpp\"\n#include \"daily/algorithm/SaturatingAdjacentAbsorption.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <climits>\n#include <iostream>\n\
    #include <map>\n#include <queue>\n#include <random>\n#include <set>\nusing V=std::vector<int>;using\
    \ U=std::size_t;using namespace eez::daily;\nstatic int power(int b,int n){int\
    \ s=1;while(n--)s*=b;return s;}\nstatic V dec(int x,int n,int b){V v(n);for(auto\
    \ &s:v){s=x%b;x/=b;}return v;}\nstatic int enc(const V&v,int b){int s=0;for(U\
    \ i=v.size();i--;)s=s*b+v[i];return s;}\nstatic long long checked;\ntemplate<class\
    \ F>static V bfs(int start,int n,F edges){\n    V d(n,-1);std::queue<int> q;q.push(start);d[start]=0;\n\
    \    while(!q.empty()){auto u=q.front();q.pop();edges(u,[&](int v){if(d[v]<0){d[v]=d[u]+1;q.push(v);}});}return\
    \ d;\n}\nstatic void binary(){\n    for(int n=0;n<=7;++n)for(int a=0;a<(1<<n);++a){\n\
    \        const auto p=dec(a,n,2);\n        auto run=bfs(a,1<<n,[&](int b,auto\
    \ next){auto v=dec(b,n,2);for(int i=0;i<n;){\n            int j=i+1;while(j<n\
    \ && v[j]==v[i])++j;\n            if(i>0 && j<n)next(b^(((1<<(j-i))-1)<<i));\n\
    \            i=j;\n        }});\n        auto flip=bfs(a,1<<n,[&](int b,auto next){auto\
    \ v=dec(b,n,2);\n            for(int i=1;i+1<n;++i)if(v[i-1]!=v[i+1])next(b^(1<<i));\n\
    \        });\n        auto broad=bfs(a,1<<n,[&](int b,auto next){\n          \
    \  auto visit=[&](auto&& self,int i,int x)->void{\n                if(i==n){next(x);return;}self(self,i+1,x);\n\
    \                if(b>>i&1){\n                    if(i && !(b>>(i-1)&1))self(self,i+1,x|(1<<(i-1)));\n\
    \                    if(i+1<n && !(b>>(i+1)&1))self(self,i+1,x|(1<<(i+1)));\n\
    \                }\n            };\n            visit(visit,0,b);\n        });\n\
    \        for(int b=0;b<(1<<n);++b){auto q=dec(b,n,2);\n            auto x=enclosed_run_inversion(p,q);assert((x?int(x->size()):-1)==run[b]);\n\
    \            if(x){\n                auto z=p;for(auto [l,r]:*x){\n          \
    \          assert(l>0 && l<r && r<z.size() && z[l-1]!=z[l] && z[r-1]!=z[r]);\n\
    \                    assert(std::all_of(z.begin()+l,z.begin()+r,[&](int t){return\
    \ t==z[l];}));\n                    for(U i=l;i<r;++i)z[i]^=1;\n             \
    \   }assert(z==q);\n            }\n            auto y=different_neighbors_bit_flip_distance(p,q);assert((y?*y:-1)==flip[b]);\n\
    \            auto t=multiseed_line_broadcast(p,q);assert((t?int(t->rounds):-1)==broad[b]);\n\
    \            if(t){\n                V cur=p;\n                for(U round=1;round<=t->rounds;++round){\n\
    \                    V out=cur,used(n);\n                    auto fire=[&](U from,U\
    \ to){assert(cur[from] && !cur[to] && !used[from]);used[from]=1;out[to]=1;};\n\
    \                    for(auto [i,l,r,lf]:t->seeds){\n                        const\
    \ U left_delay=lf?0:1,right_delay=lf?1:0;\n                        if(round>left_delay\
    \ && round-left_delay<=l){const auto step=round-left_delay;fire(i-step+1,i-step);}\n\
    \                        if(round>right_delay && round-right_delay<=r){const auto\
    \ step=round-right_delay;fire(i+step-1,i+step);}\n                    }\n    \
    \                cur.swap(out);\n                }\n                assert(cur==q);\n\
    \            }\n            checked+=3;\n        }\n    }\n}\nstatic void numeric(){\n\
    \    for(int n=0;n<=5;++n){\n        const int states=power(3,n);V zero(n);\n\
    \        auto ring=bfs(0,states,[&](int s,auto next){\n            auto u=dec(s,n,3);for(int\
    \ i=0;i<n;++i){auto v=u;for(int k=0;k<n;++k){\n                if(++v[(i+k)%n]>2)break;\n\
    \                next(enc(v,3));\n            }}\n        });\n        for(int\
    \ b=0;b<states;++b){\n            auto q=dec(b,n,3);auto a=circular_unit_arc_increments(zero,q);assert(a\
    \ && a->moves==ring[b]);\n            V v(n);std::int64_t cnt=0;for(auto [i,k,t]:a->arcs){\n\
    \                assert(i<v.size() && k && k<=v.size() && t>0);cnt+=t;\n     \
    \           for(U j=0;j<k;++j)v[(i+j)%v.size()]+=int(t);\n            }\n    \
    \        assert(cnt==a->moves && v==q);++checked;\n        }\n        for(int\
    \ a=0;a<states;++a){\n            const auto p=dec(a,n,3);\n            auto d=bfs(a,states,[&](int\
    \ s,auto next){\n                auto u=dec(s,n,3);for(int i=0;i<n;++i)if(u[i]<2\
    \ && ((i>0 && u[i-1]>=u[i]) || (i+1<n && u[i+1]>=u[i]))){\n                  \
    \  auto v=u;++v[i];next(enc(v,3));\n                }\n            });\n     \
    \       for(int b=0;b<states;++b){\n                auto ans=neighbor_supported_growth(p,dec(b,n,3));assert((ans?*ans:-1)==d[b]);++checked;\n\
    \            }\n        }\n    }\n    for(int n=0;n<=4;++n)for(int k=1;k<=n+1;++k){\n\
    \        const int states=power(4,n);\n        auto exact=bfs(0,states,[&](int\
    \ s,auto next){\n            auto u=dec(s,n,4);for(int l=0;l+k<=n;++l){\n    \
    \            auto v=u;bool ok=true;for(int i=l;i<l+k;++i){v[i]+=i-l+1;if(v[i]>3)ok=false;}\n\
    \                if(ok)next(enc(v,4));\n            }\n        });\n        for(int\
    \ b=0;b<states;++b){\n            const auto q=dec(b,n,4);\n            auto ge=bfs(0,states,[&](int\
    \ s,auto next){\n                auto u=dec(s,n,4);for(int l=0;l+k<=n;++l){\n\
    \                    auto v=u;for(int i=l;i<l+k;++i)v[i]=std::min(q[i],v[i]+i-l+1);\n\
    \                    next(enc(v,4));\n                }\n            });\n   \
    \         for(auto mode:{RampGoal::exact,RampGoal::at_least}){\n             \
    \   auto a=fixed_ramp_window_stamps(V(n),q,k,mode);\n                assert((a?a->moves:-1)==(mode==RampGoal::exact?exact[b]:ge[b]));\n\
    \                if(a){\n                    V v(n);std::int64_t cnt=0;for(int\
    \ i=0;i<n;++i)if(a->times[i]){\n                        assert(i+k<=n);cnt+=a->times[i];for(int\
    \ j=0;j<k;++j)v[i+j]+=int(a->times[i])*(j+1);\n                    }\n       \
    \             for(int i=0;i<n;++i){assert(mode==RampGoal::exact?v[i]==q[i]:v[i]>=q[i]);}\n\
    \                    assert(cnt==a->moves);\n                }\n             \
    \   ++checked;\n            }\n        }\n    }\n}\nstatic void copy(){\n    for(int\
    \ n=1;n<=3;++n){\n        const int s=power(3,n),t=power(3,n+1);\n        for(int\
    \ a=0;a<s;++a){\n            const V p=dec(a,n,3);\n            auto d=bfs(a,s+t,[&](int\
    \ state,auto next){\n                bool longer=state>=s;V u=dec(longer?state-s:state,n+int(longer),3);\n\
    \                if(!longer)for(auto y:u){auto v=u;v.push_back(y);next(s+enc(v,3));}\n\
    \                for(U i=0;i<u.size();++i)for(int dir:{-1,1})if(u[i]+dir>=0 &&\
    \ u[i]+dir<3){\n                    auto v=u;v[i]+=dir;next((longer?s:0)+enc(v,3));\n\
    \                }\n            });\n            for(int b=0;b<t;++b){auto q=dec(b,n+1,3);auto\
    \ x=append_copy_unit_edit(p,q);\n                assert(x && x->moves==d[s+b]\
    \ && x->source<p.size());\n                auto v=p;auto diff=[](int a,int b){return\
    \ std::abs(a-b);};int steps=1+diff(v[x->source],x->value_when_copied);\n     \
    \           v[x->source]=x->value_when_copied;v.push_back(v[x->source]);\n   \
    \             for(U i=0;i<v.size();++i){steps+=diff(v[i],q[i]);}assert(steps==x->moves);++checked;\n\
    \            }\n        }\n    }\n}\nstatic void palette(){\n    for(int n=0;n<=4;++n){\n\
    \        int states=power(10,n);\n        auto d=bfs(0,states,[&](int s,auto next){auto\
    \ u=dec(s,n,10);\n            for(int l=0;l<n;++l)for(int h:{1,9}){auto v=u;for(int\
    \ i=l;i<n && i<l+3;++i){\n                v[i]=(v[i]+h)%10;next(enc(v,10));\n\
    \            }}\n        });\n        for(int b=0;b<states;++b){\n           \
    \ if(n==4 && b%17)continue;\n            assert(decimal_three_window_turns(V(n),dec(b,n,10))==d[b]);++checked;\n\
    \        }\n    }\n}\nstatic void walk(){\n    std::mt19937 rng(123);\n    for(int\
    \ n=1;n<=9;++n)for(int it=0;it<15;++it){\n        V low(n,-n),high(n,n);for(int\
    \ i=0;i<n;++i){\n            if(rng()%4==0)low[i]=-int(rng()%(n+1));\n       \
    \     if(rng()%4==0)high[i]=int(rng()%(n+1));\n        }\n        std::vector<V>\
    \ paths;std::map<V,int> index;\n        for(int b=0;b<(1<<(n-1));++b){\n     \
    \       V v(n);bool ok=true;for(int i=1;i<n;++i){v[i]=v[i-1]+((b>>(i-1)&1)?1:-1);if(v[i]<low[i]\
    \ || v[i]>high[i])ok=false;}\n            if(ok){index.emplace(v,int(paths.size()));paths.push_back(v);}\n\
    \        }\n        for(U a=0;a<paths.size();a+=std::max<U>(1,paths.size()/6)){\n\
    \            auto d=bfs(int(a),int(paths.size()),[&](int s,auto next){auto u=paths[s];\n\
    \                for(int i=1;i+1<n;++i)if(u[i-1]==u[i+1]){\n                 \
    \   auto v=u;v[i]=2*v[i-1]-u[i];if(index.count(v))next(index.at(v));\n       \
    \         }\n            });\n            for(U b=0;b<paths.size();++b){auto x=banded_walk_corner_flip_distance(paths[a],paths[b],low,high);\n\
    \                assert((x?*x:-1)==d[b]);++checked;\n            }\n        }\n\
    \    }\n}\nstatic void absorb(){\n    for(int n=0;n<=5;++n)for(int a=0;a<power(4,n);++a){\n\
    \        auto p=dec(a,n,4);std::set<V> seen{p};std::queue<V>w;w.push(p);\n   \
    \     while(!w.empty()){\n            auto u=w.front();w.pop();for(U i=0;i+1<u.size();++i)for(int\
    \ dir:{-1,1}){\n                auto v=u;v[i]=std::max(0,(u[i]-u[i+1])*dir);v.erase(v.begin()+int(i+1));\n\
    \                if(seen.insert(v).second)w.push(v);\n            }\n        }\n\
    \        std::vector<V> targets(seen.begin(),seen.end());\n        for(int m=0;m<=std::min(2,n);++m)for(int\
    \ b=0;b<power(4,m);++b)targets.push_back(dec(b,m,4));\n        for(auto& q:targets){\n\
    \            auto ans=saturating_adjacent_absorption(p,q);assert(bool(ans)==seen.contains(q));\n\
    \            if(ans){\n                std::map<std::pair<U,U>,int> live;\n  \
    \              for(U i=0;i<p.size();++i)live[{i,i+1}]=p[i];\n                for(auto\
    \ [l,k,r,left,h]:*ans){\n                    int x=live.at({l,k}),y=live.at({k,r});assert(h==std::max(0,left?x-y:y-x));\n\
    \                    live.erase({l,k});live.erase({k,r});live[{l,r}]=h;\n    \
    \            }\n                V got;for(auto [interval,h]:live){(void)interval;got.push_back(h);}assert(got==q);\n\
    \            }++checked;\n        }\n    }\n}\nint main(){\n    binary();numeric();copy();palette();walk();absorb();\n\
    \    assert(!neighbor_supported_growth(V{0},V{1}));\n    assert(!multiseed_line_broadcast(V{0,0,0},V{1,1,1}));\n\
    \    assert(circular_unit_arc_increments(V{INT_MIN},V{INT_MAX})->moves==4294967295LL);\n\
    \    assert(!fixed_ramp_window_stamps(V{0},V{1},0));\n    assert(!different_neighbors_bit_flip_distance(V{1},V{2}));\n\
    \    assert(!enclosed_run_inversion(V{0},V{1}));\n    assert(!decimal_three_window_turns(V{0},V{10}));\n\
    \    assert(!banded_walk_corner_flip_distance(V{0,0},V{0,0},V(2,-2),V(2,2)));\n\
    \    assert(!append_copy_unit_edit(V{},V{1}));\n    bool limit=false;try{(void)saturating_adjacent_absorption(V{64},V{0});}catch(const\
    \ std::length_error&){limit=true;}assert(limit);\n    std::cout<<checked<<\" independent\
    \ oracle and replay checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/AppendCopyUnitEdit.hpp
  - daily/algorithm/BandedWalkCornerFlips.hpp
  - daily/algorithm/CircularUnitArcIncrements.hpp
  - daily/algorithm/DecimalThreeWindowTurns.hpp
  - daily/algorithm/DifferentNeighborsBitFlip.hpp
  - daily/algorithm/EnclosedRunInversion.hpp
  - daily/algorithm/FixedRampWindowStamps.hpp
  - daily/algorithm/MultiseedLineBroadcast.hpp
  - daily/algorithm/NeighborSupportedGrowth.hpp
  - daily/algorithm/SaturatingAdjacentAbsorption.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range_03.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range_03.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range_03.cpp
- /library/tests/sequence_transforms/range_03.cpp.html
title: tests/sequence_transforms/range_03.cpp
---
