---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ComplementPairErasure.hpp
    title: "\u548C\u304C\u4E00\u5B9A\u306E\u96A3\u63A5\u4E8C\u8981\u7D20\u3092\u6D88\
      \u3059"
  - icon: ':warning:'
    path: daily/algorithm/EqualEndpointBlockErasure.hpp
    title: "\u4E21\u7AEF\u306E\u5024\u304C\u7B49\u3057\u3044\u533A\u9593\u3092\u307E\
      \u3068\u3081\u3066\u524A\u9664\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MedianTripleContraction.hpp
    title: "\u96A3\u308A\u5408\u3046\u4E09\u70B9\u3092\u4E2D\u592E\u5024\u4E00\u500B\
      \u306B\u7E2E\u7D04\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MenorahExceptOneFlips.hpp
    title: "\u50241\u306E\u4E00\u70B9\u3092\u9664\u304F\u5168\u30D3\u30C3\u30C8\u306E\
      \u53CD\u8EE2\u306B\u3088\u308B\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/NeighborSplashReduction.hpp
    title: "\u4E2D\u5FC3\u3092 A\u30FB\u4E21\u96A3\u3092 B \u3060\u3051\u6E1B\u7B97\
      \u3059\u308B\u76EE\u6A19\u5024\u4ED8\u304D\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/PlateauUnitGrowth.hpp
    title: "\u6975\u5927\u540C\u5024\u533A\u9593\u3078\u306E\u5358\u4F4D\u52A0\u7B97\
      \u306B\u3088\u308B\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/PositiveComponentPeeling.hpp
    title: "\u6B63\u306E\u9023\u7D50\u533A\u9593\u5168\u4F53\u304B\u3089\u305D\u306E\
      \u6700\u5C0F\u5024\u3092\u5F15\u304F"
  - icon: ':warning:'
    path: daily/algorithm/RightHalfCopyUniform.hpp
    title: "\u5076\u6570\u9577\u533A\u9593\u306E\u53F3\u534A\u5206\u3092\u5DE6\u534A\
      \u5206\u306B\u8907\u5199\u3057\u3066\u305D\u308D\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SeededEnergyExpansion.hpp
    title: "\u9078\u629E\u533A\u9593\u3092\u96A3\u63A5\u8981\u7D20\u3067\u62E1\u5F35\
      \u3057\u3066\u9014\u4E2D\u306E\u7D2F\u7A4D\u91CF\u3092\u975E\u8CA0\u306B\u3059\
      \u308B\u53EF\u5426"
  - icon: ':warning:'
    path: daily/algorithm/SharedBitFloorHalving.hpp
    title: "\u5168\u8981\u7D20\u306B\u540C\u3058\u30D3\u30C3\u30C8\u3092\u8DB3\u3057\
      \u3066\u304B\u3089\u534A\u6E1B\u3059\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/PlateauUnitGrowth.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PlateauUnitGrowth.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n// Select a maximal equal-valued run and increment the entire run by one.\n\
    inline std::optional<std::uint64_t> plateau_unit_growth(\n        std::span<const\
    \ int> p,std::span<const int> q){\n    if(p.size()!=q.size())return std::nullopt;\n\
    \    std::uint64_t ans=0;\n    for(std::size_t i=0;i<p.size();++i){\n        if(p[i]>q[i])return\
    \ std::nullopt;\n        if(i && ((q[i-1]<q[i] && p[i-1]>=p[i]) ||\n         \
    \        (q[i-1]>q[i] && p[i-1]<=p[i])))return std::nullopt;\n        const auto\
    \ d=(i==0 || q[i-1]!=q[i])?std::int64_t(q[i])-p[i]:\n                        \
    \ std::max<std::int64_t>(0,std::int64_t(p[i-1])-p[i]);\n        if(ans>std::numeric_limits<std::uint64_t>::max()-std::uint64_t(d))\n\
    \            throw std::overflow_error(\"plateau move count\");\n        ans+=std::uint64_t(d);\n\
    \    }\n    return ans;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/RightHalfCopyUniform.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RightHalfCopyUniform.hpp.html\n\
    #line 7 \"daily/algorithm/RightHalfCopyUniform.hpp\"\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct RightHalfCopyStep{std::size_t left,half;};\n// Copy the\
    \ right half of an even-length interval onto its left half.\ninline std::optional<std::vector<RightHalfCopyStep>>\
    \ right_half_copy_uniform(\n        std::span<const int> p,int value){\n    std::vector<RightHalfCopyStep>\
    \ answer;\n    if(p.empty())return answer;\n    if(p.back()!=value)return std::nullopt;\n\
    \    std::size_t end=p.size()-1;\n    while(end){\n        if(p[end-1]==value){--end;continue;}\n\
    \        const auto k=std::min(end,p.size()-end);\n        answer.push_back({end-k,k});end-=k;\n\
    \    }\n    return answer;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/SeededEnergyExpansion.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SeededEnergyExpansion.hpp.html\n\
    #line 10 \"daily/algorithm/SeededEnergyExpansion.hpp\"\n\nnamespace eez::daily\
    \ {\n// The seed is occupied initially and has no energy effect. Absorbing a neighbor\n\
    // applies its signed energy, and the new balance must never become negative.\n\
    inline std::optional<std::vector<std::size_t>> seeded_energy_expansion(\n    \
    \    std::span<const int> p,std::size_t seed,std::size_t left,std::size_t right,\n\
    \        int initial,std::size_t cell_budget=8'000'000){\n    if(initial<0 ||\
    \ left>seed || seed>=right || right>p.size())return std::nullopt;\n    if(right-left>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"interval too long\");\n    const auto a=seed-left,b=right-1-seed;\n\
    \    if((a+1)>cell_budget/(b+1))throw std::length_error(\"energy DP budget\");\n\
    \    std::vector<std::int64_t> x(a+1),y(b+1);\n    for(std::size_t i=1;i<=a;++i)x[i]=x[i-1]+p[seed-i];\n\
    \    for(std::size_t j=1;j<=b;++j)y[j]=y[j-1]+p[seed+j];\n    std::vector<unsigned\
    \ char> pred((a+1)*(b+1));pred[0]=3;\n    for(std::size_t i=0;i<=a;++i)for(std::size_t\
    \ j=0;j<=b;++j){\n        const auto k=i*(b+1)+j;\n        if(k==0 || std::int64_t(initial)+x[i]+y[j]<0)continue;\n\
    \        if(i && pred[k-(b+1)])pred[k]=1;\n        else if(j && pred[k-1])pred[k]=2;\n\
    \    }\n    if(!pred.back())return std::nullopt;\n    std::vector<std::size_t>\
    \ ans(a+b);\n    for(std::size_t i=a,j=b;i+j;){\n        if(pred[i*(b+1)+j]==1){ans[i+j-1]=seed-i;--i;}\n\
    \        else{ans[i+j-1]=seed+j;--j;}\n    }\n    return ans;\n}\n}  // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/ComplementPairErasure.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ComplementPairErasure.hpp.html\n\
    #line 6 \"daily/algorithm/ComplementPairErasure.hpp\"\n#include <map>\n#line 10\
    \ \"daily/algorithm/ComplementPairErasure.hpp\"\n#include <utility>\n#line 12\
    \ \"daily/algorithm/ComplementPairErasure.hpp\"\n\nnamespace eez::daily {\n//\
    \ Delete adjacent pairs whose values sum to h. Returned pairs are original IDs.\n\
    inline std::optional<std::vector<std::pair<std::size_t,std::size_t>>> complement_pair_erasure(\n\
    \        std::span<const int> p,std::span<const int> q,std::int64_t h){\n    if(q.size()>p.size()\
    \ || (p.size()-q.size())%2)return std::nullopt;\n    std::map<std::pair<std::size_t,int>,std::size_t>\
    \ trie;\n    std::vector<std::pair<std::size_t,int>> node(1);\n    auto next=[&](std::size_t\
    \ s,int x){\n        if(s && std::int64_t(node[s].second)+x==h)return node[s].first;\n\
    \        auto key=std::pair{s,x};auto [it,fresh]=trie.emplace(key,node.size());\n\
    \        if(fresh)node.push_back(key);\n        return it->second;\n    };\n \
    \   std::vector<std::size_t> before(p.size()+1);\n    for(std::size_t i=0;i<p.size();++i)before[i+1]=next(before[i],p[i]);\n\
    \    std::vector<bool> keep(p.size());std::size_t pos=0,state=0;\n    for(int\
    \ x:q){\n        while(pos<p.size() && (p[pos]!=x || before[pos]!=state))++pos;\n\
    \        if(pos==p.size())return std::nullopt;\n        keep[pos++]=true;state=next(state,x);\n\
    \    }\n    if(before.back()!=state)return std::nullopt;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ ans;\n    std::vector<std::size_t> stack;\n    for(std::size_t i=0;i<p.size();++i){\n\
    \        if(keep[i]){stack.clear();continue;}\n        if(!stack.empty() && std::int64_t(p[stack.back()])+p[i]==h){\n\
    \            ans.emplace_back(stack.back(),i);stack.pop_back();\n        }else\
    \ stack.push_back(i);\n    }\n    return ans;\n}\n}  // namespace eez::daily\n\
    #line 2 \"daily/algorithm/MenorahExceptOneFlips.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MenorahExceptOneFlips.hpp.html\n\
    #line 8 \"daily/algorithm/MenorahExceptOneFlips.hpp\"\n\nnamespace eez::daily\
    \ {\n// Choose a lit bit and flip every other bit. A shortest sequence of chosen\
    \ IDs.\ninline std::optional<std::vector<std::size_t>> menorah_except_one_flips(\n\
    \        std::span<const int> p,std::span<const int> q){\n    if(p.size()!=q.size())return\
    \ std::nullopt;\n    std::size_t a=0,b=0,d=0,common=p.size();\n    for(std::size_t\
    \ i=0;i<p.size();++i){\n        if((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1))return\
    \ std::nullopt;\n        a+=std::size_t(p[i]);b+=std::size_t(q[i]);d+=p[i]!=q[i];\n\
    \        if(p[i] && q[i])common=i;\n    }\n    const bool even=a==b,odd=common<p.size()\
    \ && b-1==p.size()-a;\n    if(!even && !odd)return std::nullopt;\n    const bool\
    \ first=odd && (!even || p.size()-d<d);\n    std::vector<std::size_t> ans,off,on;if(first)ans.push_back(common);\n\
    \    for(std::size_t i=0;i<p.size();++i){\n        const int x=p[i]^int(first\
    \ && i!=common);\n        if(x!=q[i]){if(x)off.push_back(i);else on.push_back(i);}\n\
    \    }\n    for(std::size_t j=0;j<off.size();++j){ans.push_back(off[j]);ans.push_back(on[j]);}\n\
    \    return ans;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/EqualEndpointBlockErasure.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualEndpointBlockErasure.hpp.html\n\
    #line 11 \"daily/algorithm/EqualEndpointBlockErasure.hpp\"\n\nnamespace eez::daily\
    \ {\n// Delete a nonempty interval whose first and last values are equal (singletons\
    \ allowed).\n// The optimal witness consists of disjoint original half-open intervals,\
    \ left to right.\ninline std::optional<std::vector<std::pair<std::size_t,std::size_t>>>\
    \ equal_endpoint_block_erasure(\n        std::span<const int> p,std::span<const\
    \ int> q,std::size_t budget=8'000'000){\n    if(q.size()>p.size())return std::nullopt;\n\
    \    if(p.size()>=std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    const int n=int(p.size()),m=int(q.size()),inf=n+1;\n\
    \    if((p.size()+1)>budget/(q.size()+1))throw std::length_error(\"endpoint DP\
    \ budget\");\n    std::vector<int> previous(n+1,inf),current(n+1,inf);\n    std::vector<int>\
    \ back((p.size()+1)*(q.size()+1),-2);\n    for(int j=0;j<=m;++j){\n        std::map<int,std::pair<int,int>>\
    \ best;current[0]=j?inf:0;\n        for(int i=1;i<=n;++i){\n            auto [it,_]=best.try_emplace(p[i-1],inf,-1);\n\
    \            if(current[i-1]<it->second.first)it->second={current[i-1],i-1};\n\
    \            const auto [val,pos]=it->second;\n            auto& link=back[std::size_t(j)*(p.size()+1)+i];current[i]=inf;\n\
    \            if(val!=inf){current[i]=val+1;link=pos;}\n            if(j && p[i-1]==q[j-1]\
    \ && previous[i-1]<current[i]){\n                current[i]=previous[i-1];link=-1;\n\
    \            }\n        }\n        current.swap(previous);\n    }\n    if(previous[n]==inf)return\
    \ std::nullopt;\n    std::vector<std::pair<std::size_t,std::size_t>> ans(static_cast<std::size_t>(previous[n]),{0,0});\n\
    \    auto k=ans.size();\n    for(int i=n,j=m;i;){\n        const int a=back[std::size_t(j)*(p.size()+1)+i];\n\
    \        if(a<0){--i;--j;}else{ans[--k]={std::size_t(a),std::size_t(i)};i=a;}\n\
    \    }\n    return ans;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/MedianTripleContraction.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MedianTripleContraction.hpp.html\n\
    #line 4 \"daily/algorithm/MedianTripleContraction.hpp\"\n#include <bit>\n#line\
    \ 12 \"daily/algorithm/MedianTripleContraction.hpp\"\n\nnamespace eez::daily {\n\
    // Replace three consecutive values by their median. A forest of cuts identifies\n\
    // the three live adjacent subtrees by original index boundaries.\nstruct MedianTripleJoin{int\
    \ left,middle1,middle2,right,value;};\ninline std::optional<std::vector<MedianTripleJoin>>\
    \ median_triple_contraction(\n        std::span<const int> p,std::span<const int>\
    \ q,int n_limit=56){\n    if(q.size()>p.size() || (p.size()-q.size())%2 || (q.empty()\
    \ && !p.empty()))return std::nullopt;\n    if(n_limit<0 || p.size()>std::size_t(std::min(n_limit,64)))throw\
    \ std::length_error(\"median triples N limit\");\n    const int n=int(p.size()),m=int(q.size());\n\
    \    using U=std::uint64_t;std::vector<int> values(p.begin(),p.end());\n    std::sort(values.begin(),values.end());values.erase(std::unique(values.begin(),values.end()),values.end());\n\
    \    auto rank=[&](int x){return int(std::lower_bound(values.begin(),values.end(),x)-values.begin());};\n\
    \    auto low=[](U x){return int(std::countr_zero(x));};\n    auto high=[](U x){return\
    \ 63-int(std::countl_zero(x));};\n    auto mid=[&](U a,U b,U c){\n        // The\
    \ other two children must straddle the candidate in either order.\n        auto\
    \ interval=[](int x,int y){return x>y?U(0):(~U(0)<<x)&(~U(0)>>(63-y));};\n   \
    \     return a&(interval(low(b),high(c))|interval(low(c),high(b)));\n    };\n\
    \    std::vector<std::vector<U>> masks(n+1,std::vector<U>(n+1));\n    for(int\
    \ i=0;i<n;++i)masks[i][i+1]=U(1)<<rank(p[i]);\n    for(int w=3;w<=n;w+=2)for(int\
    \ l=0;l+w<=n;++l){\n        const int r=l+w;\n        for(int i=l+1;i<r-1;i+=2)for(int\
    \ j=i+1;j<r;j+=2){\n            const U a=masks[l][i],b=masks[i][j],c=masks[j][r];\n\
    \            masks[l][r]|=mid(a,b,c)|mid(b,a,c)|mid(c,a,b);\n        }\n    }\n\
    \    std::vector<std::vector<int>> cut(m+1,std::vector<int>(n+1,-1));cut[0][0]=0;\n\
    \    for(int z=0;z<m;++z){\n        const int v=rank(q[z]);\n        if(v==int(values.size())\
    \ || values[v]!=q[z])return std::nullopt;\n        for(int l=0;l<n;++l)if(cut[z][l]>=0){\n\
    \            for(int r=l+1;r<=n;r+=2)if(masks[l][r]&(U(1)<<v))cut[z+1][r]=l;\n\
    \        }\n    }\n    if(cut[m][n]<0)return std::nullopt;\n    std::vector<MedianTripleJoin>\
    \ out;\n    auto emit=[&](auto&& self,int l,int r,int v)->void{\n        if(l+1==r)return;\n\
    \        for(int i=l+1;i<r-1;i+=2)for(int j=i+1;j<r;j+=2){\n            const\
    \ U s[3]{masks[l][i],masks[i][j],masks[j][r]};\n            for(int t=0;t<3;++t)if(s[t]&(U(1)<<v))for(int\
    \ order=1;order<=2;++order){\n                const int a=(t+order)%3,b=3-t-a;int\
    \ chosen[3];\n                if(low(s[a])>v || high(s[b])<v)continue;\n     \
    \           chosen[t]=v;chosen[a]=low(s[a]);chosen[b]=high(s[b]);\n          \
    \      self(self,l,i,chosen[0]);self(self,i,j,chosen[1]);self(self,j,r,chosen[2]);\n\
    \                out.push_back({l,i,j,r,values[v]});return;\n            }\n \
    \       }\n        throw std::logic_error(\"median witness missing\");\n    };\n\
    \    for(int z=m,r=n;z;--z){const int l=cut[z][r];emit(emit,l,r,rank(q[z-1]));r=l;}\n\
    \    return out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/PositiveComponentPeeling.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PositiveComponentPeeling.hpp.html\n\
    #line 10 \"daily/algorithm/PositiveComponentPeeling.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PositivePeel{std::size_t left,right;int amount;};\n// On a maximal\
    \ positive component, subtract its current minimum everywhere.\ninline std::optional<std::vector<PositivePeel>>\
    \ positive_component_peeling(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    if(p.size()!=q.size())return std::nullopt;\n    const auto n=p.size();std::vector<PositivePeel>\
    \ ans;if(!n)return ans;\n    std::vector<std::size_t> lc(n,n),rc(n,n),st;std::vector<int>\
    \ d(n);\n    for(std::size_t i=0;i<n;++i){\n        if(q[i]<0 || p[i]<q[i])return\
    \ std::nullopt;\n        d[i]=p[i]-q[i];auto last=n;\n        while(!st.empty()\
    \ && p[st.back()]>p[i]){last=st.back();st.pop_back();}\n        if(!st.empty())rc[st.back()]=i;\n\
    \        lc[i]=last;st.push_back(i);\n    }\n    const auto root=st.front();std::vector<std::size_t>\
    \ order{root},lo(n),hi(n);\n    std::vector<int> mn=d,mx=d;\n    for(std::size_t\
    \ k=0;k<order.size();++k){\n        const auto x=order[k];\n        if(lc[x]!=n)order.push_back(lc[x]);\n\
    \        if(rc[x]!=n)order.push_back(rc[x]);\n    }\n    for(auto it=order.rbegin();it!=order.rend();++it){\n\
    \        const auto x=*it;lo[x]=x;hi[x]=x+1;\n        for(auto y:{lc[x],rc[x]})if(y!=n){\n\
    \            lo[x]=std::min(lo[x],lo[y]);hi[x]=std::max(hi[x],hi[y]);\n      \
    \      mn[x]=std::min(mn[x],mn[y]);mx[x]=std::max(mx[x],mx[y]);\n        }\n \
    \   }\n    std::vector<std::pair<std::size_t,int>> todo{ {root,0} };\n    while(!todo.empty()){\n\
    \        const auto [x,base]=todo.back();todo.pop_back();\n        if(mn[x]==base\
    \ && mx[x]==base)continue;\n        if(q[x]!=0)return std::nullopt;\n        if(p[x]>base)ans.push_back({lo[x],hi[x],p[x]-base});\n\
    \        for(auto y:{rc[x],lc[x]})if(y!=n)todo.emplace_back(y,p[x]);\n    }\n\
    \    return ans;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/SharedBitFloorHalving.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedBitFloorHalving.hpp.html\n\
    #line 9 \"daily/algorithm/SharedBitFloorHalving.hpp\"\n\nnamespace eez::daily\
    \ {\n// Every step chooses b in {0,1} and simultaneously writes floor((x+b)/2).\n\
    inline std::optional<std::vector<int>> shared_bit_floor_halving(\n        std::span<const\
    \ std::uint32_t> p,std::span<const std::uint32_t> q){\n    if(p.size()!=q.size())return\
    \ std::nullopt;\n    for(int k=0;k<=32;++k){\n        const std::uint64_t d=std::uint64_t(1)<<k;std::uint64_t\
    \ lo=0,hi=d-1;\n        for(std::size_t i=0;i<p.size();++i){\n            const\
    \ auto y=std::uint64_t(q[i])*d;\n            if(y>std::uint64_t(p[i])+d-1){lo=1;hi=0;break;}\n\
    \            if(y+d-1<p[i]){lo=1;hi=0;break;}\n            if(y>p[i])lo=std::max(lo,y-p[i]);\n\
    \            hi=std::min(hi,y+d-1-p[i]);\n        }\n        if(lo<=hi){\n   \
    \         std::vector<int> ans;for(int t=0;t<k;++t)ans.push_back(int((lo>>t)&1));\n\
    \            return ans;\n        }\n    }\n    return std::nullopt;\n}\n}  //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/NeighborSplashReduction.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSplashReduction.hpp.html\n\
    #line 11 \"daily/algorithm/NeighborSplashReduction.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct NeighborSplashPlan{std::int64_t moves;std::vector<int> uses;};\n//\
    \ Firing an allowed center subtracts A there and B one step to either side.\n\
    // Each cell saturates at its OWN target (overkill is allowed).\ninline std::optional<NeighborSplashPlan>\
    \ neighbor_splash_reduction(\n        std::span<const int> p,std::span<const int>\
    \ q,std::span<const int> allowed,\n        int a,int b,std::size_t cell_budget=8'000'000){\n\
    \    if(a<=0 || b<=0 || p.size()!=q.size() || p.size()!=allowed.size())return\
    \ std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    const int n=int(p.size());\n\
    \    if(!n)return NeighborSplashPlan{0,{}};\n    std::vector<std::int64_t> need(n);\n\
    \    std::int64_t maxneed=0;\n    for(int i=0;i<n;++i){\n        if(p[i]<q[i]\
    \ || (allowed[i]!=0 && allowed[i]!=1))return std::nullopt;\n        need[i]=std::int64_t(p[i])-q[i];maxneed=std::max(maxneed,need[i]);\n\
    \    }\n    if(maxneed==0)return NeighborSplashPlan{0,std::vector<int>(n)};\n\
    \    const int h=std::min(a,b);const auto upper=(maxneed+h-1)/h;\n    if(upper>=std::numeric_limits<int>::max())throw\
    \ std::length_error(\"splash count limit\");\n    const int k=int(upper),w=k+1;\n\
    \    if(std::size_t(w)>cell_budget/std::size_t(n)/std::size_t(w))throw std::length_error(\"\
    splash DP budget\");\n    const auto rows=std::size_t(w)*w;const auto inf=std::numeric_limits<std::int64_t>::max();\n\
    \    std::vector<int> back(std::size_t(n)*rows,-1),suffix(w);\n    std::vector<std::int64_t>\
    \ dp(rows,inf),next(rows);\n    auto key=[&](int x,int y){return std::size_t(x)*w+y;};\n\
    \    for(int v=0;v<=(allowed[0]?k:0);++v)dp[key(0,v)]=v;\n    for(int i=0;i<n;++i){\n\
    \        std::fill(next.begin(),next.end(),inf);\n        for(int v=0;v<=(allowed[i]?k:0);++v){\n\
    \            int best=-1;\n            for(int u=k;u>=0;--u){\n              \
    \  if(dp[key(u,v)]!=inf && (best<0 || dp[key(u,v)]<dp[key(best,v)]))best=u;\n\
    \                suffix[u]=best;\n            }\n            for(int z=0;z<=((i+1<n\
    \ && allowed[i+1])?k:0);++z){\n                const auto rem=need[i]-std::int64_t(a)*v-std::int64_t(b)*z;\n\
    \                const auto required=rem<=0?0:(rem+b-1)/b;\n                if(required>k)continue;\n\
    \                const int u=suffix[std::size_t(required)];\n                if(u>=0){\n\
    \                    next[key(v,z)]=dp[key(u,v)]+z;\n                    back[std::size_t(i)*rows+key(v,z)]=u;\n\
    \                }\n            }\n        }\n        dp.swap(next);\n    }\n\
    \    int v=0;for(int x=1;x<=k;++x)if(dp[key(x,0)]<dp[key(v,0)])v=x;\n    if(dp[key(v,0)]==inf)return\
    \ std::nullopt;\n    NeighborSplashPlan result{dp[key(v,0)],std::vector<int>(n)};\n\
    \    for(int i=n-1,z=0;i>=0;--i){\n        result.uses[i]=v;const int u=back[std::size_t(i)*rows+key(v,z)];z=v;v=u;\n\
    \    }\n    return result;\n}\n}  // namespace eez::daily\n#line 12 \"tests/sequence_transforms/range_06.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#line 15 \"tests/sequence_transforms/range_06.cpp\"\
    \n#include <numeric>\n#include <queue>\n#line 18 \"tests/sequence_transforms/range_06.cpp\"\
    \nusing V=std::vector<int>;\nusing namespace eez::daily;\nint cases=0;\nauto words(int\
    \ n,int k){\n    std::vector<V> w(1);\n    for(int i=0;i<n;++i){std::vector<V>\
    \ s;for(const auto& v:w)for(int x=0;x<k;++x){auto y=v;y.push_back(x);s.push_back(y);}s.swap(w);}\n\
    \    return w;\n}\ntemplate<class F> auto bfs(const V& p,F moves){\n    std::map<V,int>\
    \ d;std::queue<V> queue;d[p]=0;queue.push(p);\n    while(!queue.empty()){const\
    \ auto v=queue.front();queue.pop();moves(v,[&](const V& y){\n        if(d.try_emplace(y,d[v]+1).second)queue.push(y);\n\
    \    });}\n    return d;\n}\nint cost(const std::map<V,int>& d,const V& q){const\
    \ auto it=d.find(q);return it==d.end()?-1:it->second;}\nint main(){\n    for(int\
    \ n=0;n<=5;++n){const auto all=words(n,3);for(const auto& p:all){\n        const\
    \ auto d=bfs(p,[&](const V& v,auto put){for(int l=0;l<n;){\n            int r=l+1;while(r<n\
    \ && v[r]==v[l])++r;\n            if(v[l]<2){auto y=v;for(int i=l;i<r;++i)++y[i];put(y);}l=r;\n\
    \        }});\n        const auto e=bfs(p,[&](const V& v,auto put){for(int l=0;l<n;){\n\
    \            if(!v[l]){++l;continue;}int r=l+1;while(r<n && v[r])++r;\n      \
    \      const int h=*std::min_element(v.begin()+l,v.begin()+r);auto y=v;\n    \
    \        for(int i=l;i<r;++i){y[i]-=h;}put(y);l=r;\n        }});\n        for(const\
    \ auto& q:all){\n            const auto a=plateau_unit_growth(p,q);assert((a?int(*a):-1)==cost(d,q));\n\
    \            const auto b=positive_component_peeling(p,q);assert((b?int(b->size()):-1)==cost(e,q));\n\
    \            if(b){auto y=p;for(auto [l,r,h]:*b){assert((l==0 || y[l-1]==0) &&\
    \ (r==y.size() || y[r]==0));\n                assert(*std::min_element(y.begin()+int(l),y.begin()+int(r))==h\
    \ && h>0);\n                for(auto i=l;i<r;++i)y[i]-=h;\n            }assert(y==q);}cases+=2;\n\
    \        }\n    }}\n    for(int n=0;n<=8;++n){const auto all=words(n,2);for(const\
    \ auto& p:all){\n        const auto e=bfs(p,[&](const V& v,auto put){for(int i=0;i<n;++i)if(v[i]){\n\
    \            auto y=v;for(int j=0;j<n;++j)if(j!=i)y[j]^=1;put(y);\n        }});\n\
    \        const auto d=bfs(p,[&](const V& v,auto put){for(int l=0;l<n;++l)for(int\
    \ k=1;l+2*k<=n;++k){\n            auto y=v;std::copy_n(v.begin()+l+k,k,y.begin()+l);put(y);\n\
    \        }});\n        for(int x=0;x<2;++x){auto a=right_half_copy_uniform(p,x);\n\
    \            assert((a?int(a->size()):-1)==cost(d,V(n,x)));\n            if(a){auto\
    \ y=p;for(auto [l,k]:*a){assert(k>0 && l+2*k<=y.size());for(auto i=l;i<l+k;++i)y[i]=y[i+k];}assert(y==V(n,x));}++cases;}\n\
    \        for(const auto& q:all){auto a=menorah_except_one_flips(p,q);assert((a?int(a->size()):-1)==cost(e,q));\n\
    \            if(a){auto y=p;for(auto i:*a){assert(y[i]);for(int j=0;j<n;++j)if(i!=std::size_t(j))y[j]^=1;}assert(y==q);}++cases;}\n\
    \    }}\n    for(int n=1;n<=7;++n)for(auto p:words(n,3)){\n        for(int& x:p)x=(x-1)*2;\n\
    \        for(int s=0;s<n;++s)for(int initial:{0,3}){\n            auto search=[&](auto&&\
    \ self,int l,int r,int h)->bool{\n                if(l==0 && r==n)return true;\n\
    \                return (l>0 && h+p[l-1]>=0 && self(self,l-1,r,h+p[l-1])) ||\n\
    \                       (r<n && h+p[r]>=0 && self(self,l,r+1,h+p[r]));\n     \
    \       };\n            auto a=seeded_energy_expansion(p,s,0,n,initial);assert(bool(a)==search(search,s,s+1,initial));\n\
    \            if(a){int l=s,r=s,h=initial;for(int i:*a){assert(i==l-1 || i==r+1);l=std::min(l,i);r=std::max(r,i);\n\
    \                h+=p[i];assert(h>=0);}assert(l==0 && r==n-1);}++cases;\n    \
    \    }\n    }\n    for(int n=0;n<=5;++n){\n        std::vector<V> targets;for(int\
    \ m=0;m<=n;++m){auto extra=words(m,3);targets.insert(targets.end(),extra.begin(),extra.end());}\n\
    \        for(const auto& p:words(n,3)){\n            auto c=bfs(p,[&](const V&\
    \ v,auto put){for(int i=1;i<int(v.size());++i)if(v[i]+v[i-1]==2){\n          \
    \      auto y=v;y.erase(y.begin()+i-1,y.begin()+i+1);put(y);\n            }});\n\
    \            auto e=bfs(p,[&](const V& v,auto put){for(int i=0;i<int(v.size());++i)for(int\
    \ j=i;j<int(v.size());++j)if(v[i]==v[j]){\n                auto y=v;y.erase(y.begin()+i,y.begin()+j+1);put(y);\n\
    \            }});\n            auto med=bfs(p,[&](const V& v,auto put){for(int\
    \ i=0;i+2<int(v.size());++i){\n                auto y=v;V three{v[i],v[i+1],v[i+2]};std::sort(three.begin(),three.end());y[i]=three[1];\n\
    \                y.erase(y.begin()+i+1,y.begin()+i+3);put(y);\n            }});\n\
    \            for(auto& q:targets){\n                auto a=complement_pair_erasure(p,q,2);assert((a?int(a->size()):-1)==cost(c,q));\n\
    \                if(a){V ids(n);std::iota(ids.begin(),ids.end(),0);\n        \
    \            for(auto [i,j]:*a){auto k=std::find(ids.begin(),ids.end(),int(i));\n\
    \                        assert(k!=ids.end() && k+1!=ids.end() && k[1]==int(j)\
    \ && p[i]+p[j]==2);ids.erase(k,k+2);}\n                    V y;for(int i:ids)y.push_back(p[i]);assert(y==q);}\n\
    \                auto b=equal_endpoint_block_erasure(p,q);assert((b?int(b->size()):-1)==cost(e,q));\n\
    \                if(b){V y;std::size_t pos=0;for(auto [l,r]:*b){assert(l>=pos\
    \ && l<r && r<=p.size() && p[l]==p[r-1]);\n                    while(pos<l){y.push_back(p[pos]);++pos;}pos=r;}y.insert(y.end(),p.begin()+int(pos),p.end());assert(y==q);}\n\
    \                auto f=median_triple_contraction(p,q);assert((f?int(f->size()):-1)==cost(med,q));\n\
    \                if(f){std::map<int,int> live;for(int i=0;i<n;++i)live[i]=p[i];live[n]=-777;\n\
    \                    for(auto [l,i,j,r,v]:*f){auto it=live.find(l);assert(it!=live.end());V\
    \ xs{it->second};++it;\n                        assert(it->first==i);xs.push_back(it->second);it=live.erase(it);\n\
    \                        assert(it->first==j);xs.push_back(it->second);it=live.erase(it);assert(it->first==r);\n\
    \                        std::sort(xs.begin(),xs.end());assert(xs[1]==v);live[l]=v;}\n\
    \                    V y;for(auto [i,x]:live)if(i!=n)y.push_back(x);assert(y==q);}\n\
    \                cases+=3;\n            }\n        }\n    }\n    for(const auto&\
    \ p:words(3,6)){const auto d=bfs(p,[](const V& v,auto put){\n        for(int b=0;b<2;++b){auto\
    \ y=v;for(int& x:y)x=(x+b)/2;put(y);}\n    });\n        const std::vector<std::uint32_t>\
    \ u(p.begin(),p.end());\n        for(const auto& q:words(3,6)){std::vector<std::uint32_t>\
    \ v(q.begin(),q.end());\n            auto a=shared_bit_floor_halving(u,v);assert((a?int(a->size()):-1)==cost(d,q));\n\
    \            if(a){auto y=p;for(int b:*a)for(int& x:y)x=(x+b)/2;assert(y==q);}++cases;}\n\
    \    }\n    for(int n=0;n<=4;++n)for(const auto& p:words(n,3))for(const auto&\
    \ allowed:words(n,2))for(int a:{1,2})for(int b:{1,2}){\n        auto d=bfs(p,[&](const\
    \ V& v,auto put){for(int i=0;i<n;++i)if(allowed[i]){\n            auto y=v;for(int\
    \ j=std::max(0,i-1);j<=std::min(n-1,i+1);++j)y[j]=std::max(0,y[j]-(j==i?a:b));put(y);\n\
    \        }});\n        V q(n);auto plan=neighbor_splash_reduction(p,q,allowed,a,b);\n\
    \        assert((plan?int(plan->moves):-1)==cost(d,q));\n        if(plan){auto\
    \ y=p;int count=0;for(int i=0;i<n;++i){const int z=plan->uses[i];assert(!z ||\
    \ allowed[i]);count+=z;\n            for(int j=std::max(0,i-1);j<=std::min(n-1,i+1);++j)y[j]=std::max(0,y[j]-z*(j==i?a:b));}\n\
    \            assert(count==plan->moves && y==q);}++cases;\n    }\n    {std::vector<std::uint32_t>\
    \ p{0,UINT32_MAX},q{0,0};auto a=shared_bit_floor_halving(p,q);\n        assert(a\
    \ && a->size()==32);q={UINT32_MAX,UINT32_MAX};assert(!shared_bit_floor_halving(p,q));}\n\
    \    assert(!menorah_except_one_flips(V{2},V{1}));\n    assert(!positive_component_peeling(V{-1},V{-1}));\n\
    \    assert(!seeded_energy_expansion(V{1},0,1,1,0));\n    for(int t=0;t<4;++t){bool\
    \ threw=false;try{\n        if(t==0)(void)neighbor_splash_reduction(V{99},V{0},V{1},1,1,3);\n\
    \        if(t==1)(void)median_triple_contraction(V(65),V(1));\n        if(t==2)(void)equal_endpoint_block_erasure(V(5),V(4),7);\n\
    \        if(t==3)(void)seeded_energy_expansion(V(50),25,0,50,0,10);\n    }catch(const\
    \ std::length_error&){threw=true;}assert(threw);}\n    std::cout<<\"range 06:\
    \ \"<<cases<<\" independent comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/PlateauUnitGrowth.hpp\"\n#include \"daily/algorithm/RightHalfCopyUniform.hpp\"\
    \n#include \"daily/algorithm/SeededEnergyExpansion.hpp\"\n#include \"daily/algorithm/ComplementPairErasure.hpp\"\
    \n#include \"daily/algorithm/MenorahExceptOneFlips.hpp\"\n#include \"daily/algorithm/EqualEndpointBlockErasure.hpp\"\
    \n#include \"daily/algorithm/MedianTripleContraction.hpp\"\n#include \"daily/algorithm/PositiveComponentPeeling.hpp\"\
    \n#include \"daily/algorithm/SharedBitFloorHalving.hpp\"\n#include \"daily/algorithm/NeighborSplashReduction.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <iostream>\n#include <map>\n\
    #include <numeric>\n#include <queue>\n#include <vector>\nusing V=std::vector<int>;\n\
    using namespace eez::daily;\nint cases=0;\nauto words(int n,int k){\n    std::vector<V>\
    \ w(1);\n    for(int i=0;i<n;++i){std::vector<V> s;for(const auto& v:w)for(int\
    \ x=0;x<k;++x){auto y=v;y.push_back(x);s.push_back(y);}s.swap(w);}\n    return\
    \ w;\n}\ntemplate<class F> auto bfs(const V& p,F moves){\n    std::map<V,int>\
    \ d;std::queue<V> queue;d[p]=0;queue.push(p);\n    while(!queue.empty()){const\
    \ auto v=queue.front();queue.pop();moves(v,[&](const V& y){\n        if(d.try_emplace(y,d[v]+1).second)queue.push(y);\n\
    \    });}\n    return d;\n}\nint cost(const std::map<V,int>& d,const V& q){const\
    \ auto it=d.find(q);return it==d.end()?-1:it->second;}\nint main(){\n    for(int\
    \ n=0;n<=5;++n){const auto all=words(n,3);for(const auto& p:all){\n        const\
    \ auto d=bfs(p,[&](const V& v,auto put){for(int l=0;l<n;){\n            int r=l+1;while(r<n\
    \ && v[r]==v[l])++r;\n            if(v[l]<2){auto y=v;for(int i=l;i<r;++i)++y[i];put(y);}l=r;\n\
    \        }});\n        const auto e=bfs(p,[&](const V& v,auto put){for(int l=0;l<n;){\n\
    \            if(!v[l]){++l;continue;}int r=l+1;while(r<n && v[r])++r;\n      \
    \      const int h=*std::min_element(v.begin()+l,v.begin()+r);auto y=v;\n    \
    \        for(int i=l;i<r;++i){y[i]-=h;}put(y);l=r;\n        }});\n        for(const\
    \ auto& q:all){\n            const auto a=plateau_unit_growth(p,q);assert((a?int(*a):-1)==cost(d,q));\n\
    \            const auto b=positive_component_peeling(p,q);assert((b?int(b->size()):-1)==cost(e,q));\n\
    \            if(b){auto y=p;for(auto [l,r,h]:*b){assert((l==0 || y[l-1]==0) &&\
    \ (r==y.size() || y[r]==0));\n                assert(*std::min_element(y.begin()+int(l),y.begin()+int(r))==h\
    \ && h>0);\n                for(auto i=l;i<r;++i)y[i]-=h;\n            }assert(y==q);}cases+=2;\n\
    \        }\n    }}\n    for(int n=0;n<=8;++n){const auto all=words(n,2);for(const\
    \ auto& p:all){\n        const auto e=bfs(p,[&](const V& v,auto put){for(int i=0;i<n;++i)if(v[i]){\n\
    \            auto y=v;for(int j=0;j<n;++j)if(j!=i)y[j]^=1;put(y);\n        }});\n\
    \        const auto d=bfs(p,[&](const V& v,auto put){for(int l=0;l<n;++l)for(int\
    \ k=1;l+2*k<=n;++k){\n            auto y=v;std::copy_n(v.begin()+l+k,k,y.begin()+l);put(y);\n\
    \        }});\n        for(int x=0;x<2;++x){auto a=right_half_copy_uniform(p,x);\n\
    \            assert((a?int(a->size()):-1)==cost(d,V(n,x)));\n            if(a){auto\
    \ y=p;for(auto [l,k]:*a){assert(k>0 && l+2*k<=y.size());for(auto i=l;i<l+k;++i)y[i]=y[i+k];}assert(y==V(n,x));}++cases;}\n\
    \        for(const auto& q:all){auto a=menorah_except_one_flips(p,q);assert((a?int(a->size()):-1)==cost(e,q));\n\
    \            if(a){auto y=p;for(auto i:*a){assert(y[i]);for(int j=0;j<n;++j)if(i!=std::size_t(j))y[j]^=1;}assert(y==q);}++cases;}\n\
    \    }}\n    for(int n=1;n<=7;++n)for(auto p:words(n,3)){\n        for(int& x:p)x=(x-1)*2;\n\
    \        for(int s=0;s<n;++s)for(int initial:{0,3}){\n            auto search=[&](auto&&\
    \ self,int l,int r,int h)->bool{\n                if(l==0 && r==n)return true;\n\
    \                return (l>0 && h+p[l-1]>=0 && self(self,l-1,r,h+p[l-1])) ||\n\
    \                       (r<n && h+p[r]>=0 && self(self,l,r+1,h+p[r]));\n     \
    \       };\n            auto a=seeded_energy_expansion(p,s,0,n,initial);assert(bool(a)==search(search,s,s+1,initial));\n\
    \            if(a){int l=s,r=s,h=initial;for(int i:*a){assert(i==l-1 || i==r+1);l=std::min(l,i);r=std::max(r,i);\n\
    \                h+=p[i];assert(h>=0);}assert(l==0 && r==n-1);}++cases;\n    \
    \    }\n    }\n    for(int n=0;n<=5;++n){\n        std::vector<V> targets;for(int\
    \ m=0;m<=n;++m){auto extra=words(m,3);targets.insert(targets.end(),extra.begin(),extra.end());}\n\
    \        for(const auto& p:words(n,3)){\n            auto c=bfs(p,[&](const V&\
    \ v,auto put){for(int i=1;i<int(v.size());++i)if(v[i]+v[i-1]==2){\n          \
    \      auto y=v;y.erase(y.begin()+i-1,y.begin()+i+1);put(y);\n            }});\n\
    \            auto e=bfs(p,[&](const V& v,auto put){for(int i=0;i<int(v.size());++i)for(int\
    \ j=i;j<int(v.size());++j)if(v[i]==v[j]){\n                auto y=v;y.erase(y.begin()+i,y.begin()+j+1);put(y);\n\
    \            }});\n            auto med=bfs(p,[&](const V& v,auto put){for(int\
    \ i=0;i+2<int(v.size());++i){\n                auto y=v;V three{v[i],v[i+1],v[i+2]};std::sort(three.begin(),three.end());y[i]=three[1];\n\
    \                y.erase(y.begin()+i+1,y.begin()+i+3);put(y);\n            }});\n\
    \            for(auto& q:targets){\n                auto a=complement_pair_erasure(p,q,2);assert((a?int(a->size()):-1)==cost(c,q));\n\
    \                if(a){V ids(n);std::iota(ids.begin(),ids.end(),0);\n        \
    \            for(auto [i,j]:*a){auto k=std::find(ids.begin(),ids.end(),int(i));\n\
    \                        assert(k!=ids.end() && k+1!=ids.end() && k[1]==int(j)\
    \ && p[i]+p[j]==2);ids.erase(k,k+2);}\n                    V y;for(int i:ids)y.push_back(p[i]);assert(y==q);}\n\
    \                auto b=equal_endpoint_block_erasure(p,q);assert((b?int(b->size()):-1)==cost(e,q));\n\
    \                if(b){V y;std::size_t pos=0;for(auto [l,r]:*b){assert(l>=pos\
    \ && l<r && r<=p.size() && p[l]==p[r-1]);\n                    while(pos<l){y.push_back(p[pos]);++pos;}pos=r;}y.insert(y.end(),p.begin()+int(pos),p.end());assert(y==q);}\n\
    \                auto f=median_triple_contraction(p,q);assert((f?int(f->size()):-1)==cost(med,q));\n\
    \                if(f){std::map<int,int> live;for(int i=0;i<n;++i)live[i]=p[i];live[n]=-777;\n\
    \                    for(auto [l,i,j,r,v]:*f){auto it=live.find(l);assert(it!=live.end());V\
    \ xs{it->second};++it;\n                        assert(it->first==i);xs.push_back(it->second);it=live.erase(it);\n\
    \                        assert(it->first==j);xs.push_back(it->second);it=live.erase(it);assert(it->first==r);\n\
    \                        std::sort(xs.begin(),xs.end());assert(xs[1]==v);live[l]=v;}\n\
    \                    V y;for(auto [i,x]:live)if(i!=n)y.push_back(x);assert(y==q);}\n\
    \                cases+=3;\n            }\n        }\n    }\n    for(const auto&\
    \ p:words(3,6)){const auto d=bfs(p,[](const V& v,auto put){\n        for(int b=0;b<2;++b){auto\
    \ y=v;for(int& x:y)x=(x+b)/2;put(y);}\n    });\n        const std::vector<std::uint32_t>\
    \ u(p.begin(),p.end());\n        for(const auto& q:words(3,6)){std::vector<std::uint32_t>\
    \ v(q.begin(),q.end());\n            auto a=shared_bit_floor_halving(u,v);assert((a?int(a->size()):-1)==cost(d,q));\n\
    \            if(a){auto y=p;for(int b:*a)for(int& x:y)x=(x+b)/2;assert(y==q);}++cases;}\n\
    \    }\n    for(int n=0;n<=4;++n)for(const auto& p:words(n,3))for(const auto&\
    \ allowed:words(n,2))for(int a:{1,2})for(int b:{1,2}){\n        auto d=bfs(p,[&](const\
    \ V& v,auto put){for(int i=0;i<n;++i)if(allowed[i]){\n            auto y=v;for(int\
    \ j=std::max(0,i-1);j<=std::min(n-1,i+1);++j)y[j]=std::max(0,y[j]-(j==i?a:b));put(y);\n\
    \        }});\n        V q(n);auto plan=neighbor_splash_reduction(p,q,allowed,a,b);\n\
    \        assert((plan?int(plan->moves):-1)==cost(d,q));\n        if(plan){auto\
    \ y=p;int count=0;for(int i=0;i<n;++i){const int z=plan->uses[i];assert(!z ||\
    \ allowed[i]);count+=z;\n            for(int j=std::max(0,i-1);j<=std::min(n-1,i+1);++j)y[j]=std::max(0,y[j]-z*(j==i?a:b));}\n\
    \            assert(count==plan->moves && y==q);}++cases;\n    }\n    {std::vector<std::uint32_t>\
    \ p{0,UINT32_MAX},q{0,0};auto a=shared_bit_floor_halving(p,q);\n        assert(a\
    \ && a->size()==32);q={UINT32_MAX,UINT32_MAX};assert(!shared_bit_floor_halving(p,q));}\n\
    \    assert(!menorah_except_one_flips(V{2},V{1}));\n    assert(!positive_component_peeling(V{-1},V{-1}));\n\
    \    assert(!seeded_energy_expansion(V{1},0,1,1,0));\n    for(int t=0;t<4;++t){bool\
    \ threw=false;try{\n        if(t==0)(void)neighbor_splash_reduction(V{99},V{0},V{1},1,1,3);\n\
    \        if(t==1)(void)median_triple_contraction(V(65),V(1));\n        if(t==2)(void)equal_endpoint_block_erasure(V(5),V(4),7);\n\
    \        if(t==3)(void)seeded_energy_expansion(V(50),25,0,50,0,10);\n    }catch(const\
    \ std::length_error&){threw=true;}assert(threw);}\n    std::cout<<\"range 06:\
    \ \"<<cases<<\" independent comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/PlateauUnitGrowth.hpp
  - daily/algorithm/RightHalfCopyUniform.hpp
  - daily/algorithm/SeededEnergyExpansion.hpp
  - daily/algorithm/ComplementPairErasure.hpp
  - daily/algorithm/MenorahExceptOneFlips.hpp
  - daily/algorithm/EqualEndpointBlockErasure.hpp
  - daily/algorithm/MedianTripleContraction.hpp
  - daily/algorithm/PositiveComponentPeeling.hpp
  - daily/algorithm/SharedBitFloorHalving.hpp
  - daily/algorithm/NeighborSplashReduction.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range_06.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range_06.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range_06.cpp
- /library/tests/sequence_transforms/range_06.cpp.html
title: tests/sequence_transforms/range_06.cpp
---
