---
data:
  _extendedDependsOn:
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
    path: daily/algorithm/OptimalAgreeingDice.hpp
    title: "\u4E8C\u3064\u306E\u30B5\u30A4\u30B3\u30ED\u3067\u540C\u3058\u76EE\u304C\
      \u51FA\u308B\u78BA\u7387\u3092\u6700\u5927\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ScoreFrequencyClasses.hpp
    title: "\u500B\u5225\u52A0\u70B9\u306E\u305F\u3073\u306B\u5B58\u5728\u3059\u308B\
      \u5F97\u70B9\u306E\u7A2E\u985E\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SingleOrJointOrders.hpp
    title: "\u5358\u54C1\u3068\u4E8C\u54C1\u30BB\u30C3\u30C8\u3067\u5FC5\u8981\u500B\
      \u6570\u3092\u6700\u5C0F\u8CBB\u7528\u3067\u8CB7\u3046"
  - icon: ':warning:'
    path: daily/algorithm/UniformGrowthHarvest.hpp
    title: "\u690D\u3048\u305F\u682A\u3092\u4E00\u5F8B\u306B\u80B2\u3066\u3001\u6307\
      \u5B9A\u306E\u9AD8\u3055\u4EE5\u4E0A\u3092\u4E00\u62EC\u53CE\u7A6B\u3059\u308B"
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
    \ *best;\n}\n} // namespace eez::daily\n#line 8 \"tests/multiset_expansion_06_samples.cpp\"\
    \n#include <iomanip>\n#include <iostream>\n#include <string_view>\nint main(int\
    \ argc,char** argv){\n    using namespace eez::daily;\n    if(argc!=2)return 1;\n\
    \    std::string_view id=argv[1];std::uint32_t n;std::cin>>n;\n    if(id==\"abc343_d\"\
    ){std::size_t q;std::cin>>q;ScoreFrequencyClasses s(n);while(q--){std::size_t\
    \ i;std::int64_t b;std::cin>>i>>b;std::cout<<s.change(i-1,b)<<'\\n';}}\n    else\
    \ if(id==\"abc379_d\"){UniformGrowthHarvest g;while(n--){unsigned t;std::cin>>t;if(t==1)g.plant();else{std::uint64_t\
    \ x;std::cin>>x;if(t==2)g.grow(x);else std::cout<<g.harvest(x)<<'\\n';}}}\n  \
    \  else if(id==\"abc392_d\"){std::vector<std::vector<std::int32_t>> dice(n);for(auto&\
    \ row:dice){unsigned k;std::cin>>k;row.resize(k);for(auto& x:row)std::cin>>x;}\n\
    \        auto d=best_agreeing_dice(dice).value();std::cout<<std::setprecision(17)<<static_cast<long\
    \ double>(d.numerator)/d.denominator<<'\\n';}\n    else if(id==\"abc395_d\"){std::size_t\
    \ q;std::cin>>q;ExchangeableNests e(n);while(q--){unsigned t;std::size_t a,b;std::cin>>t>>a;if(t==3)std::cout<<e.nest_of(a-1)+1<<'\\\
    n';else{std::cin>>b;if(t==1)e.move(a-1,b-1);else e.swap_contents(a-1,b-1);}}}\n\
    \    else if(id==\"abc262_d\"){std::vector<std::int64_t> a(n);for(auto&x:a)std::cin>>x;std::cout<<integer_average_subset_count(a,998244353)<<'\\\
    n';}\n    else if(id==\"abc338_c\"){std::vector<std::uint32_t> v(n),a(n),b(n);for(auto*\
    \ r:{&v,&a,&b})for(auto&x:*r)std::cin>>x;auto p=two_recipe_stock(v,a,b).value();std::cout<<std::uint64_t(p.first)+p.second<<'\\\
    n';}\n    else if(id==\"arc096_a\"){std::uint32_t pb,pc,x,y;std::cin>>pb>>pc>>x>>y;std::cout<<single_or_joint_orders(x,y,n,pb,2*pc).cost<<'\\\
    n';}\n    else return 1;\n}\n"
  code: "#include \"daily/algorithm/ScoreFrequencyClasses.hpp\"\n#include \"daily/algorithm/UniformGrowthHarvest.hpp\"\
    \n#include \"daily/algorithm/OptimalAgreeingDice.hpp\"\n#include \"daily/algorithm/ExchangeableNestLabels.hpp\"\
    \n#include \"daily/algorithm/IntegralAverageSubsetCount.hpp\"\n#include \"daily/algorithm/JointStockTwoRecipes.hpp\"\
    \n#include \"daily/algorithm/SingleOrJointOrders.hpp\"\n#include <iomanip>\n#include\
    \ <iostream>\n#include <string_view>\nint main(int argc,char** argv){\n    using\
    \ namespace eez::daily;\n    if(argc!=2)return 1;\n    std::string_view id=argv[1];std::uint32_t\
    \ n;std::cin>>n;\n    if(id==\"abc343_d\"){std::size_t q;std::cin>>q;ScoreFrequencyClasses\
    \ s(n);while(q--){std::size_t i;std::int64_t b;std::cin>>i>>b;std::cout<<s.change(i-1,b)<<'\\\
    n';}}\n    else if(id==\"abc379_d\"){UniformGrowthHarvest g;while(n--){unsigned\
    \ t;std::cin>>t;if(t==1)g.plant();else{std::uint64_t x;std::cin>>x;if(t==2)g.grow(x);else\
    \ std::cout<<g.harvest(x)<<'\\n';}}}\n    else if(id==\"abc392_d\"){std::vector<std::vector<std::int32_t>>\
    \ dice(n);for(auto& row:dice){unsigned k;std::cin>>k;row.resize(k);for(auto& x:row)std::cin>>x;}\n\
    \        auto d=best_agreeing_dice(dice).value();std::cout<<std::setprecision(17)<<static_cast<long\
    \ double>(d.numerator)/d.denominator<<'\\n';}\n    else if(id==\"abc395_d\"){std::size_t\
    \ q;std::cin>>q;ExchangeableNests e(n);while(q--){unsigned t;std::size_t a,b;std::cin>>t>>a;if(t==3)std::cout<<e.nest_of(a-1)+1<<'\\\
    n';else{std::cin>>b;if(t==1)e.move(a-1,b-1);else e.swap_contents(a-1,b-1);}}}\n\
    \    else if(id==\"abc262_d\"){std::vector<std::int64_t> a(n);for(auto&x:a)std::cin>>x;std::cout<<integer_average_subset_count(a,998244353)<<'\\\
    n';}\n    else if(id==\"abc338_c\"){std::vector<std::uint32_t> v(n),a(n),b(n);for(auto*\
    \ r:{&v,&a,&b})for(auto&x:*r)std::cin>>x;auto p=two_recipe_stock(v,a,b).value();std::cout<<std::uint64_t(p.first)+p.second<<'\\\
    n';}\n    else if(id==\"arc096_a\"){std::uint32_t pb,pc,x,y;std::cin>>pb>>pc>>x>>y;std::cout<<single_or_joint_orders(x,y,n,pb,2*pc).cost<<'\\\
    n';}\n    else return 1;\n}\n"
  dependsOn:
  - daily/algorithm/ScoreFrequencyClasses.hpp
  - daily/algorithm/UniformGrowthHarvest.hpp
  - daily/algorithm/OptimalAgreeingDice.hpp
  - daily/math/RationalCompare.hpp
  - daily/algorithm/ExchangeableNestLabels.hpp
  - daily/algorithm/IntegralAverageSubsetCount.hpp
  - daily/algorithm/JointStockTwoRecipes.hpp
  - daily/algorithm/SingleOrJointOrders.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_06_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_06_samples.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_06_samples.cpp
- /library/tests/multiset_expansion_06_samples.cpp.html
title: tests/multiset_expansion_06_samples.cpp
---
