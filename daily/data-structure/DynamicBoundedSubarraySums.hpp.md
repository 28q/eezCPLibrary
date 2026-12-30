---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dynamic_bounded_subarray_sums.cpp
    title: tests/daily_dynamic_bounded_subarray_sums.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicBoundedSubarraySums.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicBoundedSubarraySums.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicBoundedSubarraySums.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicBoundedSubarraySums.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <compare>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <string>\n#include <tuple>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass DynamicBoundedSubarraySums {\npublic:\n    using\
    \ Value = std::int64_t;\n    struct Sum {\n        // Signed 128-bit value represented\
    \ by two unsigned two's-complement limbs.\n        std::uint64_t hi = 0,lo = 0;\n\
    \        static constexpr auto sign = std::uint64_t{1}<<63;\n        static Sum\
    \ from(Value x) { return {x < 0 ? std::uint64_t(-1) : 0,std::uint64_t(x)}; }\n\
    \        friend Sum operator+(Sum a,Sum b) {\n            const auto low = a.lo+b.lo;\n\
    \            return {a.hi+b.hi+(low<a.lo),low};\n        }\n        friend bool\
    \ operator==(Sum,Sum) = default;\n        friend std::strong_ordering operator<=>(Sum\
    \ a,Sum b) {\n            if (a.hi != b.hi) return (a.hi^sign) <=> (b.hi^sign);\n\
    \            return a.lo <=> b.lo;\n        }\n        std::string decimal() const\
    \ {\n            const bool negative = (hi&sign) != 0;\n            const auto\
    \ l = negative ? std::uint64_t{0}-lo : lo;\n            const auto h = negative\
    \ ? ~hi+(l==0) : hi;\n            std::array<std::uint32_t,4> digits{std::uint32_t(l),std::uint32_t(l>>32),\n\
    \                                               std::uint32_t(h),std::uint32_t(h>>32)};\n\
    \            std::string out;\n            bool more;\n            do {\n    \
    \            std::uint64_t carry = 0;\n                more = false;\n       \
    \         for (auto i = digits.size(); i--;) {\n                    const auto\
    \ v = (carry<<32)|digits[i];\n                    digits[i] = std::uint32_t(v/10);\n\
    \                    carry = v%10;\n                    more |= digits[i] != 0;\n\
    \                }\n                out.push_back(char('0'+carry));\n        \
    \    } while (more);\n            if (negative) out.push_back('-');\n        \
    \    std::reverse(out.begin(),out.end());\n            return out;\n        }\n\
    \        std::optional<Value> as_int64() const {\n            if (!hi && lo <\
    \ sign) return Value(lo);\n            if (hi == std::uint64_t(-1) && lo >= sign)\n\
    \                return std::numeric_limits<Value>::min()+Value(lo-sign);\n  \
    \          return std::nullopt;\n        }\n    };\n    struct Witness {\n   \
    \     Sum sum;\n        std::size_t left,right;\n        friend bool operator==(const\
    \ Witness&,const Witness&) = default;\n    };\n    struct Result {\n        std::optional<Witness>\
    \ minimum,maximum;\n        friend bool operator==(const Result&,const Result&)\
    \ = default;\n    };\n\nprivate:\n    struct Node {\n        std::size_t left\
    \ = 0,right = 0;\n        std::vector<Sum> prefix,suffix;\n        Result best;\n\
    \    };\n    std::size_t n_,lo_,hi_,base_ = 1;\n    std::vector<Node> tree_;\n\
    \n    static void take(std::optional<Witness>& out,Witness x,bool max) {\n   \
    \     if (!out || (max ? x.sum > out->sum : x.sum < out->sum) ||\n           \
    \ (x.sum == out->sum && std::tie(x.left,x.right) < std::tie(out->left,out->right)))\
    \ out=x;\n    }\n    Node single(std::size_t i,Value x) const {\n        const\
    \ auto y = Sum::from(x);\n        const Witness w{y,i,i+1};\n        return {i,i+1,{y},{y},lo_\
    \ == 1 ? Result{w,w} : Result{}};\n    }\n    Node join(const Node& a,const Node&\
    \ b) const {\n        if (a.left == a.right) return b;\n        if (b.left ==\
    \ b.right) return a;\n        Node s{a.left,b.right,{},{},a.best};\n        if\
    \ (b.best.minimum) take(s.best.minimum,*b.best.minimum,false);\n        if (b.best.maximum)\
    \ take(s.best.maximum,*b.best.maximum,true);\n        const auto na=a.right-a.left,\
    \ nb=b.right-b.left, k=std::min(hi_,s.right-s.left);\n        s.prefix.reserve(k);\n\
    \        s.suffix.reserve(k);\n        for (std::size_t i = 1; i <= k; ++i) {\n\
    \            s.prefix.push_back(i <= na ? a.prefix[i-1] : a.prefix.back()+b.prefix[i-na-1]);\n\
    \            s.suffix.push_back(i <= nb ? b.suffix[i-1] : a.suffix[i-nb-1]+b.suffix.back());\n\
    \        }\n        if (hi_ < 2 || s.right-s.left < lo_) return s;\n        std::vector<std::size_t>\
    \ mins,maxs;\n        mins.reserve(b.prefix.size());\n        maxs.reserve(b.prefix.size());\n\
    \        std::size_t ml=0,mh=0,j=1;\n        for (auto i = std::min(hi_-1,a.suffix.size());\
    \ i; --i) {\n            const auto l = lo_ > i ? lo_-i : 1;\n            const\
    \ auto r = std::min(hi_-i,b.prefix.size());\n            while (j <= r) {\n  \
    \              const auto x = b.prefix[j-1];\n                while (mins.size()\
    \ > ml && b.prefix[mins.back()-1] > x) mins.pop_back();\n                while\
    \ (maxs.size() > mh && b.prefix[maxs.back()-1] < x) maxs.pop_back();\n       \
    \         mins.push_back(j);\n                maxs.push_back(j++);\n         \
    \   }\n            while (ml < mins.size() && mins[ml] < l) ++ml;\n          \
    \  while (mh < maxs.size() && maxs[mh] < l) ++mh;\n            const auto x =\
    \ a.suffix[i-1];\n            if (ml < mins.size()) take(s.best.minimum,{x+b.prefix[mins[ml]-1],a.right-i,b.left+mins[ml]},false);\n\
    \            if (mh < maxs.size()) take(s.best.maximum,{x+b.prefix[maxs[mh]-1],a.right-i,b.left+maxs[mh]},true);\n\
    \        }\n        return s;\n    }\n\npublic:\n    explicit DynamicBoundedSubarraySums(std::span<const\
    \ Value> a,std::size_t min_len,std::size_t max_len)\n        : n_(a.size()),lo_(min_len),hi_(std::min(max_len,a.size()))\
    \ {\n        if (!min_len || min_len > max_len) throw std::invalid_argument(\"\
    bounded subarray lengths\");\n        if (n_ > std::numeric_limits<std::uint32_t>::max())\n\
    \            throw std::length_error(\"bounded subarray size\");\n        while\
    \ (base_ < n_) {\n            if (base_ > tree_.max_size()/4) throw std::length_error(\"\
    bounded subarray tree\");\n            base_ *= 2;\n        }\n        tree_.resize(2*base_);\n\
    \        for (std::size_t i = 0; i < n_; ++i) tree_[base_+i] = single(i,a[i]);\n\
    \        for (auto i = base_; i > 1;) { --i; tree_[i] = join(tree_[2*i],tree_[2*i+1]);\
    \ }\n    }\n    std::size_t size() const { return n_; }\n    void set(std::size_t\
    \ i,Value x) {\n        if (i >= n_) throw std::out_of_range(\"bounded subarray\
    \ point\");\n        auto p = base_+i;\n        tree_[p] = single(i,x);\n    \
    \    while ((p /= 2) != 0) tree_[p] = join(tree_[2*p],tree_[2*p+1]);\n    }\n\
    \    Result query(std::size_t l,std::size_t r) const {\n        if (l > r || r\
    \ > n_) throw std::out_of_range(\"bounded subarray range\");\n        if (r-l\
    \ < lo_) return {};\n        Node a,b;\n        for (l += base_,r += base_; l\
    \ < r; l /= 2,r /= 2) {\n            if (l%2) a = join(a,tree_[l++]);\n      \
    \      if (r%2) b = join(tree_[--r],b);\n        }\n        return join(a,b).best;\n\
    \    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicBoundedSubarraySums.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicBoundedSubarraySums.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <compare>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <string>\n#include <tuple>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass DynamicBoundedSubarraySums {\npublic:\n    using\
    \ Value = std::int64_t;\n    struct Sum {\n        // Signed 128-bit value represented\
    \ by two unsigned two's-complement limbs.\n        std::uint64_t hi = 0,lo = 0;\n\
    \        static constexpr auto sign = std::uint64_t{1}<<63;\n        static Sum\
    \ from(Value x) { return {x < 0 ? std::uint64_t(-1) : 0,std::uint64_t(x)}; }\n\
    \        friend Sum operator+(Sum a,Sum b) {\n            const auto low = a.lo+b.lo;\n\
    \            return {a.hi+b.hi+(low<a.lo),low};\n        }\n        friend bool\
    \ operator==(Sum,Sum) = default;\n        friend std::strong_ordering operator<=>(Sum\
    \ a,Sum b) {\n            if (a.hi != b.hi) return (a.hi^sign) <=> (b.hi^sign);\n\
    \            return a.lo <=> b.lo;\n        }\n        std::string decimal() const\
    \ {\n            const bool negative = (hi&sign) != 0;\n            const auto\
    \ l = negative ? std::uint64_t{0}-lo : lo;\n            const auto h = negative\
    \ ? ~hi+(l==0) : hi;\n            std::array<std::uint32_t,4> digits{std::uint32_t(l),std::uint32_t(l>>32),\n\
    \                                               std::uint32_t(h),std::uint32_t(h>>32)};\n\
    \            std::string out;\n            bool more;\n            do {\n    \
    \            std::uint64_t carry = 0;\n                more = false;\n       \
    \         for (auto i = digits.size(); i--;) {\n                    const auto\
    \ v = (carry<<32)|digits[i];\n                    digits[i] = std::uint32_t(v/10);\n\
    \                    carry = v%10;\n                    more |= digits[i] != 0;\n\
    \                }\n                out.push_back(char('0'+carry));\n        \
    \    } while (more);\n            if (negative) out.push_back('-');\n        \
    \    std::reverse(out.begin(),out.end());\n            return out;\n        }\n\
    \        std::optional<Value> as_int64() const {\n            if (!hi && lo <\
    \ sign) return Value(lo);\n            if (hi == std::uint64_t(-1) && lo >= sign)\n\
    \                return std::numeric_limits<Value>::min()+Value(lo-sign);\n  \
    \          return std::nullopt;\n        }\n    };\n    struct Witness {\n   \
    \     Sum sum;\n        std::size_t left,right;\n        friend bool operator==(const\
    \ Witness&,const Witness&) = default;\n    };\n    struct Result {\n        std::optional<Witness>\
    \ minimum,maximum;\n        friend bool operator==(const Result&,const Result&)\
    \ = default;\n    };\n\nprivate:\n    struct Node {\n        std::size_t left\
    \ = 0,right = 0;\n        std::vector<Sum> prefix,suffix;\n        Result best;\n\
    \    };\n    std::size_t n_,lo_,hi_,base_ = 1;\n    std::vector<Node> tree_;\n\
    \n    static void take(std::optional<Witness>& out,Witness x,bool max) {\n   \
    \     if (!out || (max ? x.sum > out->sum : x.sum < out->sum) ||\n           \
    \ (x.sum == out->sum && std::tie(x.left,x.right) < std::tie(out->left,out->right)))\
    \ out=x;\n    }\n    Node single(std::size_t i,Value x) const {\n        const\
    \ auto y = Sum::from(x);\n        const Witness w{y,i,i+1};\n        return {i,i+1,{y},{y},lo_\
    \ == 1 ? Result{w,w} : Result{}};\n    }\n    Node join(const Node& a,const Node&\
    \ b) const {\n        if (a.left == a.right) return b;\n        if (b.left ==\
    \ b.right) return a;\n        Node s{a.left,b.right,{},{},a.best};\n        if\
    \ (b.best.minimum) take(s.best.minimum,*b.best.minimum,false);\n        if (b.best.maximum)\
    \ take(s.best.maximum,*b.best.maximum,true);\n        const auto na=a.right-a.left,\
    \ nb=b.right-b.left, k=std::min(hi_,s.right-s.left);\n        s.prefix.reserve(k);\n\
    \        s.suffix.reserve(k);\n        for (std::size_t i = 1; i <= k; ++i) {\n\
    \            s.prefix.push_back(i <= na ? a.prefix[i-1] : a.prefix.back()+b.prefix[i-na-1]);\n\
    \            s.suffix.push_back(i <= nb ? b.suffix[i-1] : a.suffix[i-nb-1]+b.suffix.back());\n\
    \        }\n        if (hi_ < 2 || s.right-s.left < lo_) return s;\n        std::vector<std::size_t>\
    \ mins,maxs;\n        mins.reserve(b.prefix.size());\n        maxs.reserve(b.prefix.size());\n\
    \        std::size_t ml=0,mh=0,j=1;\n        for (auto i = std::min(hi_-1,a.suffix.size());\
    \ i; --i) {\n            const auto l = lo_ > i ? lo_-i : 1;\n            const\
    \ auto r = std::min(hi_-i,b.prefix.size());\n            while (j <= r) {\n  \
    \              const auto x = b.prefix[j-1];\n                while (mins.size()\
    \ > ml && b.prefix[mins.back()-1] > x) mins.pop_back();\n                while\
    \ (maxs.size() > mh && b.prefix[maxs.back()-1] < x) maxs.pop_back();\n       \
    \         mins.push_back(j);\n                maxs.push_back(j++);\n         \
    \   }\n            while (ml < mins.size() && mins[ml] < l) ++ml;\n          \
    \  while (mh < maxs.size() && maxs[mh] < l) ++mh;\n            const auto x =\
    \ a.suffix[i-1];\n            if (ml < mins.size()) take(s.best.minimum,{x+b.prefix[mins[ml]-1],a.right-i,b.left+mins[ml]},false);\n\
    \            if (mh < maxs.size()) take(s.best.maximum,{x+b.prefix[maxs[mh]-1],a.right-i,b.left+maxs[mh]},true);\n\
    \        }\n        return s;\n    }\n\npublic:\n    explicit DynamicBoundedSubarraySums(std::span<const\
    \ Value> a,std::size_t min_len,std::size_t max_len)\n        : n_(a.size()),lo_(min_len),hi_(std::min(max_len,a.size()))\
    \ {\n        if (!min_len || min_len > max_len) throw std::invalid_argument(\"\
    bounded subarray lengths\");\n        if (n_ > std::numeric_limits<std::uint32_t>::max())\n\
    \            throw std::length_error(\"bounded subarray size\");\n        while\
    \ (base_ < n_) {\n            if (base_ > tree_.max_size()/4) throw std::length_error(\"\
    bounded subarray tree\");\n            base_ *= 2;\n        }\n        tree_.resize(2*base_);\n\
    \        for (std::size_t i = 0; i < n_; ++i) tree_[base_+i] = single(i,a[i]);\n\
    \        for (auto i = base_; i > 1;) { --i; tree_[i] = join(tree_[2*i],tree_[2*i+1]);\
    \ }\n    }\n    std::size_t size() const { return n_; }\n    void set(std::size_t\
    \ i,Value x) {\n        if (i >= n_) throw std::out_of_range(\"bounded subarray\
    \ point\");\n        auto p = base_+i;\n        tree_[p] = single(i,x);\n    \
    \    while ((p /= 2) != 0) tree_[p] = join(tree_[2*p],tree_[2*p+1]);\n    }\n\
    \    Result query(std::size_t l,std::size_t r) const {\n        if (l > r || r\
    \ > n_) throw std::out_of_range(\"bounded subarray range\");\n        if (r-l\
    \ < lo_) return {};\n        Node a,b;\n        for (l += base_,r += base_; l\
    \ < r; l /= 2,r /= 2) {\n            if (l%2) a = join(a,tree_[l++]);\n      \
    \      if (r%2) b = join(tree_[--r],b);\n        }\n        return join(a,b).best;\n\
    \    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DynamicBoundedSubarraySums.hpp
  requiredBy:
  - tests/daily_dynamic_bounded_subarray_sums.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicBoundedSubarraySums.hpp
layout: document
title: "\u70B9\u66F4\u65B0\u4ED8\u304D\u30FB\u9577\u3055\u5236\u7D04\u4ED8\u304D\u90E8\
  \u5206\u914D\u5217\u548C\u306E\u6700\u5C0F\u5024\u30FB\u6700\u5927\u5024"
---

整数列と、採用する連続区間の長さの範囲 $[A,B]$ が与えられる。
一点の置換を処理しながら、指定区間 $[l,r)$ に完全に含まれる長さ $A$ 以上 $B$ 以下の連続区間のうち、
和が最小・最大になるものとその元の座標を求める。

## API

- `DynamicBoundedSubarraySums(values,min_len,max_len)`：初期列と固定の長さ範囲を指定する。
- `set(i,x)`：位置 $i$ の値の置換。 `size()`：列長。
- `query(l,r)`：半開区間に対する `{minimum,maximum}`。各結果は `{sum,left,right}` で、該当する長さがなければ両方とも `nullopt`。
- `Sum::decimal()`：和の十進文字列。 `Sum::as_int64()`：64ビット整数に収まる場合だけその値を返す。

和が等しいときは半開座標 $(left,right)$ が辞書順最小の区間を使う。
長さの制約は閉区間で、 $1\le A\le B$。一回の管理器で長さ制約は固定。
値は符号付き64ビット、列長 $N\le 2^{32}-1$。和は符号付き128ビット相当で厳密に扱う。
範囲外の添字・区間は `std::out_of_range`、$A=0$ または $A>B$ は `std::invalid_argument`。$B>N$ も有効。$A>N$ なら任意の照会で解がないが、点置換は可能。

## 計算量

$$B'=\min(B,N)$$ とする。
構築・領域は $$O(N\log B')$$、一点置換・区間照会は $$O(B'\log N)$$。$$B'=1$$ の構築・領域は $O(N)$、$N=1$ の操作と空列の構築・領域は定数。照会区間が $A$ 未満なら定数時間で解なしを返す。
長さ上限が小さい用途向け。長さ制約が不要なら `MaxSubarrayTree` を使える。

セグメント木の各節点で、最適区間と上限長までの接頭辞和・接尾辞和を持つ。
境界をまたぐ候補では、左の接尾辞の長さを変えながら、右の許容できる接頭辞長の範囲をずらす。
単調キューにより、各境界での候補探索を $$O(B')$$ にまとめられる。

[CSES Maximum Subarray Sum II](https://cses.fi/problemset/task/1644) は、更新なし・全体区間の最大だけを求める場合に対応する。
この場合は静的専用の `BoundedLengthMaxSubarray` の方が速い。
