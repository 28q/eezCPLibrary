---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_12.cpp
    title: tests/multiset_expansion_12.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_12_samples.cpp
    title: tests/multiset_expansion_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RankedTeamBuildingCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedTeamBuildingCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/RankedTeamBuildingCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RankedTeamBuildingCount.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::uint32_t ranked_team_building_count(std::span<const\
    \ std::int32_t> own,std::span<const std::int32_t> rival,std::size_t k,std::uint32_t\
    \ mod=1000000009){\n    using U=std::uint64_t;if(!mod)throw std::invalid_argument(\"\
    positive modulus\");if(!k)return 1%mod;\n    auto n=own.size(),m=rival.size();if(k>std::min(n,m))return\
    \ 0;if(n==std::numeric_limits<std::size_t>::max()||m==std::numeric_limits<std::size_t>::max()||n+1>std::numeric_limits<std::size_t>::max()/(m+1))throw\
    \ std::length_error(\"selection table\");\n    std::vector<std::int32_t>a(own.begin(),own.end()),b(rival.begin(),rival.end());std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());\n\
    \    auto w=m+1;std::vector<std::uint32_t> previous((n+1)*w,1%mod),next(previous.size());\n\
    \    for(std::size_t t=1;t<=k;++t){std::fill(next.begin(),next.end(),0);for(std::size_t\
    \ i=t;i<=n;++i)for(std::size_t j=t;j<=m;++j){auto id=i*w+j;\n            U v=U(next[id-w])+next[id-1]+mod-next[id-w-1];if(a[i-1]>b[j-1])v+=previous[id-w-1];next[id]=std::uint32_t(v%mod);}\n\
    \        previous.swap(next);}\n    return previous.back();\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedTeamBuildingCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RankedTeamBuildingCount.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::uint32_t ranked_team_building_count(std::span<const\
    \ std::int32_t> own,std::span<const std::int32_t> rival,std::size_t k,std::uint32_t\
    \ mod=1000000009){\n    using U=std::uint64_t;if(!mod)throw std::invalid_argument(\"\
    positive modulus\");if(!k)return 1%mod;\n    auto n=own.size(),m=rival.size();if(k>std::min(n,m))return\
    \ 0;if(n==std::numeric_limits<std::size_t>::max()||m==std::numeric_limits<std::size_t>::max()||n+1>std::numeric_limits<std::size_t>::max()/(m+1))throw\
    \ std::length_error(\"selection table\");\n    std::vector<std::int32_t>a(own.begin(),own.end()),b(rival.begin(),rival.end());std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());\n\
    \    auto w=m+1;std::vector<std::uint32_t> previous((n+1)*w,1%mod),next(previous.size());\n\
    \    for(std::size_t t=1;t<=k;++t){std::fill(next.begin(),next.end(),0);for(std::size_t\
    \ i=t;i<=n;++i)for(std::size_t j=t;j<=m;++j){auto id=i*w+j;\n            U v=U(next[id-w])+next[id-1]+mod-next[id-w-1];if(a[i-1]>b[j-1])v+=previous[id-w-1];next[id]=std::uint32_t(v%mod);}\n\
    \        previous.swap(next);}\n    return previous.back();\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RankedTeamBuildingCount.hpp
  requiredBy:
  - tests/multiset_expansion_12.cpp
  - tests/multiset_expansion_12_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RankedTeamBuildingCount.hpp
layout: document
title: "\u9078\u3093\u3060\u4E8C\u3064\u306E K \u90E8\u5206\u5217\u3092\u30BD\u30FC\
  \u30C8\u3057\u3066\u6210\u5206\u3054\u3068\u306B\u53B3\u5BC6\u6BD4\u8F03\u3059\u308B\
  \u9078\u629E\u6570"
---

二つの名簿からそれぞれ $K$ 人を選び、選ばれた人を強さ順で対応させる。全順位で一つ目の名簿の人が厳密に強くなければならない。 添字部分集合の組として異なる選び方を指定法で数える。

## API

`ranked_team_building_count(a,b,k,mod=1000000009)`。強さは符号付き32ビット、法は正32ビット。同点は元添字で一意に並べる。同じ二組の選抜に異なる全単射を複数数えない。

~~~cpp
#include "daily/algorithm/RankedTeamBuildingCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{2,4,6},b{1,3}; assert(ranked_team_building_count(a,b,2)==3);
}
~~~

## 正当性と計算量

両名簿を昇順にする。長さ $i,j$ の接頭辞から $t$ 人ずつ選ぶとき、末尾の少なくとも片方を使わない解を包除で足す。両末尾を使う場合は二人が共に選抜の最後であり、厳密に勝てるときだけ一つずつ短い接頭辞の $t-1$ 人の解を足す。

時間 $O(N\log(N+2)+M\log(M+2)+KNM)$、空間 $O(NM+N+M)$。
