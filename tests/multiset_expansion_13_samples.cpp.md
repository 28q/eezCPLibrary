---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CampaignSpeakerSwings.hpp
    title: "\u8981\u7D20\u9078\u629E\u3067\u4E8C\u7FA4\u306E\u7DCF\u548C\u5DEE\u3092\
      \u53B3\u5BC6\u306B\u53CD\u8EE2\u3059\u308B\u6700\u5C11\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/CapacityBoxJewelPacking.hpp
    title: "\u5BB9\u91CF\u306E\u7570\u306A\u308B\u7BB1\u306B\u4E92\u3044\u306B\u5225\
      \u306E\u54C1\u3092\u4E00\u3064\u305A\u3064\u5165\u308C\u3066\u4FA1\u5024\u306E\
      \u5408\u8A08\u3092\u6700\u5927\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DestructiveColorBoxUnions.hpp
    title: "\u591A\u91CD\u96C6\u5408\u9593\u306E\u7834\u58CA\u7684\u30DE\u30FC\u30B8\
      \u3068\u7570\u306A\u308B\u5024\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/DieProductHitChance.hpp
    title: "\u72EC\u7ACB\u4E00\u69D8\u6574\u6570\u306E\u7D2F\u7A4D\u7A4D\u304C\u521D\
      \u3081\u3066 N \u4EE5\u4E0A\u306B\u306A\u308A N \u3068\u4E00\u81F4\u3059\u308B\
      \u78BA\u7387"
  - icon: ':warning:'
    path: daily/algorithm/FiniteRerollStoppingValue.hpp
    title: "\u56DE\u6570\u5236\u9650\u4ED8\u304D\u4E00\u69D8\u5206\u5E03\u306E\u6700\
      \u9069\u505C\u6B62\u671F\u5F85\u5024"
  - icon: ':warning:'
    path: daily/algorithm/FirstGenreShoppingReward.hpp
    title: "\u30E9\u30D9\u30EB\u5225\u521D\u56DE\u30DC\u30FC\u30CA\u30B9\u4ED8\u304D\
      \ 0/1 \u30CA\u30C3\u30D7\u30B5\u30C3\u30AF"
  - icon: ':warning:'
    path: daily/algorithm/NoOtherListedDivisors.hpp
    title: "\u4ED6\u306E\u3069\u306E\u5165\u529B\u5024\u3067\u3082\u5272\u308A\u5207\
      \u308C\u306A\u3044\u54C1\u306E\u6DFB\u5B57\u3092\u5217\u6319\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OptimalDivisionServices.hpp
    title: "\u5B9A\u6570\u9664\u7B97\u307E\u305F\u306F\u4E00\u69D8\u78BA\u7387\u9664\
      \u7B97\u3067 0 \u306B\u81F3\u308B\u6700\u5C0F\u671F\u5F85\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/PairFloorQuotientSum.hpp
    title: "\u5168\u3066\u306E\u7570\u306A\u308B\u6DFB\u5B57\u5BFE\u306B\u3064\u3044\
      \u3066\u5927\u304D\u3044\u5024\u3092\u5C0F\u3055\u3044\u5024\u3067\u5272\u3063\
      \u305F\u6574\u6570\u5546\u306E\u7DCF\u548C\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PublicLowerCardExchange.hpp
    title: "\u624B\u5143\u96C6\u5408\u30FB\u5171\u6709\u96C6\u5408\u9593\u306E\u5024\
      \u6E1B\u5C11\u4EA4\u63DB\u30B2\u30FC\u30E0\u306E\u52DD\u6557"
  - icon: ':warning:'
    path: daily/algorithm/SwissGestureTournament.hpp
    title: "3 \u5024\u306E\u52DD\u6557\u95A2\u4FC2\u3068\u9806\u4F4D\u96A3\u63A5\u30DA\
      \u30A2\u306B\u3088\u308B\u53CD\u5FA9\u9806\u4F4D\u66F4\u65B0"
  - icon: ':warning:'
    path: daily/algorithm/TwoMachineStageQuota.hpp
    title: "\u4E88\u7B97\u5185\u3067\u5404\u7FA4\u306E\u9078\u629E\u80FD\u529B\u548C\
      \u306E\u6700\u5C0F\u5024\u3092\u6700\u5927\u5316\uFF08\u4E8C\u7A2E\u985E\u305A\
      \u3064\u9078\u629E\u53EF\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/FirstGenreShoppingReward.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstGenreShoppingReward.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct GenrePurchase{std::uint32_t\
    \ price,value,genre;};\ninline std::uint64_t first_genre_shopping_reward(std::vector<GenrePurchase>\
    \ a,std::uint32_t budget,std::uint32_t bonus){\n    if(budget>1000000||a.size()>1000000)throw\
    \ std::length_error(\"budget or items\");\n    for(auto x:a)if(!x.price)throw\
    \ std::invalid_argument(\"positive price\");\n    std::sort(a.begin(),a.end(),[](auto\
    \ x,auto y){return x.genre<y.genre;});\n    using S=std::int64_t;std::vector<S>d(budget+1),e(budget+1);\n\
    \    for(std::size_t l=0;l<a.size();){std::size_t r=l;std::fill(e.begin(),e.end(),-1);\n\
    \        while(r<a.size()&&a[r].genre==a[l].genre){auto [p,v,c]=a[r++];for(auto\
    \ j=budget;j>=p;--j){\n                auto first=d[j-p]+S(v)+bonus;e[j]=std::max(e[j],first);if(e[j-p]>=0)e[j]=std::max(e[j],e[j-p]+v);}}\n\
    \        for(std::size_t j=0;j<e.size();++j)d[j]=std::max(d[j],e[j]);\n      \
    \  l=r;}\n    return d.back();\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PublicLowerCardExchange.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PublicLowerCardExchange.hpp.html\n\
    #include <bit>\n#include <span>\n#line 7 \"daily/algorithm/PublicLowerCardExchange.hpp\"\
    \n\nnamespace eez::daily {\ninline bool public_lower_card_exchange(std::span<const\
    \ int> first,std::span<const int> second,std::span<const int> table){\n    if(first.size()>12||second.size()>12||table.size()>12||first.size()+second.size()+table.size()>12)throw\
    \ std::length_error(\"at most twelve cards\");\n    std::vector<int>a(first.begin(),first.end());a.insert(a.end(),second.begin(),second.end());a.insert(a.end(),table.begin(),table.end());\n\
    \    unsigned n=unsigned(a.size()),all=(1u<<n)-1;std::vector<unsigned>enc(all+1);unsigned\
    \ cells=1;for(unsigned i=0;i<n;++i){unsigned b=1u<<i;for(unsigned s=0;s<b;++s)enc[b+s]=cells+enc[s];cells*=3;}\n\
    \    std::vector<signed char> memo(cells,-1);\n    auto visit=[&](auto&& self,unsigned\
    \ me,unsigned them)->bool{auto& ans=memo[enc[me]+2*enc[them]];if(ans>=0)return\
    \ ans!=0;\n        for(auto bits=me;bits;bits&=bits-1){auto i=std::countr_zero(bits);auto\
    \ rest=me^(1u<<i);if(!self(self,them,rest)){ans=1;return true;}\n            for(auto\
    \ board=all^(me|them);board;board&=board-1){auto j=std::countr_zero(board);if(a[j]<a[i]&&!self(self,them,rest|(1u<<j))){ans=1;return\
    \ true;}}}\n        ans=0;return false;};\n    return visit(visit,(1u<<first.size())-1,((1u<<second.size())-1)<<first.size());\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TwoMachineStageQuota.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoMachineStageQuota.hpp.html\n\
    #line 5 \"daily/algorithm/TwoMachineStageQuota.hpp\"\n#include <limits>\n#include\
    \ <numeric>\n#line 9 \"daily/algorithm/TwoMachineStageQuota.hpp\"\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct MachineStage{std::uint32_t units_a,price_a,units_b,price_b;};\n\
    inline std::uint64_t two_machine_stage_quota(std::span<const MachineStage> stages,std::uint32_t\
    \ budget){\n    using U=std::uint64_t;if(stages.empty())throw std::invalid_argument(\"\
    nonempty stages\");U upper=std::numeric_limits<U>::max();\n    for(auto [a,p,b,q]:stages){if(!a||!b||!p||!q||a>10000||b>10000)throw\
    \ std::invalid_argument(\"positive price, bounded capacity\");\n        upper=std::min(upper,U(budget/std::min(p,q))*std::max(a,b));}\n\
    \    auto ok=[&](U t){U left=budget;for(auto [a,p,b,q]:stages){if(U(p)*b>U(q)*a){std::swap(a,b);std::swap(p,q);}\n\
    \        U best=left+1;auto bound=std::min<U>(a/std::gcd(a,b)-1,left/q);\n   \
    \     for(U j=0;j<=bound;++j){auto rem=t>j*b?t-j*b:0,need=(rem+a-1)/a,exp=j*q;if(need<=(left-exp)/p)best=std::min(best,exp+need*p);}\n\
    \        if(best>left)return false;\n        left-=best;}return true;};\n    U\
    \ lo=0,hi=upper;while(lo<hi){auto m=lo+(hi-lo+1)/2;if(ok(m))lo=m;else hi=m-1;}return\
    \ lo;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PairFloorQuotientSum.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairFloorQuotientSum.hpp.html\n\
    #line 9 \"daily/algorithm/PairFloorQuotientSum.hpp\"\n\nnamespace eez::daily {\n\
    inline std::uint64_t pair_floor_quotient_sum(std::span<const std::uint32_t> a){\n\
    \    if(a.size()>1000000)throw std::length_error(\"bag size\");\n    std::uint32_t\
    \ v=0;for(auto x:a){if(!x||x>1000000)throw std::invalid_argument(\"values 1..1000000\"\
    );v=std::max(v,x);}\n    std::vector<std::uint32_t> pref(v+2);for(auto x:a)++pref[x+1];std::partial_sum(pref.begin(),pref.end(),pref.begin());std::uint64_t\
    \ ans=0;\n    for(std::uint32_t d=1;d<=v;++d){std::uint64_t f=pref[d+1]-pref[d];if(!f)continue;ans+=f*(f-1)/2;\n\
    \        for(auto l=d;l<=v;l+=d)ans+=f*(l/d)*(pref[std::min(v+1,l+d)]-pref[l+(l==d)]);}\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OptimalDivisionServices.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OptimalDivisionServices.hpp.html\n\
    #line 5 \"daily/algorithm/OptimalDivisionServices.hpp\"\n#include <map>\n#line\
    \ 7 \"daily/algorithm/OptimalDivisionServices.hpp\"\n\nnamespace eez::daily {\n\
    inline long double optimal_division_service(std::uint64_t n,unsigned a,std::uint32_t\
    \ x,std::uint32_t y){\n    if(a<2||a>6)throw std::invalid_argument(\"divisor 2..6\"\
    );\n    std::map<std::uint64_t,long double> m;\n    auto solve=[&](auto&& self,std::uint64_t\
    \ k)->long double{if(!k)return 0;auto it=m.find(k);if(it!=m.end())return it->second;\n\
    \        long double s=6.L*y;for(unsigned d=2;d<=6;++d)s+=self(self,k/d);return\
    \ m[k]=std::min(s/5,x+self(self,k/a));};\n    return solve(solve,n);\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/DestructiveColorBoxUnions.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DestructiveColorBoxUnions.hpp.html\n\
    #line 5 \"daily/algorithm/DestructiveColorBoxUnions.hpp\"\n#include <set>\n#line\
    \ 10 \"daily/algorithm/DestructiveColorBoxUnions.hpp\"\n\nnamespace eez::daily\
    \ {\nclass DestructiveColorBoxes{\n    std::vector<std::set<std::int64_t>> sets_;std::vector<std::size_t>\
    \ mass_;\npublic:\n    explicit DestructiveColorBoxes(std::span<const std::int64_t>\
    \ colors):sets_(colors.size()),mass_(colors.size(),1){for(std::size_t i=0;i<colors.size();++i)sets_[i].insert(colors[i]);}\n\
    \    std::size_t distinct(std::size_t box) const{return sets_.at(box).size();}\n\
    \    std::size_t move_all(std::size_t from,std::size_t to){if(from>=sets_.size()||to>=sets_.size())throw\
    \ std::out_of_range(\"box\");\n        if(from!=to){if(mass_[from]>mass_[to]){sets_[from].swap(sets_[to]);std::swap(mass_[from],mass_[to]);}\n\
    \            sets_[to].insert(sets_[from].begin(),sets_[from].end());sets_[from].clear();mass_[to]+=mass_[from];mass_[from]=0;}return\
    \ distinct(to);}\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DieProductHitChance.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DieProductHitChance.hpp.html\n\
    #line 6 \"daily/algorithm/DieProductHitChance.hpp\"\n\nnamespace eez::daily {\n\
    inline std::uint32_t die_product_hit_chance(std::uint64_t n){\n    if(!n)throw\
    \ std::invalid_argument(\"positive target\");\n    constexpr std::uint64_t mod=998244353,inv5=598946612;\n\
    \    std::map<std::uint64_t,std::uint32_t> memo;auto solve=[&](auto&& self,std::uint64_t\
    \ t)->std::uint32_t{\n        if(t==1)return 1;\n        auto it=memo.find(t);if(it!=memo.end())return\
    \ it->second;std::uint64_t s=0;\n        for(unsigned d=2;d<=6;++d)if(t%d==0)s+=self(self,t/d);\n\
    \        return memo[t]=std::uint32_t((s%mod)*inv5%mod);};return solve(solve,n);\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FiniteRerollStoppingValue.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FiniteRerollStoppingValue.hpp.html\n\
    #line 8 \"daily/algorithm/FiniteRerollStoppingValue.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<long double> finite_reroll_values(std::vector<std::int32_t>\
    \ scores,std::size_t throws){\n    if(scores.empty())throw std::invalid_argument(\"\
    nonempty die\");\n    std::sort(scores.begin(),scores.end());std::vector<long\
    \ double> suffix(scores.size()+1);for(auto i=scores.size();i;--i)suffix[i-1]=suffix[i]+scores[i-1];\n\
    \    std::vector<long double> value;value.reserve(throws);if(!throws)return value;value.push_back(suffix[0]/scores.size());\n\
    \    while(value.size()<throws){auto v=value.back();auto k=std::size_t(std::upper_bound(scores.begin(),scores.end(),v)-scores.begin());value.push_back((v*k+suffix[k])/scores.size());}\n\
    \    return value;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CampaignSpeakerSwings.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CampaignSpeakerSwings.hpp.html\n\
    #line 7 \"daily/algorithm/CampaignSpeakerSwings.hpp\"\n#include <optional>\n#line\
    \ 12 \"daily/algorithm/CampaignSpeakerSwings.hpp\"\n\nnamespace eez::daily {\n\
    inline std::optional<std::vector<std::size_t>> campaign_speaker_swings(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> regions){\n    if(regions.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"region count\");\n    using U=std::uint64_t;U deficit=0;std::vector<std::pair<U,std::size_t>>\
    \ gain;for(std::size_t i=0;i<regions.size();++i){auto [a,b]=regions[i];deficit+=a;gain.emplace_back(U(2)*a+b,i);}\n\
    \    std::sort(gain.begin(),gain.end(),[](auto x,auto y){return x.first!=y.first?x.first>y.first:x.second<y.second;});\n\
    \    std::vector<std::size_t> path;for(auto [g,i]:gain){path.push_back(i);if(g>deficit)return\
    \ path;deficit-=g;}return std::nullopt;\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/NoOtherListedDivisors.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NoOtherListedDivisors.hpp.html\n\
    #line 9 \"daily/algorithm/NoOtherListedDivisors.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::size_t> no_other_listed_divisors(std::span<const\
    \ std::uint32_t> a){\n    std::uint32_t v=0;for(auto x:a){if(!x||x>1000000)throw\
    \ std::invalid_argument(\"values 1..1000000\");v=std::max(v,x);}\n    std::vector<unsigned\
    \ char> f(v+1),bad(v+1);for(auto x:a)if(f[x]<2)++f[x];\n    for(std::uint32_t\
    \ d=1;d<=v;++d)if(f[d]&&!bad[d])for(auto j=d+d;j<=v;j+=d)bad[j]=1;\n    std::vector<std::size_t>\
    \ out;for(std::size_t i=0;i<a.size();++i)if(!bad[a[i]]&&f[a[i]]==1)out.push_back(i);return\
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SwissGestureTournament.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SwissGestureTournament.hpp.html\n\
    #line 7 \"daily/algorithm/SwissGestureTournament.hpp\"\n#include <string>\n#line\
    \ 10 \"daily/algorithm/SwissGestureTournament.hpp\"\n\nnamespace eez::daily {\n\
    inline std::vector<std::pair<std::size_t,std::size_t>> swiss_gesture_tournament(std::span<const\
    \ std::string> moves){\n    auto n=moves.size();if(n%2)throw std::invalid_argument(\"\
    even player count\");auto r=n?moves[0].size():0;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ rank;for(std::size_t i=0;i<n;++i){if(moves[i].size()!=r||moves[i].find_first_not_of(\"\
    GCP\")!=std::string::npos)throw std::invalid_argument(\"equal rounds of GCP\"\
    );rank.emplace_back(i,0);}\n    auto wins=[](char a,char b){return (a=='G'&&b=='C')||(a=='C'&&b=='P')||(a=='P'&&b=='G');};\n\
    \    for(std::size_t j=0;j<r;++j){for(std::size_t i=0;i<n;i+=2){auto& x=rank[i];auto&\
    \ y=rank[i+1];char a=moves[x.first][j],b=moves[y.first][j];x.second+=wins(a,b);y.second+=wins(b,a);}\n\
    \        std::sort(rank.begin(),rank.end(),[](auto x,auto y){return x.second!=y.second?x.second>y.second:x.first<y.first;});}return\
    \ rank;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CapacityBoxJewelPacking.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CapacityBoxJewelPacking.hpp.html\n\
    #line 9 \"daily/algorithm/CapacityBoxJewelPacking.hpp\"\n#include <queue>\n#line\
    \ 14 \"daily/algorithm/CapacityBoxJewelPacking.hpp\"\n\nnamespace eez::daily {\n\
    struct CapacityBoxPacking{std::uint64_t value=0;std::vector<std::optional<std::size_t>>\
    \ item_at_box;};\ninline CapacityBoxPacking capacity_box_jewel_packing(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> items,std::span<const std::uint32_t>\
    \ capacity){\n    if(items.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"item count\");\n    std::vector<std::size_t> ix(items.size()),bx(capacity.size());std::iota(ix.begin(),ix.end(),std::size_t(0));std::iota(bx.begin(),bx.end(),std::size_t(0));\n\
    \    std::sort(ix.begin(),ix.end(),[&](auto i,auto j){return items[i].first<items[j].first;});std::sort(bx.begin(),bx.end(),[&](auto\
    \ i,auto j){return capacity[i]<capacity[j];});\n    std::priority_queue<std::pair<std::uint32_t,std::size_t>>\
    \ q;std::size_t k=0;CapacityBoxPacking out;out.item_at_box.resize(bx.size());\n\
    \    for(auto b:bx){while(k<ix.size()&&items[ix[k]].first<=capacity[b]){auto j=ix[k++];q.emplace(items[j].second,j);}if(!q.empty()){auto\
    \ [v,j]=q.top();q.pop();out.item_at_box[b]=j;out.value+=v;}}return out;\n}\n}\
    \ // namespace eez::daily\n#line 13 \"tests/multiset_expansion_13_samples.cpp\"\
    \n#include <iostream>\n#include <iomanip>\nusing namespace std;using namespace\
    \ eez::daily;\nint main(int argc,char** argv){\n if(argc!=2)return 1;\n string\
    \ id=argv[1];cout<<setprecision(18);\n if(id==\"abc383_f\"){unsigned n,b,k;cin>>n>>b>>k;vector<GenrePurchase>a(n);for(auto&\
    \ x:a)cin>>x.price>>x.value>>x.genre;cout<<first_genre_shopping_reward(a,b,k);}\n\
    \ else if(id==\"abc380_f\"){int n,m,l;cin>>n>>m>>l;vector<int>x(n),y(m),z(l);for(auto\
    \ p:{&x,&y,&z})for(auto& a:*p)cin>>a;cout<<(public_lower_card_exchange(x,y,z)?\"\
    Takahashi\":\"Aoki\");}\n else if(id==\"abc374_e\"){unsigned n,b;cin>>n>>b;vector<MachineStage>a(n);for(auto&x:a)cin>>x.units_a>>x.price_a>>x.units_b>>x.price_b;cout<<two_machine_stage_quota(a,b);}\n\
    \ else if(id==\"abc356_e\"||id==\"abc170_d\"){int n;cin>>n;vector<uint32_t>a(n);for(auto&x:a)cin>>x;if(id==\"\
    abc356_e\")cout<<pair_floor_quotient_sum(a);else cout<<no_other_listed_divisors(a).size();}\n\
    \ else if(id==\"abc350_e\"){uint64_t n;unsigned a,x,y;cin>>n>>a>>x>>y;cout<<optimal_division_service(n,a,x,y);}\n\
    \ else if(id==\"abc329_f\"){int n,q;cin>>n>>q;vector<int64_t>a(n);for(auto&x:a)cin>>x;DestructiveColorBoxes\
    \ b(a);while(q--){int x,y;cin>>x>>y;cout<<b.move_all(x-1,y-1)<<'\\n';}}\n else\
    \ if(id==\"abc300_e\"){uint64_t n;cin>>n;cout<<die_product_hit_chance(n);}\n else\
    \ if(id==\"abc266_e\"){unsigned n;cin>>n;cout<<finite_reroll_values({1,2,3,4,5,6},n).back();}\n\
    \ else if(id==\"abc187_d\"){unsigned n;cin>>n;vector<pair<uint32_t,uint32_t>>\
    \ a(n);for(auto&[x,y]:a)cin>>x>>y;cout<<campaign_speaker_swings(a)->size();}\n\
    \ else if(id==\"abc222_c\"){int n,m;cin>>n>>m;vector<string>a(2*n);for(auto&x:a)cin>>x;for(auto\
    \ [i,w]:swiss_gesture_tournament(a))cout<<i+1<<'\\n';}\n else if(id==\"abc195_d\"\
    ){int n,m,q;cin>>n>>m>>q;vector<pair<uint32_t,uint32_t>> a(n);for(auto&[x,y]:a)cin>>x>>y;vector<uint32_t>b(m);for(auto&x:b)cin>>x;\n\
    \    while(q--){int l,r;cin>>l>>r;auto c=b;c.erase(c.begin()+l-1,c.begin()+r);cout<<capacity_box_jewel_packing(a,c).value<<'\\\
    n';}}\n else return 1;\n}\n"
  code: "#include \"daily/algorithm/FirstGenreShoppingReward.hpp\"\n#include \"daily/algorithm/PublicLowerCardExchange.hpp\"\
    \n#include \"daily/algorithm/TwoMachineStageQuota.hpp\"\n#include \"daily/algorithm/PairFloorQuotientSum.hpp\"\
    \n#include \"daily/algorithm/OptimalDivisionServices.hpp\"\n#include \"daily/algorithm/DestructiveColorBoxUnions.hpp\"\
    \n#include \"daily/algorithm/DieProductHitChance.hpp\"\n#include \"daily/algorithm/FiniteRerollStoppingValue.hpp\"\
    \n#include \"daily/algorithm/CampaignSpeakerSwings.hpp\"\n#include \"daily/algorithm/NoOtherListedDivisors.hpp\"\
    \n#include \"daily/algorithm/SwissGestureTournament.hpp\"\n#include \"daily/algorithm/CapacityBoxJewelPacking.hpp\"\
    \n#include <iostream>\n#include <iomanip>\nusing namespace std;using namespace\
    \ eez::daily;\nint main(int argc,char** argv){\n if(argc!=2)return 1;\n string\
    \ id=argv[1];cout<<setprecision(18);\n if(id==\"abc383_f\"){unsigned n,b,k;cin>>n>>b>>k;vector<GenrePurchase>a(n);for(auto&\
    \ x:a)cin>>x.price>>x.value>>x.genre;cout<<first_genre_shopping_reward(a,b,k);}\n\
    \ else if(id==\"abc380_f\"){int n,m,l;cin>>n>>m>>l;vector<int>x(n),y(m),z(l);for(auto\
    \ p:{&x,&y,&z})for(auto& a:*p)cin>>a;cout<<(public_lower_card_exchange(x,y,z)?\"\
    Takahashi\":\"Aoki\");}\n else if(id==\"abc374_e\"){unsigned n,b;cin>>n>>b;vector<MachineStage>a(n);for(auto&x:a)cin>>x.units_a>>x.price_a>>x.units_b>>x.price_b;cout<<two_machine_stage_quota(a,b);}\n\
    \ else if(id==\"abc356_e\"||id==\"abc170_d\"){int n;cin>>n;vector<uint32_t>a(n);for(auto&x:a)cin>>x;if(id==\"\
    abc356_e\")cout<<pair_floor_quotient_sum(a);else cout<<no_other_listed_divisors(a).size();}\n\
    \ else if(id==\"abc350_e\"){uint64_t n;unsigned a,x,y;cin>>n>>a>>x>>y;cout<<optimal_division_service(n,a,x,y);}\n\
    \ else if(id==\"abc329_f\"){int n,q;cin>>n>>q;vector<int64_t>a(n);for(auto&x:a)cin>>x;DestructiveColorBoxes\
    \ b(a);while(q--){int x,y;cin>>x>>y;cout<<b.move_all(x-1,y-1)<<'\\n';}}\n else\
    \ if(id==\"abc300_e\"){uint64_t n;cin>>n;cout<<die_product_hit_chance(n);}\n else\
    \ if(id==\"abc266_e\"){unsigned n;cin>>n;cout<<finite_reroll_values({1,2,3,4,5,6},n).back();}\n\
    \ else if(id==\"abc187_d\"){unsigned n;cin>>n;vector<pair<uint32_t,uint32_t>>\
    \ a(n);for(auto&[x,y]:a)cin>>x>>y;cout<<campaign_speaker_swings(a)->size();}\n\
    \ else if(id==\"abc222_c\"){int n,m;cin>>n>>m;vector<string>a(2*n);for(auto&x:a)cin>>x;for(auto\
    \ [i,w]:swiss_gesture_tournament(a))cout<<i+1<<'\\n';}\n else if(id==\"abc195_d\"\
    ){int n,m,q;cin>>n>>m>>q;vector<pair<uint32_t,uint32_t>> a(n);for(auto&[x,y]:a)cin>>x>>y;vector<uint32_t>b(m);for(auto&x:b)cin>>x;\n\
    \    while(q--){int l,r;cin>>l>>r;auto c=b;c.erase(c.begin()+l-1,c.begin()+r);cout<<capacity_box_jewel_packing(a,c).value<<'\\\
    n';}}\n else return 1;\n}\n"
  dependsOn:
  - daily/algorithm/FirstGenreShoppingReward.hpp
  - daily/algorithm/PublicLowerCardExchange.hpp
  - daily/algorithm/TwoMachineStageQuota.hpp
  - daily/algorithm/PairFloorQuotientSum.hpp
  - daily/algorithm/OptimalDivisionServices.hpp
  - daily/algorithm/DestructiveColorBoxUnions.hpp
  - daily/algorithm/DieProductHitChance.hpp
  - daily/algorithm/FiniteRerollStoppingValue.hpp
  - daily/algorithm/CampaignSpeakerSwings.hpp
  - daily/algorithm/NoOtherListedDivisors.hpp
  - daily/algorithm/SwissGestureTournament.hpp
  - daily/algorithm/CapacityBoxJewelPacking.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_13_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_13_samples.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_13_samples.cpp
- /library/tests/multiset_expansion_13_samples.cpp.html
title: tests/multiset_expansion_13_samples.cpp
---
