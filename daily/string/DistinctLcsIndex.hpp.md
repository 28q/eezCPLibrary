---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_distinct_lcs_index.cpp
    title: tests/daily_distinct_lcs_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/DistinctLcsIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/DistinctLcsIndex.hpp
  bundledCode: "#line 2 \"daily/string/DistinctLcsIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DistinctLcsIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <iterator>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass DistinctLcsIndex {\npublic:\n    using Token=std::int64_t;\n    struct\
    \ Count { std::uint64_t value=0; bool overflow=false; };\n\nprivate:\n    struct\
    \ Cell { std::size_t length=0; Count count; };\n    std::size_t n_,m_;\n    std::vector<Token>\
    \ alphabet_;\n    std::vector<std::size_t> next_a_,next_b_;\n    std::vector<Cell>\
    \ table_;\n\n    static std::vector<Token> bytes(std::string_view s) {\n     \
    \   std::vector<Token> out;\n        out.reserve(s.size());\n        for (unsigned\
    \ char c:s) out.push_back(c);\n        return out;\n    }\n    static std::vector<Token>\
    \ symbols(std::span<const Token> a) {\n        std::vector<Token> out(a.begin(),a.end());\n\
    \        std::sort(out.begin(),out.end());\n        out.erase(std::unique(out.begin(),out.end()),out.end());\n\
    \        return out;\n    }\n    Cell& at(std::size_t i,std::size_t j) { return\
    \ table_[i*(m_+1)+j]; }\n    const Cell& at(std::size_t i,std::size_t j) const\
    \ { return table_[i*(m_+1)+j]; }\n    static void add(Count& a,Count b) {\n  \
    \      constexpr auto max=std::numeric_limits<std::uint64_t>::max();\n       \
    \ if (a.overflow || b.overflow || b.value>max-a.value) a={max,true};\n       \
    \ else a.value+=b.value;\n    }\n    std::vector<std::size_t> next_table(std::span<const\
    \ Token> a) const {\n        std::vector<std::size_t> out;\n        const auto\
    \ k=alphabet_.size(),n=a.size();\n        if (!k) return out;\n        if (n+1>out.max_size()/k)\
    \ throw std::length_error(\"LCS transition table too large\");\n        out.resize((n+1)*k,n);\n\
    \        for (auto i=n;i;) {\n            --i;\n            std::copy_n(out.begin()+(i+1)*k,k,out.begin()+i*k);\n\
    \            auto c=std::lower_bound(alphabet_.begin(),alphabet_.end(),a[i]);\n\
    \            if (c!=alphabet_.end() && *c==a[i]) out[i*k+(c-alphabet_.begin())]=i;\n\
    \        }\n        return out;\n    }\n    struct Step { std::size_t i,j; };\n\
    \    std::optional<Step> step(std::size_t i,std::size_t j,std::size_t c) const\
    \ {\n        const auto k=alphabet_.size();\n        auto x=next_a_[i*k+c],y=next_b_[j*k+c];\n\
    \        if (x==n_ || y==m_ || at(x+1,y+1).length+1!=at(i,j).length) return std::nullopt;\n\
    \        return Step{x+1,y+1};\n    }\n\npublic:\n    DistinctLcsIndex(std::span<const\
    \ Token> a,std::span<const Token> b) : n_(a.size()),m_(b.size()) {\n        constexpr\
    \ auto max=std::numeric_limits<std::size_t>::max();\n        if (n_==max || m_==max\
    \ || n_+1>table_.max_size()/(m_+1))\n            throw std::length_error(\"LCS\
    \ table too large\");\n        const auto x=symbols(a),y=symbols(b);\n       \
    \ std::set_intersection(x.begin(),x.end(),y.begin(),y.end(),std::back_inserter(alphabet_));\n\
    \        next_a_=next_table(a); next_b_=next_table(b);\n        table_.resize((n_+1)*(m_+1));\n\
    \        for (auto ii=n_+1;ii;) {\n            const auto i=--ii;\n          \
    \  for (auto jj=m_+1;jj;) {\n                const auto j=--jj;\n            \
    \    auto& cell=at(i,j);\n                if (i<n_ && j<m_) cell.length=a[i]==b[j]\n\
    \                    ? at(i+1,j+1).length+1\n                    : std::max(at(i+1,j).length,at(i,j+1).length);\n\
    \                if (!cell.length) { cell.count={1,false}; continue; }\n     \
    \           for (std::size_t c=0;c<alphabet_.size();++c)\n                   \
    \ if (auto s=step(i,j,c)) add(cell.count,at(s->i,s->j).count);\n            }\n\
    \        }\n    }\n    DistinctLcsIndex(std::string_view a,std::string_view b)\n\
    \        : DistinctLcsIndex(std::span<const Token>(bytes(a)),std::span<const Token>(bytes(b)))\
    \ {}\n\n    std::size_t length() const { return at(0,0).length; }\n    Count count()\
    \ const { return at(0,0).count; }\n    std::optional<std::vector<Token>> kth(std::uint64_t\
    \ k) const {\n        auto total=count();\n        if (!total.overflow && k>=total.value)\
    \ return std::nullopt;\n        std::size_t i=0,j=0;\n        std::vector<Token>\
    \ word;\n        word.reserve(length());\n        while (at(i,j).length)\n   \
    \         for (std::size_t c=0;c<alphabet_.size();++c) if (auto s=step(i,j,c))\
    \ {\n                const auto block=at(s->i,s->j).count;\n                if\
    \ (!block.overflow && k>=block.value) { k-=block.value; continue; }\n        \
    \        word.push_back(alphabet_[c]);\n                i=s->i; j=s->j;\n    \
    \            break;\n            }\n        return word;\n    }\n    std::optional<Count>\
    \ rank(std::span<const Token> word) const {\n        if (word.size()!=length())\
    \ return std::nullopt;\n        Count out;\n        std::size_t i=0,j=0;\n   \
    \     for (auto token:word) {\n            std::size_t c=0;\n            for (;c<alphabet_.size()\
    \ && alphabet_[c]<token;++c)\n                if (auto s=step(i,j,c)) add(out,at(s->i,s->j).count);\n\
    \            if (c==alphabet_.size() || alphabet_[c]!=token) return std::nullopt;\n\
    \            const auto s=step(i,j,c);\n            if (!s) return std::nullopt;\n\
    \            i=s->i; j=s->j;\n        }\n        return out;\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DistinctLcsIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/DistinctLcsIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <iterator>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass DistinctLcsIndex {\npublic:\n    using Token=std::int64_t;\n    struct\
    \ Count { std::uint64_t value=0; bool overflow=false; };\n\nprivate:\n    struct\
    \ Cell { std::size_t length=0; Count count; };\n    std::size_t n_,m_;\n    std::vector<Token>\
    \ alphabet_;\n    std::vector<std::size_t> next_a_,next_b_;\n    std::vector<Cell>\
    \ table_;\n\n    static std::vector<Token> bytes(std::string_view s) {\n     \
    \   std::vector<Token> out;\n        out.reserve(s.size());\n        for (unsigned\
    \ char c:s) out.push_back(c);\n        return out;\n    }\n    static std::vector<Token>\
    \ symbols(std::span<const Token> a) {\n        std::vector<Token> out(a.begin(),a.end());\n\
    \        std::sort(out.begin(),out.end());\n        out.erase(std::unique(out.begin(),out.end()),out.end());\n\
    \        return out;\n    }\n    Cell& at(std::size_t i,std::size_t j) { return\
    \ table_[i*(m_+1)+j]; }\n    const Cell& at(std::size_t i,std::size_t j) const\
    \ { return table_[i*(m_+1)+j]; }\n    static void add(Count& a,Count b) {\n  \
    \      constexpr auto max=std::numeric_limits<std::uint64_t>::max();\n       \
    \ if (a.overflow || b.overflow || b.value>max-a.value) a={max,true};\n       \
    \ else a.value+=b.value;\n    }\n    std::vector<std::size_t> next_table(std::span<const\
    \ Token> a) const {\n        std::vector<std::size_t> out;\n        const auto\
    \ k=alphabet_.size(),n=a.size();\n        if (!k) return out;\n        if (n+1>out.max_size()/k)\
    \ throw std::length_error(\"LCS transition table too large\");\n        out.resize((n+1)*k,n);\n\
    \        for (auto i=n;i;) {\n            --i;\n            std::copy_n(out.begin()+(i+1)*k,k,out.begin()+i*k);\n\
    \            auto c=std::lower_bound(alphabet_.begin(),alphabet_.end(),a[i]);\n\
    \            if (c!=alphabet_.end() && *c==a[i]) out[i*k+(c-alphabet_.begin())]=i;\n\
    \        }\n        return out;\n    }\n    struct Step { std::size_t i,j; };\n\
    \    std::optional<Step> step(std::size_t i,std::size_t j,std::size_t c) const\
    \ {\n        const auto k=alphabet_.size();\n        auto x=next_a_[i*k+c],y=next_b_[j*k+c];\n\
    \        if (x==n_ || y==m_ || at(x+1,y+1).length+1!=at(i,j).length) return std::nullopt;\n\
    \        return Step{x+1,y+1};\n    }\n\npublic:\n    DistinctLcsIndex(std::span<const\
    \ Token> a,std::span<const Token> b) : n_(a.size()),m_(b.size()) {\n        constexpr\
    \ auto max=std::numeric_limits<std::size_t>::max();\n        if (n_==max || m_==max\
    \ || n_+1>table_.max_size()/(m_+1))\n            throw std::length_error(\"LCS\
    \ table too large\");\n        const auto x=symbols(a),y=symbols(b);\n       \
    \ std::set_intersection(x.begin(),x.end(),y.begin(),y.end(),std::back_inserter(alphabet_));\n\
    \        next_a_=next_table(a); next_b_=next_table(b);\n        table_.resize((n_+1)*(m_+1));\n\
    \        for (auto ii=n_+1;ii;) {\n            const auto i=--ii;\n          \
    \  for (auto jj=m_+1;jj;) {\n                const auto j=--jj;\n            \
    \    auto& cell=at(i,j);\n                if (i<n_ && j<m_) cell.length=a[i]==b[j]\n\
    \                    ? at(i+1,j+1).length+1\n                    : std::max(at(i+1,j).length,at(i,j+1).length);\n\
    \                if (!cell.length) { cell.count={1,false}; continue; }\n     \
    \           for (std::size_t c=0;c<alphabet_.size();++c)\n                   \
    \ if (auto s=step(i,j,c)) add(cell.count,at(s->i,s->j).count);\n            }\n\
    \        }\n    }\n    DistinctLcsIndex(std::string_view a,std::string_view b)\n\
    \        : DistinctLcsIndex(std::span<const Token>(bytes(a)),std::span<const Token>(bytes(b)))\
    \ {}\n\n    std::size_t length() const { return at(0,0).length; }\n    Count count()\
    \ const { return at(0,0).count; }\n    std::optional<std::vector<Token>> kth(std::uint64_t\
    \ k) const {\n        auto total=count();\n        if (!total.overflow && k>=total.value)\
    \ return std::nullopt;\n        std::size_t i=0,j=0;\n        std::vector<Token>\
    \ word;\n        word.reserve(length());\n        while (at(i,j).length)\n   \
    \         for (std::size_t c=0;c<alphabet_.size();++c) if (auto s=step(i,j,c))\
    \ {\n                const auto block=at(s->i,s->j).count;\n                if\
    \ (!block.overflow && k>=block.value) { k-=block.value; continue; }\n        \
    \        word.push_back(alphabet_[c]);\n                i=s->i; j=s->j;\n    \
    \            break;\n            }\n        return word;\n    }\n    std::optional<Count>\
    \ rank(std::span<const Token> word) const {\n        if (word.size()!=length())\
    \ return std::nullopt;\n        Count out;\n        std::size_t i=0,j=0;\n   \
    \     for (auto token:word) {\n            std::size_t c=0;\n            for (;c<alphabet_.size()\
    \ && alphabet_[c]<token;++c)\n                if (auto s=step(i,j,c)) add(out,at(s->i,s->j).count);\n\
    \            if (c==alphabet_.size() || alphabet_[c]!=token) return std::nullopt;\n\
    \            const auto s=step(i,j,c);\n            if (!s) return std::nullopt;\n\
    \            i=s->i; j=s->j;\n        }\n        return out;\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/DistinctLcsIndex.hpp
  requiredBy:
  - tests/daily_distinct_lcs_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/DistinctLcsIndex.hpp
