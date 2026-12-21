---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dynamic_subsequence_count.cpp
    title: tests/daily_dynamic_subsequence_count.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/DynamicSubsequenceCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/DynamicSubsequenceCount.hpp
  bundledCode: "#line 2 \"daily/string/DynamicSubsequenceCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DynamicSubsequenceCount.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass DynamicSubsequenceCount {\n\
    public:\n    static constexpr std::size_t max_pattern_size = 64;\n\n    DynamicSubsequenceCount(std::string_view\
    \ text,std::string_view pattern,std::uint32_t mod)\n        : n_(text.size()),\
    \ mod_(mod) {\n        if (!mod_) throw std::invalid_argument(\"dynamic subsequence\
    \ count modulus is zero\");\n        if (pattern.size()>max_pattern_size) throw\
    \ std::length_error(\"dynamic subsequence pattern too long\");\n        pattern_=pattern;\n\
    \        if (!n_ || pattern_.empty() || mod_==1) return;\n        for (Id i=0;i<pattern_.size();++i)\
    \ {\n            offset_[i]=cells_;\n            cells_+=pattern_.size()-i;\n\
    \        }\n        while (base_<n_) {\n            if (base_>std::numeric_limits<Id>::max()/2)\n\
    \                throw std::length_error(\"dynamic subsequence count text too\
    \ long\");\n            base_*=2;\n        }\n        if (cells_>tree_.max_size()/2/base_)\n\
    \            throw std::length_error(\"dynamic subsequence count matrix storage\
    \ too large\");\n        tree_.resize(2*base_*cells_);\n        for (Id i=0;i<n_;++i)\
    \ set_leaf(i,text[i]);\n        for (Id v=base_; v-- > 1;) rebuild(v);\n    }\n\
    \n    std::size_t size() const { return n_; }\n    std::size_t pattern_size()\
    \ const { return pattern_.size(); }\n\n    void set(std::size_t pos,char symbol)\
    \ {\n        if (pos>=n_) throw std::out_of_range(\"dynamic subsequence text update\"\
    );\n        if (tree_.empty()) return;\n        set_leaf(pos,symbol);\n      \
    \  for (Id v=(base_+pos)/2;v;v/=2) rebuild(v);\n    }\n\n    std::uint32_t count(std::size_t\
    \ l,std::size_t r) const { return count(l,r,0,pattern_size()); }\n    std::uint32_t\
    \ count(std::size_t l,std::size_t r,std::size_t pl,std::size_t pr) const {\n \
    \       if (l>r || r>n_ || pl>pr || pr>pattern_size())\n            throw std::out_of_range(\"\
    dynamic subsequence count range\");\n        if (pl==pr) return 1U%mod_;\n   \
    \     if (l==r || tree_.empty() || r-l<pr-pl) return 0;\n        if (!l && r==n_)\
    \ return value(1,pl,pr);\n        // Apply only one row to each segment, in left-to-right\
    \ order.\n        std::array<V,max_pattern_size+1> dp{};\n        dp[0]=1;\n \
    \       const auto apply=[&](Id v) {\n            for (Id j=pr;j>pl;--j) {\n \
    \               V sum=dp[j-pl];\n                for (Id i=pl;i<j;++i) sum=add_product(sum,dp[i-pl],value(v,i,j));\n\
    \                dp[j-pl]=sum;\n            }\n        };\n        std::array<Id,std::numeric_limits<Id>::digits>\
    \ right;\n        Id used=0;\n        for (l+=base_,r+=base_;l<r;l/=2,r/=2) {\n\
    \            if (l&1) apply(l++);\n            if (r&1) right[used++]=--r;\n \
    \       }\n        while (used) apply(right[--used]);\n        return dp[pr-pl];\n\
    \    }\n\nprivate:\n    using Id=std::size_t;\n    using V=std::uint32_t;\n  \
    \  Id n_,base_=1,cells_=0;\n    V mod_;\n    std::string pattern_;\n    std::array<Id,max_pattern_size>\
    \ offset_{};\n    std::vector<V> tree_;\n\n    Id index(Id v,Id i,Id j) const\
    \ { return v*cells_+offset_[i]+(j-i-1); }\n    V value(Id v,Id i,Id j) const {\
    \ return tree_[index(v,i,j)]; }\n    V add_product(V x,V a,V b) const { return\
    \ (std::uint64_t(a)*b+x)%mod_; }\n\n    void set_leaf(Id pos,char symbol) {\n\
    \        const Id v=base_+pos;\n        std::fill_n(tree_.data()+v*cells_,cells_,V(0));\n\
    \        for (Id i=0;i<pattern_.size();++i)\n            if (pattern_[i]==symbol)\
    \ tree_[index(v,i,i+1)]=1;\n    }\n    void rebuild(Id v) {\n        for (Id i=0;i<pattern_.size();++i)\n\
    \            for (Id j=i+1;j<=pattern_.size();++j) {\n                V sum=(std::uint64_t(value(2*v,i,j))+value(2*v+1,i,j))%mod_;\n\
    \                for (Id k=i+1;k<j;++k) sum=add_product(sum,value(2*v,i,k),value(2*v+1,k,j));\n\
    \                tree_[index(v,i,j)]=sum;\n            }\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DynamicSubsequenceCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/DynamicSubsequenceCount.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass DynamicSubsequenceCount {\n\
    public:\n    static constexpr std::size_t max_pattern_size = 64;\n\n    DynamicSubsequenceCount(std::string_view\
    \ text,std::string_view pattern,std::uint32_t mod)\n        : n_(text.size()),\
    \ mod_(mod) {\n        if (!mod_) throw std::invalid_argument(\"dynamic subsequence\
    \ count modulus is zero\");\n        if (pattern.size()>max_pattern_size) throw\
    \ std::length_error(\"dynamic subsequence pattern too long\");\n        pattern_=pattern;\n\
    \        if (!n_ || pattern_.empty() || mod_==1) return;\n        for (Id i=0;i<pattern_.size();++i)\
    \ {\n            offset_[i]=cells_;\n            cells_+=pattern_.size()-i;\n\
    \        }\n        while (base_<n_) {\n            if (base_>std::numeric_limits<Id>::max()/2)\n\
    \                throw std::length_error(\"dynamic subsequence count text too\
    \ long\");\n            base_*=2;\n        }\n        if (cells_>tree_.max_size()/2/base_)\n\
    \            throw std::length_error(\"dynamic subsequence count matrix storage\
    \ too large\");\n        tree_.resize(2*base_*cells_);\n        for (Id i=0;i<n_;++i)\
    \ set_leaf(i,text[i]);\n        for (Id v=base_; v-- > 1;) rebuild(v);\n    }\n\
    \n    std::size_t size() const { return n_; }\n    std::size_t pattern_size()\
    \ const { return pattern_.size(); }\n\n    void set(std::size_t pos,char symbol)\
    \ {\n        if (pos>=n_) throw std::out_of_range(\"dynamic subsequence text update\"\
    );\n        if (tree_.empty()) return;\n        set_leaf(pos,symbol);\n      \
    \  for (Id v=(base_+pos)/2;v;v/=2) rebuild(v);\n    }\n\n    std::uint32_t count(std::size_t\
    \ l,std::size_t r) const { return count(l,r,0,pattern_size()); }\n    std::uint32_t\
    \ count(std::size_t l,std::size_t r,std::size_t pl,std::size_t pr) const {\n \
    \       if (l>r || r>n_ || pl>pr || pr>pattern_size())\n            throw std::out_of_range(\"\
    dynamic subsequence count range\");\n        if (pl==pr) return 1U%mod_;\n   \
    \     if (l==r || tree_.empty() || r-l<pr-pl) return 0;\n        if (!l && r==n_)\
    \ return value(1,pl,pr);\n        // Apply only one row to each segment, in left-to-right\
    \ order.\n        std::array<V,max_pattern_size+1> dp{};\n        dp[0]=1;\n \
    \       const auto apply=[&](Id v) {\n            for (Id j=pr;j>pl;--j) {\n \
    \               V sum=dp[j-pl];\n                for (Id i=pl;i<j;++i) sum=add_product(sum,dp[i-pl],value(v,i,j));\n\
    \                dp[j-pl]=sum;\n            }\n        };\n        std::array<Id,std::numeric_limits<Id>::digits>\
    \ right;\n        Id used=0;\n        for (l+=base_,r+=base_;l<r;l/=2,r/=2) {\n\
    \            if (l&1) apply(l++);\n            if (r&1) right[used++]=--r;\n \
    \       }\n        while (used) apply(right[--used]);\n        return dp[pr-pl];\n\
    \    }\n\nprivate:\n    using Id=std::size_t;\n    using V=std::uint32_t;\n  \
    \  Id n_,base_=1,cells_=0;\n    V mod_;\n    std::string pattern_;\n    std::array<Id,max_pattern_size>\
    \ offset_{};\n    std::vector<V> tree_;\n\n    Id index(Id v,Id i,Id j) const\
    \ { return v*cells_+offset_[i]+(j-i-1); }\n    V value(Id v,Id i,Id j) const {\
    \ return tree_[index(v,i,j)]; }\n    V add_product(V x,V a,V b) const { return\
    \ (std::uint64_t(a)*b+x)%mod_; }\n\n    void set_leaf(Id pos,char symbol) {\n\
    \        const Id v=base_+pos;\n        std::fill_n(tree_.data()+v*cells_,cells_,V(0));\n\
    \        for (Id i=0;i<pattern_.size();++i)\n            if (pattern_[i]==symbol)\
    \ tree_[index(v,i,i+1)]=1;\n    }\n    void rebuild(Id v) {\n        for (Id i=0;i<pattern_.size();++i)\n\
    \            for (Id j=i+1;j<=pattern_.size();++j) {\n                V sum=(std::uint64_t(value(2*v,i,j))+value(2*v+1,i,j))%mod_;\n\
    \                for (Id k=i+1;k<j;++k) sum=add_product(sum,value(2*v,i,k),value(2*v+1,k,j));\n\
    \                tree_[index(v,i,j)]=sum;\n            }\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/DynamicSubsequenceCount.hpp
  requiredBy:
  - tests/daily_dynamic_subsequence_count.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/DynamicSubsequenceCount.hpp
