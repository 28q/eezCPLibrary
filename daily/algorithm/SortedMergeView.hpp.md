---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_window_frontiers_and_co_ranks.cpp
    title: tests/daily_window_frontiers_and_co_ranks.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SortedMergeView.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SortedMergeView.hpp
  bundledCode: "#line 2 \"daily/algorithm/SortedMergeView.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SortedMergeView.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\n// Nonowning stable merge of two ranges already sorted by the same order.\n\
    template<class T,class Less=std::less<T>>\nclass SortedMergeView {\n    std::span<const\
    \ T> a_,b_;\n    [[no_unique_address]] Less less_;\n    bool second_first(std::size_t\
    \ i,std::size_t j) const {\n        return j<b_.size() && (i==a_.size() || less_(b_[j],a_[i]));\n\
    \    }\npublic:\n    struct Location {\n        bool second;\n        std::size_t\
    \ index;\n        bool operator==(const Location&) const=default;\n    };\n  \
    \  SortedMergeView(std::span<const T> a,std::span<const T> b,Less less=Less{})\n\
    \        :a_(a),b_(b),less_(std::move(less)) {\n        if (b_.size()>std::numeric_limits<std::size_t>::max()-a_.size())\n\
    \            throw std::length_error(\"merge length\");\n    }\n    std::size_t\
    \ size() const { return a_.size()+b_.size(); }\n    // Numbers of a- and b-elements\
    \ in the first k merged positions.\n    std::pair<std::size_t,std::size_t> split(std::size_t\
    \ k) const {\n        if (k>size()) throw std::out_of_range(\"merge split\");\n\
    \        std::size_t lo=k>b_.size()?k-b_.size():0,hi=std::min(k,a_.size());\n\
    \        while (lo<hi) {\n            const auto i=lo+(hi-lo)/2,j=k-i;\n     \
    \       if (j && i<a_.size() && !less_(b_[j-1],a_[i])) lo=i+1;\n            else\
    \ hi=i;\n        }\n        return {lo,k-lo};\n    }\n    Location location(std::size_t\
    \ k) const {\n        if (k>=size()) throw std::out_of_range(\"merge position\"\
    );\n        const auto [i,j]=split(k);\n        return second_first(i,j)?Location{true,j}:Location{false,i};\n\
    \    }\n    const T& at(std::size_t k) const {\n        const auto z=location(k);\n\
    \        return z.second?b_[z.index]:a_[z.index];\n    }\n    std::size_t count_before(const\
    \ T& value) const {\n        const auto a=std::lower_bound(a_.begin(),a_.end(),value,less_)-a_.begin();\n\
    \        const auto b=std::lower_bound(b_.begin(),b_.end(),value,less_)-b_.begin();\n\
    \        return static_cast<std::size_t>(a)+static_cast<std::size_t>(b);\n   \
    \ }\n    std::size_t count_through(const T& value) const {\n        const auto\
    \ a=std::upper_bound(a_.begin(),a_.end(),value,less_)-a_.begin();\n        const\
    \ auto b=std::upper_bound(b_.begin(),b_.end(),value,less_)-b_.begin();\n     \
    \   return static_cast<std::size_t>(a)+static_cast<std::size_t>(b);\n    }\n \
    \   template<class Emit>\n    void visit(std::size_t l,std::size_t r,Emit emit)\
    \ const {\n        if (l>r || r>size()) throw std::out_of_range(\"merge range\"\
    );\n        auto [i,j]=split(l);\n        for (;l<r;++l) {\n            if (second_first(i,j))\
    \ { emit(Location{true,j},b_[j]); ++j; }\n            else { emit(Location{false,i},a_[i]);\
    \ ++i; }\n        }\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SortedMergeView.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SortedMergeView.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\n// Nonowning stable merge of two ranges already sorted by the same order.\n\
    template<class T,class Less=std::less<T>>\nclass SortedMergeView {\n    std::span<const\
    \ T> a_,b_;\n    [[no_unique_address]] Less less_;\n    bool second_first(std::size_t\
    \ i,std::size_t j) const {\n        return j<b_.size() && (i==a_.size() || less_(b_[j],a_[i]));\n\
    \    }\npublic:\n    struct Location {\n        bool second;\n        std::size_t\
    \ index;\n        bool operator==(const Location&) const=default;\n    };\n  \
    \  SortedMergeView(std::span<const T> a,std::span<const T> b,Less less=Less{})\n\
    \        :a_(a),b_(b),less_(std::move(less)) {\n        if (b_.size()>std::numeric_limits<std::size_t>::max()-a_.size())\n\
    \            throw std::length_error(\"merge length\");\n    }\n    std::size_t\
    \ size() const { return a_.size()+b_.size(); }\n    // Numbers of a- and b-elements\
    \ in the first k merged positions.\n    std::pair<std::size_t,std::size_t> split(std::size_t\
    \ k) const {\n        if (k>size()) throw std::out_of_range(\"merge split\");\n\
    \        std::size_t lo=k>b_.size()?k-b_.size():0,hi=std::min(k,a_.size());\n\
    \        while (lo<hi) {\n            const auto i=lo+(hi-lo)/2,j=k-i;\n     \
    \       if (j && i<a_.size() && !less_(b_[j-1],a_[i])) lo=i+1;\n            else\
    \ hi=i;\n        }\n        return {lo,k-lo};\n    }\n    Location location(std::size_t\
    \ k) const {\n        if (k>=size()) throw std::out_of_range(\"merge position\"\
    );\n        const auto [i,j]=split(k);\n        return second_first(i,j)?Location{true,j}:Location{false,i};\n\
    \    }\n    const T& at(std::size_t k) const {\n        const auto z=location(k);\n\
    \        return z.second?b_[z.index]:a_[z.index];\n    }\n    std::size_t count_before(const\
    \ T& value) const {\n        const auto a=std::lower_bound(a_.begin(),a_.end(),value,less_)-a_.begin();\n\
    \        const auto b=std::lower_bound(b_.begin(),b_.end(),value,less_)-b_.begin();\n\
    \        return static_cast<std::size_t>(a)+static_cast<std::size_t>(b);\n   \
    \ }\n    std::size_t count_through(const T& value) const {\n        const auto\
    \ a=std::upper_bound(a_.begin(),a_.end(),value,less_)-a_.begin();\n        const\
    \ auto b=std::upper_bound(b_.begin(),b_.end(),value,less_)-b_.begin();\n     \
    \   return static_cast<std::size_t>(a)+static_cast<std::size_t>(b);\n    }\n \
    \   template<class Emit>\n    void visit(std::size_t l,std::size_t r,Emit emit)\
    \ const {\n        if (l>r || r>size()) throw std::out_of_range(\"merge range\"\
    );\n        auto [i,j]=split(l);\n        for (;l<r;++l) {\n            if (second_first(i,j))\
    \ { emit(Location{true,j},b_[j]); ++j; }\n            else { emit(Location{false,i},a_[i]);\
    \ ++i; }\n        }\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SortedMergeView.hpp
  requiredBy:
  - tests/daily_window_frontiers_and_co_ranks.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SortedMergeView.hpp
