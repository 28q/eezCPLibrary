---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_greedy_egyptian_fraction.cpp
    title: tests/daily_greedy_egyptian_fraction.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/GreedyEgyptianFraction.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/GreedyEgyptianFraction.hpp
  bundledCode: "#line 2 \"daily/math/GreedyEgyptianFraction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/GreedyEgyptianFraction.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct GreedyEgyptianFraction\
    \ {\n    enum class Status { complete, term_limit, denominator_overflow };\n \
    \   std::uint64_t integer_part;\n    std::vector<std::uint64_t> denominators;\n\
    \    std::uint64_t remainder_numerator, remainder_denominator;\n    Status status;\n\
    };\n\n// At each step, take the largest unit fraction not exceeding the remainder.\n\
    inline GreedyEgyptianFraction greedy_egyptian_fraction(std::uint64_t numerator,\n\
    \    std::uint64_t denominator,std::size_t max_terms=64) {\n    if (!denominator)\
    \ throw std::invalid_argument(\"zero rational denominator\");\n    using Status=GreedyEgyptianFraction::Status;\n\
    \    GreedyEgyptianFraction out{numerator/denominator,{},0,1,Status::complete};\n\
    \    numerator%=denominator;\n    const auto common=std::gcd(numerator,denominator);\n\
    \    numerator/=common;\n    denominator/=common;\n    while (numerator&&out.denominators.size()<max_terms)\
    \ {\n        const auto tail=denominator%numerator;\n        const auto term=denominator/numerator+(tail!=0);\n\
    \        if (!tail) {\n            out.denominators.push_back(term);\n       \
    \     return out;\n        }\n        auto next=numerator-tail;\n        // Cancel\
    \ from both factors before computing the product denominator.\n        const auto\
    \ a=std::gcd(next,denominator);\n        next/=a;\n        const auto q=denominator/a;\n\
    \        const auto b=std::gcd(next,term);\n        next/=b;\n        const auto\
    \ d=term/b;\n        if (q>std::numeric_limits<std::uint64_t>::max()/d) {\n  \
    \          out.status=Status::denominator_overflow;\n            break;\n    \
    \    }\n        out.denominators.push_back(term);\n        numerator=next;\n \
    \       denominator=q*d;\n    }\n    if (numerator&&out.status==Status::complete)\
    \ out.status=Status::term_limit;\n    out.remainder_numerator=numerator;\n   \
    \ out.remainder_denominator=denominator;\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/GreedyEgyptianFraction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/GreedyEgyptianFraction.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct GreedyEgyptianFraction\
    \ {\n    enum class Status { complete, term_limit, denominator_overflow };\n \
    \   std::uint64_t integer_part;\n    std::vector<std::uint64_t> denominators;\n\
    \    std::uint64_t remainder_numerator, remainder_denominator;\n    Status status;\n\
    };\n\n// At each step, take the largest unit fraction not exceeding the remainder.\n\
    inline GreedyEgyptianFraction greedy_egyptian_fraction(std::uint64_t numerator,\n\
    \    std::uint64_t denominator,std::size_t max_terms=64) {\n    if (!denominator)\
    \ throw std::invalid_argument(\"zero rational denominator\");\n    using Status=GreedyEgyptianFraction::Status;\n\
    \    GreedyEgyptianFraction out{numerator/denominator,{},0,1,Status::complete};\n\
    \    numerator%=denominator;\n    const auto common=std::gcd(numerator,denominator);\n\
    \    numerator/=common;\n    denominator/=common;\n    while (numerator&&out.denominators.size()<max_terms)\
    \ {\n        const auto tail=denominator%numerator;\n        const auto term=denominator/numerator+(tail!=0);\n\
    \        if (!tail) {\n            out.denominators.push_back(term);\n       \
    \     return out;\n        }\n        auto next=numerator-tail;\n        // Cancel\
    \ from both factors before computing the product denominator.\n        const auto\
    \ a=std::gcd(next,denominator);\n        next/=a;\n        const auto q=denominator/a;\n\
    \        const auto b=std::gcd(next,term);\n        next/=b;\n        const auto\
    \ d=term/b;\n        if (q>std::numeric_limits<std::uint64_t>::max()/d) {\n  \
    \          out.status=Status::denominator_overflow;\n            break;\n    \
    \    }\n        out.denominators.push_back(term);\n        numerator=next;\n \
    \       denominator=q*d;\n    }\n    if (numerator&&out.status==Status::complete)\
    \ out.status=Status::term_limit;\n    out.remainder_numerator=numerator;\n   \
    \ out.remainder_denominator=denominator;\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/GreedyEgyptianFraction.hpp
  requiredBy:
  - tests/daily_greedy_egyptian_fraction.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/GreedyEgyptianFraction.hpp
layout: document
title: "\u8CAA\u6B32\u30A8\u30B8\u30D7\u30C8\u5206\u6570\u5206\u89E3"
---

## 問題

非負の有理数 \(p/q\) と項数の上限 \(K\) が与えられる。
整数部を取り除いた後、残りを超えない最大の単位分数 \(1/d\) を順に引き、
得られた分母列と残りを求める。

分母は狭義単調増加する。項数上限か整数型の範囲で止まった場合も、
整数部・採用済みの項・残りの和は入力に等しい。

## API

- `greedy_egyptian_fraction(p,q,K=64)`:
  \(p,q\) は `uint64_t`、\(q>0\)。ゼロ分母は `std::invalid_argument`。
- 結果の `integer_part` は整数部、`denominators` は分母列。
  残りは既約の `remainder_numerator / remainder_denominator`。
- `status` は `complete`（残りゼロ）、`term_limit`（項数上限）、または
  `denominator_overflow`（次の項を引いた後の既約分母が \(2^{64}-1\) を超える）。
  最後の場合、その項は採用しない。\(K=0\) でも整数部は返す。
- 残りが既約の \(a/b\) なら \(d=\lceil b/a\rceil\)。
  \(b\) を \(a\) で割った余りから次の分子を求め、積 \(bd\) を作る前に約分する。
  この貪欲規則での分解を返し、項数最小の分解は求めない。

## 計算量

検査した貪欲ステップ数を \(T\)、64 ビット整数の最大値を \(U\) とすると、
初期化と各ステップはそれぞれ $O(\log U)$、出力を除く追加領域は $O(1)$。
停止前に残りがゼロになるか、次のステップで止まるため \(T\le K\)。

## 使用例

~~~cpp
#include "daily/math/GreedyEgyptianFraction.hpp"
#include <cassert>
#include <cstdint>
#include <vector>

int main() {
    auto r=eez::daily::greedy_egyptian_fraction(13,7);
    assert(r.integer_part==1 && (r.denominators==std::vector<std::uint64_t>{2,3,42}));
    assert(r.status==eez::daily::GreedyEgyptianFraction::Status::complete);
}
~~~
