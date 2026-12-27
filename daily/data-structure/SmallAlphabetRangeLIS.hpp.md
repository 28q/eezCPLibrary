---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/LongestIncreasingSubsequence.hpp
    title: "\u6700\u9577\u5897\u52A0\u90E8\u5206\u5217\uFF08LIS\uFF09\u306E\u9577\u3055\
      \u3068\u5FA9\u5143"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/small_alphabet_range_lis.cpp
    title: benchmarks/small_alphabet_range_lis.cpp
  - icon: ':warning:'
    path: tests/daily_small_alphabet_range_lis.cpp
    title: tests/daily_small_alphabet_range_lis.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/SmallAlphabetRangeLIS.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SmallAlphabetRangeLIS.hpp
  bundledCode: "#line 2 \"daily/data-structure/SmallAlphabetRangeLIS.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SmallAlphabetRangeLIS.hpp.html\n\
    #line 2 \"daily/algorithm/LongestIncreasingSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestIncreasingSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class LisOrder { strict, nondecreasing };\nstruct\
    \ LisResult {\n    std::vector<std::size_t> indices, ending_length;\n};\nnamespace\
    \ lis_detail {\ntemplate<class Seq, class Less, class Visit>\nstd::vector<std::size_t>\
    \ tails(const Seq& a, LisOrder order, Less less, Visit visit) {\n    std::vector<std::size_t>\
    \ t;\n    for (std::size_t i=0; i<a.size(); ++i) {\n        auto before = [&](auto\
    \ x, auto y) { return less(a[x],a[y]); };\n        auto it = order == LisOrder::strict\
    \ ? std::lower_bound(t.begin(),t.end(),i,before)\n                           \
    \                 : std::upper_bound(t.begin(),t.end(),i,before);\n        auto\
    \ k = static_cast<std::size_t>(it-t.begin());\n        visit(i,k,k ? t[k-1] :\
    \ a.size());\n        if (it == t.end()) t.push_back(i); else *it = i;\n    }\n\
    \    return t;\n}\n} // namespace lis_detail\n\ntemplate<class Seq, class Less\
    \ = std::less<>>\nstd::size_t lis_length(const Seq& a, LisOrder order = LisOrder::strict,\
    \ Less less = {}) {\n    return lis_detail::tails(a,order,less,[](auto,auto,auto){}).size();\n\
    }\ntemplate<class Seq, class Less = std::less<>>\nLisResult longest_increasing_subsequence(const\
    \ Seq& a, LisOrder order = LisOrder::strict, Less less = {}) {\n    LisResult\
    \ out;\n    out.ending_length.resize(a.size());\n    std::vector<std::size_t>\
    \ prev(a.size());\n    auto t = lis_detail::tails(a,order,less,[&](auto i, auto\
    \ k, auto p){\n        out.ending_length[i] = k+1;\n        prev[i] = p;\n   \
    \ });\n    if (!t.empty()) {\n        for (auto i=t.back(); i!=a.size(); i=prev[i])\
    \ out.indices.push_back(i);\n        std::reverse(out.indices.begin(),out.indices.end());\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 5 \"daily/data-structure/SmallAlphabetRangeLIS.hpp\"\
    \n#include <array>\n#include <bit>\n#line 8 \"daily/data-structure/SmallAlphabetRangeLIS.hpp\"\
    \n#include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #line 13 \"daily/data-structure/SmallAlphabetRangeLIS.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Fixed sequence of ranks, point replacements, range LIS length.\n// Each\
    \ block stores an upper-triangular max-plus transition matrix.\nclass SmallAlphabetRangeLIS\
    \ {\n    static constexpr int max_symbols=32;\n    using State=std::array<int,max_symbols+1>;\n\
    \    int sigma_;\n    LisOrder order_;\n    std::size_t block_,base_,cells_;\n\
    \    std::vector<int> values_,matrix_;\n    std::array<std::size_t,max_symbols+1>\
    \ row_{};\n\n    static int alphabet_size(int sigma) {\n        if (sigma<0 ||\
    \ sigma>max_symbols) throw std::invalid_argument(\"range LIS alphabet limit\"\
    );\n        return sigma;\n    }\n    static std::size_t block_size(std::size_t\
    \ block) {\n        if (!block) throw std::invalid_argument(\"range LIS block\
    \ length\");\n        return block;\n    }\n    static std::size_t number_of_blocks(std::size_t\
    \ n,std::size_t block) {\n        if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"range LIS length\");\n        return n/block+(n%block!=0);\n\
    \    }\n    int rank(int x) const {\n        if (x<0 || x>=sigma_) throw std::out_of_range(\"\
    range LIS symbol\");\n        return x+1; // state 0 means no preceding element\n\
    \    }\n    int preceding(std::optional<int> x) const { return x?rank(*x):0; }\n\
    \    int allowed(int x) const { return order_==LisOrder::strict?x-1:x; }\n   \
    \ int* matrix(std::size_t p) { return matrix_.data()+p*cells_; }\n    const int*\
    \ matrix(std::size_t p) const { return matrix_.data()+p*cells_; }\n    void unit(int*\
    \ m) const {\n        std::fill(m,m+cells_,-1);\n        for (int i=0;i<=sigma_;++i)\
    \ m[row_[i]]=0;\n    }\n    void leaf(std::size_t b) {\n        auto* m=matrix(base_+b);\n\
    \        unit(m);\n        const auto l=b*block_,r=l+std::min(block_,size()-l);\n\
    \        for (auto k=l;k<r;++k) {\n            const int x=values_[k],hi=allowed(x);\n\
    \            for (int i=0;i<=hi;++i) {\n                auto* row=m+row_[i];\n\
    \                const int best=*std::max_element(row,row+(hi-i+1));\n       \
    \         if (best>=0) row[x-i]=std::max(row[x-i],best+1);\n            }\n  \
    \      }\n    }\n    void pull(std::size_t p) {\n        auto* out=matrix(p);\n\
    \        const auto* a=matrix(2*p);\n        const auto* b=matrix(2*p+1);\n  \
    \      std::fill(out,out+cells_,-1);\n        for (int i=0;i<=sigma_;++i) {\n\
    \            auto* dst=out+row_[i];\n            for (int j=i;j<=sigma_;++j) {\n\
    \                const int x=a[row_[i]+j-i];\n                if (x<0) continue;\n\
    \                const auto* src=b+row_[j];\n                for (int k=j;k<=sigma_;++k)\
    \ {\n                    const int y=src[k-j];\n                    if (y>=0)\
    \ dst[k-i]=std::max(dst[k-i],x+y);\n                }\n            }\n       \
    \ }\n    }\n    void one(State& dp,int x) const {\n        const int best=*std::max_element(dp.begin(),dp.begin()+allowed(x)+1);\n\
    \        if (best>=0) dp[x]=std::max(dp[x],best+1);\n    }\n    void apply(State&\
    \ dp,std::size_t p) const {\n        State next;\n        next.fill(-1);\n   \
    \     const auto* m=matrix(p);\n        for (int i=0;i<=sigma_;++i) {\n      \
    \      if (dp[i]<0) continue;\n            const auto* row=m+row_[i];\n      \
    \      for (int j=i;j<=sigma_;++j)\n                if (row[j-i]>=0) next[j]=std::max(next[j],dp[i]+row[j-i]);\n\
    \        }\n        dp=next;\n    }\npublic:\n    SmallAlphabetRangeLIS(std::span<const\
    \ int> values,int alphabet,\n                          LisOrder order=LisOrder::strict,std::size_t\
    \ block=32)\n        :sigma_(alphabet_size(alphabet)),order_(order),block_(block_size(block)),\n\
    \         base_(std::bit_ceil(std::max<std::size_t>(1,number_of_blocks(values.size(),block_)))),\n\
    \         cells_(static_cast<std::size_t>((sigma_+1)*(sigma_+2)/2)),\n       \
    \  values_(values.begin(),values.end()) {\n        if (base_>matrix_.max_size()/cells_/2)\
    \ throw std::length_error(\"range LIS matrix storage\");\n        matrix_.resize(2*base_*cells_);\n\
    \        for (int i=1;i<=sigma_;++i) row_[i]=row_[i-1]+sigma_-i+2;\n        for\
    \ (auto& v:values_) v=rank(v);\n        const auto n=number_of_blocks(size(),block_);\n\
    \        for (std::size_t b=0;b<n;++b) leaf(b);\n        for (auto p=base_+n;p<2*base_;++p)\
    \ unit(matrix(p));\n        for (auto p=base_;--p;) pull(p);\n    }\n    std::size_t\
    \ size() const { return values_.size(); }\n    std::size_t matrix_entries() const\
    \ { return matrix_.size(); }\n    int get(std::size_t i) const { return values_.at(i)-1;\
    \ }\n    void set(std::size_t i,int x) {\n        auto& v=values_.at(i);\n   \
    \     const int y=rank(x);\n        if (v==y) return;\n        v=y;\n        const\
    \ auto b=i/block_;\n        leaf(b);\n        for (auto p=(base_+b)/2;p;p/=2)\
    \ pull(p);\n    }\n    int all(std::optional<int> previous=std::nullopt) const\
    \ {\n        const int i=preceding(previous);\n        const auto* begin=matrix(1)+row_[i];\n\
    \        return *std::max_element(begin,begin+(sigma_-i+1));\n    }\n    int query(std::size_t\
    \ l,std::size_t r,std::optional<int> previous=std::nullopt) const {\n        if\
    \ (l>r || r>size()) throw std::out_of_range(\"range LIS interval\");\n       \
    \ const int i=preceding(previous);\n        State dp;\n        dp.fill(-1);\n\
    \        dp[i]=0;\n        for (;l<r && l%block_;++l) one(dp,values_[l]);\n  \
    \      if (l==r) return *std::max_element(dp.begin(),dp.begin()+sigma_+1);\n \
    \       auto a=base_+l/block_,b=base_+r/block_;\n        std::array<std::size_t,std::numeric_limits<std::size_t>::digits>\
    \ right;\n        std::size_t n=0;\n        for (;a<b;a/=2,b/=2) {\n         \
    \   if (a%2) apply(dp,a++);\n            if (b%2) right[n++]=--b;\n        }\n\
    \        while (n) apply(dp,right[--n]);\n        for (auto p=(r/block_)*block_;p<r;++p)\
    \ one(dp,values_[p]);\n        return *std::max_element(dp.begin(),dp.begin()+sigma_+1);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SmallAlphabetRangeLIS.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/SmallAlphabetRangeLIS.hpp.html\n\
    #include \"../algorithm/LongestIncreasingSubsequence.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cstddef>\n#include <limits>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// Fixed sequence of ranks, point replacements, range LIS length.\n\
    // Each block stores an upper-triangular max-plus transition matrix.\nclass SmallAlphabetRangeLIS\
    \ {\n    static constexpr int max_symbols=32;\n    using State=std::array<int,max_symbols+1>;\n\
    \    int sigma_;\n    LisOrder order_;\n    std::size_t block_,base_,cells_;\n\
    \    std::vector<int> values_,matrix_;\n    std::array<std::size_t,max_symbols+1>\
    \ row_{};\n\n    static int alphabet_size(int sigma) {\n        if (sigma<0 ||\
    \ sigma>max_symbols) throw std::invalid_argument(\"range LIS alphabet limit\"\
    );\n        return sigma;\n    }\n    static std::size_t block_size(std::size_t\
    \ block) {\n        if (!block) throw std::invalid_argument(\"range LIS block\
    \ length\");\n        return block;\n    }\n    static std::size_t number_of_blocks(std::size_t\
    \ n,std::size_t block) {\n        if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"range LIS length\");\n        return n/block+(n%block!=0);\n\
    \    }\n    int rank(int x) const {\n        if (x<0 || x>=sigma_) throw std::out_of_range(\"\
    range LIS symbol\");\n        return x+1; // state 0 means no preceding element\n\
    \    }\n    int preceding(std::optional<int> x) const { return x?rank(*x):0; }\n\
    \    int allowed(int x) const { return order_==LisOrder::strict?x-1:x; }\n   \
    \ int* matrix(std::size_t p) { return matrix_.data()+p*cells_; }\n    const int*\
    \ matrix(std::size_t p) const { return matrix_.data()+p*cells_; }\n    void unit(int*\
    \ m) const {\n        std::fill(m,m+cells_,-1);\n        for (int i=0;i<=sigma_;++i)\
    \ m[row_[i]]=0;\n    }\n    void leaf(std::size_t b) {\n        auto* m=matrix(base_+b);\n\
    \        unit(m);\n        const auto l=b*block_,r=l+std::min(block_,size()-l);\n\
    \        for (auto k=l;k<r;++k) {\n            const int x=values_[k],hi=allowed(x);\n\
    \            for (int i=0;i<=hi;++i) {\n                auto* row=m+row_[i];\n\
    \                const int best=*std::max_element(row,row+(hi-i+1));\n       \
    \         if (best>=0) row[x-i]=std::max(row[x-i],best+1);\n            }\n  \
    \      }\n    }\n    void pull(std::size_t p) {\n        auto* out=matrix(p);\n\
    \        const auto* a=matrix(2*p);\n        const auto* b=matrix(2*p+1);\n  \
    \      std::fill(out,out+cells_,-1);\n        for (int i=0;i<=sigma_;++i) {\n\
    \            auto* dst=out+row_[i];\n            for (int j=i;j<=sigma_;++j) {\n\
    \                const int x=a[row_[i]+j-i];\n                if (x<0) continue;\n\
    \                const auto* src=b+row_[j];\n                for (int k=j;k<=sigma_;++k)\
    \ {\n                    const int y=src[k-j];\n                    if (y>=0)\
    \ dst[k-i]=std::max(dst[k-i],x+y);\n                }\n            }\n       \
    \ }\n    }\n    void one(State& dp,int x) const {\n        const int best=*std::max_element(dp.begin(),dp.begin()+allowed(x)+1);\n\
    \        if (best>=0) dp[x]=std::max(dp[x],best+1);\n    }\n    void apply(State&\
    \ dp,std::size_t p) const {\n        State next;\n        next.fill(-1);\n   \
    \     const auto* m=matrix(p);\n        for (int i=0;i<=sigma_;++i) {\n      \
    \      if (dp[i]<0) continue;\n            const auto* row=m+row_[i];\n      \
    \      for (int j=i;j<=sigma_;++j)\n                if (row[j-i]>=0) next[j]=std::max(next[j],dp[i]+row[j-i]);\n\
    \        }\n        dp=next;\n    }\npublic:\n    SmallAlphabetRangeLIS(std::span<const\
    \ int> values,int alphabet,\n                          LisOrder order=LisOrder::strict,std::size_t\
    \ block=32)\n        :sigma_(alphabet_size(alphabet)),order_(order),block_(block_size(block)),\n\
    \         base_(std::bit_ceil(std::max<std::size_t>(1,number_of_blocks(values.size(),block_)))),\n\
    \         cells_(static_cast<std::size_t>((sigma_+1)*(sigma_+2)/2)),\n       \
    \  values_(values.begin(),values.end()) {\n        if (base_>matrix_.max_size()/cells_/2)\
    \ throw std::length_error(\"range LIS matrix storage\");\n        matrix_.resize(2*base_*cells_);\n\
    \        for (int i=1;i<=sigma_;++i) row_[i]=row_[i-1]+sigma_-i+2;\n        for\
    \ (auto& v:values_) v=rank(v);\n        const auto n=number_of_blocks(size(),block_);\n\
    \        for (std::size_t b=0;b<n;++b) leaf(b);\n        for (auto p=base_+n;p<2*base_;++p)\
    \ unit(matrix(p));\n        for (auto p=base_;--p;) pull(p);\n    }\n    std::size_t\
    \ size() const { return values_.size(); }\n    std::size_t matrix_entries() const\
    \ { return matrix_.size(); }\n    int get(std::size_t i) const { return values_.at(i)-1;\
    \ }\n    void set(std::size_t i,int x) {\n        auto& v=values_.at(i);\n   \
    \     const int y=rank(x);\n        if (v==y) return;\n        v=y;\n        const\
    \ auto b=i/block_;\n        leaf(b);\n        for (auto p=(base_+b)/2;p;p/=2)\
    \ pull(p);\n    }\n    int all(std::optional<int> previous=std::nullopt) const\
    \ {\n        const int i=preceding(previous);\n        const auto* begin=matrix(1)+row_[i];\n\
    \        return *std::max_element(begin,begin+(sigma_-i+1));\n    }\n    int query(std::size_t\
    \ l,std::size_t r,std::optional<int> previous=std::nullopt) const {\n        if\
    \ (l>r || r>size()) throw std::out_of_range(\"range LIS interval\");\n       \
    \ const int i=preceding(previous);\n        State dp;\n        dp.fill(-1);\n\
    \        dp[i]=0;\n        for (;l<r && l%block_;++l) one(dp,values_[l]);\n  \
    \      if (l==r) return *std::max_element(dp.begin(),dp.begin()+sigma_+1);\n \
    \       auto a=base_+l/block_,b=base_+r/block_;\n        std::array<std::size_t,std::numeric_limits<std::size_t>::digits>\
    \ right;\n        std::size_t n=0;\n        for (;a<b;a/=2,b/=2) {\n         \
    \   if (a%2) apply(dp,a++);\n            if (b%2) right[n++]=--b;\n        }\n\
    \        while (n) apply(dp,right[--n]);\n        for (auto p=(r/block_)*block_;p<r;++p)\
    \ one(dp,values_[p]);\n        return *std::max_element(dp.begin(),dp.begin()+sigma_+1);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/LongestIncreasingSubsequence.hpp
  isVerificationFile: false
  path: daily/data-structure/SmallAlphabetRangeLIS.hpp
  requiredBy:
  - tests/daily_small_alphabet_range_lis.cpp
  - benchmarks/small_alphabet_range_lis.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/SmallAlphabetRangeLIS.hpp
