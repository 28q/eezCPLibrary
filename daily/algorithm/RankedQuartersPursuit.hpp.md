---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_10.cpp
    title: tests/multiset_expansion_10.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_10_samples.cpp
    title: tests/multiset_expansion_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RankedQuartersPursuit.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedQuartersPursuit.hpp
  bundledCode: "#line 2 \"daily/algorithm/RankedQuartersPursuit.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RankedQuartersPursuit.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::uint64_t ranked_quarters_pursuit(std::span<const\
    \ std::uint32_t> own,std::span<const std::uint32_t> rival,std::uint32_t max_score=100){\n\
    \    using U=std::uint64_t;U n=own.size();if(own.size()!=rival.size()||n>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::invalid_argument(\"equal bounded score lists\");\n    auto prefix=[&](auto\
    \ a){std::vector<std::uint32_t> s(a.begin(),a.end());std::sort(s.rbegin(),s.rend());std::vector<U>\
    \ p(s.size()+1);for(std::size_t i=0;i<s.size();++i){if(s[i]>max_score)throw std::out_of_range(\"\
    score\");p[i+1]=p[i]+s[i];}return p;};\n    auto p=prefix(own),q=prefix(rival);auto\
    \ reaches=[&](U x){U keep=n+x-(n+x)/4,added=std::min(x,keep),op=q[std::min(n,keep)],old=p[std::min(n,keep-added)];return\
    \ old>=op || (max_score && added>(op-old-1)/max_score);};\n    U lo=0,hi=4*n;while(lo<hi){U\
    \ m=lo+(hi-lo)/2;if(reaches(m))hi=m;else lo=m+1;}return lo;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedQuartersPursuit.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RankedQuartersPursuit.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::uint64_t ranked_quarters_pursuit(std::span<const\
    \ std::uint32_t> own,std::span<const std::uint32_t> rival,std::uint32_t max_score=100){\n\
    \    using U=std::uint64_t;U n=own.size();if(own.size()!=rival.size()||n>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::invalid_argument(\"equal bounded score lists\");\n    auto prefix=[&](auto\
    \ a){std::vector<std::uint32_t> s(a.begin(),a.end());std::sort(s.rbegin(),s.rend());std::vector<U>\
    \ p(s.size()+1);for(std::size_t i=0;i<s.size();++i){if(s[i]>max_score)throw std::out_of_range(\"\
    score\");p[i+1]=p[i]+s[i];}return p;};\n    auto p=prefix(own),q=prefix(rival);auto\
    \ reaches=[&](U x){U keep=n+x-(n+x)/4,added=std::min(x,keep),op=q[std::min(n,keep)],old=p[std::min(n,keep-added)];return\
    \ old>=op || (max_score && added>(op-old-1)/max_score);};\n    U lo=0,hi=4*n;while(lo<hi){U\
    \ m=lo+(hi-lo)/2;if(reaches(m))hi=m;else lo=m+1;}return lo;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RankedQuartersPursuit.hpp
  requiredBy:
  - tests/multiset_expansion_10.cpp
  - tests/multiset_expansion_10_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RankedQuartersPursuit.hpp
layout: document
title: "\u4E0B\u4F4D\u56DB\u5206\u306E\u4E00\u3092\u9664\u304F\u63A1\u70B9\u3067\u76F8\
  \u624B\u306B\u8FFD\u3044\u3064\u304F\u8FFD\u52A0\u8A66\u5408\u6570\u3092\u6C42\u3081\
  \u308B"
---

同数の得点を持つ二人について、それぞれ全試合の下位 $\lfloor N/4\rfloor$ 回を捨てて合計点を出す。追加試合では自分が満点 $M$、相手が0点を得る。 自分の合計点が相手以上になる最少の追加試合数を求める。

## API

`ranked_quarters_pursuit(own,rival,max_score=100)`。同長の非負32ビット列で全点が満点以下。試合数は32ビット以内。

~~~cpp
#include "daily/algorithm/RankedQuartersPursuit.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a(4,0),b(4,100); assert(ranked_quarters_pursuit(a,b)==4);
}
~~~

## 正当性と計算量

追加 $x$ 回で採用は $K=N+x-\lfloor(N+x)/4\rfloor$ 回。自分は追加満点を優先し、相手は元の高得点を優先するため降順累積和で比較できる。追加1回で採用数が変わらなければ相手は不変、1増えれば相手の増加は満点以下で自分には満点が加わる。よって差は単調非減少。$4N$ 回で元の点をすべて捨てられるので十分。

時間 $O(N\log N)$、空間 $O(N)$。