layout: document
title: "\u7570\u306A\u308B\u6700\u9577\u5171\u901A\u90E8\u5206\u5217\u306E\u500B\u6570\
  \u3068\u8F9E\u66F8\u9806"
---

## 問題

2つの列に対して、異なる最長共通部分列の個数と、辞書順での順位・順位選択を求める。同じ内容を異なる位置から選んでも1通りと数える。

## API

- `DistinctLcsIndex(a,b)`：2つのバイト列または符号付き64ビット整数列を前処理する。バイト列の比較には符号なしのバイト値を使う。
- `length()`：最長共通部分列の長さ。`count()`：異なる最長共通部分列の個数。長さが0の場合は空列が1通り。
- `kth(k)`：0始まり順位 $k$ の列をトークン列で返す。順位が範囲外なら `nullopt`。
- `rank(word)`：最長共通部分列の0始まり順位。該当しない列は `nullopt`。
- `Count` は真の値が符号なし64ビットの上限を超えた場合だけ `overflow=true` で `value` が飽和する。

~~~cpp
#include "daily/string/DistinctLcsIndex.hpp"
#include <cassert>
int main() {
    const eez::daily::DistinctLcsIndex index("aca","caa");
    assert(index.length()==2 && index.count().value==2);
    const auto first=index.kth(0);
    assert(first && (*first)[0]=='a' && (*first)[1]=='a');
}
~~~

## 計算量

列の長さを $N,M$、共通する記号の種類数を $\sigma$、最長共通部分列の長さを $L$ とする。
記号のソートに $O(N\log N+M\log M)$、両方が非空なら、ソート後の構築時間は $O(NM(\sigma+1))$。
領域 $O(NM+(N+M)\sigma)$、個数照会 $O(1)$、順位・順位選択 $O(L\sigma)$。片方だけが空なら、ソート後の構築は長い側に対して線形時間・領域。両方が空なら定数。

次の記号は両方の列で最初に現れる位置を使う。この選択は後続の候補を失わず、同じ部分列を重複して数えない。