layout: document
title: "\u5024\u57DF\u304C\u5C0F\u3055\u3044\u5217\u306E\u70B9\u66F4\u65B0\u4ED8\u304D\
  \u533A\u9593 LIS"
---

$0,\dots,\sigma-1$ の値を持つ整数列に、点代入と区間照会が与えられる。
各照会の区間に含まれる最長増加部分列の長さを求める。
狭義増加と広義増加を選べる。

## API

- `SmallAlphabetRangeLIS(values,alphabet,order,block)`：値域サイズと順序を指定する。`order` は `LisOrder::strict`（既定）または `LisOrder::nondecreasing`。ブロック長 `block` の既定は $32$。
- `set(i,x)`、`get(i)`：位置のランクを変更・参照する。
- `query(l,r,previous)`：半開区間 $[l,r)$ の最長長。`previous` を指定する場合、そのランクの後に追加できる要素の最大数を返し、そのランク自体は数えない。
- `all(previous)`：全体の同じ照会。`previous` は両照会で省略可能。
- `size()`、`matrix_entries()`：配列長と、内部行列に割り当てられた `int` の個数。

$0\le \sigma\le 32$。値域サイズが 0 なら配列も空でなければならない。ブロック長 0 と範囲外の値域サイズは std::invalid_argument。照会と点代入に使う値は、はじめに同じ比較順で $0$ 始まりのランクに直す。
範囲外のランク（previous も含む）、添字、区間は std::out_of_range。範囲内の空区間は 0。
previous と同じランクの要素は広義増加なら選べるが、狭義増加では選べない。復元や範囲更新には対応しない。更新がない場合や値域が大きい場合は [静的 RangeLIS](https://github.com/28q/eezCPLibrary/blob/main/docs/dp/range_lis.md) と使い分ける。

## 計算量

$S=\sigma+1$、ブロック長を $B$、ブロック数を $M=\lceil N/B\rceil$ とする。
ブロック内では値を順に追加し、ブロック間の遷移は三角 max-plus 行列で結合する。

| 操作 | 時間 |
|---|---|
| 構築 | $O(NS^2+MS^3+S^2)$ |
| 点代入 | $O(BS^2+S^3\log(M+1))$ |
| 区間照会 | $O(BS+S^2\log(M+1))$ |
| 全区間の照会 | $O(S)$ |

$P$ を $\max(1,M)$ 以上の最小の 2 冪とすると、領域は $O(N+PS^2)$。空配列でも $P=1$。
行列領域は $PS(S+1)$ 個の `int`。別に入力を $N$ 個保存する。

## ローカル実測

AMD EPYC 9V74、GCC 14.2、`-O3 -DNDEBUG -mno-avx -mno-avx2`。
$N=120{,}000$、$B=32$、一様ランダム値、各組は 480 点更新と 1,920 照会。
短区間は長さ $1$〜$48$、長区間は $7{,}500$〜$60{,}000$。表は構築を除く全操作時間の 3 回中央値。
`直接` は更新を配列に適用し、照会ごとに通常の LIS を計算する。
`上限打ち切り` は狭義増加で長さ $\sigma$ に達したら停止する直接法。

| 値域・順序・幅 | 行列領域 (MiB) | 本構造 (ms) | 直接 (ms) | 上限打ち切り (ms) |
|---|---:|---:|---:|---:|
| 8・狭義・短 | 1.41 | 2.01 | 0.81 | 0.62 |
| 8・狭義・長 | 1.41 | 3.18 | 1020.37 | 7.05 |
| 8・広義・長 | 1.41 | 2.94 | 2455.37 | 非対応 |
| 16・広義・長 | 4.78 | 11.54 | 2623.49 | 非対応 |
| 32・広義・長 | 17.53 | 48.58 | 2646.75 | 非対応 |

短い区間では直接法のほうが速い。狭義増加で上限にすぐ達する入力でも、打ち切り付き直接法が有力。
事前計算の費用を払っても、大きな区間を何度も更新・照会する場合、特に広義増加で効果がある。
`benchmarks/small_alphabet_range_lis.cpp` で比較を再現できる。
