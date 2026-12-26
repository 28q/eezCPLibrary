---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BoundedDiameterGroups.hpp
    title: "\u5404\u7D44\u306E\u5024\u5E45\u304C\u4E0A\u9650\u4EE5\u4E0B\u306B\u306A\
      \u308B\u3088\u3046\u6700\u5C11\u6570\u306E\u7D44\u306B\u5206\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DisjointEqualSumBarter.hpp
    title: "\u540C\u3058\u5408\u8A08\u4FA1\u5024\u306E\u4E8C\u54C1\u540C\u58EB\u3092\
      \u6DFB\u5B57\u306E\u91CD\u8907\u306A\u304F\u4EA4\u63DB\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExchangeableNestLabels.hpp
    title: "\u5DE3\u306E\u4E2D\u8EAB\u3092\u4E38\u3054\u3068\u4EA4\u63DB\u3057\u306A\
      \u304C\u3089\u5404\u500B\u4F53\u306E\u5C45\u5834\u6240\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IntegralAverageSubsetCount.hpp
    title: "\u5E73\u5747\u304C\u6574\u6570\u306B\u306A\u308B\u7A7A\u3067\u306A\u3044\
      \u9078\u629E\u306E\u500B\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/JointStockTwoRecipes.hpp
    title: "\u5171\u901A\u5728\u5EAB\u3067\u4E8C\u7A2E\u985E\u306E\u6599\u7406\u3092\
      \u5408\u308F\u305B\u3066\u4F55\u76BF\u4F5C\u308C\u308B\u304B\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NextLowerExistingLevel.hpp
    title: "\u6700\u5927\u306E\u4E00\u54C1\u3092\u76F4\u4E0B\u306E\u65E2\u5B58\u5024\
      \u306B\u4E0B\u3052\u7D9A\u3051\u3066\u5168\u54C1\u3092\u305D\u308D\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OptimalAgreeingDice.hpp
    title: "\u4E8C\u3064\u306E\u30B5\u30A4\u30B3\u30ED\u3067\u540C\u3058\u76EE\u304C\
      \u51FA\u308B\u78BA\u7387\u3092\u6700\u5927\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ProcessorStartupGroups.hpp
    title: "\u8D77\u52D5\u5B8C\u4E86\u6642\u523B\u306E\u7570\u306A\u308B\u4E26\u5217\
      \u67A0\u306B\u4ED5\u4E8B\u3092\u914D\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ScoreFrequencyClasses.hpp
    title: "\u500B\u5225\u52A0\u70B9\u306E\u305F\u3073\u306B\u5B58\u5728\u3059\u308B\
      \u5F97\u70B9\u306E\u7A2E\u985E\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SingleOrJointOrders.hpp
    title: "\u5358\u54C1\u3068\u4E8C\u54C1\u30BB\u30C3\u30C8\u3067\u5FC5\u8981\u500B\
      \u6570\u3092\u6700\u5C0F\u8CBB\u7528\u3067\u8CB7\u3046"
  - icon: ':warning:'
    path: daily/algorithm/ThreeNoteExactCount.hpp
    title: "\u4E09\u7A2E\u985E\u306E\u984D\u9762\u3067\u7DCF\u984D\u3068\u5408\u8A08\
      \u679A\u6570\u3092\u540C\u6642\u306B\u5408\u308F\u305B\u308B"
  - icon: ':warning:'
    path: daily/algorithm/UniformGrowthHarvest.hpp
    title: "\u690D\u3048\u305F\u682A\u3092\u4E00\u5F8B\u306B\u80B2\u3066\u3001\u6307\
      \u5B9A\u306E\u9AD8\u3055\u4EE5\u4E0A\u3092\u4E00\u62EC\u53CE\u7A6B\u3059\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':warning:'
    path: daily/math/LinearDiophantineBox.hpp
    title: "\u9577\u65B9\u5F62\u5185\u306E\u4E00\u6B21\u4E0D\u5B9A\u65B9\u7A0B\u5F0F"
  - icon: ':warning:'
    path: daily/math/RationalCompare.hpp
    title: "\u6709\u7406\u6570\u306E\u53B3\u5BC6\u6BD4\u8F03"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/ScoreFrequencyClasses.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ScoreFrequencyClasses.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass ScoreFrequencyClasses{\n\
    \    using I=std::int64_t;std::vector<I> scores_;std::map<I,std::size_t> count_;\n\
    public:\n    explicit ScoreFrequencyClasses(std::size_t n,I initial=0):scores_(n,initial){if(n)count_[initial]=n;}\n\
    \    I score(std::size_t i)const{return scores_.at(i);}\n    std::size_t frequency(I\
    \ value)const{auto it=count_.find(value);return it==count_.end()?0:it->second;}\n\
    \    std::size_t classes()const{return count_.size();}\n    std::size_t change(std::size_t\
    \ i,I delta){\n        auto& old=scores_.at(i);if(!delta)return classes();\n \
    \       if((delta>0 && old>std::numeric_limits<I>::max()-delta)||(delta<0 && old<std::numeric_limits<I>::min()-delta))throw\
    \ std::overflow_error(\"score\");\n        I value=old+delta;++count_[value];auto\
    \ it=count_.find(old);if(!--it->second)count_.erase(it);old=value;return classes();\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/UniformGrowthHarvest.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformGrowthHarvest.hpp.html\n\
    #include <algorithm>\n#line 5 \"daily/algorithm/UniformGrowthHarvest.hpp\"\n#include\
    \ <deque>\n#line 8 \"daily/algorithm/UniformGrowthHarvest.hpp\"\n#include <utility>\n\
    \nnamespace eez::daily {\nclass UniformGrowthHarvest{\n    using U=std::uint64_t;U\
    \ growth_=0,count_=0;std::deque<std::pair<U,U>> batches_;\npublic:\n    U size()const{return\
    \ count_;}\n    void grow(U delta){if(delta>std::numeric_limits<U>::max()-growth_)throw\
    \ std::overflow_error(\"accumulated growth\");growth_+=delta;}\n    void plant(U\
    \ count=1){\n        if(!count)return;\n        if(count>std::numeric_limits<U>::max()-count_)throw\
    \ std::overflow_error(\"plant count\");\n        if(!batches_.empty() && batches_.back().first==growth_)batches_.back().second+=count;\n\
    \        else batches_.emplace_back(growth_,count);\n        count_+=count;\n\
    \    }\n    U harvest(U minimum_height){\n        U removed=0;\n        while(!batches_.empty()\
    \ && growth_-batches_.front().first>=minimum_height){removed+=batches_.front().second;batches_.pop_front();}\n\
    \        count_-=removed;return removed;\n    }\n};\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/OptimalAgreeingDice.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OptimalAgreeingDice.hpp.html\n\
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
    \ y;\n        sign = -sign;\n    }\n}\n\n} // namespace eez::daily\n#line 9 \"\
    daily/algorithm/OptimalAgreeingDice.hpp\"\n#include <numeric>\n#include <optional>\n\
    #line 13 \"daily/algorithm/OptimalAgreeingDice.hpp\"\n\nnamespace eez::daily {\n\
    struct AgreeingDice{std::size_t i,j;std::uint64_t numerator,denominator;};\ninline\
    \ std::optional<AgreeingDice> best_agreeing_dice(const std::vector<std::vector<std::int32_t>>&\
    \ dice){\n    using U=std::uint64_t;std::vector<std::map<std::int32_t,std::uint32_t>>\
    \ freq(dice.size());\n    for(std::size_t i=0;i<dice.size();++i){if(dice[i].empty()\
    \ || dice[i].size()>std::size_t(std::numeric_limits<std::int32_t>::max()))throw\
    \ std::invalid_argument(\"die face count\");for(auto x:dice[i])++freq[i][x];}\n\
    \    std::optional<AgreeingDice> best;\n    for(std::size_t i=0;i<dice.size();++i)for(std::size_t\
    \ j=i+1;j<dice.size();++j){\n        auto x=i,y=j;if(freq[x].size()>freq[y].size())std::swap(x,y);U\
    \ ways=0;\n        for(auto [label,n]:freq[x]){auto p=freq[y].find(label);if(p!=freq[y].end())ways+=U(n)*p->second;}\n\
    \        U total=U(dice[i].size())*dice[j].size();\n        if(!best || rational_compare(std::int64_t(ways),std::int64_t(total),std::int64_t(best->numerator),std::int64_t(best->denominator))>0){auto\
    \ g=std::gcd(ways,total);best=AgreeingDice{i,j,ways/g,total/g};}\n    }\n    return\
    \ best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ExchangeableNestLabels.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExchangeableNestLabels.hpp.html\n\
    #line 8 \"daily/algorithm/ExchangeableNestLabels.hpp\"\n\nnamespace eez::daily\
    \ {\nclass ExchangeableNests{\n    std::vector<std::size_t> group_of_bird_,group_of_label_,label_of_group_;\n\
    public:\n    explicit ExchangeableNests(std::size_t n):group_of_bird_(n){std::iota(group_of_bird_.begin(),group_of_bird_.end(),std::size_t{0});group_of_label_=group_of_bird_;label_of_group_=group_of_bird_;}\n\
    \    std::size_t nest_of(std::size_t bird)const{return label_of_group_[group_of_bird_.at(bird)];}\n\
    \    void move(std::size_t bird,std::size_t nest){auto g=group_of_label_.at(nest);group_of_bird_.at(bird)=g;}\n\
    \    void swap_contents(std::size_t i,std::size_t j){auto& a=group_of_label_.at(i);auto&\
    \ b=group_of_label_.at(j);std::swap(a,b);label_of_group_[a]=i;label_of_group_[b]=j;}\n\
    };\n} // namespace eez::daily\n#line 2 \"daily/algorithm/IntegralAverageSubsetCount.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/IntegralAverageSubsetCount.hpp.html\n\
    #line 7 \"daily/algorithm/IntegralAverageSubsetCount.hpp\"\n#include <span>\n\
    #line 10 \"daily/algorithm/IntegralAverageSubsetCount.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t integer_average_subset_count(std::span<const std::int64_t>\
    \ values,std::uint64_t mod){\n    using U=std::uint64_t;if(!mod)throw std::invalid_argument(\"\
    positive modulus\");\n    if(mod==1 || values.empty())return 0;\n    const auto\
    \ n=values.size();\n    if(n>=std::vector<U>().max_size() || n+1>std::vector<U>().max_size()/n)throw\
    \ std::length_error(\"average DP size\");\n    auto plus=[&](U a,U b){return a>=mod-b?a-(mod-b):a+b;};U\
    \ answer=0;\n    for(std::size_t s=1;s<=n;++s){std::vector<U> dp((s+1)*s);dp[0]=1;std::size_t\
    \ seen=0;\n        for(auto value:values){auto rem=value%std::int64_t(s);if(rem<0)rem+=std::int64_t(s);\n\
    \            for(auto used=std::min(s,++seen);used>0;--used)for(std::size_t r=0;r<s;++r){\n\
    \                auto j=used*s+(r+std::size_t(rem))%s;dp[j]=plus(dp[j],dp[(used-1)*s+r]);}}\n\
    \        answer=plus(answer,dp[s*s]);}\n    return answer;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/JointStockTwoRecipes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/JointStockTwoRecipes.hpp.html\n\
    #line 11 \"daily/algorithm/JointStockTwoRecipes.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::pair<std::uint32_t,std::uint32_t>> two_recipe_stock(std::span<const\
    \ std::uint32_t> stock,std::span<const std::uint32_t> a,std::span<const std::uint32_t>\
    \ b){\n    using U=std::uint64_t;constexpr U inf=std::numeric_limits<U>::max();\n\
    \    if(a.size()!=stock.size() || b.size()!=stock.size())throw std::invalid_argument(\"\
    recipe shape\");\n    auto limit=[&](auto v){U c=inf;for(std::size_t i=0;i<v.size();++i)if(v[i])c=std::min<U>(c,stock[i]/v[i]);return\
    \ c;};\n    auto ca=limit(a),cb=limit(b);if(ca==inf || cb==inf)return std::nullopt;\n\
    \    bool swap=cb<ca;if(swap){std::swap(a,b);std::swap(ca,cb);}\n    U bestx=0,besty=cb;\n\
    \    for(U x=1;x<=ca;++x){U y=cb;for(std::size_t i=0;i<b.size();++i)if(b[i])y=std::min<U>(y,(stock[i]-x*a[i])/b[i]);if(x+y>bestx+besty){bestx=x;besty=y;}}\n\
    \    if(swap)std::swap(bestx,besty);\n    return std::pair{std::uint32_t(bestx),std::uint32_t(besty)};\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SingleOrJointOrders.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleOrJointOrders.hpp.html\n\
    #line 4 \"daily/algorithm/SingleOrJointOrders.hpp\"\n#include <array>\n#line 9\
    \ \"daily/algorithm/SingleOrJointOrders.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ JointOrderPlan{std::uint64_t cost;std::uint32_t a,b,pairs;};\ninline JointOrderPlan\
    \ single_or_joint_orders(std::uint32_t a,std::uint32_t b,std::uint32_t price_a,std::uint32_t\
    \ price_b,std::uint32_t price_pair){\n    using U=std::uint64_t;constexpr U max=std::numeric_limits<U>::max();std::optional<JointOrderPlan>\
    \ best;\n    for(auto x:std::array<std::uint32_t,3>{0,std::min(a,b),std::max(a,b)}){\n\
    \        auto na=a-std::min(x,a),nb=b-std::min(x,b);U cost=U(price_pair)*x,ca=U(na)*price_a,cb=U(nb)*price_b;\n\
    \        if(ca>max-cost || cb>max-cost-ca)continue;\n        cost+=ca+cb;if(!best||cost<best->cost)best=JointOrderPlan{cost,na,nb,x};\n\
    \    }\n    if(!best)throw std::overflow_error(\"joint order cost\");\n    return\
    \ *best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ThreeNoteExactCount.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeNoteExactCount.hpp.html\n\
    #line 2 \"daily/math/LinearDiophantineBox.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/LinearDiophantineBox.hpp.html\n\
    #line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily {\n\nstruct Bezout64\
    \ { std::int64_t gcd, x, y; };\n\ninline Bezout64 extended_gcd(std::int64_t a,\
    \ std::int64_t b) {\n    using I = std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n\
    \    if (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
    );\n    I r = a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0,\
    \ v = 1;\n    while (s) {\n        const I q = r / s, rem = r % s;\n        const\
    \ I nx = x - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u\
    \ = nx;\n        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ?\
    \ -y : y};\n}\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t\
    \ a, std::int64_t m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] =\
    \ extended_gcd(a, m);\n    if (g != 1) return std::nullopt;\n    return x < 0\
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 9 \"daily/math/LinearDiophantineBox.hpp\"\
    \n\nnamespace eez::daily {\n\nclass LinearDiophantineBox {\n    using I=std::int64_t;\n\
    \    using U=std::uint64_t;\n    U count_=0, height_=0;\n    I x_=0,y_=0,sx_=0,sy_=0;\n\
    \    static I floor_div(I x,I d) { return x/d-(x%d<0); }\n    static I ceil_div(I\
    \ x,I d) { return x/d+(x%d>0); }\n    static I mod(I x,I m) { const I r=x%m; return\
    \ r<0?r+m:r; }\npublic:\n    // a,b and the box endpoints must all be in [-10^9,10^9].\n\
    \    LinearDiophantineBox(I a,I b,I c,I lx,I rx,I ly,I ry) {\n        constexpr\
    \ I limit=1'000'000'000, max_rhs=2*limit*limit;\n        const auto inside=[](I\
    \ z){return -limit<=z&&z<=limit;};\n        if(!inside(a)||!inside(b)||!inside(lx)||!inside(rx)||!inside(ly)||!inside(ry))\n\
    \            throw std::invalid_argument(\"LinearDiophantineBox exceeds the 1e9\
    \ coordinate bound\");\n        if(lx>rx||ly>ry||c<-max_rhs||c>max_rhs) return;\n\
    \        if(!a&&!b){\n            if(c) return;\n            x_=lx;y_=ly;\n  \
    \          height_=U(ry-ly+1);\n            count_=U(rx-lx+1)*height_;\n     \
    \       return;\n        }\n        if(!b){\n            if(c%a||c/a<lx||c/a>rx)return;\n\
    \            x_=c/a;y_=ly;sy_=1;count_=U(ry-ly+1);\n            return;\n    \
    \    }\n        const auto e=extended_gcd(a,b);\n        if(c%e.gcd) return;\n\
    \        sx_=(b<0 ? -b : b)/e.gcd;\n        sy_=b<0 ? a/e.gcd : -a/e.gcd;\n  \
    \      const I x0=(mod(e.x,sx_)*mod(c/e.gcd,sx_))%sx_;\n        const I y0=(c-a*x0)/b;\n\
    \        I low=ceil_div(lx-x0,sx_),high=floor_div(rx-x0,sx_);\n        if(sy_>0){\n\
    \            low=std::max(low,ceil_div(ly-y0,sy_));\n            high=std::min(high,floor_div(ry-y0,sy_));\n\
    \        }else if(sy_<0){\n            low=std::max(low,ceil_div(y0-ry,-sy_));\n\
    \            high=std::min(high,floor_div(y0-ly,-sy_));\n        }else if(y0<ly||y0>ry)return;\n\
    \        if(low>high) return;\n        x_=x0+sx_*low;y_=y0+sy_*low;\n        count_=U(high-low+1);\n\
    \    }\n    U count() const { return count_; }\n    std::optional<std::pair<I,I>>\
    \ kth(U k) const {\n        if(k>=count_) return std::nullopt;\n        if(height_)\
    \ return std::pair{x_+I(k/height_),y_+I(k%height_)};\n        return std::pair{x_+I(k)*sx_,y_+I(k)*sy_};\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 9 \"daily/algorithm/ThreeNoteExactCount.hpp\"\
    \n\nnamespace eez::daily {\nstruct ThreeNoteResult{std::uint64_t count;std::optional<std::array<std::uint32_t,3>>\
    \ example;};\ninline ThreeNoteResult three_note_count(const std::array<std::uint32_t,3>&\
    \ denominations,std::uint32_t notes,std::uint64_t amount){\n    using U=std::uint64_t;std::array<unsigned,3>\
    \ p{0,1,2};std::sort(p.begin(),p.end(),[&](auto i,auto j){return denominations[i]<denominations[j];});\n\
    \    const auto a=denominations[p[0]],b=denominations[p[1]],c=denominations[p[2]];\n\
    \    if(!a||a==b||b==c||c>1000000000U||notes>1000000000U)throw std::invalid_argument(\"\
    note bounds or equal denominations\");\n    U lower=U(a)*notes;if(amount<lower\
    \ || amount>U(c)*notes)return {0,std::nullopt};\n    LinearDiophantineBox box(b-a,c-a,std::int64_t(amount-lower),0,notes,0,notes);\n\
    \    U lo=0,hi=box.count();while(lo<hi){auto m=lo+(hi-lo)/2;auto [x,y]=*box.kth(m);if(x+y<=notes)lo=m+1;else\
    \ hi=m;}\n    if(!lo)return {0,std::nullopt};\n    auto [x,y]=*box.kth(0);std::array<std::uint32_t,3>\
    \ witness{};witness[p[0]]=std::uint32_t(notes-x-y);witness[p[1]]=std::uint32_t(x);witness[p[2]]=std::uint32_t(y);return\
    \ {lo,witness};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ProcessorStartupGroups.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ProcessorStartupGroups.hpp.html\n\
    #line 11 \"daily/algorithm/ProcessorStartupGroups.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct StartupSlotPlan{std::uint64_t finish;std::vector<std::size_t> owner;};\n\
    inline std::optional<StartupSlotPlan> assign_startup_slots(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ processors,std::span<const std::uint32_t> durations){\n    std::vector<std::size_t>\
    \ proc(processors.size()),jobs(durations.size());std::iota(proc.begin(),proc.end(),std::size_t{0});std::iota(jobs.begin(),jobs.end(),std::size_t{0});\n\
    \    std::sort(proc.begin(),proc.end(),[&](auto i,auto j){return processors[i].first<processors[j].first;});\n\
    \    std::sort(jobs.begin(),jobs.end(),[&](auto i,auto j){return durations[i]>durations[j];});\n\
    \    StartupSlotPlan result{0,std::vector<std::size_t>(jobs.size())};std::size_t\
    \ pos=0;\n    for(auto p:proc){auto [start,cap]=processors[p];while(cap-- && pos<jobs.size()){\n\
    \        auto j=jobs[pos++];result.owner[j]=p;result.finish=std::max(result.finish,std::uint64_t(start)+durations[j]);}}\n\
    \    if(pos!=jobs.size())return std::nullopt;\n    return result;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/DisjointEqualSumBarter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointEqualSumBarter.hpp.html\n\
    #line 12 \"daily/algorithm/DisjointEqualSumBarter.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::array<std::size_t,4>> equal_sum_barter(std::span<const\
    \ std::int32_t> values){\n    using A=std::array<std::size_t,4>;std::map<std::int32_t,std::vector<std::size_t>>\
    \ ids;std::optional<std::pair<std::size_t,std::size_t>> duplicate;\n    for(std::size_t\
    \ i=0;i<values.size();++i){auto& v=ids[values[i]];v.push_back(i);if(v.size()==4)return\
    \ A{v[0],v[1],v[2],v[3]};\n        if(v.size()==2){if(duplicate)return A{v[0],duplicate->first,v[1],duplicate->second};duplicate=std::pair{v[0],v[1]};}}\n\
    \    std::map<std::int64_t,std::pair<std::size_t,std::size_t>> seen;\n    if(duplicate){auto\
    \ [a,b]=*duplicate;seen.emplace(std::int64_t(values[a])+values[b],*duplicate);}\n\
    \    for(auto it=ids.begin();it!=ids.end();++it)for(auto jt=ids.begin();jt!=it;++jt){\n\
    \        auto i=it->second.front(),j=jt->second.front();auto [p,added]=seen.emplace(std::int64_t(values[i])+values[j],std::pair{i,j});\n\
    \        if(!added)return A{p->second.first,p->second.second,i,j};}\n    return\
    \ std::nullopt;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BoundedDiameterGroups.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedDiameterGroups.hpp.html\n\
    #line 9 \"daily/algorithm/BoundedDiameterGroups.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::size_t> bounded_width_groups(std::span<const std::int32_t>\
    \ values,std::uint32_t k){\n    std::vector<std::size_t> order(values.size()),owner(values.size());std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){return values[i]<values[j];});if(order.empty())return\
    \ owner;\n    std::size_t group=0;auto low=values[order.front()];for(auto i:order){if(std::int64_t(values[i])-low>k){++group;low=values[i];}owner[i]=group;}\n\
    \    return owner;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/NextLowerExistingLevel.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/NextLowerExistingLevel.hpp.html\n\
    #line 9 \"daily/algorithm/NextLowerExistingLevel.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t next_lower_equalization_steps(std::span<const std::int32_t>\
    \ values){\n    using U=std::uint64_t;std::map<std::int32_t,std::size_t> freq;for(auto\
    \ x:values)++freq[x];U total=0,rank=0;\n    for(const auto& it:freq){U count=it.second;if(count\
    \ && rank>(std::numeric_limits<U>::max()-total)/count)throw std::overflow_error(\"\
    steps\");total+=rank*count;++rank;}\n    return total;\n}\n} // namespace eez::daily\n\
    #line 15 \"tests/multiset_expansion_06.cpp\"\n#include <bit>\n#include <cassert>\n\
    #include <cmath>\n#include <iostream>\n#line 21 \"tests/multiset_expansion_06.cpp\"\
    \n#include <random>\n#include <set>\nusing namespace eez::daily;\nusing U=std::uint32_t;using\
    \ L=std::uint64_t;using I=std::int32_t;\nint main(){\n    unsigned checks=0;auto\
    \ ck=[&](bool v){assert(v);++checks;};std::mt19937 g(61331);auto rand=[&](U s){return\
    \ U(g()%s);};\n    for(U test=0;test<500;++test){\n        U n=1+rand(8);std::vector<std::int64_t>\
    \ points(n);ScoreFrequencyClasses scoreboard(n);\n        UniformGrowthHarvest\
    \ garden;std::vector<L> plants;ExchangeableNests nests(n);std::vector<std::size_t>\
    \ loc(n);std::iota(loc.begin(),loc.end(),std::size_t{0});\n        for(U q=0;q<26;++q){\n\
    \            U i=rand(n),j=rand(n);int d=int(rand(20))-10;points[i]+=d;\n    \
    \        ck(scoreboard.change(i,d)==std::set<std::int64_t>(points.begin(),points.end()).size());\n\
    \            ck(scoreboard.score(i)==points[i] && scoreboard.frequency(points[j])==std::size_t(std::count(points.begin(),points.end(),points[j])));\n\
    \            U type=rand(3),v=rand(10);\n            if(type==0){plants.insert(plants.end(),v,0);garden.plant(v);}\n\
    \            else if(type==1){for(auto& h:plants)h+=v;garden.grow(v);}\n     \
    \       else{auto old=plants.size();std::erase_if(plants,[&](auto h){return h>=v;});ck(garden.harvest(v)==old-plants.size());}\n\
    \            ck(garden.size()==plants.size());\n            if(rand(2)){nests.move(i,j);loc[i]=j;}else{nests.swap_contents(i,j);for(auto&x:loc){if(x==i)x=j;else\
    \ if(x==j)x=i;}}\n            for(U who=0;who<n;++who)ck(nests.nest_of(who)==loc[who]);\n\
    \        }\n        std::vector<std::vector<I>> dice(n);for(auto& die:dice){die.resize(1+rand(7));for(auto&x:die)x=int(rand(7))-3;}\n\
    \        auto p=best_agreeing_dice(dice);ck(bool(p)==(n>=2));if(p){\n        \
    \    U a=0,b=1,ii=0,jj=1;for(U i=0;i<n;++i)for(U j=i+1;j<n;++j){U x=0,y=0;for(auto\
    \ l:dice[i])for(auto r:dice[j]){++y;x+=l==r;}\n                if(x*b>a*y){a=x;b=y;ii=i;jj=j;}}\n\
    \            ck(ii==p->i && jj==p->j && p->numerator*b==p->denominator*a && std::gcd(p->numerator,p->denominator)==1);}\n\
    \        auto mod=1+rand(300);unsigned average=0;\n        for(unsigned mask=1;mask<(1u<<n);++mask){std::int64_t\
    \ s=0;for(U i=0;i<n;++i)if(mask>>i&1)s+=points[i];average+=!(s%std::popcount(mask));}\n\
    \        ck(integer_average_subset_count(points,mod)==average%mod);\n        std::vector<U>\
    \ stock(n),a(n),b(n);for(U i=0;i<n;++i){stock[i]=rand(13);a[i]=rand(4);b[i]=rand(4);}\n\
    \        auto mix=two_recipe_stock(stock,a,b);bool finite=*std::max_element(a.begin(),a.end())\
    \ && *std::max_element(b.begin(),b.end());ck(bool(mix)==finite);\n        if(finite){unsigned\
    \ best=0;auto can=[&](U x,U y){for(U i=0;i<n;++i)if(x*a[i]+y*b[i]>stock[i])return\
    \ false;return true;};\n            for(U x=0;x<=12;++x)for(U y=0;y<=12;++y)if(can(x,y))best=std::max(best,x+y);\n\
    \            ck(mix->first+mix->second==best && can(mix->first,mix->second));}\n\
    \        U a0=rand(9),b0=rand(9),pa=rand(10),pb=rand(10),pc=rand(10);\n      \
    \  auto buy=single_or_joint_orders(a0,b0,pa,pb,pc);U mincost=UINT32_MAX;\n   \
    \     for(U x=0;x<=a0;++x)for(U y=0;y<=b0;++y)for(U z=0;z<=std::max(a0,b0);++z)if(x+z>=a0\
    \ && y+z>=b0)mincost=std::min(mincost,x*pa+y*pb+z*pc);\n        ck(buy.cost==mincost\
    \ && buy.a+buy.pairs>=a0 && buy.b+buy.pairs>=b0 && buy.a*pa+buy.b*pb+buy.pairs*pc==mincost);\n\
    \        std::set<U> kinds;while(kinds.size()<3)kinds.insert(1+rand(15));std::array<U,3>\
    \ den;std::copy(kinds.begin(),kinds.end(),den.begin());std::shuffle(den.begin(),den.end(),g);\n\
    \        U qty=rand(15),total=rand(90),valid=0;for(U x=0;x<=qty;++x)for(U y=0;y<=qty-x;++y)valid+=x*den[0]+y*den[1]+(qty-x-y)*den[2]==total;\n\
    \        auto notes=three_note_count(den,qty,total);ck(notes.count==valid && bool(notes.example)==bool(valid));\n\
    \        if(valid){auto x=*notes.example;ck(x[0]+x[1]+x[2]==qty&&x[0]*den[0]+x[1]*den[1]+x[2]*den[2]==total);}\n\
    \        std::vector<std::pair<U,U>> proc(1+rand(4));for(auto& [start,slots]:proc){start=rand(6);slots=rand(4);}\n\
    \        std::vector<U> durations(rand(7));for(auto& d:durations)d=rand(10);\n\
    \        auto assign=[&](auto&rec,U j,U now)->U{\n            if(j==durations.size())return\
    \ now;\n            U best=UINT32_MAX;for(auto& [s,cap]:proc)if(cap){--cap;best=std::min(best,rec(rec,j+1,std::max(now,s+durations[j])));++cap;}\n\
    \            return best;\n        };\n        U finish=assign(assign,0,0);auto\
    \ result=assign_startup_slots(proc,durations);ck(bool(result)==(finish!=UINT32_MAX));\n\
    \        if(result){ck(result->finish==finish && result->owner.size()==durations.size());std::vector<U>\
    \ load(proc.size());\n            for(U j=0;j<durations.size();++j){auto who=result->owner[j];ck(who<proc.size()\
    \ && ++load[who]<=proc[who].second && proc[who].first+durations[j]<=finish);}}\n\
    \        std::vector<I> values(n);for(auto& v:values)v=int(rand(12))-6;\n    \
    \    bool edge=false;for(U i=0;i<n;++i)for(U j=0;j<i;++j)for(U s=0;s<n;++s)for(U\
    \ t=0;t<s;++t){\n            if(i!=s && i!=t && j!=s && j!=t)edge|=(values[i]+values[j]==values[s]+values[t]);}\n\
    \        auto barter=equal_sum_barter(values);ck(bool(barter)==edge);if(barter){auto\
    \ w=*barter;ck(std::set<std::size_t>(w.begin(),w.end()).size()==4 && values[w[0]]+values[w[1]]==values[w[2]]+values[w[3]]);}\n\
    \        U k=rand(7);std::vector<unsigned> groups(1u<<n,n+1);groups[0]=0;for(U\
    \ m=1;m<groups.size();++m){for(U s=m;s;s=(s-1)&m){int lo=100,hi=-100;for(U i=0;i<n;++i)if(s>>i&1){lo=std::min(lo,values[i]);hi=std::max(hi,values[i]);}\n\
    \                if(hi-lo<=int(k))groups[m]=std::min(groups[m],groups[m^s]+1);}}\n\
    \        auto partition=bounded_width_groups(values,k);ck(*std::max_element(partition.begin(),partition.end())+1==groups.back());\n\
    \        for(U i=0;i<n;++i)for(U j=0;j<i;++j)if(partition[i]==partition[j])ck(std::abs(values[i]-values[j])<=int(k));\n\
    \        U steps=0;auto v=values;for(;;){auto h=std::max_element(v.begin(),v.end());I\
    \ second=INT32_MIN;bool found=false;for(auto x:v)if(x<*h){found=true;second=std::max(second,x);}if(!found)break;*h=second;++steps;}\n\
    \        ck(next_lower_equalization_steps(values)==steps);\n    }\n    UniformGrowthHarvest\
    \ all;all.plant(UINT64_MAX);all.grow(UINT64_MAX);ck(all.harvest(UINT64_MAX)==UINT64_MAX);\n\
    \    ScoreFrequencyClasses s(1,INT64_MAX);bool exc=false;try{s.change(0,1);}catch(const\
    \ std::overflow_error&){exc=true;}ck(exc && s.score(0)==INT64_MAX && s.classes()==1);\n\
    \    auto notes=three_note_count({1,2,3},1000000000U,2000000000);ck(notes.count==500000001);\n\
    \    auto deal=single_or_joint_orders(UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX,0);ck(deal.cost==0);\n\
    \    std::cout<<checks<<\" independent and boundary checks passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/ScoreFrequencyClasses.hpp\"\n#include \"daily/algorithm/UniformGrowthHarvest.hpp\"\
    \n#include \"daily/algorithm/OptimalAgreeingDice.hpp\"\n#include \"daily/algorithm/ExchangeableNestLabels.hpp\"\
    \n#include \"daily/algorithm/IntegralAverageSubsetCount.hpp\"\n#include \"daily/algorithm/JointStockTwoRecipes.hpp\"\
    \n#include \"daily/algorithm/SingleOrJointOrders.hpp\"\n#include \"daily/algorithm/ThreeNoteExactCount.hpp\"\
    \n#include \"daily/algorithm/ProcessorStartupGroups.hpp\"\n#include \"daily/algorithm/DisjointEqualSumBarter.hpp\"\
    \n#include \"daily/algorithm/BoundedDiameterGroups.hpp\"\n#include \"daily/algorithm/NextLowerExistingLevel.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cassert>\n\
    #include <cmath>\n#include <iostream>\n#include <numeric>\n#include <optional>\n\
    #include <random>\n#include <set>\nusing namespace eez::daily;\nusing U=std::uint32_t;using\
    \ L=std::uint64_t;using I=std::int32_t;\nint main(){\n    unsigned checks=0;auto\
    \ ck=[&](bool v){assert(v);++checks;};std::mt19937 g(61331);auto rand=[&](U s){return\
    \ U(g()%s);};\n    for(U test=0;test<500;++test){\n        U n=1+rand(8);std::vector<std::int64_t>\
    \ points(n);ScoreFrequencyClasses scoreboard(n);\n        UniformGrowthHarvest\
    \ garden;std::vector<L> plants;ExchangeableNests nests(n);std::vector<std::size_t>\
    \ loc(n);std::iota(loc.begin(),loc.end(),std::size_t{0});\n        for(U q=0;q<26;++q){\n\
    \            U i=rand(n),j=rand(n);int d=int(rand(20))-10;points[i]+=d;\n    \
    \        ck(scoreboard.change(i,d)==std::set<std::int64_t>(points.begin(),points.end()).size());\n\
    \            ck(scoreboard.score(i)==points[i] && scoreboard.frequency(points[j])==std::size_t(std::count(points.begin(),points.end(),points[j])));\n\
    \            U type=rand(3),v=rand(10);\n            if(type==0){plants.insert(plants.end(),v,0);garden.plant(v);}\n\
    \            else if(type==1){for(auto& h:plants)h+=v;garden.grow(v);}\n     \
    \       else{auto old=plants.size();std::erase_if(plants,[&](auto h){return h>=v;});ck(garden.harvest(v)==old-plants.size());}\n\
    \            ck(garden.size()==plants.size());\n            if(rand(2)){nests.move(i,j);loc[i]=j;}else{nests.swap_contents(i,j);for(auto&x:loc){if(x==i)x=j;else\
    \ if(x==j)x=i;}}\n            for(U who=0;who<n;++who)ck(nests.nest_of(who)==loc[who]);\n\
    \        }\n        std::vector<std::vector<I>> dice(n);for(auto& die:dice){die.resize(1+rand(7));for(auto&x:die)x=int(rand(7))-3;}\n\
    \        auto p=best_agreeing_dice(dice);ck(bool(p)==(n>=2));if(p){\n        \
    \    U a=0,b=1,ii=0,jj=1;for(U i=0;i<n;++i)for(U j=i+1;j<n;++j){U x=0,y=0;for(auto\
    \ l:dice[i])for(auto r:dice[j]){++y;x+=l==r;}\n                if(x*b>a*y){a=x;b=y;ii=i;jj=j;}}\n\
    \            ck(ii==p->i && jj==p->j && p->numerator*b==p->denominator*a && std::gcd(p->numerator,p->denominator)==1);}\n\
    \        auto mod=1+rand(300);unsigned average=0;\n        for(unsigned mask=1;mask<(1u<<n);++mask){std::int64_t\
    \ s=0;for(U i=0;i<n;++i)if(mask>>i&1)s+=points[i];average+=!(s%std::popcount(mask));}\n\
    \        ck(integer_average_subset_count(points,mod)==average%mod);\n        std::vector<U>\
    \ stock(n),a(n),b(n);for(U i=0;i<n;++i){stock[i]=rand(13);a[i]=rand(4);b[i]=rand(4);}\n\
    \        auto mix=two_recipe_stock(stock,a,b);bool finite=*std::max_element(a.begin(),a.end())\
    \ && *std::max_element(b.begin(),b.end());ck(bool(mix)==finite);\n        if(finite){unsigned\
    \ best=0;auto can=[&](U x,U y){for(U i=0;i<n;++i)if(x*a[i]+y*b[i]>stock[i])return\
    \ false;return true;};\n            for(U x=0;x<=12;++x)for(U y=0;y<=12;++y)if(can(x,y))best=std::max(best,x+y);\n\
    \            ck(mix->first+mix->second==best && can(mix->first,mix->second));}\n\
    \        U a0=rand(9),b0=rand(9),pa=rand(10),pb=rand(10),pc=rand(10);\n      \
    \  auto buy=single_or_joint_orders(a0,b0,pa,pb,pc);U mincost=UINT32_MAX;\n   \
    \     for(U x=0;x<=a0;++x)for(U y=0;y<=b0;++y)for(U z=0;z<=std::max(a0,b0);++z)if(x+z>=a0\
    \ && y+z>=b0)mincost=std::min(mincost,x*pa+y*pb+z*pc);\n        ck(buy.cost==mincost\
    \ && buy.a+buy.pairs>=a0 && buy.b+buy.pairs>=b0 && buy.a*pa+buy.b*pb+buy.pairs*pc==mincost);\n\
    \        std::set<U> kinds;while(kinds.size()<3)kinds.insert(1+rand(15));std::array<U,3>\
    \ den;std::copy(kinds.begin(),kinds.end(),den.begin());std::shuffle(den.begin(),den.end(),g);\n\
    \        U qty=rand(15),total=rand(90),valid=0;for(U x=0;x<=qty;++x)for(U y=0;y<=qty-x;++y)valid+=x*den[0]+y*den[1]+(qty-x-y)*den[2]==total;\n\
    \        auto notes=three_note_count(den,qty,total);ck(notes.count==valid && bool(notes.example)==bool(valid));\n\
    \        if(valid){auto x=*notes.example;ck(x[0]+x[1]+x[2]==qty&&x[0]*den[0]+x[1]*den[1]+x[2]*den[2]==total);}\n\
    \        std::vector<std::pair<U,U>> proc(1+rand(4));for(auto& [start,slots]:proc){start=rand(6);slots=rand(4);}\n\
    \        std::vector<U> durations(rand(7));for(auto& d:durations)d=rand(10);\n\
    \        auto assign=[&](auto&rec,U j,U now)->U{\n            if(j==durations.size())return\
    \ now;\n            U best=UINT32_MAX;for(auto& [s,cap]:proc)if(cap){--cap;best=std::min(best,rec(rec,j+1,std::max(now,s+durations[j])));++cap;}\n\
    \            return best;\n        };\n        U finish=assign(assign,0,0);auto\
    \ result=assign_startup_slots(proc,durations);ck(bool(result)==(finish!=UINT32_MAX));\n\
    \        if(result){ck(result->finish==finish && result->owner.size()==durations.size());std::vector<U>\
    \ load(proc.size());\n            for(U j=0;j<durations.size();++j){auto who=result->owner[j];ck(who<proc.size()\
    \ && ++load[who]<=proc[who].second && proc[who].first+durations[j]<=finish);}}\n\
    \        std::vector<I> values(n);for(auto& v:values)v=int(rand(12))-6;\n    \
    \    bool edge=false;for(U i=0;i<n;++i)for(U j=0;j<i;++j)for(U s=0;s<n;++s)for(U\
    \ t=0;t<s;++t){\n            if(i!=s && i!=t && j!=s && j!=t)edge|=(values[i]+values[j]==values[s]+values[t]);}\n\
    \        auto barter=equal_sum_barter(values);ck(bool(barter)==edge);if(barter){auto\
    \ w=*barter;ck(std::set<std::size_t>(w.begin(),w.end()).size()==4 && values[w[0]]+values[w[1]]==values[w[2]]+values[w[3]]);}\n\
    \        U k=rand(7);std::vector<unsigned> groups(1u<<n,n+1);groups[0]=0;for(U\
    \ m=1;m<groups.size();++m){for(U s=m;s;s=(s-1)&m){int lo=100,hi=-100;for(U i=0;i<n;++i)if(s>>i&1){lo=std::min(lo,values[i]);hi=std::max(hi,values[i]);}\n\
    \                if(hi-lo<=int(k))groups[m]=std::min(groups[m],groups[m^s]+1);}}\n\
    \        auto partition=bounded_width_groups(values,k);ck(*std::max_element(partition.begin(),partition.end())+1==groups.back());\n\
    \        for(U i=0;i<n;++i)for(U j=0;j<i;++j)if(partition[i]==partition[j])ck(std::abs(values[i]-values[j])<=int(k));\n\
    \        U steps=0;auto v=values;for(;;){auto h=std::max_element(v.begin(),v.end());I\
    \ second=INT32_MIN;bool found=false;for(auto x:v)if(x<*h){found=true;second=std::max(second,x);}if(!found)break;*h=second;++steps;}\n\
    \        ck(next_lower_equalization_steps(values)==steps);\n    }\n    UniformGrowthHarvest\
    \ all;all.plant(UINT64_MAX);all.grow(UINT64_MAX);ck(all.harvest(UINT64_MAX)==UINT64_MAX);\n\
    \    ScoreFrequencyClasses s(1,INT64_MAX);bool exc=false;try{s.change(0,1);}catch(const\
    \ std::overflow_error&){exc=true;}ck(exc && s.score(0)==INT64_MAX && s.classes()==1);\n\
    \    auto notes=three_note_count({1,2,3},1000000000U,2000000000);ck(notes.count==500000001);\n\
    \    auto deal=single_or_joint_orders(UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX,0);ck(deal.cost==0);\n\
    \    std::cout<<checks<<\" independent and boundary checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/ScoreFrequencyClasses.hpp
  - daily/algorithm/UniformGrowthHarvest.hpp
  - daily/algorithm/OptimalAgreeingDice.hpp
  - daily/math/RationalCompare.hpp
  - daily/algorithm/ExchangeableNestLabels.hpp
  - daily/algorithm/IntegralAverageSubsetCount.hpp
  - daily/algorithm/JointStockTwoRecipes.hpp
  - daily/algorithm/SingleOrJointOrders.hpp
  - daily/algorithm/ThreeNoteExactCount.hpp
  - daily/math/LinearDiophantineBox.hpp
  - daily/math/ExtendedGcd.hpp
  - daily/algorithm/ProcessorStartupGroups.hpp
  - daily/algorithm/DisjointEqualSumBarter.hpp
  - daily/algorithm/BoundedDiameterGroups.hpp
  - daily/algorithm/NextLowerExistingLevel.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_06.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_06.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_06.cpp
- /library/tests/multiset_expansion_06.cpp.html
title: tests/multiset_expansion_06.cpp
---
