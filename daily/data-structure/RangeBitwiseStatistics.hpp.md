---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_range_bitwise_statistics.cpp
    title: tests/daily_range_bitwise_statistics.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RangeBitwiseStatistics.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeBitwiseStatistics.hpp
  bundledCode: "#line 2 \"daily/data-structure/RangeBitwiseStatistics.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeBitwiseStatistics.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string>\n#include <vector>\n\nnamespace eez::daily {\n\
    \ntemplate<unsigned Width = 64>\nclass RangeBitwiseStatistics {\n    static_assert(1\
    \ <= Width && Width <= 64);\npublic:\n    using Word = std::uint64_t;\n    using\
    \ Count = std::uint32_t;\n    static constexpr Word mask = std::numeric_limits<Word>::max()>>(64-Width);\n\
    \    struct Sum {\n        Word hi = 0,lo = 0;\n        friend bool operator==(Sum,Sum)\
    \ = default;\n        std::string decimal() const {\n            std::array<std::uint32_t,4>\
    \ words{std::uint32_t(lo),std::uint32_t(lo>>32),\n                           \
    \                  std::uint32_t(hi),std::uint32_t(hi>>32)};\n            std::string\
    \ out;\n            bool more;\n            do {\n                Word carry =\
    \ 0;\n                more = false;\n                for (auto i = words.size();\
    \ i--;) {\n                    const auto n = (carry<<32)|words[i];\n        \
    \            words[i] = std::uint32_t(n/10);\n                    carry = n%10;\n\
    \                    more |= words[i] != 0;\n                }\n             \
    \   out.push_back(char('0'+carry));\n            } while (more);\n           \
    \ std::reverse(out.begin(),out.end());\n            return out;\n        }\n \
    \   };\n    struct Statistics {\n        std::array<Count,Width> ones{};\n   \
    \     Sum sum;\n        Word bit_or = 0,bit_and = mask;\n        friend bool operator==(const\
    \ Statistics&,const Statistics&) = default;\n    };\n\nprivate:\n    struct Tag\
    \ { Word keep=mask,flip=0; };\n    using Counts = std::array<Count,Width>;\n \
    \   struct Node { Counts counts{}; Tag pending; };\n    std::size_t n_,base_ =\
    \ 1;\n    std::vector<Node> tree_;\n\n    static Tag then(Tag a,Tag b) {\n   \
    \     return {a.keep&b.keep,(a.flip&b.keep)^b.flip};\n    }\n    static Count\
    \ transformed(Count x,Count n,unsigned i,Tag t) {\n        const bool flip = (t.flip>>i)&1;\n\
    \        if (!((t.keep>>i)&1)) return flip ? n : 0;\n        return flip ? n-x\
    \ : x;\n    }\n    static void check_word(Word x) {\n        if (x > mask) throw\
    \ std::out_of_range(\"bitwise word width\");\n    }\n    static void check_bit(unsigned\
    \ bit) {\n        if (bit >= Width) throw std::out_of_range(\"bitwise bit index\"\
    );\n    }\n    void check(std::size_t l,std::size_t r) const {\n        if (l\
    \ > r || r > n_) throw std::out_of_range(\"bitwise range\");\n    }\n    void\
    \ pull(std::size_t p) {\n        for (unsigned i = 0; i < Width; ++i)\n      \
    \      tree_[p].counts[i] = tree_[2*p].counts[i]+tree_[2*p+1].counts[i];\n   \
    \ }\n    void apply(std::size_t p,std::size_t len,Tag t) {\n        auto active\
    \ = (mask^t.keep)|t.flip;\n        while (active) {\n            const auto i\
    \ = unsigned(std::countr_zero(active));\n            tree_[p].counts[i] = transformed(tree_[p].counts[i],Count(len),i,t);\n\
    \            active &= active-1;\n        }\n        tree_[p].pending = then(tree_[p].pending,t);\n\
    \    }\n    void push(std::size_t p,std::size_t len) {\n        const auto t =\
    \ tree_[p].pending;\n        if (t.keep == mask && t.flip == 0) return;\n    \
    \    apply(2*p,len/2,t);\n        apply(2*p+1,len/2,t);\n        tree_[p].pending\
    \ = {};\n    }\n    void edit(std::size_t p,std::size_t a,std::size_t b,std::size_t\
    \ l,std::size_t r,Tag t) {\n        if (b <= l || r <= a) return;\n        if\
    \ (l <= a && b <= r) { apply(p,b-a,t); return; }\n        push(p,b-a);\n     \
    \   const auto m = a+(b-a)/2;\n        edit(2*p,a,m,l,r,t);\n        edit(2*p+1,m,b,l,r,t);\n\
    \        pull(p);\n    }\n    template<class Visit>\n    void collect(std::size_t\
    \ p,std::size_t a,std::size_t b,std::size_t l,std::size_t r,\n               \
    \  Tag after,Visit& visit) const {\n        if (b <= l || r <= a) return;\n  \
    \      if (l <= a && b <= r) { visit(tree_[p].counts,Count(b-a),after); return;\
    \ }\n        const auto next = then(tree_[p].pending,after);\n        const auto\
    \ m = a+(b-a)/2;\n        collect(2*p,a,m,l,r,next,visit);\n        collect(2*p+1,m,b,l,r,next,visit);\n\
    \    }\n    std::size_t select(std::size_t p,std::size_t a,std::size_t b,std::size_t\
    \ l,std::size_t r,\n                       unsigned bit,std::size_t& k,bool value,Tag\
    \ after) const {\n        if (b <= l || r <= a) return n_;\n        if (l <= a\
    \ && b <= r) {\n            const auto ones = transformed(tree_[p].counts[bit],Count(b-a),bit,after);\n\
    \            const auto count = value ? ones : b-a-ones;\n            if (count\
    \ <= k) { k -= count; return n_; }\n            if (b-a == 1) return a;\n    \
    \    }\n        const auto next = then(tree_[p].pending,after);\n        const\
    \ auto m = a+(b-a)/2;\n        const auto x = select(2*p,a,m,l,r,bit,k,value,next);\n\
    \        return x != n_ ? x : select(2*p+1,m,b,l,r,bit,k,value,next);\n    }\n\
    \npublic:\n    explicit RangeBitwiseStatistics(std::span<const Word> values) :\
    \ n_(values.size()) {\n        if (n_ > std::numeric_limits<Count>::max()) throw\
    \ std::length_error(\"bitwise array size\");\n        while (base_ < n_) {\n \
    \           if (base_ > tree_.max_size()/4) throw std::length_error(\"bitwise\
    \ tree size\");\n            base_ *= 2;\n        }\n        tree_.resize(2*base_);\n\
    \        for (std::size_t i = 0; i < n_; ++i) {\n            auto x = values[i];\n\
    \            check_word(x);\n            while (x) {\n                tree_[base_+i].counts[std::countr_zero(x)]\
    \ = 1;\n                x &= x-1;\n            }\n        }\n        for (auto\
    \ i = base_; i > 1;) pull(--i);\n    }\n    std::size_t size() const { return\
    \ n_; }\n\n    // x -> (x & keep) ^ flip.\n    void transform(std::size_t l,std::size_t\
    \ r,Word keep,Word flip) {\n        check(l,r);\n        check_word(keep);\n \
    \       check_word(flip);\n        if (l != r) edit(1,0,base_,l,r,{keep,flip});\n\
    \    }\n    void range_and(std::size_t l,std::size_t r,Word x) { transform(l,r,x,0);\
    \ }\n    void range_or(std::size_t l,std::size_t r,Word x) { transform(l,r,mask^x,x);\
    \ }\n    void range_xor(std::size_t l,std::size_t r,Word x) { transform(l,r,mask,x);\
    \ }\n    void assign(std::size_t l,std::size_t r,Word x) { transform(l,r,0,x);\
    \ }\n\n    Statistics query(std::size_t l,std::size_t r) const {\n        check(l,r);\n\
    \        Statistics out;\n        if (l == r) return out;\n        auto visit\
    \ = [&](const Counts& a,Count len,Tag t) {\n            for (unsigned i = 0; i\
    \ < Width; ++i) out.ones[i] += transformed(a[i],len,i,t);\n        };\n      \
    \  collect(1,0,base_,l,r,{},visit);\n        for (unsigned i = 0; i < Width; ++i)\
    \ {\n            const Word n = out.ones[i];\n            if (n) out.bit_or |=\
    \ Word{1}<<i;\n            if (n != r-l) out.bit_and &= ~(Word{1}<<i);\n     \
    \       const auto low = n<<i;\n            const auto sum = out.sum.lo+low;\n\
    \            out.sum.hi += (i ? n>>(64-i) : 0)+(sum<out.sum.lo);\n           \
    \ out.sum.lo = sum;\n        }\n        return out;\n    }\n    Count count_bit(std::size_t\
    \ l,std::size_t r,unsigned bit,bool value = true) const {\n        check(l,r);\n\
    \        check_bit(bit);\n        if (l == r) return 0;\n        Count sum = 0;\n\
    \        auto visit = [&](const Counts& a,Count len,Tag t) { sum += transformed(a[bit],len,bit,t);\
    \ };\n        collect(1,0,base_,l,r,{},visit);\n        return value ? sum : Count(r-l)-sum;\n\
    \    }\n    std::optional<std::size_t> kth_bit(std::size_t l,std::size_t r,unsigned\
    \ bit,std::size_t k,\n                                       bool value = true)\
    \ const {\n        check(l,r);\n        check_bit(bit);\n        if (l == r) return\
    \ std::nullopt;\n        const auto i = select(1,0,base_,l,r,bit,k,value,{});\n\
    \        if (i == n_) return std::nullopt;\n        return i;\n    }\n};\n\n}\
    \  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeBitwiseStatistics.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RangeBitwiseStatistics.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string>\n#include <vector>\n\nnamespace eez::daily {\n\
    \ntemplate<unsigned Width = 64>\nclass RangeBitwiseStatistics {\n    static_assert(1\
    \ <= Width && Width <= 64);\npublic:\n    using Word = std::uint64_t;\n    using\
    \ Count = std::uint32_t;\n    static constexpr Word mask = std::numeric_limits<Word>::max()>>(64-Width);\n\
    \    struct Sum {\n        Word hi = 0,lo = 0;\n        friend bool operator==(Sum,Sum)\
    \ = default;\n        std::string decimal() const {\n            std::array<std::uint32_t,4>\
    \ words{std::uint32_t(lo),std::uint32_t(lo>>32),\n                           \
    \                  std::uint32_t(hi),std::uint32_t(hi>>32)};\n            std::string\
    \ out;\n            bool more;\n            do {\n                Word carry =\
    \ 0;\n                more = false;\n                for (auto i = words.size();\
    \ i--;) {\n                    const auto n = (carry<<32)|words[i];\n        \
    \            words[i] = std::uint32_t(n/10);\n                    carry = n%10;\n\
    \                    more |= words[i] != 0;\n                }\n             \
    \   out.push_back(char('0'+carry));\n            } while (more);\n           \
    \ std::reverse(out.begin(),out.end());\n            return out;\n        }\n \
    \   };\n    struct Statistics {\n        std::array<Count,Width> ones{};\n   \
    \     Sum sum;\n        Word bit_or = 0,bit_and = mask;\n        friend bool operator==(const\
    \ Statistics&,const Statistics&) = default;\n    };\n\nprivate:\n    struct Tag\
    \ { Word keep=mask,flip=0; };\n    using Counts = std::array<Count,Width>;\n \
    \   struct Node { Counts counts{}; Tag pending; };\n    std::size_t n_,base_ =\
    \ 1;\n    std::vector<Node> tree_;\n\n    static Tag then(Tag a,Tag b) {\n   \
    \     return {a.keep&b.keep,(a.flip&b.keep)^b.flip};\n    }\n    static Count\
    \ transformed(Count x,Count n,unsigned i,Tag t) {\n        const bool flip = (t.flip>>i)&1;\n\
    \        if (!((t.keep>>i)&1)) return flip ? n : 0;\n        return flip ? n-x\
    \ : x;\n    }\n    static void check_word(Word x) {\n        if (x > mask) throw\
    \ std::out_of_range(\"bitwise word width\");\n    }\n    static void check_bit(unsigned\
    \ bit) {\n        if (bit >= Width) throw std::out_of_range(\"bitwise bit index\"\
    );\n    }\n    void check(std::size_t l,std::size_t r) const {\n        if (l\
    \ > r || r > n_) throw std::out_of_range(\"bitwise range\");\n    }\n    void\
    \ pull(std::size_t p) {\n        for (unsigned i = 0; i < Width; ++i)\n      \
    \      tree_[p].counts[i] = tree_[2*p].counts[i]+tree_[2*p+1].counts[i];\n   \
    \ }\n    void apply(std::size_t p,std::size_t len,Tag t) {\n        auto active\
    \ = (mask^t.keep)|t.flip;\n        while (active) {\n            const auto i\
    \ = unsigned(std::countr_zero(active));\n            tree_[p].counts[i] = transformed(tree_[p].counts[i],Count(len),i,t);\n\
    \            active &= active-1;\n        }\n        tree_[p].pending = then(tree_[p].pending,t);\n\
    \    }\n    void push(std::size_t p,std::size_t len) {\n        const auto t =\
    \ tree_[p].pending;\n        if (t.keep == mask && t.flip == 0) return;\n    \
    \    apply(2*p,len/2,t);\n        apply(2*p+1,len/2,t);\n        tree_[p].pending\
    \ = {};\n    }\n    void edit(std::size_t p,std::size_t a,std::size_t b,std::size_t\
    \ l,std::size_t r,Tag t) {\n        if (b <= l || r <= a) return;\n        if\
    \ (l <= a && b <= r) { apply(p,b-a,t); return; }\n        push(p,b-a);\n     \
    \   const auto m = a+(b-a)/2;\n        edit(2*p,a,m,l,r,t);\n        edit(2*p+1,m,b,l,r,t);\n\
    \        pull(p);\n    }\n    template<class Visit>\n    void collect(std::size_t\
    \ p,std::size_t a,std::size_t b,std::size_t l,std::size_t r,\n               \
    \  Tag after,Visit& visit) const {\n        if (b <= l || r <= a) return;\n  \
    \      if (l <= a && b <= r) { visit(tree_[p].counts,Count(b-a),after); return;\
    \ }\n        const auto next = then(tree_[p].pending,after);\n        const auto\
    \ m = a+(b-a)/2;\n        collect(2*p,a,m,l,r,next,visit);\n        collect(2*p+1,m,b,l,r,next,visit);\n\
    \    }\n    std::size_t select(std::size_t p,std::size_t a,std::size_t b,std::size_t\
    \ l,std::size_t r,\n                       unsigned bit,std::size_t& k,bool value,Tag\
    \ after) const {\n        if (b <= l || r <= a) return n_;\n        if (l <= a\
    \ && b <= r) {\n            const auto ones = transformed(tree_[p].counts[bit],Count(b-a),bit,after);\n\
    \            const auto count = value ? ones : b-a-ones;\n            if (count\
    \ <= k) { k -= count; return n_; }\n            if (b-a == 1) return a;\n    \
    \    }\n        const auto next = then(tree_[p].pending,after);\n        const\
    \ auto m = a+(b-a)/2;\n        const auto x = select(2*p,a,m,l,r,bit,k,value,next);\n\
    \        return x != n_ ? x : select(2*p+1,m,b,l,r,bit,k,value,next);\n    }\n\
    \npublic:\n    explicit RangeBitwiseStatistics(std::span<const Word> values) :\
    \ n_(values.size()) {\n        if (n_ > std::numeric_limits<Count>::max()) throw\
    \ std::length_error(\"bitwise array size\");\n        while (base_ < n_) {\n \
    \           if (base_ > tree_.max_size()/4) throw std::length_error(\"bitwise\
    \ tree size\");\n            base_ *= 2;\n        }\n        tree_.resize(2*base_);\n\
    \        for (std::size_t i = 0; i < n_; ++i) {\n            auto x = values[i];\n\
    \            check_word(x);\n            while (x) {\n                tree_[base_+i].counts[std::countr_zero(x)]\
    \ = 1;\n                x &= x-1;\n            }\n        }\n        for (auto\
    \ i = base_; i > 1;) pull(--i);\n    }\n    std::size_t size() const { return\
    \ n_; }\n\n    // x -> (x & keep) ^ flip.\n    void transform(std::size_t l,std::size_t\
    \ r,Word keep,Word flip) {\n        check(l,r);\n        check_word(keep);\n \
    \       check_word(flip);\n        if (l != r) edit(1,0,base_,l,r,{keep,flip});\n\
    \    }\n    void range_and(std::size_t l,std::size_t r,Word x) { transform(l,r,x,0);\
    \ }\n    void range_or(std::size_t l,std::size_t r,Word x) { transform(l,r,mask^x,x);\
    \ }\n    void range_xor(std::size_t l,std::size_t r,Word x) { transform(l,r,mask,x);\
    \ }\n    void assign(std::size_t l,std::size_t r,Word x) { transform(l,r,0,x);\
    \ }\n\n    Statistics query(std::size_t l,std::size_t r) const {\n        check(l,r);\n\
    \        Statistics out;\n        if (l == r) return out;\n        auto visit\
    \ = [&](const Counts& a,Count len,Tag t) {\n            for (unsigned i = 0; i\
    \ < Width; ++i) out.ones[i] += transformed(a[i],len,i,t);\n        };\n      \
    \  collect(1,0,base_,l,r,{},visit);\n        for (unsigned i = 0; i < Width; ++i)\
    \ {\n            const Word n = out.ones[i];\n            if (n) out.bit_or |=\
    \ Word{1}<<i;\n            if (n != r-l) out.bit_and &= ~(Word{1}<<i);\n     \
    \       const auto low = n<<i;\n            const auto sum = out.sum.lo+low;\n\
    \            out.sum.hi += (i ? n>>(64-i) : 0)+(sum<out.sum.lo);\n           \
    \ out.sum.lo = sum;\n        }\n        return out;\n    }\n    Count count_bit(std::size_t\
    \ l,std::size_t r,unsigned bit,bool value = true) const {\n        check(l,r);\n\
    \        check_bit(bit);\n        if (l == r) return 0;\n        Count sum = 0;\n\
    \        auto visit = [&](const Counts& a,Count len,Tag t) { sum += transformed(a[bit],len,bit,t);\
    \ };\n        collect(1,0,base_,l,r,{},visit);\n        return value ? sum : Count(r-l)-sum;\n\
    \    }\n    std::optional<std::size_t> kth_bit(std::size_t l,std::size_t r,unsigned\
    \ bit,std::size_t k,\n                                       bool value = true)\
    \ const {\n        check(l,r);\n        check_bit(bit);\n        if (l == r) return\
    \ std::nullopt;\n        const auto i = select(1,0,base_,l,r,bit,k,value,{});\n\
    \        if (i == n_) return std::nullopt;\n        return i;\n    }\n};\n\n}\
    \  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/RangeBitwiseStatistics.hpp
  requiredBy:
  - tests/daily_range_bitwise_statistics.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/RangeBitwiseStatistics.hpp