layout: document
title: "\u6587\u5B57\u7F6E\u63DB\u3092\u4F34\u3046\u90E8\u5206\u5217\u57CB\u3081\u8FBC\
  \u307F\u306E\u533A\u9593\u500B\u6570"
---

## 問題

本文 $T$ と固定パターン $P$ に対して、$T$ の指定位置の文字を置換する。
また、$T$ の指定区間から増加する添字を選び、$P$ またはその指定区間の文字列を作る個数を求める。

## API

- `eez::daily::DynamicSubsequenceCount(text,pattern,mod)`：本文とパターンはバイト列。パターンは高々64バイトで、短いパターン向け。法は非零の `uint32_t`。
  `size()` と `pattern_size()` は本文とパターンのバイト数。元の文字列の参照は保持しない。
- `set(i,c)`：本文の位置 $i$ を文字 $c$ に置換する。
- `count(l,r)`：本文 $T[l:r]$ に $P$ が部分列として現れる添字の選び方の個数。`count(l,r,pl,pr)` は対象を $P[pl:pr]$ に限定する。すべて0始まり半開区間。空の対象は1通りとして `1 % mod`。法1では空の対象も含めた全照会が0になる。
- 法が0なら `invalid_argument`。パターン長や領域上限を超えると `length_error`。位置・区間が不正なら `out_of_range`。

