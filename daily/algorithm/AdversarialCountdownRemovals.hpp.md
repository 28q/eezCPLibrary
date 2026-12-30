---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_07.cpp
    title: tests/multiset_expansion_07.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_07_samples.cpp
    title: tests/multiset_expansion_07_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialCountdownRemovals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialCountdownRemovals.hpp
  bundledCode: "#line 2 \"daily/algorithm/AdversarialCountdownRemovals.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialCountdownRemovals.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <set>\n#include <span>\n\nnamespace\
    \ eez::daily {\ninline std::size_t max_guaranteed_countdown(std::span<const std::uint32_t>\
    \ values){\n    auto fits=[&](std::size_t k){\n        std::multiset<std::uint32_t,std::less<>>\
    \ a(values.begin(),values.end());\n        for(auto t=k;t;--t){auto it=a.upper_bound(t);if(it==a.begin())return\
    \ false;a.erase(--it);if(!a.empty())a.erase(a.begin());}\n        return true;\n\
    \    };\n    std::size_t lo=0,hi=values.size();while(lo<hi){auto m=lo+(hi-lo)/2+(hi-lo)%2;if(fits(m))lo=m;else\
    \ hi=m-1;}return lo;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialCountdownRemovals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialCountdownRemovals.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <set>\n#include <span>\n\nnamespace\
    \ eez::daily {\ninline std::size_t max_guaranteed_countdown(std::span<const std::uint32_t>\
    \ values){\n    auto fits=[&](std::size_t k){\n        std::multiset<std::uint32_t,std::less<>>\
    \ a(values.begin(),values.end());\n        for(auto t=k;t;--t){auto it=a.upper_bound(t);if(it==a.begin())return\
    \ false;a.erase(--it);if(!a.empty())a.erase(a.begin());}\n        return true;\n\
    \    };\n    std::size_t lo=0,hi=values.size();while(lo<hi){auto m=lo+(hi-lo)/2+(hi-lo)%2;if(fits(m))lo=m;else\
    \ hi=m-1;}return lo;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdversarialCountdownRemovals.hpp
  requiredBy:
  - tests/multiset_expansion_07_samples.cpp
  - tests/multiset_expansion_07.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdversarialCountdownRemovals.hpp
layout: document
title: "\u964D\u9806\u306E\u95BE\u5024\u4EE5\u4E0B\u306E\u524A\u9664\u3068\u6575\u5BFE\
  \u7684\u306A\u70B9\u52A0\u7B97\u306E\u6700\u5927\u53CD\u5FA9\u56DE\u6570"
---

最初に $k$ を選ぶ。$t=k,k-1,\ldots,1$ の順に、自分は値が $t$ 以下の品を一つ除き、敵は残りの好きな一品に $t$ を足す（空の場合は何もしない）。 相手の選択にかかわらず最後まで除去できる最大の $k$ を求める。

## API

`max_guaranteed_countdown(values)` は最大段階数。非負32ビット値。$k=0$ は常に可。

~~~cpp
#include "daily/algorithm/AdversarialCountdownRemovals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,1,1}; assert(max_guaranteed_countdown(a)==2);
}
~~~

## 正当性と計算量

敵に加算された品は非負値なので $t$ 以上になり、以後の上限 $t-1$ 以下ではもう選べない。自分にとって小さい値ほど将来使いやすいので、今は最大の合法値を取るのが最善。敵は未使用の最小値を封じるのが最悪。残った値の小さい順の列が各成分で小さい方が自分に不利にならないという交換で両者の選択を正当化できる。$k$ を 1 減らせば、最初のゲームの第 1 段階終了後より多い有効品から同じ残り段階を始められるので可能性は単調。

時間 $O(N\log^2(N+2))$、空間 $O(N)$。
