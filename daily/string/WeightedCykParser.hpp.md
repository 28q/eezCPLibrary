---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_weighted_cyk_parser.cpp
    title: tests/daily_weighted_cyk_parser.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WeightedCykParser.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WeightedCykParser.hpp
  bundledCode: "#line 2 \"daily/string/WeightedCykParser.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WeightedCykParser.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass WeightedCykParser {\npublic:\n\
    \    using Cost=std::int64_t;\n    struct TerminalRule { std::size_t head; int\
    \ token; Cost cost; };\n    struct BinaryRule { std::size_t head,left,right; Cost\
    \ cost; };\n    static constexpr auto none=std::numeric_limits<std::size_t>::max();\n\
    \    struct Node {\n        std::size_t begin,end,state,rule,left,right;\n   \
    \     bool terminal() const { return left==none; }\n    };\n\nprivate:\n    struct\
    \ Choice { Cost cost; std::size_t rule,split; };\n    std::size_t symbols_, side_;\n\
    \    std::vector<BinaryRule> binary_;\n    std::vector<std::optional<Choice>>\
    \ dp_;\n\n    std::size_t offset(std::size_t l,std::size_t r,std::size_t a) const\
    \ {\n        return (l*side_+r)*symbols_+a;\n    }\n    void check_range(std::size_t\
    \ l,std::size_t r,std::size_t a) const {\n        if (a>=symbols_ || l>r || r>=side_)\
    \ throw std::out_of_range(\"invalid grammar query\");\n    }\n    static Cost\
    \ add(Cost a,Cost b) {\n        constexpr auto lo=std::numeric_limits<Cost>::min(),\
    \ hi=std::numeric_limits<Cost>::max();\n        if ((b>0 && a>hi-b) || (b<0 &&\
    \ a<lo-b))\n            throw std::overflow_error(\"grammar derivation cost outside\
    \ int64\");\n        return a+b;\n    }\n    static Cost add_three(Cost a,Cost\
    \ b,Cost c) {\n        if ((a<0)==(b<0) && (a<0)!=(c<0)) std::swap(b,c);\n   \
    \     return add(add(a,b),c);\n    }\n    void improve(std::size_t l,std::size_t\
    \ r,std::size_t a,Choice x) {\n        auto& cell=dp_[offset(l,r,a)];\n      \
    \  if (!cell || x.cost<cell->cost) cell=x;\n    }\n    static std::vector<int>\
    \ bytes(std::string_view s) {\n        std::vector<int> a;\n        a.reserve(s.size());\n\
    \        for (unsigned char c:s) a.push_back(c);\n        return a;\n    }\n\n\
    public:\n    WeightedCykParser(std::size_t states,std::span<const int> text,\n\
    \                      std::span<const TerminalRule> terminal,std::span<const\
    \ BinaryRule> binary)\n        : symbols_(states),side_(text.size()+1),binary_(binary.begin(),binary.end())\
    \ {\n        if (!states || !side_) throw std::invalid_argument(\"invalid grammar\
    \ dimensions\");\n        auto state=[&](std::size_t a) {\n            if (a>=states)\
    \ throw std::invalid_argument(\"grammar state out of range\");\n        };\n \
    \       for (auto r:terminal) state(r.head);\n        for (auto r:binary_) { state(r.head);\
    \ state(r.left); state(r.right); }\n        if (side_>dp_.max_size()/states/side_)\n\
    \            throw std::length_error(\"grammar table too large\");\n        dp_.resize(side_*side_*states);\n\
    \        const auto n=text.size();\n        for (std::size_t i=0;i<n;++i)\n  \
    \          for (std::size_t j=0;j<terminal.size();++j) {\n                const\
    \ auto r=terminal[j];\n                if (text[i]==r.token) improve(i,i+1,r.head,{r.cost,j,none});\n\
    \            }\n        if (binary_.empty()) return;\n        for (std::size_t\
    \ len=2;len<=n;++len)\n            for (std::size_t l=0;l<=n-len;++l) {\n    \
    \            const auto r=l+len;\n                for (auto k=l+1;k<r;++k)\n \
    \                   for (std::size_t j=0;j<binary_.size();++j) {\n           \
    \             const auto b=binary_[j];\n                        const auto& x=dp_[offset(l,k,b.left)];\n\
    \                        const auto& y=dp_[offset(k,r,b.right)];\n           \
    \             if (x && y) improve(l,r,b.head,{add_three(x->cost,y->cost,b.cost),j,k});\n\
    \                    }\n            }\n    }\n    WeightedCykParser(std::size_t\
    \ states,std::string_view text,\n                      std::span<const TerminalRule>\
    \ terminal,std::span<const BinaryRule> binary)\n        : WeightedCykParser(states,std::span<const\
    \ int>(bytes(text)),terminal,binary) {}\n\n    std::optional<Cost> cost(std::size_t\
    \ l,std::size_t r,std::size_t state) const {\n        check_range(l,r,state);\n\
    \        const auto& c=dp_[offset(l,r,state)];\n        if (!c) return std::nullopt;\n\
    \        return c->cost;\n    }\n    std::optional<std::vector<Node>> parse(std::size_t\
    \ l,std::size_t r,std::size_t state) const {\n        if (!cost(l,r,state)) return\
    \ std::nullopt;\n        auto node=[&](std::size_t a,std::size_t b,std::size_t\
    \ s) {\n            return Node{a,b,s,dp_[offset(a,b,s)]->rule,none,none};\n \
    \       };\n        std::vector<Node> out{node(l,r,state)};\n        for (std::size_t\
    \ i=0;i<out.size();++i) {\n            const auto x=out[i];\n            const\
    \ auto c=*dp_[offset(x.begin,x.end,x.state)];\n            if (c.split==none)\
    \ continue;\n            const auto b=binary_[c.rule];\n            out[i].left=out.size();\
    \ out[i].right=out.size()+1;\n            out.push_back(node(x.begin,c.split,b.left));\n\
    \            out.push_back(node(c.split,x.end,b.right));\n        }\n        return\
    \ out;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WeightedCykParser.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WeightedCykParser.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass WeightedCykParser {\npublic:\n\
    \    using Cost=std::int64_t;\n    struct TerminalRule { std::size_t head; int\
    \ token; Cost cost; };\n    struct BinaryRule { std::size_t head,left,right; Cost\
    \ cost; };\n    static constexpr auto none=std::numeric_limits<std::size_t>::max();\n\
    \    struct Node {\n        std::size_t begin,end,state,rule,left,right;\n   \
    \     bool terminal() const { return left==none; }\n    };\n\nprivate:\n    struct\
    \ Choice { Cost cost; std::size_t rule,split; };\n    std::size_t symbols_, side_;\n\
    \    std::vector<BinaryRule> binary_;\n    std::vector<std::optional<Choice>>\
    \ dp_;\n\n    std::size_t offset(std::size_t l,std::size_t r,std::size_t a) const\
    \ {\n        return (l*side_+r)*symbols_+a;\n    }\n    void check_range(std::size_t\
    \ l,std::size_t r,std::size_t a) const {\n        if (a>=symbols_ || l>r || r>=side_)\
    \ throw std::out_of_range(\"invalid grammar query\");\n    }\n    static Cost\
    \ add(Cost a,Cost b) {\n        constexpr auto lo=std::numeric_limits<Cost>::min(),\
    \ hi=std::numeric_limits<Cost>::max();\n        if ((b>0 && a>hi-b) || (b<0 &&\
    \ a<lo-b))\n            throw std::overflow_error(\"grammar derivation cost outside\
    \ int64\");\n        return a+b;\n    }\n    static Cost add_three(Cost a,Cost\
    \ b,Cost c) {\n        if ((a<0)==(b<0) && (a<0)!=(c<0)) std::swap(b,c);\n   \
    \     return add(add(a,b),c);\n    }\n    void improve(std::size_t l,std::size_t\
    \ r,std::size_t a,Choice x) {\n        auto& cell=dp_[offset(l,r,a)];\n      \
    \  if (!cell || x.cost<cell->cost) cell=x;\n    }\n    static std::vector<int>\
    \ bytes(std::string_view s) {\n        std::vector<int> a;\n        a.reserve(s.size());\n\
    \        for (unsigned char c:s) a.push_back(c);\n        return a;\n    }\n\n\
    public:\n    WeightedCykParser(std::size_t states,std::span<const int> text,\n\
    \                      std::span<const TerminalRule> terminal,std::span<const\
    \ BinaryRule> binary)\n        : symbols_(states),side_(text.size()+1),binary_(binary.begin(),binary.end())\
    \ {\n        if (!states || !side_) throw std::invalid_argument(\"invalid grammar\
    \ dimensions\");\n        auto state=[&](std::size_t a) {\n            if (a>=states)\
    \ throw std::invalid_argument(\"grammar state out of range\");\n        };\n \
    \       for (auto r:terminal) state(r.head);\n        for (auto r:binary_) { state(r.head);\
    \ state(r.left); state(r.right); }\n        if (side_>dp_.max_size()/states/side_)\n\
    \            throw std::length_error(\"grammar table too large\");\n        dp_.resize(side_*side_*states);\n\
    \        const auto n=text.size();\n        for (std::size_t i=0;i<n;++i)\n  \
    \          for (std::size_t j=0;j<terminal.size();++j) {\n                const\
    \ auto r=terminal[j];\n                if (text[i]==r.token) improve(i,i+1,r.head,{r.cost,j,none});\n\
    \            }\n        if (binary_.empty()) return;\n        for (std::size_t\
    \ len=2;len<=n;++len)\n            for (std::size_t l=0;l<=n-len;++l) {\n    \
    \            const auto r=l+len;\n                for (auto k=l+1;k<r;++k)\n \
    \                   for (std::size_t j=0;j<binary_.size();++j) {\n           \
    \             const auto b=binary_[j];\n                        const auto& x=dp_[offset(l,k,b.left)];\n\
    \                        const auto& y=dp_[offset(k,r,b.right)];\n           \
    \             if (x && y) improve(l,r,b.head,{add_three(x->cost,y->cost,b.cost),j,k});\n\
    \                    }\n            }\n    }\n    WeightedCykParser(std::size_t\
    \ states,std::string_view text,\n                      std::span<const TerminalRule>\
    \ terminal,std::span<const BinaryRule> binary)\n        : WeightedCykParser(states,std::span<const\
    \ int>(bytes(text)),terminal,binary) {}\n\n    std::optional<Cost> cost(std::size_t\
    \ l,std::size_t r,std::size_t state) const {\n        check_range(l,r,state);\n\
    \        const auto& c=dp_[offset(l,r,state)];\n        if (!c) return std::nullopt;\n\
    \        return c->cost;\n    }\n    std::optional<std::vector<Node>> parse(std::size_t\
    \ l,std::size_t r,std::size_t state) const {\n        if (!cost(l,r,state)) return\
    \ std::nullopt;\n        auto node=[&](std::size_t a,std::size_t b,std::size_t\
    \ s) {\n            return Node{a,b,s,dp_[offset(a,b,s)]->rule,none,none};\n \
    \       };\n        std::vector<Node> out{node(l,r,state)};\n        for (std::size_t\
    \ i=0;i<out.size();++i) {\n            const auto x=out[i];\n            const\
    \ auto c=*dp_[offset(x.begin,x.end,x.state)];\n            if (c.split==none)\
    \ continue;\n            const auto b=binary_[c.rule];\n            out[i].left=out.size();\
    \ out[i].right=out.size()+1;\n            out.push_back(node(x.begin,c.split,b.left));\n\
    \            out.push_back(node(c.split,x.end,b.right));\n        }\n        return\
    \ out;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/WeightedCykParser.hpp
  requiredBy:
  - tests/daily_weighted_cyk_parser.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WeightedCykParser.hpp
