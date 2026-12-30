---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_02.cpp
    title: tests/multiset_expansion_02.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_02_samples.cpp
    title: tests/multiset_expansion_02_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GuaranteedTopElection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuaranteedTopElection.hpp
  bundledCode: "#line 2 \"daily/algorithm/GuaranteedTopElection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GuaranteedTopElection.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::optional<std::uint64_t>> guaranteed_election_votes(std::span<const\
    \ std::uint64_t> votes,std::size_t seats,std::uint64_t remaining){\n    using\
    \ U=std::uint64_t;const auto n=votes.size();\n    if(!seats||seats>n) throw std::invalid_argument(\"\
    seat count\");\n    U total=remaining;for(auto v:votes){if(v>std::numeric_limits<U>::max()-total)throw\
    \ std::overflow_error(\"vote total\");total+=v;}\n    std::vector<std::optional<U>>\
    \ ans(n);\n    if(seats==n){std::fill(ans.begin(),ans.end(),0);return ans;}\n\
    \    std::vector<std::size_t> ord(n);std::iota(ord.begin(),ord.end(),std::size_t{0});\n\
    \    std::sort(ord.begin(),ord.end(),[&](auto i,auto j){return votes[i]<votes[j];});\n\
    \    std::vector<U> a(n),sum(n+1);\n    for(std::size_t i=0;i<n;++i){a[i]=votes[ord[i]];sum[i+1]=sum[i]+a[i];}\n\
    \    for(std::size_t i=0;i<n;++i){\n        const std::size_t start=n-seats-(i>=n-seats);\n\
    \        auto safe=[&](U x){\n            if(a[i]+x==std::numeric_limits<U>::max())return\
    \ true;\n            const U target=a[i]+x+1;\n            const auto end=std::size_t(std::lower_bound(a.begin()+start,a.end(),target)-a.begin());\n\
    \            U count=end-start,already=sum[end]-sum[start];\n            if(start<=i\
    \ && i<end){--count;already-=a[i];}\n            // Compare count*target > already\
    \ + (remaining-x) without multiplying.\n            return count && target>(already+remaining-x)/count;\n\
    \        };\n        if(!safe(remaining))continue;\n        U lo=0,hi=remaining;\n\
    \        while(lo<hi){const U m=lo+(hi-lo)/2;if(safe(m))hi=m;else lo=m+1;}\n \
    \       ans[ord[i]]=lo;\n    }\n    return ans;\n}\ninline std::vector<std::optional<std::uint64_t>>\
    \ guaranteed_election_votes(std::span<const std::uint32_t> votes,std::size_t seats,std::uint64_t\
    \ remaining){\n    std::vector<std::uint64_t> wide(votes.begin(),votes.end());return\
    \ guaranteed_election_votes(wide,seats,remaining);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuaranteedTopElection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GuaranteedTopElection.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::optional<std::uint64_t>> guaranteed_election_votes(std::span<const\
    \ std::uint64_t> votes,std::size_t seats,std::uint64_t remaining){\n    using\
    \ U=std::uint64_t;const auto n=votes.size();\n    if(!seats||seats>n) throw std::invalid_argument(\"\
    seat count\");\n    U total=remaining;for(auto v:votes){if(v>std::numeric_limits<U>::max()-total)throw\
    \ std::overflow_error(\"vote total\");total+=v;}\n    std::vector<std::optional<U>>\
    \ ans(n);\n    if(seats==n){std::fill(ans.begin(),ans.end(),0);return ans;}\n\
    \    std::vector<std::size_t> ord(n);std::iota(ord.begin(),ord.end(),std::size_t{0});\n\
    \    std::sort(ord.begin(),ord.end(),[&](auto i,auto j){return votes[i]<votes[j];});\n\
    \    std::vector<U> a(n),sum(n+1);\n    for(std::size_t i=0;i<n;++i){a[i]=votes[ord[i]];sum[i+1]=sum[i]+a[i];}\n\
    \    for(std::size_t i=0;i<n;++i){\n        const std::size_t start=n-seats-(i>=n-seats);\n\
    \        auto safe=[&](U x){\n            if(a[i]+x==std::numeric_limits<U>::max())return\
    \ true;\n            const U target=a[i]+x+1;\n            const auto end=std::size_t(std::lower_bound(a.begin()+start,a.end(),target)-a.begin());\n\
    \            U count=end-start,already=sum[end]-sum[start];\n            if(start<=i\
    \ && i<end){--count;already-=a[i];}\n            // Compare count*target > already\
    \ + (remaining-x) without multiplying.\n            return count && target>(already+remaining-x)/count;\n\
    \        };\n        if(!safe(remaining))continue;\n        U lo=0,hi=remaining;\n\
    \        while(lo<hi){const U m=lo+(hi-lo)/2;if(safe(m))hi=m;else lo=m+1;}\n \
    \       ans[ord[i]]=lo;\n    }\n    return ans;\n}\ninline std::vector<std::optional<std::uint64_t>>\
    \ guaranteed_election_votes(std::span<const std::uint32_t> votes,std::size_t seats,std::uint64_t\
    \ remaining){\n    std::vector<std::uint64_t> wide(votes.begin(),votes.end());return\
    \ guaranteed_election_votes(wide,seats,remaining);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GuaranteedTopElection.hpp
  requiredBy:
  - tests/multiset_expansion_02_samples.cpp
  - tests/multiset_expansion_02.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GuaranteedTopElection.hpp
layout: document
title: "\u6B8B\u4F59\u52A0\u7B97\u306E\u4EFB\u610F\u914D\u5206\u306B\u5BFE\u3059\u308B\
  \u4E0A\u4F4D M \u4F4D\u306E\u4FDD\u8A3C\u306B\u5FC5\u8981\u306A\u52A0\u7B97\u91CF"
---

現在値の列と未配分の非負整数 $R$ が与えられる。要素 $i$ に $x$ を加えた後、残り $R-x$ を他要素へ任意に配分する。 自分より大きい要素が常に $M$ 個未満となる最小の $x$ を各要素について求める。

## API

`guaranteed_election_votes(votes,seats,remaining)` は元順の `vector<optional<uint64_t>>`。全残票を与えても保証不可なら `nullopt`。現在票は32/64ビット、残余票は64ビットの非負整数。全票数が64ビットを超えたら `overflow_error`。$1\le M\le N$。

~~~cpp
#include "daily/algorithm/GuaranteedTopElection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> v{10,9,1};
    auto a=guaranteed_election_votes(v,1,2);
    assert(a[0]==1 && a[1]==2 && !a[2]);
}
~~~

## 正当性と計算量

相手が負かすには、自分を除く現在上位 $M$ 人を自分の得票より 1 票高くするのが最安。現在点の高い人ほどこの費用は小さい。整列して実質上位の区間を取り、しきい値未満の部分の不足票を累積和で求める。本人が区間内なら本人を抜く。必要票が残余より **大きい** 場合のみ保証が成立し、これは $x$ について単調。

時間 $O(N\log N\log(R+2))$、追加空間 $O(N)$。
