---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_15.cpp
    title: tests/multiset_expansion_15.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_15_samples.cpp
    title: tests/multiset_expansion_15_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NonorthogonalBagSelections.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonorthogonalBagSelections.hpp
  bundledCode: "#line 2 \"daily/algorithm/NonorthogonalBagSelections.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NonorthogonalBagSelections.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <map>\n#include <numeric>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\n\
    inline std::uint32_t nonorthogonal_bag_selections(std::span<const std::pair<std::int64_t,std::int64_t>>\
    \ v){\n    using S=std::int64_t;using P=std::pair<S,S>;constexpr S m=1000000007;auto\
    \ norm=[](S x,S y)->P{auto g=std::gcd(x,y);x/=g;y/=g;if(x<0||(x==0&&y<0)){x=-x;y=-y;}return\
    \ {x,y};};\n    std::map<P,S> powers;S zero=0;for(auto [x,y]:v){if(x==std::numeric_limits<S>::min()||y==std::numeric_limits<S>::min())throw\
    \ std::out_of_range(\"absolute component\");if(x==0&&y==0){zero=(zero+1)%m;continue;}auto\
    \ [it,newly]=powers.emplace(norm(x,y),1);it->second=it->second*2%m;}\n    S ways=1;while(!powers.empty()){auto\
    \ [p,a]=*powers.begin();powers.erase(powers.begin());auto it=powers.find(norm(-p.second,p.first));S\
    \ b=1;if(it!=powers.end()){b=it->second;powers.erase(it);}ways=ways*((a+b-1+m)%m)%m;}\n\
    \    return std::uint32_t((ways+zero+m-1)%m);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonorthogonalBagSelections.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NonorthogonalBagSelections.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <map>\n#include <numeric>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\n\
    inline std::uint32_t nonorthogonal_bag_selections(std::span<const std::pair<std::int64_t,std::int64_t>>\
    \ v){\n    using S=std::int64_t;using P=std::pair<S,S>;constexpr S m=1000000007;auto\
    \ norm=[](S x,S y)->P{auto g=std::gcd(x,y);x/=g;y/=g;if(x<0||(x==0&&y<0)){x=-x;y=-y;}return\
    \ {x,y};};\n    std::map<P,S> powers;S zero=0;for(auto [x,y]:v){if(x==std::numeric_limits<S>::min()||y==std::numeric_limits<S>::min())throw\
    \ std::out_of_range(\"absolute component\");if(x==0&&y==0){zero=(zero+1)%m;continue;}auto\
    \ [it,newly]=powers.emplace(norm(x,y),1);it->second=it->second*2%m;}\n    S ways=1;while(!powers.empty()){auto\
    \ [p,a]=*powers.begin();powers.erase(powers.begin());auto it=powers.find(norm(-p.second,p.first));S\
    \ b=1;if(it!=powers.end()){b=it->second;powers.erase(it);}ways=ways*((a+b-1+m)%m)%m;}\n\
    \    return std::uint32_t((ways+zero+m-1)%m);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NonorthogonalBagSelections.hpp
  requiredBy:
  - tests/multiset_expansion_15.cpp
  - tests/multiset_expansion_15_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NonorthogonalBagSelections.hpp
layout: document
title: "\u9078\u3093\u3060\u4E8C\u672C\u304C\u3069\u308C\u3082\u76F4\u4EA4\u3057\u306A\
  \u3044\u5E73\u9762\u30D9\u30AF\u30C8\u30EB\u306E\u975E\u7A7A\u9078\u629E\u3092\u6570\
  \u3048\u308B"
---

平面上の整数ベクトルが添字付きで与えられる。選んだ異なるどの二本の内積も0であってはならない。 条件を満たす非空の添字集合数を法1,000,000,007で返す。

## API

`nonorthogonal_bag_selections(v)` は絶対値が符号付き64ビットに収まる整数成分の組を受ける。ゼロベクトルを含めてよい。

~~~cpp
#include "daily/algorithm/NonorthogonalBagSelections.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int64_t,std::int64_t>> a{ {1,0},{0,2},{0,0} }; assert(nonorthogonal_bag_selections(a)==3);
}
~~~

## 正当性と計算量

非零ベクトルは同一直線方向にまとめる。各方向クラスに直交する方向はただ一つなので、直交クラス対のサイズが $a,b$ のとき選択は片側だけに限り $2^a+2^b-1$ 通り。互いに独立な対を掛け、空選択を除く。零ベクトルを使うときは一本のみなので零の個数を足す。

時間 $O(N(\log(N+2)+\log(C+2)))$、空間 $O(N)$。$C$ は最大絶対成分。
