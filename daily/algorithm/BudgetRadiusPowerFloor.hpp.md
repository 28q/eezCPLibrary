---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_07.cpp
    title: tests/sequence_transforms/range_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetRadiusPowerFloor.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetRadiusPowerFloor.hpp
  bundledCode: "#line 2 \"daily/algorithm/BudgetRadiusPowerFloor.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetRadiusPowerFloor.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct RadiusPowerPlan{std::int64_t floor;std::vector<int>\
    \ additions;};\n// A unit bought at t raises every original level p[i] with |i-t|<=radius.\n\
    inline std::optional<RadiusPowerPlan> budget_radius_power_floor(\n        std::span<const\
    \ int> p,int radius,std::span<const int> cap,int budget){\n    if(radius<0 ||\
    \ budget<0 || p.empty() || p.size()!=cap.size())return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    for(int c:cap)if(c<0)return std::nullopt;\n\
    \    const int n=int(p.size());\n    auto check=[&](std::int64_t goal,std::vector<int>&\
    \ used){\n        std::set<int> available;used.assign(n,0);std::vector<int> expire(n);int\
    \ active=0,spent=0;\n        for(int t=0;t<n;++t)if(cap[t])available.insert(t);\n\
    \        for(int i=0;i<n;++i){\n            active-=expire[i];\n            const\
    \ int r=int(std::min<std::int64_t>(n-1,std::int64_t(i)+radius));\n           \
    \ while(std::int64_t(p[i])+active<goal){\n                auto it=available.upper_bound(r);if(it==available.begin())return\
    \ false;--it;\n                const int t=*it;if(t<i-radius || spent==budget)return\
    \ false;\n                const int take=int(std::min<std::int64_t>({goal-p[i]-active,budget-spent,cap[t]-used[t]}));\n\
    \                used[t]+=take;active+=take;spent+=take;\n                const\
    \ auto end=std::int64_t(t)+radius+1;if(end<n)expire[std::size_t(end)]+=take;\n\
    \                if(used[t]==cap[t])available.erase(it);\n            }\n    \
    \    }return true;\n    };\n    std::int64_t lo=*std::min_element(p.begin(),p.end()),hi=lo+budget;\n\
    \    std::vector<int> used;\n    while(lo<hi){const auto mid=lo+(hi-lo+1)/2;if(check(mid,used))lo=mid;else\
    \ hi=mid-1;}\n    check(lo,used);return RadiusPowerPlan{lo,used};\n}\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetRadiusPowerFloor.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetRadiusPowerFloor.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct RadiusPowerPlan{std::int64_t floor;std::vector<int>\
    \ additions;};\n// A unit bought at t raises every original level p[i] with |i-t|<=radius.\n\
    inline std::optional<RadiusPowerPlan> budget_radius_power_floor(\n        std::span<const\
    \ int> p,int radius,std::span<const int> cap,int budget){\n    if(radius<0 ||\
    \ budget<0 || p.empty() || p.size()!=cap.size())return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    for(int c:cap)if(c<0)return std::nullopt;\n\
    \    const int n=int(p.size());\n    auto check=[&](std::int64_t goal,std::vector<int>&\
    \ used){\n        std::set<int> available;used.assign(n,0);std::vector<int> expire(n);int\
    \ active=0,spent=0;\n        for(int t=0;t<n;++t)if(cap[t])available.insert(t);\n\
    \        for(int i=0;i<n;++i){\n            active-=expire[i];\n            const\
    \ int r=int(std::min<std::int64_t>(n-1,std::int64_t(i)+radius));\n           \
    \ while(std::int64_t(p[i])+active<goal){\n                auto it=available.upper_bound(r);if(it==available.begin())return\
    \ false;--it;\n                const int t=*it;if(t<i-radius || spent==budget)return\
    \ false;\n                const int take=int(std::min<std::int64_t>({goal-p[i]-active,budget-spent,cap[t]-used[t]}));\n\
    \                used[t]+=take;active+=take;spent+=take;\n                const\
    \ auto end=std::int64_t(t)+radius+1;if(end<n)expire[std::size_t(end)]+=take;\n\
    \                if(used[t]==cap[t])available.erase(it);\n            }\n    \
    \    }return true;\n    };\n    std::int64_t lo=*std::min_element(p.begin(),p.end()),hi=lo+budget;\n\
    \    std::vector<int> used;\n    while(lo<hi){const auto mid=lo+(hi-lo+1)/2;if(check(mid,used))lo=mid;else\
    \ hi=mid-1;}\n    check(lo,used);return RadiusPowerPlan{lo,used};\n}\n}  // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BudgetRadiusPowerFloor.hpp
  requiredBy:
  - tests/sequence_transforms/range_07.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BudgetRadiusPowerFloor.hpp
layout: document
title: "\u5BB9\u91CF\u4ED8\u304D\u306E\u767A\u96FB\u6240\u5897\u8A2D\u3067\u5217\u306E\
  \u6700\u5C0F\u5F37\u5EA6\u3092\u6700\u5927\u5316\u3059\u308B"
---

初期強度 P と場所別の増設上限が与えられる。増設一回で半径 R の全地点を 1 強め、予算内で最小強度を最大にする。 達成できる最大の下限と場所別増設数。

## API

`eez::daily::budget_radius_power_floor(p,radius,cap,budget)`

P はすでに各地点に届いている強度。既存発電所の数そのものではない。空列、長さ不一致、負の予算・容量・半径は std::nullopt。N≤INT_MAX。

**計算量：** 予算 $B$ として $O(N\log(N+2)\log(B+2))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BudgetRadiusPowerFloor.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,0},cap{0,2,0};
    auto a=budget_radius_power_floor(p,1,cap,2);
    assert(a && a->floor==2 && a->additions[1]==2);
}
~~~

## 成立する理由

下限候補を固定し、左から不足分を補う。いま必要な増設を現在地に届く中で最も右の空き地点へ寄せても、すでに確保した左側の強度は損なわず、今後の右側には少なくとも同じだけ届く。容量が尽きた地点を除き、効力の失効は差分カウンタで管理する。この判定で下限を二分探索する。