layout: document
title: "\u533A\u9593\u30D3\u30C3\u30C8\u6F14\u7B97\u3068\u30D3\u30C3\u30C8\u5225\u30FB\
  \u6570\u5024\u96C6\u8A08"
---

固定ビット幅の非負整数列に対し、区間内のすべての値への AND・OR・XOR・代入が与えられる。
各操作後に、区間の数値和、全要素の AND・OR、各ビットが立つ位置の個数を求める。

特定のビットが立つ、または立たない位置を、左から数えて第 $k$ 番目まで探索できる。

## API

- `RangeBitwiseStatistics<Width>(values)`：使用するビット幅 $W$ を指定する。既定は $64$。 `size()` は列長。
- `range_and(l,r,x)`、`range_or(l,r,x)`、`range_xor(l,r,x)`：区間要素ごとに値 $x$ との各ビット演算を行う。
- `assign(l,r,x)`：区間全体に同じ値を代入する。
- `transform(l,r,keep,flip)`： $x$ を $(x\mathbin{\&}keep)\oplus flip$ に置き換える。
- `query(l,r)`：各ビットの個数 `ones`、数値の総和 `sum`、全要素のビット OR `bit_or` と AND `bit_and`。
- `count_bit(l,r,bit,value)`：指定ビットが `value` と等しい位置の個数。 `value` は既定で真。
- `kth_bit(l,r,bit,k,value)`：そのような位置の左から $0$ 始まり第 $k$ 番目の元添字。存在しなければ `nullopt`。
- `Sum::decimal()`：総和の正確な十進文字列。 `hi,lo` は符号なし128ビット相当の上下64ビット。

