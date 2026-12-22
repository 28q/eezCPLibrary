---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rank_carry_and_convex.cpp
    title: tests/daily_rank_carry_and_convex.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/IntegerPartitionIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/IntegerPartitionIndex.hpp
  bundledCode: "#line 2 \"daily/math/IntegerPartitionIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/IntegerPartitionIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass IntegerPartitionIndex {\npublic:\n    struct\
    \ Count {\n        std::uint64_t value=0;\n        bool at_least_two_to_64=false;\n\
    \    };\nprivate:\n    using I=std::size_t;\n    using U=std::uint64_t;\n    I\
    \ n_,m_,stride_;\n    bool distinct_;\n    std::vector<Count> table_;\n    static\
    \ Count plus(Count a,Count b) {\n        constexpr auto max=std::numeric_limits<U>::max();\n\
    \        if(a.at_least_two_to_64 || b.at_least_two_to_64 || a.value>max-b.value)\n\
    \            return {0,true};\n        return {a.value+b.value,false};\n    }\n\
    \    Count at(I s,I m) const { return table_[s*stride_+m]; }\n    static bool\
    \ above(Count c,U k) { return c.at_least_two_to_64 || c.value>k; }\n\npublic:\n\
    \    // Partitions are nonincreasing lists, ordered lexicographically by those\
    \ lists.\n    explicit IntegerPartitionIndex(I n,I max_part=std::numeric_limits<I>::max(),bool\
    \ distinct=false)\n        : n_(n),m_(std::min(n,max_part)),stride_(0),distinct_(distinct)\
    \ {\n        if(n==std::numeric_limits<I>::max()) throw std::length_error(\"partition\
    \ index too large\");\n        stride_=m_+1;\n        if(n+1>table_.max_size()/stride_)\
    \ throw std::length_error(\"partition index too large\");\n        table_.resize((n+1)*stride_);\n\
    \        for(I m=0;m<=m_;++m) table_[m]={1,false};\n        for(I s=1;s<=n_;++s)\
    \ for(I m=1;m<=m_;++m) {\n            auto c=at(s,m-1);\n            if(m<=s)\
    \ c=plus(c,at(s-m,distinct_?m-1:m));\n            table_[s*stride_+m]=c;\n   \
    \     }\n    }\n\n    Count count() const { return at(n_,m_); }\n\n    std::optional<std::vector<I>>\
    \ kth(U k) const {\n        if(!above(count(),k)) return std::nullopt;\n     \
    \   I remaining=n_,cap=m_;\n        std::vector<I> out;\n        while(remaining)\
    \ {\n            I l=1,r=std::min(cap,remaining);\n            while(l<r) {\n\
    \                const auto mid=l+(r-l)/2;\n                if(above(at(remaining,mid),k))\
    \ r=mid;\n                else l=mid+1;\n            }\n            k-=at(remaining,l-1).value;\n\
    \            out.push_back(l);\n            remaining-=l;\n            cap=distinct_?l-1:l;\n\
    \        }\n        return out;\n    }\n\n    // nullopt means malformed/out-of-scope\
    \ partition, or a rank at least 2^64.\n    std::optional<U> rank(std::span<const\
    \ I> parts) const {\n        I remaining=n_,cap=m_;\n        Count acc;\n    \
    \    for(const auto x:parts) {\n            if(!x || x>cap || x>remaining) return\
    \ std::nullopt;\n            acc=plus(acc,at(remaining,x-1));\n            if(acc.at_least_two_to_64)\
    \ return std::nullopt;\n            remaining-=x;\n            cap=distinct_?x-1:x;\n\
    \        }\n        if(remaining) return std::nullopt;\n        return acc.value;\n\
    \    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/IntegerPartitionIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/IntegerPartitionIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass IntegerPartitionIndex {\npublic:\n    struct\
    \ Count {\n        std::uint64_t value=0;\n        bool at_least_two_to_64=false;\n\
    \    };\nprivate:\n    using I=std::size_t;\n    using U=std::uint64_t;\n    I\
    \ n_,m_,stride_;\n    bool distinct_;\n    std::vector<Count> table_;\n    static\
    \ Count plus(Count a,Count b) {\n        constexpr auto max=std::numeric_limits<U>::max();\n\
    \        if(a.at_least_two_to_64 || b.at_least_two_to_64 || a.value>max-b.value)\n\
    \            return {0,true};\n        return {a.value+b.value,false};\n    }\n\
    \    Count at(I s,I m) const { return table_[s*stride_+m]; }\n    static bool\
    \ above(Count c,U k) { return c.at_least_two_to_64 || c.value>k; }\n\npublic:\n\
    \    // Partitions are nonincreasing lists, ordered lexicographically by those\
    \ lists.\n    explicit IntegerPartitionIndex(I n,I max_part=std::numeric_limits<I>::max(),bool\
    \ distinct=false)\n        : n_(n),m_(std::min(n,max_part)),stride_(0),distinct_(distinct)\
    \ {\n        if(n==std::numeric_limits<I>::max()) throw std::length_error(\"partition\
    \ index too large\");\n        stride_=m_+1;\n        if(n+1>table_.max_size()/stride_)\
    \ throw std::length_error(\"partition index too large\");\n        table_.resize((n+1)*stride_);\n\
    \        for(I m=0;m<=m_;++m) table_[m]={1,false};\n        for(I s=1;s<=n_;++s)\
    \ for(I m=1;m<=m_;++m) {\n            auto c=at(s,m-1);\n            if(m<=s)\
    \ c=plus(c,at(s-m,distinct_?m-1:m));\n            table_[s*stride_+m]=c;\n   \
    \     }\n    }\n\n    Count count() const { return at(n_,m_); }\n\n    std::optional<std::vector<I>>\
    \ kth(U k) const {\n        if(!above(count(),k)) return std::nullopt;\n     \
    \   I remaining=n_,cap=m_;\n        std::vector<I> out;\n        while(remaining)\
    \ {\n            I l=1,r=std::min(cap,remaining);\n            while(l<r) {\n\
    \                const auto mid=l+(r-l)/2;\n                if(above(at(remaining,mid),k))\
    \ r=mid;\n                else l=mid+1;\n            }\n            k-=at(remaining,l-1).value;\n\
    \            out.push_back(l);\n            remaining-=l;\n            cap=distinct_?l-1:l;\n\
    \        }\n        return out;\n    }\n\n    // nullopt means malformed/out-of-scope\
    \ partition, or a rank at least 2^64.\n    std::optional<U> rank(std::span<const\
    \ I> parts) const {\n        I remaining=n_,cap=m_;\n        Count acc;\n    \
    \    for(const auto x:parts) {\n            if(!x || x>cap || x>remaining) return\
    \ std::nullopt;\n            acc=plus(acc,at(remaining,x-1));\n            if(acc.at_least_two_to_64)\
    \ return std::nullopt;\n            remaining-=x;\n            cap=distinct_?x-1:x;\n\
    \        }\n        if(remaining) return std::nullopt;\n        return acc.value;\n\
    \    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/IntegerPartitionIndex.hpp
  requiredBy:
  - tests/daily_rank_carry_and_convex.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/IntegerPartitionIndex.hpp
