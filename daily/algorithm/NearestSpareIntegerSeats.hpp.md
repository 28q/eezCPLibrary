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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NearestSpareIntegerSeats.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearestSpareIntegerSeats.hpp
  bundledCode: "#line 2 \"daily/algorithm/NearestSpareIntegerSeats.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NearestSpareIntegerSeats.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <iterator>\n#include <limits>\n#include <map>\n#include <numeric>\n#include\
    \ <optional>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nclass NearestSpareIntegerSeats{\n\
    \    using W=std::int64_t;using U=std::uint64_t;std::map<W,W> free_;\npublic:\n\
    \    explicit NearestSpareIntegerSeats(std::span<const std::pair<W,W>> intervals){std::vector<std::pair<W,W>>\
    \ v(intervals.begin(),intervals.end());std::sort(v.begin(),v.end());\n       \
    \ for(auto [l,r]:v){if(l>r)throw std::invalid_argument(\"invalid closed interval\"\
    );if(!free_.empty()){auto& last=free_.rbegin()->second;if(l<=last||(last!=std::numeric_limits<W>::max()&&l==last+1)){last=std::max(last,r);continue;}}free_.emplace(l,r);}}\n\
    \    std::optional<W> take(W x){if(free_.empty())return std::nullopt;auto after=free_.upper_bound(x),it=after;W\
    \ chosen;\n        if(after==free_.begin())chosen=after->first;else{auto before=std::prev(after);if(x<=before->second){it=before;chosen=x;}\n\
    \            else if(after==free_.end()||U(x)-U(before->second)<=U(after->first)-U(x)){it=before;chosen=before->second;}else\
    \ chosen=after->first;}\n        auto [l,r]=*it;free_.erase(it);if(l<chosen)free_.emplace(l,chosen-1);if(chosen<r)free_.emplace(chosen+1,r);return\
    \ chosen;}\n};\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearestSpareIntegerSeats.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NearestSpareIntegerSeats.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <iterator>\n#include <limits>\n#include <map>\n#include <numeric>\n#include\
    \ <optional>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nclass NearestSpareIntegerSeats{\n\
    \    using W=std::int64_t;using U=std::uint64_t;std::map<W,W> free_;\npublic:\n\
    \    explicit NearestSpareIntegerSeats(std::span<const std::pair<W,W>> intervals){std::vector<std::pair<W,W>>\
    \ v(intervals.begin(),intervals.end());std::sort(v.begin(),v.end());\n       \
    \ for(auto [l,r]:v){if(l>r)throw std::invalid_argument(\"invalid closed interval\"\
    );if(!free_.empty()){auto& last=free_.rbegin()->second;if(l<=last||(last!=std::numeric_limits<W>::max()&&l==last+1)){last=std::max(last,r);continue;}}free_.emplace(l,r);}}\n\
    \    std::optional<W> take(W x){if(free_.empty())return std::nullopt;auto after=free_.upper_bound(x),it=after;W\
    \ chosen;\n        if(after==free_.begin())chosen=after->first;else{auto before=std::prev(after);if(x<=before->second){it=before;chosen=x;}\n\
    \            else if(after==free_.end()||U(x)-U(before->second)<=U(after->first)-U(x)){it=before;chosen=before->second;}else\
    \ chosen=after->first;}\n        auto [l,r]=*it;free_.erase(it);if(l<chosen)free_.emplace(l,chosen-1);if(chosen<r)free_.emplace(chosen+1,r);return\
    \ chosen;}\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NearestSpareIntegerSeats.hpp
  requiredBy:
  - tests/multiset_expansion_12.cpp
  - tests/multiset_expansion_12_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NearestSpareIntegerSeats.hpp
layout: document
title: "\u5404\u5E0C\u671B\u756A\u53F7\u306B\u6700\u3082\u8FD1\u3044\u672A\u5272\u5F53\
  \u306E\u6574\u6570\u67A0\u3092\u53D6\u308A\u51FA\u3059"
---

初期の利用可能な番号が整数閉区間の列で与えられる。希望番号ごとに最も距離が小さい未使用番号を割り当て、同距離なら小さい方を選ぶ。 各希望への実割当または在庫切れを逐次返す。

## API

`NearestSpareIntegerSeats(intervals)` と `take(preferred)`。符号付き64ビット全域に対応し、重複・隣接区間はまとめる。初期から空でもよい。

~~~cpp
#include "daily/algorithm/NearestSpareIntegerSeats.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int64_t,std::int64_t>> a{ {1,2},{6,7} }; NearestSpareIntegerSeats seats(a); assert(seats.take(4)==2 && seats.take(4)==6);
}
~~~

## 正当性と計算量

未割当の整数を互いに離れた極大区間で管理する。希望値が区間内ならその値を取れる。含まれないときは直前の区間の右端と直後の区間の左端だけが最近傍候補。選んだ番号を含む区間を消して左右の残りを戻す。整数端でも左右が空のときに加減算しない。

初期区間数 $N$ に対し構築 $O(N\log N)$、現存区間数 $D$ で一回の割当 $O(\log(D+2))$、空間 $O(D)$。
