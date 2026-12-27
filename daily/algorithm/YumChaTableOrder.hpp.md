---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_16.cpp
    title: tests/multiset_expansion_16.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_16_samples.cpp
    title: tests/multiset_expansion_16_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/YumChaTableOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/YumChaTableOrder.hpp
  bundledCode: "#line 2 \"daily/algorithm/YumChaTableOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/YumChaTableOrder.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> yum_cha_table_order(unsigned people,std::uint32_t\
    \ per_budget,std::uint32_t tea,std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ dishes){\n    using U=std::uint64_t;if(!people||people>50)throw std::invalid_argument(\"\
    table size 1..50\");\n    U total=U(people)*per_budget*10/11,charge=U(people)*tea;if(total<charge)return\
    \ std::nullopt;\n    U room=total-charge;if(room>10000)throw std::length_error(\"\
    available food budget\");auto b=unsigned(room),h=people*2;\n    std::vector<std::vector<U>>\
    \ d(h+1,std::vector<U>(b+1));for(auto [price,score]:dishes)if(price<=b){\n   \
    \     for(unsigned repeat=0;repeat<2;++repeat)for(unsigned c=h;c>0;--c)for(unsigned\
    \ j=b+1;j-->price;)d[c][j]=std::max(d[c][j],d[c-1][j-price]+score);}\n    return\
    \ d[h][b];\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/YumChaTableOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/YumChaTableOrder.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> yum_cha_table_order(unsigned people,std::uint32_t\
    \ per_budget,std::uint32_t tea,std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ dishes){\n    using U=std::uint64_t;if(!people||people>50)throw std::invalid_argument(\"\
    table size 1..50\");\n    U total=U(people)*per_budget*10/11,charge=U(people)*tea;if(total<charge)return\
    \ std::nullopt;\n    U room=total-charge;if(room>10000)throw std::length_error(\"\
    available food budget\");auto b=unsigned(room),h=people*2;\n    std::vector<std::vector<U>>\
    \ d(h+1,std::vector<U>(b+1));for(auto [price,score]:dishes)if(price<=b){\n   \
    \     for(unsigned repeat=0;repeat<2;++repeat)for(unsigned c=h;c>0;--c)for(unsigned\
    \ j=b+1;j-->price;)d[c][j]=std::max(d[c][j],d[c-1][j-price]+score);}\n    return\
    \ d[h][b];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/YumChaTableOrder.hpp
  requiredBy:
  - tests/multiset_expansion_16_samples.cpp
  - tests/multiset_expansion_16.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/YumChaTableOrder.hpp
layout: document
title: "\u5353\u5168\u4F53\u306E\u8336\u4EE3\u30FB\u30B5\u30FC\u30D3\u30B9\u6599\u30FB\
  \u76BF\u6570\u5236\u9650\u3092\u6E80\u305F\u3057\u3066\u70B9\u5FC3\u306E\u8A55\u4FA1\
  \u3092\u6700\u5927\u5316\u3059\u308B"
---

卓人数 $P$ と一人あたり予算・茶代、各皿の価格と全員分の合計評価がある。各種類の皿は二皿まで、卓には合計 $2P$ 皿まで。茶と料理の合計に10%のサービス料を加え、合計は単位通貨に切り上げる。 予算内の最大評価合計を返す。平均評価はこれを人数で割る。

## API

`yum_cha_table_order(people,budget_per_person,tea_per_person,dishes)`。皿は `{price,table_favor}`。人数1..50、茶代を除いた使用可能な料理代は1万以下。茶代だけで予算超過なら `nullopt`。

~~~cpp
#include "daily/algorithm/YumChaTableOrder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {6,27},{10,37} }; assert(yum_cha_table_order(4,10,5,a)==64);
}
~~~

## 正当性と計算量

予算合計 $B$ に対してサービス料込みの支払条件は、税前小計 $s\le\lfloor10B/11\rfloor$ と同値。茶代を引いた残りを料理代の上限にする。各品を二枚の0/1候補として、皿数と価格の双方が増えない向きに更新すれば、赤字なく最大評価を選べる。

料理の種類数 $N$・利用可能価格 $C$ として時間 $O(NP(C+1))$、空間 $O(P(C+1))$。