layout: document
title: "\u4E8C\u3064\u306E\u6574\u5217\u5217\u306E\u5B89\u5B9A\u30DE\u30FC\u30B8\u4E0A\
  \u3067\u9806\u4F4D\u7167\u4F1A"
---

同じ比較規則でソートされた二列と、安定マージ後の順位または区間が与えられる。
マージ列全体を作らず、その位置の要素・出所や、区間に含まれる要素を求める。

## API

- `SortedMergeView<T,Less>(a,b,less)`：二つの整列済み範囲を参照する。比較器は const 呼び出し可能な狭義弱順序。比較上等しい値は一列目を先にし、各列内の順は保つ。
- `split(k)`：マージ後の先頭 $k$ 個のうち、一列目・二列目から取られる個数の組。split(size()) は有効で、両入力列の全長を返す。
- `location(k)`、`at(k)`：$0$ 始まりの位置の出所 `{second,index}`、および元の入力要素への const 参照。second=true は二列目、index はその元の列での添字。location(size()) と at(size()) は無効。
- `count_before(x)`、`count_through(x)`：比較順で $x$ 未満、または $x$ 以下の個数。降順比較ならその順序で解釈する。
- `visit(l,r,emit)`：マージ後の半開区間を先頭から `emit(location,value)` に渡す。返り値で列挙を打ち切る規約はない。空区間では呼ばないが、空区間でも分割点を計算する。
- `size()`：合計長。

入力が比較規則に従って整列済みであることは前提で、検査しない。元の範囲はビューと参照を使用し終わるまで有効・整列済みに保つ。元の値はコピーしないため、整列順を保った上書きは後続の照会に反映される。再確保した場合はビューを作り直す。
不正な順位や逆順・範囲外の区間は std::out_of_range。両列空でも split(0) や visit(0,0,...) は有効。
中央値の参照や、二列のマージを複数の出力区間に分割する用途に使える。

## 計算量

長さ $N,M$ に対して構築・追加領域は $O(1)$。
分割点・順位の照会は $O(1+\log(1+\min(N,M)))$、
値による個数の照会は $O(1+\log(N+1)+\log(M+1))$。
区間の列挙は分割点の取得時間に出力件数を加えた時間。比較器と各コールバックの費用は定数時間とする。
