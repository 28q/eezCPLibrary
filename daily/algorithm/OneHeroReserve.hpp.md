---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_02.cpp
    title: tests/multiset_expansion_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneHeroReserve.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneHeroReserve.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneHeroReserve.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneHeroReserve.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass HeroReserveIndex {\n    std::vector<std::uint32_t> a_;std::uint64_t\
    \ total_=0;\npublic:\n    explicit HeroReserveIndex(std::span<const std::uint32_t>\
    \ strength):a_(strength.begin(),strength.end()){\n        if(a_.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"too many people\");\n        std::sort(a_.begin(),a_.end());for(auto\
    \ t:a_)total_+=t;\n    }\n    std::optional<std::uint64_t> minimum_training(std::uint32_t\
    \ x,std::uint32_t y) const {\n        if(a_.empty()||(a_.size()==1&&y))return\
    \ std::nullopt;\n        auto cost=[&](std::uint64_t t){const auto rest=total_-t;return\
    \ (x>t?x-t:0)+(y>rest?y-rest:0);};\n        auto it=std::lower_bound(a_.begin(),a_.end(),x);\n\
    \        std::uint64_t best=std::numeric_limits<std::uint64_t>::max();\n     \
    \   if(it!=a_.end())best=cost(*it);\n        if(it!=a_.begin())best=std::min(best,cost(*--it));\n\
    \        return best;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneHeroReserve.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneHeroReserve.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass HeroReserveIndex {\n    std::vector<std::uint32_t> a_;std::uint64_t\
    \ total_=0;\npublic:\n    explicit HeroReserveIndex(std::span<const std::uint32_t>\
    \ strength):a_(strength.begin(),strength.end()){\n        if(a_.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"too many people\");\n        std::sort(a_.begin(),a_.end());for(auto\
    \ t:a_)total_+=t;\n    }\n    std::optional<std::uint64_t> minimum_training(std::uint32_t\
    \ x,std::uint32_t y) const {\n        if(a_.empty()||(a_.size()==1&&y))return\
    \ std::nullopt;\n        auto cost=[&](std::uint64_t t){const auto rest=total_-t;return\
    \ (x>t?x-t:0)+(y>rest?y-rest:0);};\n        auto it=std::lower_bound(a_.begin(),a_.end(),x);\n\
    \        std::uint64_t best=std::numeric_limits<std::uint64_t>::max();\n     \
    \   if(it!=a_.end())best=cost(*it);\n        if(it!=a_.begin())best=std::min(best,cost(*--it));\n\
    \        return best;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneHeroReserve.hpp
  requiredBy:
  - tests/multiset_expansion_02.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneHeroReserve.hpp
layout: document
title: "\u9078\u3093\u3060\u4E00\u8981\u7D20\u3068\u6B8B\u308A\u306E\u7DCF\u548C\u306B\
  \u4E0B\u9650\u3092\u8AB2\u3059\u6700\u5C0F\u52A0\u7B97\u56DE\u6570"
---

一要素を $X$ 以上にし、残りの総和を $Y$ 以上にする。一操作で任意の要素を 1 増やせる。 各組の下限値 $(X,Y)$ に対する最少加算回数を求める。

## API

`HeroReserveIndex index(strength)` で非負32ビットの強さを前処理し、`index.minimum_training(x,y)` で64ビット費用を返す。人がいない、または一人だけで残り全員への正の要求がある場合は `nullopt`。

~~~cpp
#include "daily/algorithm/OneHeroReserve.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{3,7,10};
    HeroReserveIndex index(a);
    assert(index.minimum_training(8,12)==1);
}
~~~

## 正当性と計算量

全員の強さの和 $S$、代表の強さ $v$ とすると費用は $\max(0,X-v)+\max(0,Y-(S-v))$。$v<X$ では非増加、$v\ge X$ では非減少。従って整列済みの $X$ の直前と直後だけ比較すればよい。

人数 $N$、前処理時間 $O(N\log N)$、問い合わせ $O(\log N)$、空間 $O(N)$。
