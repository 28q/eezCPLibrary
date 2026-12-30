---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_03.cpp
    title: tests/multiset_expansion_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MajoritySafeEvacuation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MajoritySafeEvacuation.hpp
  bundledCode: "#line 2 \"daily/algorithm/MajoritySafeEvacuation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MajoritySafeEvacuation.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nusing EvacuationStep=std::pair<std::size_t,std::optional<std::size_t>>;\n\
    inline std::optional<std::vector<EvacuationStep>> majority_safe_evacuation(std::span<const\
    \ std::uint32_t> counts){\n    using U=std::uint64_t;using Node=std::pair<std::uint32_t,std::size_t>;\n\
    \    std::vector<Node> initial;U left=0;\n    for(std::size_t i=0;i<counts.size();++i)if(counts[i]){\n\
    \        if(counts[i]>std::numeric_limits<U>::max()-left)throw std::overflow_error(\"\
    evacuees\");\n        left+=counts[i];initial.emplace_back(counts[i],i);\n   \
    \ }\n    std::priority_queue<Node> q(std::less<Node>{},std::move(initial));std::vector<EvacuationStep>\
    \ plan;\n    auto take=[&](){auto [cnt,id]=q.top();q.pop();if(--cnt)q.emplace(cnt,id);--left;return\
    \ id;};\n    auto bad=[&](){return !q.empty() && q.top().first>left/2;};\n   \
    \ while(left){EvacuationStep s{take(),std::nullopt};if(bad())s.second=take();if(bad())return\
    \ std::nullopt;plan.push_back(s);}\n    return plan;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MajoritySafeEvacuation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MajoritySafeEvacuation.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nusing EvacuationStep=std::pair<std::size_t,std::optional<std::size_t>>;\n\
    inline std::optional<std::vector<EvacuationStep>> majority_safe_evacuation(std::span<const\
    \ std::uint32_t> counts){\n    using U=std::uint64_t;using Node=std::pair<std::uint32_t,std::size_t>;\n\
    \    std::vector<Node> initial;U left=0;\n    for(std::size_t i=0;i<counts.size();++i)if(counts[i]){\n\
    \        if(counts[i]>std::numeric_limits<U>::max()-left)throw std::overflow_error(\"\
    evacuees\");\n        left+=counts[i];initial.emplace_back(counts[i],i);\n   \
    \ }\n    std::priority_queue<Node> q(std::less<Node>{},std::move(initial));std::vector<EvacuationStep>\
    \ plan;\n    auto take=[&](){auto [cnt,id]=q.top();q.pop();if(--cnt)q.emplace(cnt,id);--left;return\
    \ id;};\n    auto bad=[&](){return !q.empty() && q.top().first>left/2;};\n   \
    \ while(left){EvacuationStep s{take(),std::nullopt};if(bad())s.second=take();if(bad())return\
    \ std::nullopt;plan.push_back(s);}\n    return plan;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MajoritySafeEvacuation.hpp
  requiredBy:
  - tests/multiset_expansion_03.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MajoritySafeEvacuation.hpp
layout: document
title: "1\u30FB2 \u8981\u7D20\u305A\u3064\u524A\u9664\u3057\u904E\u534A\u6570\u306E\
  \u30E9\u30D9\u30EB\u3092\u4F5C\u3089\u306A\u3044\u64CD\u4F5C\u5217"
---

各党の人数が与えられる。1 手で 1 人または 2 人を退場させ、各手の直後にどの党も残った全員の半数を超えないようにする。 全員の退場手順を構成するか、不可能と判定する。

## API

`majority_safe_evacuation(counts)` は手ごとの `pair<党ID,optional<党ID>>` の列。一手で同党から 2 人も可能。空は手数 0。合計の64ビット超過は例外。出力量に注意。

~~~cpp
#include "daily/algorithm/MajoritySafeEvacuation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> c{2,2}; auto p=majority_safe_evacuation(c); assert(p && p->size()==2);
}
~~~

## 正当性と計算量

最大党から 1 人退場させる。ここで過半数の党があれば、その党からもう 1 人を退場させる。元が均衡状態なら、1 人の削除で生じる超過は 1 票分まで（$2m-T\le1$）。過半数の党から除くと均衡が戻る。他党が新たに過半数になることもない。初期状態だけ既に過半数なら、その党から最大 2 人除くのが最も超過を減らせる。不均衡が残る場合は他の第一手も成立しない。

総人数 $T$・党数 $D$ に対し時間 $O(D+T\log(D+2))$、出力込み空間 $O(D+T)$。
