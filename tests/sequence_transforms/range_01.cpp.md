---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ClippedLightsOutLine.hpp
    title: "\u4E2D\u5FC3\u3068\u4E21\u96A3\u306E\u30D3\u30C3\u30C8\u53CD\u8EE2\u306B\
      \u3088\u308B\u6700\u5C0F\u8CBB\u7528\u5909\u63DB\uFF08\u7981\u6B62\u6DFB\u5B57\
      \u3042\u308A\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/DictionarySetOneCover.hpp
    title: "\u8CBB\u7528\u4ED8\u304D\u6307\u5B9A\u533A\u9593\u306E\u4E00\u62EC\u4EE3\
      \u51651\u306B\u3088\u308B\u4E8C\u5024\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/DyadicIntervalFlipCost.hpp
    title: "\u4E8C\u5206\u533A\u9593\u3060\u3051\u3092\u53CD\u8EE2\u3059\u308B\u6700\
      \u5C0F\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/EastFacilitatedFlips.hpp
    title: "\u5DE6\u304C 1 \u306E\u4F4D\u7F6E\u3060\u3051\u70B9\u53CD\u8EE2\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EqualBitPairFlipDistance.hpp
    title: "\u96A3\u63A5\u3059\u308B 00\u219411 \u306E\u7F6E\u63DB\u306B\u3088\u308B\
      \u4E8C\u5024\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/FenceHorizontalVerticalStrokes.hpp
    title: "\u533A\u9593\u52A0\u7B971\u3068\u4E00\u70B9\u306E\u76EE\u6A19\u5024\u4EE3\
      \u5165\u306B\u3088\u308B\u6700\u5C0F\u5909\u63DB\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/OrderedPointRepainting.hpp
    title: "\u6307\u5B9A\u5024\u5217\u3092\u9806\u306B\u4E00\u70B9\u4EE3\u5165\u3059\
      \u308B\u76EE\u6A19\u5217\u3078\u306E\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/StartAnchoredUnitIntervals.hpp
    title: "\u958B\u59CB\u4F4D\u7F6E\u3054\u3068\u306B\u7D42\u70B9\u304C\u6C7A\u307E\
      \u3063\u305F\u533A\u9593\u52A0\u7B97"
  - icon: ':warning:'
    path: daily/algorithm/TwoEndedLiteralPainting.hpp
    title: "\u63A5\u982D\u8F9E\u307E\u305F\u306F\u63A5\u5C3E\u8F9E\u306E\u4E00\u62EC\
      \u4EE3\u5165\u306B\u3088\u308B\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/TwoEndedUnitIncrement.hpp
    title: "\u63A5\u982D\u8F9E\u307E\u305F\u306F\u63A5\u5C3E\u8F9E\u306B 1 \u52A0\u7B97\
      \u3059\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/ClippedLightsOutLine.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ClippedLightsOutLine.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ClippedLightsOutAnswer { std::int64_t cost; std::vector<std::size_t>\
    \ centers; };\n// Press c toggles bit c and each in-bounds neighbor. -1 denotes\
    \ a broken switch.\ninline std::optional<ClippedLightsOutAnswer> clipped_lights_out_line(\n\
    \        std::span<const int> p, std::span<const int> q, std::span<const int>\
    \ price) {\n    const auto n=p.size();\n    if (n!=q.size() || n!=price.size())\
    \ return std::nullopt;\n    if (n>std::size_t(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"sequence too long\");\n    for (std::size_t i=0;i<n;++i)\n\
    \        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)||price[i]<-1) return std::nullopt;\n\
    \    if (!n) return ClippedLightsOutAnswer{0,{}};\n    std::optional<ClippedLightsOutAnswer>\
    \ best;\n    for (int first:{0,1}) {\n        int prev=0,cur=first;\n        ClippedLightsOutAnswer\
    \ ans{0,{}};\n        bool legal=true;\n        for (std::size_t i=0;i<n;++i)\
    \ {\n            if (cur) {\n                if (price[i]<0) {legal=false;break;}\n\
    \                ans.cost+=price[i]; ans.centers.push_back(i);\n            }\n\
    \            const int next=p[i]^q[i]^prev^cur;\n            prev=cur;cur=next;\n\
    \        }\n        if (legal && !cur && (!best || ans.cost<best->cost)) best=ans;\n\
    \    }\n    return best;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/DictionarySetOneCover.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DictionarySetOneCover.hpp.html\n\
    #include <algorithm>\n#line 10 \"daily/algorithm/DictionarySetOneCover.hpp\"\n\
    #include <tuple>\n#include <utility>\n#line 13 \"daily/algorithm/DictionarySetOneCover.hpp\"\
    \n\nnamespace eez::daily {\nstruct SetOneOffer {std::size_t left,right;int price;};\
    \ // [left,right)\nstruct SetOneAnswer {std::int64_t cost;std::vector<std::size_t>\
    \ ids;};\n// Each offer sets all bits in its interval to one; prices are nonnegative.\n\
    inline std::optional<SetOneAnswer> dictionary_set_one_cover(\n        std::span<const\
    \ int> p,std::span<const int> q,std::span<const SetOneOffer> offers) {\n    const\
    \ auto n=p.size();\n    if(n!=q.size()) return std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max())/2)\
    \ throw std::length_error(\"sequence too long\");\n    std::vector<std::size_t>\
    \ need(n+1),bad(n+1);\n    for(std::size_t i=0;i<n;++i) {\n        if ((p[i]!=0\
    \ && p[i]!=1)||(q[i]!=0 && q[i]!=1)||p[i]>q[i]) return std::nullopt;\n       \
    \ need[i+1]=need[i]+(p[i]!=q[i]);bad[i+1]=bad[i]+(q[i]==0);\n    }\n    using\
    \ E=std::tuple<std::size_t,std::size_t,std::size_t>;\n    std::vector<E> valid;\n\
    \    for(std::size_t i=0;i<offers.size();++i) {\n        const auto [l,r,c]=offers[i];\n\
    \        if(l>r || r>n || c<0) return std::nullopt;\n        if(bad[l]==bad[r]\
    \ && need[l]<need[r]) valid.emplace_back(need[r],need[l],i);\n    }\n    std::sort(valid.begin(),valid.end());\n\
    \    const auto k=need[n];std::size_t base=1;while(base<k+1) base*=2;\n    constexpr\
    \ auto INF=std::numeric_limits<std::int64_t>::max();\n    using D=std::pair<std::int64_t,std::size_t>;\n\
    \    std::vector<D> tree(2*base,{INF,0});\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ prev(k+1);\n    auto set=[&](std::size_t i,std::int64_t d) {\n        auto v=base+i;tree[v]={d,i};\n\
    \        while(v>1) {v/=2;tree[v]=std::min(tree[2*v],tree[2*v+1]);}\n    };\n\
    \    auto query=[&](std::size_t l,std::size_t r) {\n        D a{INF,0};\n    \
    \    for(l+=base,r+=base;l<r;l/=2,r/=2) {\n            if(l%2) a=std::min(a,tree[l++]);\n\
    \            if(r%2) a=std::min(a,tree[--r]);\n        }\n        return a;\n\
    \    };\n    set(0,0);\n    for(const auto& [r,l,id]:valid) {\n        auto [d,j]=query(l,r);\n\
    \        if(d!=INF && d+offers[id].price<tree[base+r].first) {\n            set(r,d+offers[id].price);prev[r]={j,id};\n\
    \        }\n    }\n    if(tree[base+k].first==INF) return std::nullopt;\n    SetOneAnswer\
    \ ans{tree[base+k].first,{}};\n    for(auto v=k;v;){auto [j,id]=prev[v];ans.ids.push_back(id);v=j;}\n\
    \    std::reverse(ans.ids.begin(),ans.ids.end());return ans;\n}\n}  // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/DyadicIntervalFlipCost.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicIntervalFlipCost.hpp.html\n\
    #line 4 \"daily/algorithm/DyadicIntervalFlipCost.hpp\"\n#include <array>\n#line\
    \ 13 \"daily/algorithm/DyadicIntervalFlipCost.hpp\"\n\nnamespace eez::daily {\n\
    struct DyadicFlipAnswer {std::int64_t cost;std::vector<std::size_t> heap_nodes;};\n\
    // N is a power of two. Root=1, children of v=2v,2v+1, leaf i=N+i.\n// price has\
    \ 2N entries; index zero is unused, -1 prohibits the interval.\ninline std::optional<DyadicFlipAnswer>\
    \ dyadic_interval_flip_cost(\n        std::span<const int> p, std::span<const\
    \ int> q,std::span<const int> price) {\n    const auto n=p.size();\n    if (n!=q.size()\
    \ || (n && (n&(n-1)))) return std::nullopt;\n    if (n>std::size_t(std::numeric_limits<int>::max())/2)\
    \ throw std::length_error(\"sequence too long\");\n    if (price.size()!=2*n)\
    \ return std::nullopt;\n    if (!n) return DyadicFlipAnswer{0,{}};\n    for (std::size_t\
    \ i=0;i<n;++i)\n        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)) return\
    \ std::nullopt;\n    constexpr auto INF=std::numeric_limits<std::int64_t>::max();\n\
    \    std::vector<std::array<std::int64_t,2>> dp(2*n);\n    std::vector<std::array<bool,2>>\
    \ take(2*n);\n    for (std::size_t v=2*n;--v;) {\n        if (price[v]<-1) return\
    \ std::nullopt;\n        std::int64_t below[2];\n        for (int s=0;s<2;++s)\
    \ {\n            if (v>=n) below[s]=((p[v-n]^s)==q[v-n]?0:INF);\n            else\
    \ {\n                const auto a=dp[2*v][s],b=dp[2*v+1][s];\n               \
    \ below[s]=(a==INF || b==INF)?INF:a+b;\n            }\n        }\n        for\
    \ (int s=0;s<2;++s) {\n            const auto alt=(price[v]<0 || below[1-s]==INF)?INF:below[1-s]+price[v];\n\
    \            take[v][s]=alt<below[s];dp[v][s]=std::min(alt,below[s]);\n      \
    \  }\n    }\n    if (dp[1][0]==INF) return std::nullopt;\n    DyadicFlipAnswer\
    \ ans{dp[1][0],{}};\n    std::vector<std::pair<std::size_t,int>> todo;\n    todo.emplace_back(1,0);\n\
    \    while (!todo.empty()) {\n        auto [v,s]=todo.back();todo.pop_back();\n\
    \        if(take[v][s]) {ans.heap_nodes.push_back(v);s^=1;}\n        if(v<n) {todo.emplace_back(2*v+1,s);todo.emplace_back(2*v,s);}\n\
    \    }\n    return ans;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/EastFacilitatedFlips.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/EastFacilitatedFlips.hpp.html\n\
    #line 7 \"daily/algorithm/EastFacilitatedFlips.hpp\"\n\nnamespace eez::daily {\n\
    // Flip bit i>0 only while bit i-1 is 1. Position 0 is fixed.\ninline std::optional<std::vector<std::size_t>>\
    \ east_facilitated_flips(\n        std::span<const int> p, std::span<const int>\
    \ q) {\n    if (p.size()!=q.size()) return std::nullopt;\n    std::vector<bool>\
    \ bridge(p.size());\n    bool needs_support=false;\n    for (std::size_t i=p.size();i--;)\
    \ {\n        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)) return std::nullopt;\n\
    \        bridge[i]=needs_support && !p[i] && !q[i];\n        needs_support=(p[i]!=q[i])\
    \ || bridge[i];\n    }\n    if (needs_support) return std::nullopt;\n    std::vector<std::size_t>\
    \ moves;\n    for (std::size_t i=1;i<p.size();++i)\n        if ((!p[i] && q[i])\
    \ || bridge[i]) moves.push_back(i);\n    for (std::size_t i=p.size();i--;)\n \
    \       if ((p[i] && !q[i]) || bridge[i]) moves.push_back(i);\n    return moves;\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/EqualBitPairFlipDistance.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualBitPairFlipDistance.hpp.html\n\
    #line 8 \"daily/algorithm/EqualBitPairFlipDistance.hpp\"\n\nnamespace eez::daily\
    \ {\n// One move: 00 <-> 11 on adjacent positions; 01 and 10 cannot be selected.\n\
    inline std::optional<std::int64_t> equal_bit_pair_flip_distance(\n        std::span<const\
    \ int> p, std::span<const int> q) {\n    if (p.size()!=q.size()) return std::nullopt;\n\
    \    if (p.size()>std::size_t(std::numeric_limits<int>::max())) throw std::length_error(\"\
    sequence too long\");\n    std::int64_t balance=0,cost=0;\n    for (std::size_t\
    \ i=0;i<p.size();++i) {\n        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1))\
    \ return std::nullopt;\n        const int parity=int(i%2);\n        balance+=(p[i]^parity)-(q[i]^parity);\n\
    \        cost+=balance<0?-balance:balance;\n    }\n    return balance?std::nullopt:std::optional{cost};\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/FenceHorizontalVerticalStrokes.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FenceHorizontalVerticalStrokes.hpp.html\n\
    #line 11 \"daily/algorithm/FenceHorizontalVerticalStrokes.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct FenceStrokeBatch {\n    enum Kind {horizontal,vertical} kind;\n  \
    \  std::size_t left,right; std::int64_t times;\n};\nstruct FenceStrokeAnswer {\
    \ std::size_t moves; std::vector<FenceStrokeBatch> batches; };\n// Horizontal:\
    \ add 1 to all deficits on a nonempty interval without overshoot.\n// Vertical:\
    \ finish one position to Q in one move.\ninline std::optional<FenceStrokeAnswer>\
    \ fence_horizontal_vertical_strokes(\n        std::span<const int> p,std::span<const\
    \ int> q) {\n    const std::size_t n=p.size();\n    if (n!=q.size()) return std::nullopt;\n\
    \    if (n>std::size_t(std::numeric_limits<int>::max())) throw std::length_error(\"\
    sequence too long\");\n    FenceStrokeAnswer ans{0,{}};\n    if (!n) return ans;\n\
    \    std::vector<std::int64_t> h(n);\n    std::vector<std::size_t> l(n,n),r(n,n),parent(n,n),lo(n),hi(n),dp(n),stack,order;\n\
    \    for(std::size_t i=0;i<n;++i) {\n        h[i]=std::int64_t(q[i])-p[i];if(h[i]<0)\
    \ return std::nullopt;\n        std::size_t last=n;\n        while(!stack.empty()\
    \ && h[stack.back()]>h[i]) {last=stack.back();stack.pop_back();}\n        if(!stack.empty())\
    \ {r[stack.back()]=i;parent[i]=stack.back();}\n        if(last!=n) {l[i]=last;parent[last]=i;}\n\
    \        stack.push_back(i);\n    }\n    const auto root=stack.front(); stack.clear();\
    \ stack.push_back(root);\n    while(!stack.empty()) {\n        const auto v=stack.back();stack.pop_back();order.push_back(v);\n\
    \        if(l[v]!=n) stack.push_back(l[v]);\n        if(r[v]!=n) stack.push_back(r[v]);\n\
    \    }\n    std::vector<bool> vertical(n);\n    for(std::size_t j=order.size();j--;)\
    \ {\n        const auto v=order[j];lo[v]=l[v]==n?v:lo[l[v]];hi[v]=r[v]==n?v+1:hi[r[v]];\n\
    \        const auto base=parent[v]==n?0:h[parent[v]];\n        auto cost=h[v]-base+std::int64_t(l[v]==n?0:dp[l[v]])+std::int64_t(r[v]==n?0:dp[r[v]]);\n\
    \        // On a tie prefer horizontal if the minimum is already at the base.\n\
    \        vertical[v]=std::int64_t(hi[v]-lo[v])<cost;\n        dp[v]=vertical[v]?hi[v]-lo[v]:std::size_t(cost);\n\
    \    }\n    ans.moves=dp[root];stack.push_back(root);\n    while(!stack.empty())\
    \ {\n        const auto v=stack.back();stack.pop_back();\n        if(vertical[v])\
    \ {\n            for(std::size_t i=lo[v];i<hi[v];++i) ans.batches.push_back({FenceStrokeBatch::vertical,i,i+1,1});\n\
    \        } else {\n            const auto d=h[v]-(parent[v]==n?0:h[parent[v]]);\n\
    \            if(d) ans.batches.push_back({FenceStrokeBatch::horizontal,lo[v],hi[v],d});\n\
    \            if(r[v]!=n) stack.push_back(r[v]);\n            if(l[v]!=n) stack.push_back(l[v]);\n\
    \        }\n    }\n    return ans;\n}\n}  // namespace eez::daily\n#line 2 \"\
    daily/algorithm/OrderedPointRepainting.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPointRepainting.hpp.html\n\
    #line 4 \"daily/algorithm/OrderedPointRepainting.hpp\"\n#include <map>\n#line\
    \ 8 \"daily/algorithm/OrderedPointRepainting.hpp\"\n\nnamespace eez::daily {\n\
    // Each supplied color must be used once, in chronological order.\ninline std::optional<std::vector<std::size_t>>\
    \ ordered_point_repainting(\n        std::span<const int> p, std::span<const int>\
    \ q, std::span<const int> colors) {\n    if (p.size() != q.size()) return std::nullopt;\n\
    \    std::map<int,std::vector<std::size_t>> missing;\n    std::map<int,std::size_t>\
    \ representative;\n    std::size_t todo=0;\n    for (std::size_t i=0; i<p.size();\
    \ ++i) {\n        representative[q[i]]=i;\n        if (p[i]!=q[i]) { missing[q[i]].push_back(i);\
    \ ++todo; }\n    }\n    std::vector<std::size_t> at(colors.size());\n    std::optional<std::size_t>\
    \ anchor;\n    for (std::size_t j=colors.size(); j--;) {\n        const int c=colors[j];\n\
    \        auto it=missing.find(c);\n        if (it!=missing.end() && !it->second.empty())\
    \ {\n            anchor=it->second.back(); it->second.pop_back(); --todo;\n  \
    \      } else if (auto f=representative.find(c); f!=representative.end()) {\n\
    \            anchor=f->second;\n        }\n        if (!anchor) return std::nullopt;\n\
    \        at[j]=*anchor;\n    }\n    return todo?std::nullopt:std::optional{at};\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/StartAnchoredUnitIntervals.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/StartAnchoredUnitIntervals.hpp.html\n\
    #line 10 \"daily/algorithm/StartAnchoredUnitIntervals.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct StartAnchoredUnitAnswer { std::int64_t moves; std::vector<std::int64_t>\
    \ times; };\n// At i, the only available stroke increments [i,end[i]); end[i]==i\
    \ disables it.\ninline std::optional<StartAnchoredUnitAnswer> start_anchored_unit_intervals(\n\
    \        std::span<const int> p, std::span<const int> q, std::span<const int>\
    \ end) {\n    const auto n=p.size();\n    if (n!=q.size() || n!=end.size()) return\
    \ std::nullopt;\n    if (n>std::size_t(std::numeric_limits<int>::max())) throw\
    \ std::length_error(\"sequence too long\");\n    std::vector<std::int64_t> expires(n+1);\n\
    \    StartAnchoredUnitAnswer ans{0,std::vector<std::int64_t>(n)};\n    std::int64_t\
    \ active=0;\n    for (std::size_t i=0;i<n;++i) {\n        if (end[i]<int(i) ||\
    \ std::size_t(end[i])>n) return std::nullopt;\n        active-=expires[i];\n \
    \       const auto x=std::int64_t(q[i])-p[i]-active;\n        if (x<0 || (x &&\
    \ end[i]==int(i))) return std::nullopt;\n        ans.times[i]=x; ans.moves+=x;\
    \ active+=x; expires[std::size_t(end[i])]+=x;\n    }\n    return ans;\n}\n}  //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/TwoEndedLiteralPainting.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndedLiteralPainting.hpp.html\n\
    #line 9 \"daily/algorithm/TwoEndedLiteralPainting.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TwoEndedPaintStroke {std::size_t left,right; int color;};\n// One\
    \ operation paints a complete prefix or a complete suffix in one literal color.\n\
    inline std::optional<std::vector<TwoEndedPaintStroke>> two_ended_literal_painting(\n\
    \        std::span<const int> p,std::span<const int> q) {\n    if (p.size()!=q.size())\
    \ return std::nullopt;\n    const auto n=p.size();\n    std::vector<std::size_t>\
    \ prefix(n+1),suffix(n+1);\n    for (std::size_t i=0;i<n;++i) prefix[i+1]=prefix[i]+(!i\
    \ || q[i]!=q[i-1]);\n    for (std::size_t i=n;i--;) suffix[i]=suffix[i+1]+(i+1==n\
    \ || q[i]!=q[i+1]);\n    std::size_t L=n,R=n,best=prefix[n];\n    for (std::size_t\
    \ i=0;i<n;) {\n        if (p[i]!=q[i]) { ++i; continue; }\n        const auto\
    \ l=i;\n        do {++i;} while(i<n && p[i]==q[i]);\n        if (prefix[l]+suffix[i]<best)\
    \ {best=prefix[l]+suffix[i];L=l;R=i;}\n    }\n    std::vector<TwoEndedPaintStroke>\
    \ out;\n    for (std::size_t i=L;i;) {\n        const auto r=i; const int c=q[--i];\n\
    \        while(i && q[i-1]==c) --i;\n        out.push_back({0,r,c});\n    }\n\
    \    for (std::size_t i=R;i<n;) {\n        const auto l=i; const int c=q[i++];\n\
    \        while(i<n && q[i]==c) ++i;\n        out.push_back({l,n,c});\n    }\n\
    \    return out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/TwoEndedUnitIncrement.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndedUnitIncrement.hpp.html\n\
    #line 11 \"daily/algorithm/TwoEndedUnitIncrement.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TwoEndedIncrementBatch { std::size_t left,right; std::int64_t times;\
    \ };\nstruct TwoEndedIncrementAnswer { std::int64_t moves; std::vector<TwoEndedIncrementBatch>\
    \ batches; };\n// Every move increments one nonempty prefix or suffix by 1.\n\
    inline std::optional<TwoEndedIncrementAnswer> two_ended_unit_increment(\n    \
    \    std::span<const int> p, std::span<const int> q) {\n    if (p.size()!=q.size())\
    \ return std::nullopt;\n    const auto n=p.size();\n    if (n>std::size_t(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"sequence too long\");\n    TwoEndedIncrementAnswer\
    \ a{0,{}};\n    if (!n) return a;\n    auto prev=std::int64_t(q[0])-p[0],available=prev;\n\
    \    if (prev<0) return std::nullopt;\n    for (std::size_t i=1;i<n;++i) {\n \
    \       const auto cur=std::int64_t(q[i])-p[i], delta=cur-prev;\n        if (delta<0)\
    \ {\n            if (-delta>available) return std::nullopt;\n            available+=delta;\
    \ a.batches.push_back({0,i,-delta}); a.moves-=delta;\n        } else if (delta>0)\
    \ {\n            a.batches.push_back({i,n,delta}); a.moves+=delta;\n        }\n\
    \        prev=cur;\n    }\n    if (available) {a.batches.push_back({0,n,available});a.moves+=available;}\n\
    \    return a;\n}\n}  // namespace eez::daily\n#line 12 \"tests/sequence_transforms/range_01.cpp\"\
    \n#include <cassert>\n#include <climits>\n#line 15 \"tests/sequence_transforms/range_01.cpp\"\
    \n#include <iostream>\n#include <numeric>\n#include <queue>\n#include <random>\n\
    #line 20 \"tests/sequence_transforms/range_01.cpp\"\nusing namespace eez::daily;\n\
    using V=std::vector<int>;\nusing U=std::size_t;\nstatic int power(int b,int e)\
    \ {int a=1;while(e--) a*=b;return a;}\nstatic V digits(int x,int n,int b=2) {V\
    \ a(n);for(int &v:a){v=x%b;x/=b;}return a;}\nstatic int code(const V&a,int b=2){int\
    \ x=0;for(U i=a.size();i--;)x=x*b+a[i];return x;}\nstatic long long queries;\n\
    template<class Neighbors>static V bfs(int st,int states,Neighbors neighbors){\n\
    \    V d(states,-1);std::queue<int>w;w.push(st);d[st]=0;\n    while(!w.empty()){int\
    \ u=w.front();w.pop();neighbors(u,[&](int v){if(d[v]==-1){d[v]=d[u]+1;w.push(v);}});}return\
    \ d;\n}\nstatic void local_binary(){\n    for(int n=0;n<=7;++n)for(int a=0;a<(1<<n);++a){\n\
    \        auto p=digits(a,n);\n        auto east=bfs(a,1<<n,[&](int x,auto go){for(int\
    \ i=1;i<n;++i)if(x&(1<<(i-1)))go(x^(1<<i));});\n        auto equal=bfs(a,1<<n,[&](int\
    \ x,auto go){for(int i=1;i<n;++i)if(((x>>i)^(x>>(i-1)))%2==0)go(x^(3<<(i-1)));});\n\
    \        for(int b=0;b<(1<<n);++b){auto q=digits(b,n),v=p;auto s=east_facilitated_flips(p,q);auto\
    \ c=equal_bit_pair_flip_distance(p,q);\n            assert((c?*c:-1)==equal[b]\
    \ && (s?int(s->size()):-1)==east[b]);\n            if(s){for(auto i:*s){assert(i>0\
    \ && i<v.size() && v[i-1]==1);v[i]^=1;}assert(v==q);}queries+=2;\n        }\n\
    \    }\n}\nstatic void subset_flips(){\n    std::mt19937 rnd(71);\n    for(int\
    \ n=0;n<=8;++n)for(int it=0;it<16;++it){\n        V cost(n);for(auto &c:cost)c=int(rnd()%6)-1;\n\
    \        V opt(1<<n,INT_MAX);\n        for(int m=0;m<(1<<n);++m){int out=0,d=0;bool\
    \ ok=true;for(int i=0;i<n;++i){if(m>>i&1){\n            if(cost[i]<0){ok=false;break;}d+=cost[i];\n\
    \            for(int j=std::max(0,i-1);j<std::min(n,i+2);++j)out^=1<<j;\n    \
    \    }}\n        if(ok)opt[out]=std::min(opt[out],d);}\n        for(int b=0;b<(1<<n);++b){auto\
    \ q=digits(b,n);auto a=clipped_lights_out_line(V(n),q,cost);\n            assert((a?a->cost:INT_MAX)==opt[b]);if(a){V\
    \ p(n);int d=0;for(auto i:a->centers){\n                assert(i<p.size() && cost[i]>=0);d+=cost[i];for(int\
    \ j=std::max(0,int(i)-1);j<std::min(n,int(i)+2);++j)p[j]^=1;\n            }assert(p==q\
    \ && d==a->cost);}++queries;}\n    }\n    for(int n:{1,2,4,8})for(int it=0;it<5;++it){\n\
    \        V cost(2*n);for(auto &c:cost)c=int(rnd()%6)-1;\n        V opt(1<<n,INT_MAX),where(2*n);\n\
    \        for(int i=n;i<2*n;++i)where[i]=1<<(i-n);\n        for(int i=n-1;i;--i)where[i]=where[2*i]|where[2*i+1];\n\
    \        for(int m=0;m<(1<<(2*n-1));++m){int d=0,out=0;bool ok=true;for(int i=1;i<2*n;++i){if(m>>(i-1)&1){\n\
    \            if(cost[i]<0){ok=false;break;}d+=cost[i];out^=where[i];}}\n     \
    \   if(ok)opt[out]=std::min(opt[out],d);}\n        for(int b=0;b<(1<<n);++b){auto\
    \ a=dyadic_interval_flip_cost(V(n),digits(b,n),cost);assert((a?a->cost:INT_MAX)==opt[b]);\n\
    \            if(a){int x=0,d=0;for(auto v:a->heap_nodes){assert(v>0 && v<cost.size()\
    \ && cost[v]>=0);d+=cost[v];x^=where[v];}assert(x==b && d==a->cost);}++queries;}\n\
    \    }\n    for(int it=0;it<5000;++it){int n=int(rnd()%8),m=int(rnd()%9);auto\
    \ p=digits(int(rnd()%(1<<n)),n),q=digits(int(rnd()%(1<<n)),n);\n        std::vector<SetOneOffer>\
    \ offers;\n        for(int j=0;j<m;++j){U l=rnd()%(n+1),r=rnd()%(n+1);if(l>r)std::swap(l,r);offers.push_back({l,r,int(rnd()%5)});}\n\
    \        int best=INT_MAX;for(int mask=0;mask<(1<<m);++mask){V v=p;int c=0;for(int\
    \ j=0;j<m;++j){if(mask>>j&1){\n            auto [l,r,w]=offers[j];c+=w;std::fill(v.begin()+l,v.begin()+r,1);}}\n\
    \        if(v==q)best=std::min(best,c);}\n        auto a=dictionary_set_one_cover(p,q,offers);assert((a?a->cost:INT_MAX)==best);\n\
    \        if(a){int c=0;for(auto id:a->ids){assert(id<offers.size());auto [l,r,w]=offers[id];c+=w;std::fill(p.begin()+l,p.begin()+r,1);}assert(p==q\
    \ && c==a->cost);}++queries;}\n}\nstatic void paint(){\n    for(int n=0;n<=4;++n){int\
    \ states=power(3,n);\n        for(int a=0;a<states;++a){auto p=digits(a,n,3);\n\
    \            auto dp=bfs(a,states,[&](int x,auto go){auto v=digits(x,n,3);for(int\
    \ i=0;i<n;++i)for(int c=0;c<3;++c){\n                V u=v;std::fill(u.begin(),u.begin()+i+1,c);go(code(u,3));\n\
    \                u=v;std::fill(u.begin()+i,u.end(),c);go(code(u,3));}});\n   \
    \         for(int b=0;b<states;++b){auto q=digits(b,n,3);auto ans=two_ended_literal_painting(p,q);assert(ans\
    \ && int(ans->size())==dp[b]);\n                V v=p;for(auto [l,r,c]:*ans){assert(l<r\
    \ && r<=v.size() && (l==0 || r==v.size()));std::fill(v.begin()+l,v.begin()+r,c);}assert(v==q);++queries;}\n\
    \        }\n    }\n    // Enumerate all chronological choices of positions (not\
    \ a reverse greedy).\n    for(int n=0;n<=3;++n)for(int a=0;a<(1<<n);++a)for(int\
    \ m=0;m<=4;++m)for(int s=0;s<power(3,m);++s){\n        auto p=digits(a,n),colors=digits(s,m,3);V\
    \ reached(power(3,n));\n        auto visit=[&](auto&& self,int k,V v)->void{if(k==m){reached[code(v,3)]=1;return;}\n\
    \            for(int i=0;i<n;++i){V u=v;u[i]=colors[k];self(self,k+1,u);}};visit(visit,0,p);\n\
    \        for(int b=0;b<power(3,n);++b){auto q=digits(b,n,3);auto ans=ordered_point_repainting(p,q,colors);assert(bool(ans)==bool(reached[b]));\n\
    \            if(ans){V v=p;assert(ans->size()==colors.size());for(int j=0;j<m;++j){assert((*ans)[j]<v.size());v[(*ans)[j]]=colors[j];}assert(v==q);}++queries;}\n\
    \    }\n}\nstatic void amounts(){\n    std::mt19937 rnd(34);\n    for(int n=0;n<=5;++n){int\
    \ states=power(3,n);V zero(n);\n        for(int it=0;it<50;++it){\n          \
    \  V end(n);for(int i=0;i<n;++i)end[i]=i+int(rnd()%(n-i+1));\n            for(int\
    \ mode=0;mode<(it?1:2);++mode){\n                auto d=bfs(0,states,[&](int x,auto\
    \ go){auto v=digits(x,n,3);for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r){\n    \
    \                if(mode==0?r!=end[l]:(l!=0 && r!=n))continue;\n             \
    \       auto u=v;bool ok=true;for(int i=l;i<r;++i)if(++u[i]>2)ok=false;if(ok)go(code(u,3));\n\
    \                }});\n                for(int b=0;b<states;++b){V q=digits(b,n,3),v(n);\n\
    \                    if(!mode){auto a=start_anchored_unit_intervals(zero,q,end);assert((a?a->moves:-1)==d[b]);\n\
    \                        if(a){std::int64_t num=0;for(int i=0;i<n;++i){num+=a->times[i];for(int\
    \ j=i;j<end[i];++j)v[j]+=int(a->times[i]);}assert(v==q && num==a->moves);}}\n\
    \                    else {auto a=two_ended_unit_increment(zero,q);assert((a?a->moves:-1)==d[b]);\n\
    \                        if(a){std::int64_t num=0;for(auto [l,r,k]:a->batches){assert(l<r\
    \ && (l==0 || r==v.size()));num+=k;for(U j=l;j<r;++j)v[j]+=int(k);}assert(v==q\
    \ && num==a->moves);}}\n                    ++queries;\n                }\n  \
    \          }\n        }\n        for(int b=0;b<states;++b){auto q=digits(b,n,3);auto\
    \ d=bfs(0,states,[&](int x,auto go){auto v=digits(x,n,3);\n            for(int\
    \ l=0;l<n;++l){V u=v;u[l]=q[l];go(code(u,3));u=v;for(int r=l;r<n;++r){\n     \
    \           if(v[r]>=q[r])break;\n                ++u[r];go(code(u,3));}}});\n\
    \            auto a=fence_horizontal_vertical_strokes(zero,q);assert(a && int(a->moves)==d[b]);\n\
    \            V v(n);std::int64_t num=0;for(auto [kind,l,r,k]:a->batches){assert(l<r\
    \ && r<=v.size());num+=k;\n                if(kind==FenceStrokeBatch::vertical){assert(r==l+1\
    \ && k==1);v[l]=q[l];}\n                else for(U j=l;j<r;++j){v[j]+=int(k);assert(v[j]<=q[j]);}}\n\
    \            assert(v==q && num==std::int64_t(a->moves));++queries;}\n    }\n\
    }\nint main(){\n    // Codeforces 448C, the three published examples.\n    for(auto\
    \ [target,expect]:std::vector<std::pair<V,int>>{{{2,2,1,2,1},3},{{2,2},2},{{5},1}})\n\
    \        assert(fence_horizontal_vertical_strokes(V(target.size()),target)->moves==U(expect));\n\
    \    // Codeforces 1481C, all six published cases; the witness is not unique.\n\
    \    auto sample=[](V src,V dst,V colors,bool feasible) {\n        auto a=ordered_point_repainting(src,dst,colors);assert(bool(a)==feasible);\n\
    \        if(a){assert(a->size()==colors.size());for(U j=0;j<colors.size();++j)src[a->at(j)]=colors[j];assert(src==dst);}\n\
    \    };\n    sample({1},{1},{1},true);\n    sample({1,2,2,1,1},{1,2,2,1,1},{1,2},true);\n\
    \    sample({2,2,2},{2,2,2},{2,3,2},true);\n    sample({7,3,2,1,7,9,4,2,7,9},{9,9,2,1,4,9,4,2,3,9},{9,9,7,4,3},true);\n\
    \    sample({1,2,2,1,1},{1,2,2,1,1},{3,3},false);\n    sample({3,4,2,4,1,2},{2,3,1,3,1,1},{2,2,3,4},false);\n\
    \    local_binary();subset_flips();paint();amounts();\n    assert(!dyadic_interval_flip_cost(V(3),V(3),V(6)));\n\
    \    assert(!dictionary_set_one_cover(V{0},V{1},std::vector<SetOneOffer>{{0,2,1}}));\n\
    \    assert(!clipped_lights_out_line(V{2},V{0},V{0}));\n    assert(!fence_horizontal_vertical_strokes(V{1},V{0}));\n\
    \    assert(!start_anchored_unit_intervals(V{0},V{1},V{-1}));\n    assert(!east_facilitated_flips(V{1},V{0}));\n\
    \    assert(dyadic_interval_flip_cost(V{},V{},V{})->cost==0);\n    assert(start_anchored_unit_intervals(V{INT_MIN},V{INT_MAX},V{1})->moves==4294967295LL);\n\
    \    assert(two_ended_unit_increment(V{INT_MIN},V{INT_MAX})->moves==4294967295LL);\n\
    \    const int n=200000;V p(n),q(n);std::iota(q.begin(),q.end(),0);\n    assert(fence_horizontal_vertical_strokes(p,q)->moves==U(n-1));\
    \ // no recursion on a degenerate Cartesian tree\n    std::cout<<queries<<\" bounded\
    \ exhaustive / oracle comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/ClippedLightsOutLine.hpp\"\n#include \"daily/algorithm/DictionarySetOneCover.hpp\"\
    \n#include \"daily/algorithm/DyadicIntervalFlipCost.hpp\"\n#include \"daily/algorithm/EastFacilitatedFlips.hpp\"\
    \n#include \"daily/algorithm/EqualBitPairFlipDistance.hpp\"\n#include \"daily/algorithm/FenceHorizontalVerticalStrokes.hpp\"\
    \n#include \"daily/algorithm/OrderedPointRepainting.hpp\"\n#include \"daily/algorithm/StartAnchoredUnitIntervals.hpp\"\
    \n#include \"daily/algorithm/TwoEndedLiteralPainting.hpp\"\n#include \"daily/algorithm/TwoEndedUnitIncrement.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <climits>\n#include <cstdint>\n\
    #include <iostream>\n#include <numeric>\n#include <queue>\n#include <random>\n\
    #include <vector>\nusing namespace eez::daily;\nusing V=std::vector<int>;\nusing\
    \ U=std::size_t;\nstatic int power(int b,int e) {int a=1;while(e--) a*=b;return\
    \ a;}\nstatic V digits(int x,int n,int b=2) {V a(n);for(int &v:a){v=x%b;x/=b;}return\
    \ a;}\nstatic int code(const V&a,int b=2){int x=0;for(U i=a.size();i--;)x=x*b+a[i];return\
    \ x;}\nstatic long long queries;\ntemplate<class Neighbors>static V bfs(int st,int\
    \ states,Neighbors neighbors){\n    V d(states,-1);std::queue<int>w;w.push(st);d[st]=0;\n\
    \    while(!w.empty()){int u=w.front();w.pop();neighbors(u,[&](int v){if(d[v]==-1){d[v]=d[u]+1;w.push(v);}});}return\
    \ d;\n}\nstatic void local_binary(){\n    for(int n=0;n<=7;++n)for(int a=0;a<(1<<n);++a){\n\
    \        auto p=digits(a,n);\n        auto east=bfs(a,1<<n,[&](int x,auto go){for(int\
    \ i=1;i<n;++i)if(x&(1<<(i-1)))go(x^(1<<i));});\n        auto equal=bfs(a,1<<n,[&](int\
    \ x,auto go){for(int i=1;i<n;++i)if(((x>>i)^(x>>(i-1)))%2==0)go(x^(3<<(i-1)));});\n\
    \        for(int b=0;b<(1<<n);++b){auto q=digits(b,n),v=p;auto s=east_facilitated_flips(p,q);auto\
    \ c=equal_bit_pair_flip_distance(p,q);\n            assert((c?*c:-1)==equal[b]\
    \ && (s?int(s->size()):-1)==east[b]);\n            if(s){for(auto i:*s){assert(i>0\
    \ && i<v.size() && v[i-1]==1);v[i]^=1;}assert(v==q);}queries+=2;\n        }\n\
    \    }\n}\nstatic void subset_flips(){\n    std::mt19937 rnd(71);\n    for(int\
    \ n=0;n<=8;++n)for(int it=0;it<16;++it){\n        V cost(n);for(auto &c:cost)c=int(rnd()%6)-1;\n\
    \        V opt(1<<n,INT_MAX);\n        for(int m=0;m<(1<<n);++m){int out=0,d=0;bool\
    \ ok=true;for(int i=0;i<n;++i){if(m>>i&1){\n            if(cost[i]<0){ok=false;break;}d+=cost[i];\n\
    \            for(int j=std::max(0,i-1);j<std::min(n,i+2);++j)out^=1<<j;\n    \
    \    }}\n        if(ok)opt[out]=std::min(opt[out],d);}\n        for(int b=0;b<(1<<n);++b){auto\
    \ q=digits(b,n);auto a=clipped_lights_out_line(V(n),q,cost);\n            assert((a?a->cost:INT_MAX)==opt[b]);if(a){V\
    \ p(n);int d=0;for(auto i:a->centers){\n                assert(i<p.size() && cost[i]>=0);d+=cost[i];for(int\
    \ j=std::max(0,int(i)-1);j<std::min(n,int(i)+2);++j)p[j]^=1;\n            }assert(p==q\
    \ && d==a->cost);}++queries;}\n    }\n    for(int n:{1,2,4,8})for(int it=0;it<5;++it){\n\
    \        V cost(2*n);for(auto &c:cost)c=int(rnd()%6)-1;\n        V opt(1<<n,INT_MAX),where(2*n);\n\
    \        for(int i=n;i<2*n;++i)where[i]=1<<(i-n);\n        for(int i=n-1;i;--i)where[i]=where[2*i]|where[2*i+1];\n\
    \        for(int m=0;m<(1<<(2*n-1));++m){int d=0,out=0;bool ok=true;for(int i=1;i<2*n;++i){if(m>>(i-1)&1){\n\
    \            if(cost[i]<0){ok=false;break;}d+=cost[i];out^=where[i];}}\n     \
    \   if(ok)opt[out]=std::min(opt[out],d);}\n        for(int b=0;b<(1<<n);++b){auto\
    \ a=dyadic_interval_flip_cost(V(n),digits(b,n),cost);assert((a?a->cost:INT_MAX)==opt[b]);\n\
    \            if(a){int x=0,d=0;for(auto v:a->heap_nodes){assert(v>0 && v<cost.size()\
    \ && cost[v]>=0);d+=cost[v];x^=where[v];}assert(x==b && d==a->cost);}++queries;}\n\
    \    }\n    for(int it=0;it<5000;++it){int n=int(rnd()%8),m=int(rnd()%9);auto\
    \ p=digits(int(rnd()%(1<<n)),n),q=digits(int(rnd()%(1<<n)),n);\n        std::vector<SetOneOffer>\
    \ offers;\n        for(int j=0;j<m;++j){U l=rnd()%(n+1),r=rnd()%(n+1);if(l>r)std::swap(l,r);offers.push_back({l,r,int(rnd()%5)});}\n\
    \        int best=INT_MAX;for(int mask=0;mask<(1<<m);++mask){V v=p;int c=0;for(int\
    \ j=0;j<m;++j){if(mask>>j&1){\n            auto [l,r,w]=offers[j];c+=w;std::fill(v.begin()+l,v.begin()+r,1);}}\n\
    \        if(v==q)best=std::min(best,c);}\n        auto a=dictionary_set_one_cover(p,q,offers);assert((a?a->cost:INT_MAX)==best);\n\
    \        if(a){int c=0;for(auto id:a->ids){assert(id<offers.size());auto [l,r,w]=offers[id];c+=w;std::fill(p.begin()+l,p.begin()+r,1);}assert(p==q\
    \ && c==a->cost);}++queries;}\n}\nstatic void paint(){\n    for(int n=0;n<=4;++n){int\
    \ states=power(3,n);\n        for(int a=0;a<states;++a){auto p=digits(a,n,3);\n\
    \            auto dp=bfs(a,states,[&](int x,auto go){auto v=digits(x,n,3);for(int\
    \ i=0;i<n;++i)for(int c=0;c<3;++c){\n                V u=v;std::fill(u.begin(),u.begin()+i+1,c);go(code(u,3));\n\
    \                u=v;std::fill(u.begin()+i,u.end(),c);go(code(u,3));}});\n   \
    \         for(int b=0;b<states;++b){auto q=digits(b,n,3);auto ans=two_ended_literal_painting(p,q);assert(ans\
    \ && int(ans->size())==dp[b]);\n                V v=p;for(auto [l,r,c]:*ans){assert(l<r\
    \ && r<=v.size() && (l==0 || r==v.size()));std::fill(v.begin()+l,v.begin()+r,c);}assert(v==q);++queries;}\n\
    \        }\n    }\n    // Enumerate all chronological choices of positions (not\
    \ a reverse greedy).\n    for(int n=0;n<=3;++n)for(int a=0;a<(1<<n);++a)for(int\
    \ m=0;m<=4;++m)for(int s=0;s<power(3,m);++s){\n        auto p=digits(a,n),colors=digits(s,m,3);V\
    \ reached(power(3,n));\n        auto visit=[&](auto&& self,int k,V v)->void{if(k==m){reached[code(v,3)]=1;return;}\n\
    \            for(int i=0;i<n;++i){V u=v;u[i]=colors[k];self(self,k+1,u);}};visit(visit,0,p);\n\
    \        for(int b=0;b<power(3,n);++b){auto q=digits(b,n,3);auto ans=ordered_point_repainting(p,q,colors);assert(bool(ans)==bool(reached[b]));\n\
    \            if(ans){V v=p;assert(ans->size()==colors.size());for(int j=0;j<m;++j){assert((*ans)[j]<v.size());v[(*ans)[j]]=colors[j];}assert(v==q);}++queries;}\n\
    \    }\n}\nstatic void amounts(){\n    std::mt19937 rnd(34);\n    for(int n=0;n<=5;++n){int\
    \ states=power(3,n);V zero(n);\n        for(int it=0;it<50;++it){\n          \
    \  V end(n);for(int i=0;i<n;++i)end[i]=i+int(rnd()%(n-i+1));\n            for(int\
    \ mode=0;mode<(it?1:2);++mode){\n                auto d=bfs(0,states,[&](int x,auto\
    \ go){auto v=digits(x,n,3);for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r){\n    \
    \                if(mode==0?r!=end[l]:(l!=0 && r!=n))continue;\n             \
    \       auto u=v;bool ok=true;for(int i=l;i<r;++i)if(++u[i]>2)ok=false;if(ok)go(code(u,3));\n\
    \                }});\n                for(int b=0;b<states;++b){V q=digits(b,n,3),v(n);\n\
    \                    if(!mode){auto a=start_anchored_unit_intervals(zero,q,end);assert((a?a->moves:-1)==d[b]);\n\
    \                        if(a){std::int64_t num=0;for(int i=0;i<n;++i){num+=a->times[i];for(int\
    \ j=i;j<end[i];++j)v[j]+=int(a->times[i]);}assert(v==q && num==a->moves);}}\n\
    \                    else {auto a=two_ended_unit_increment(zero,q);assert((a?a->moves:-1)==d[b]);\n\
    \                        if(a){std::int64_t num=0;for(auto [l,r,k]:a->batches){assert(l<r\
    \ && (l==0 || r==v.size()));num+=k;for(U j=l;j<r;++j)v[j]+=int(k);}assert(v==q\
    \ && num==a->moves);}}\n                    ++queries;\n                }\n  \
    \          }\n        }\n        for(int b=0;b<states;++b){auto q=digits(b,n,3);auto\
    \ d=bfs(0,states,[&](int x,auto go){auto v=digits(x,n,3);\n            for(int\
    \ l=0;l<n;++l){V u=v;u[l]=q[l];go(code(u,3));u=v;for(int r=l;r<n;++r){\n     \
    \           if(v[r]>=q[r])break;\n                ++u[r];go(code(u,3));}}});\n\
    \            auto a=fence_horizontal_vertical_strokes(zero,q);assert(a && int(a->moves)==d[b]);\n\
    \            V v(n);std::int64_t num=0;for(auto [kind,l,r,k]:a->batches){assert(l<r\
    \ && r<=v.size());num+=k;\n                if(kind==FenceStrokeBatch::vertical){assert(r==l+1\
    \ && k==1);v[l]=q[l];}\n                else for(U j=l;j<r;++j){v[j]+=int(k);assert(v[j]<=q[j]);}}\n\
    \            assert(v==q && num==std::int64_t(a->moves));++queries;}\n    }\n\
    }\nint main(){\n    // Codeforces 448C, the three published examples.\n    for(auto\
    \ [target,expect]:std::vector<std::pair<V,int>>{{{2,2,1,2,1},3},{{2,2},2},{{5},1}})\n\
    \        assert(fence_horizontal_vertical_strokes(V(target.size()),target)->moves==U(expect));\n\
    \    // Codeforces 1481C, all six published cases; the witness is not unique.\n\
    \    auto sample=[](V src,V dst,V colors,bool feasible) {\n        auto a=ordered_point_repainting(src,dst,colors);assert(bool(a)==feasible);\n\
    \        if(a){assert(a->size()==colors.size());for(U j=0;j<colors.size();++j)src[a->at(j)]=colors[j];assert(src==dst);}\n\
    \    };\n    sample({1},{1},{1},true);\n    sample({1,2,2,1,1},{1,2,2,1,1},{1,2},true);\n\
    \    sample({2,2,2},{2,2,2},{2,3,2},true);\n    sample({7,3,2,1,7,9,4,2,7,9},{9,9,2,1,4,9,4,2,3,9},{9,9,7,4,3},true);\n\
    \    sample({1,2,2,1,1},{1,2,2,1,1},{3,3},false);\n    sample({3,4,2,4,1,2},{2,3,1,3,1,1},{2,2,3,4},false);\n\
    \    local_binary();subset_flips();paint();amounts();\n    assert(!dyadic_interval_flip_cost(V(3),V(3),V(6)));\n\
    \    assert(!dictionary_set_one_cover(V{0},V{1},std::vector<SetOneOffer>{{0,2,1}}));\n\
    \    assert(!clipped_lights_out_line(V{2},V{0},V{0}));\n    assert(!fence_horizontal_vertical_strokes(V{1},V{0}));\n\
    \    assert(!start_anchored_unit_intervals(V{0},V{1},V{-1}));\n    assert(!east_facilitated_flips(V{1},V{0}));\n\
    \    assert(dyadic_interval_flip_cost(V{},V{},V{})->cost==0);\n    assert(start_anchored_unit_intervals(V{INT_MIN},V{INT_MAX},V{1})->moves==4294967295LL);\n\
    \    assert(two_ended_unit_increment(V{INT_MIN},V{INT_MAX})->moves==4294967295LL);\n\
    \    const int n=200000;V p(n),q(n);std::iota(q.begin(),q.end(),0);\n    assert(fence_horizontal_vertical_strokes(p,q)->moves==U(n-1));\
    \ // no recursion on a degenerate Cartesian tree\n    std::cout<<queries<<\" bounded\
    \ exhaustive / oracle comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/ClippedLightsOutLine.hpp
  - daily/algorithm/DictionarySetOneCover.hpp
  - daily/algorithm/DyadicIntervalFlipCost.hpp
  - daily/algorithm/EastFacilitatedFlips.hpp
  - daily/algorithm/EqualBitPairFlipDistance.hpp
  - daily/algorithm/FenceHorizontalVerticalStrokes.hpp
  - daily/algorithm/OrderedPointRepainting.hpp
  - daily/algorithm/StartAnchoredUnitIntervals.hpp
  - daily/algorithm/TwoEndedLiteralPainting.hpp
  - daily/algorithm/TwoEndedUnitIncrement.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range_01.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:50:26+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range_01.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range_01.cpp
- /library/tests/sequence_transforms/range_01.cpp.html
title: tests/sequence_transforms/range_01.cpp
---