添字区間は半開。空区間の和・OR・個数は $0$、AND は幅 $W$ の全ビットが $1$。
$1\le W\le64$、列長 $N\le 2^{32}-1$。値・更新マスクは幅 $W$ 内とし、範囲外なら `std::out_of_range`。空区間でもマスクと単一ビット番号を検査する。列長・表の大きさの超過は `std::length_error`。
ビット同士を独立に更新するため、キャリーが発生する通常の加算には対応しない。

## 計算量

構築・領域 $O((N+1)W)$、区間更新・全統計の照会 $O(W(1+\log(N+1)))$。空区間の更新は定数時間、全統計の照会は長さ $W$ の個数配列を初期化するため $O(W)$。
指定した一ビットだけの個数・位置探索は $O(\log(N+2))$。
照会は遅延情報を木に書き戻さず、経路に沿って読み取る。

各ビットの変化は「維持・反転・定数 $0$・定数 $1$」の四種類。
区間内の $1$ の個数と遅延操作をビット単位で保てば、これらを合成しつつ区間全体を更新できる。
不要に大きい幅を選ぶと、節点に持つビット別個数の領域が増える。

[Codeforces 242E: XOR on Segment](https://codeforces.com/problemset/problem/242/E) は、区間 XOR と数値和だけを使う場合に対応する。