layout: document
title: "\u4E8C\u5206\u6587\u6CD5\u306E\u6700\u5C0F\u30B3\u30B9\u30C8\u69CB\u6587\u89E3\
  \u6790"
---

## 問題

トークン列と、生成規則ごとにコストの付いた文脈自由文法が与えられる。指定した非終端記号から区間のトークン列を生成できるかを判定し、可能なら最小コストと構文木を求める。

## API

- `WeightedCykParser(states,text,terminal,binary)`：非終端記号は $[0,V)$ の整数で $V>0$。規則に範囲外の記号があれば `std::invalid_argument`。文字列の場合は各バイトを $[0,256)$ の整数とする。任意の `int` トークン列も渡せる。
- `TerminalRule{A,a,w}` は $A\to a$、`BinaryRule{A,B,C,w}` は $A\to BC$。空規則・単項の非終端規則は対象外。
- `cost(l,r,A)`：半開区間 $[l,r)$ の最小コスト。空区間も指定できるが、空規則がないので `std::nullopt`。その他の生成不能な区間も同様。
- `parse(l,r,A)`：最小コスト解のノード列を幅優先順（先頭が根）で返す。生成不能なら `std::nullopt`。各ノードの `rule` は、終端規則・二分規則それぞれの入力配列での 0-indexed 番号。`terminal()` が偽のノードの `left,right` は結果配列内の子の添字。
- コストは符号付き64ビット。前処理中、実際に比較する候補の3項の和が範囲外なら `std::overflow_error`。その候補が最適でない場合や、照会しない区間でも送出し得る。範囲外の状態や区間の照会は `std::out_of_range`。

~~~cpp
#include "daily/string/WeightedCykParser.hpp"
#include <cassert>
int main() {
    using P = eez::daily::WeightedCykParser;
    const P::TerminalRule terminal[] = { {1,'a',2}, {2,'b',3} };
    const P::BinaryRule binary[] = { {0,1,2,-1} };
    const P p(3,"ab",terminal,binary);
    assert(p.cost(0,2,0) == 4 && p.parse(0,2,0)->size() == 3);
}
~~~

## 計算量

列長 $N$、非終端記号数 $V$、終端規則数 $T$、二分規則数 $B$ に対して、
非空列の前処理時間 $O(N^2V+NT+N^3B)$、領域 $O(N^2V+B)$。空列では時間 $O(V+T+B)$、領域 $O(V+B)$。
コスト照会は $O(1)$、長さ $m$ の生成可能な区間の構文木は $2m-1$ ノードで、復元は $O(m)$。