~~~cpp
#include "daily/string/DynamicSubsequenceCount.hpp"
#include <cassert>
int main() {
    eez::daily::DynamicSubsequenceCount count("ababa","aba",1000000007);
    assert(count.count(0,5) == 4);
    count.set(2,'b');
    assert(count.count(0,5) == 3 && count.count(1,4,1,2) == 3);
}
~~~

## 計算量

パターン中の位置を状態として、本文の区間ごとの上三角な遷移行列をセグメント木に保存する。
照会では左から順に、必要な区間の行列だけを初期ベクトルへ掛ける。

本文長 $N$、パターン長 $M$ がともに正で法が 1 より大きいとき、構築時間 $O(NM^3)$、保存領域 $O(NM^2)$。
$N\ge2$ なら、1点更新は $O(M^3\log N)$、長さ $K>0$ の対象パターン部分の照会は $O(K^2\log N)$。$K=0$ の照会は定数時間。$N=1$ では更新 $O(M^3)$、照会は高々 $O(K^2)$。
本文全域の照会は根を参照するので $O(1)$。空本文・空パターン・法1では、構築時にパターンをコピーするだけで木は確保しない。更新・照会は範囲の検査を含めて定数時間。

## 検証問題

- [AtCoder ABC211 C: chokudai](https://atcoder.jp/contests/abc211/tasks/abc211_c)（置換なし・本文全域の照会）
