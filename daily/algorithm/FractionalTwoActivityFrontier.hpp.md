---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_17.cpp
    title: tests/multiset_expansion_17.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_17_samples.cpp
    title: tests/multiset_expansion_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FractionalTwoActivityFrontier.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FractionalTwoActivityFrontier.hpp
  bundledCode: "#line 2 \"daily/algorithm/FractionalTwoActivityFrontier.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/FractionalTwoActivityFrontier.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass FractionalTwoActivityFrontier{\n    using U=std::uint64_t;using P=std::pair<std::uint32_t,std::uint32_t>;std::vector<P>\
    \ slots_;std::vector<U> cap_{0},lost_{0};U total_=0;\npublic:\n    explicit FractionalTwoActivityFrontier(std::span<const\
    \ P> slots){if(slots.size()>1000000)throw std::length_error(\"slot count\");for(auto\
    \ [c,e]:slots){if(c>1000000||e>1000000)throw std::out_of_range(\"slot output\"\
    );total_+=e;if(c)slots_.emplace_back(c,e);}\n        std::sort(slots_.begin(),slots_.end(),[](P\
    \ a,P b){return U(a.second)*b.first<U(b.second)*a.first;});for(auto [c,e]:slots_){cap_.push_back(cap_.back()+c);lost_.push_back(lost_.back()+e);}}\n\
    \    bool feasible(U c,U e)const{if(e>total_||c>cap_.back())return false;if(!c)return\
    \ true;\n        auto j=std::size_t(std::lower_bound(cap_.begin(),cap_.end(),c)-cap_.begin())-1;auto\
    \ left=total_-lost_[j];if(left<e)return false;return (c-cap_[j])*slots_[j].second<=(left-e)*slots_[j].first;}\n\
    };\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FractionalTwoActivityFrontier.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FractionalTwoActivityFrontier.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass FractionalTwoActivityFrontier{\n    using U=std::uint64_t;using P=std::pair<std::uint32_t,std::uint32_t>;std::vector<P>\
    \ slots_;std::vector<U> cap_{0},lost_{0};U total_=0;\npublic:\n    explicit FractionalTwoActivityFrontier(std::span<const\
    \ P> slots){if(slots.size()>1000000)throw std::length_error(\"slot count\");for(auto\
    \ [c,e]:slots){if(c>1000000||e>1000000)throw std::out_of_range(\"slot output\"\
    );total_+=e;if(c)slots_.emplace_back(c,e);}\n        std::sort(slots_.begin(),slots_.end(),[](P\
    \ a,P b){return U(a.second)*b.first<U(b.second)*a.first;});for(auto [c,e]:slots_){cap_.push_back(cap_.back()+c);lost_.push_back(lost_.back()+e);}}\n\
    \    bool feasible(U c,U e)const{if(e>total_||c>cap_.back())return false;if(!c)return\
    \ true;\n        auto j=std::size_t(std::lower_bound(cap_.begin(),cap_.end(),c)-cap_.begin())-1;auto\
    \ left=total_-lost_[j];if(left<e)return false;return (c-cap_[j])*slots_[j].second<=(left-e)*slots_[j].first;}\n\
    };\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FractionalTwoActivityFrontier.hpp
  requiredBy:
  - tests/multiset_expansion_17_samples.cpp
  - tests/multiset_expansion_17.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FractionalTwoActivityFrontier.hpp
layout: document
title: "\u6642\u9593\u67A0\u3092\u4E8C\u6D3B\u52D5\u306B\u9023\u7D9A\u7684\u306B\u5206\
  \u3051\u3001\u76EE\u6A19\u6210\u679C\u306E\u7D44\u304C\u540C\u6642\u306B\u5B9F\u73FE\
  \u3067\u304D\u308B\u304B\u5224\u5B9A\u3059\u308B"
---

各枠を100%一方に使うとそれぞれ $C_i,E_i$ の成果があり、実数割合でどちらへも分割できる。複数の目標 $(C,E)$ を照会する。 全枠で両方の成果を指定以上にできるか、浮動小数の丸めなしで答える。

## API

`FractionalTwoActivityFrontier(slots)`、`feasible(c,e)`。枠の成果各100万以下、枠数100万以下。目標は非負64ビット。

~~~cpp
#include "daily/algorithm/FractionalTwoActivityFrontier.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> s{ {3,8},{6,10} }; FractionalTwoActivityFrontier f(s); assert(f.feasible(3,13) && !f.feasible(10,0));
}
~~~

## 正当性と計算量

まず全てを第2活動へ使う。第1活動の単位当たり第2活動の損失 $E_i/C_i$ が小さい枠から振り替えれば、所要の第1成果に対して残る第2成果が最大。整列済みの累積から最後に一部使う枠を二分探索し、ここだけ交差積で比較する。

構築時間 $O(N\log N)$・空間 $O(N)$、照会時間 $O(\log(N+2))$。