layout: document
title: "\u6574\u6570\u5206\u5272\u306E\u500B\u6570\u30FB\u9806\u4F4D\u30FB\u5FA9\u5143"
---

## 問題

合計 $$n$$ と部分の上限が与えられる。整数分割の個数、辞書順の順位、指定順位の整数分割を求める。

## API

`IntegerPartitionIndex(n[,max_part,distinct]), count(), rank(parts), kth(k)`

部分は正で非増加順に並べ、その列同士を辞書順の昇順に並べる。順位は0始まり。
たとえば $n=4$ では `[1,1,1,1]` が順位0、`[4]` が最後。$n=0$ には空分割が1個ある。`distinct=true` なら各部分を相異なるものに限定する。
`count()` は $$2^{64}$$ 未満なら `value`。それ以上なら `at_least_two_to_64=true` とし、`value` は0を返す。この場合の0は個数ではない。
`kth(uint64_t k)` は有効な順位なら分割、個数未満でなければ `nullopt`。個数が $2^{64}$ 以上ならすべての `uint64_t` 順位が有効。`rank` は不正な分割、または順位が $$2^{64}$$ 以上で `nullopt`。
$$M$$ は $$n$$ と指定した部分上限の小さい方。$$L$$ は照会で扱う分割の長さ。

## 計算量

構築と領域 $$O((n+1)(M+1))$$、順位 $$O(L+1)$$、復元 $$O(1+L\log(M+1))$$。

## 使用例

~~~cpp
#include "daily/math/IntegerPartitionIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::IntegerPartitionIndex index(4);
    assert(index.count().value==5 && index.kth(2).value()==std::vector<std::size_t>({2,2}));
    assert(index.rank(std::vector<std::size_t>{4})==4);
}
~~~
