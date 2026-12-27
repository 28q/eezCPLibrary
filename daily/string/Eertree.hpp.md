---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/string/WeightedPalindromePartition.hpp
    title: "\u958B\u59CB\u4F4D\u7F6E\u306B\u8CBB\u7528\u304C\u3042\u308B\u56DE\u6587\
      \u5206\u5272"
  - icon: ':warning:'
    path: tests/daily_weighted_palindrome_partition.cpp
    title: tests/daily_weighted_palindrome_partition.cpp
  - icon: ':warning:'
    path: tests/eertree.cpp
    title: tests/eertree.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-string/yosupo-eertree.test.cpp
    title: verify/verify-yosupo-string/yosupo-eertree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/Eertree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/Eertree.hpp
  bundledCode: "#line 2 \"daily/string/Eertree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/Eertree.hpp.html\n\
    \n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass Eertree {\npublic:\n    static constexpr int odd_root=0, even_root=1;\n\
    \nprivate:\n    static constexpr int inf=std::numeric_limits<int>::max();\n  \
    \  using Parts=std::array<int,2>;\n    struct Node {\n        int len, suffix,\
    \ parent, diff=0, series=0, first=-1;\n        Parts best{inf,inf};\n    };\n\
    \    struct Edge { int to,next; char ch; };\n    std::vector<Node> nodes;\n  \
    \  std::vector<Edge> edges;\n    std::vector<char> text;\n    std::vector<Parts>\
    \ dp;\n    int last=even_root;\n\n    int next(int v,char c) const {\n       \
    \ for (int i=nodes[v].first;i!=-1;i=edges[i].next)\n            if (edges[i].ch==c)\
    \ return edges[i].to;\n        return -1;\n    }\n    int extendable(int v,int\
    \ i,char c) const {\n        for (;;) {\n            int j=i-1-nodes[v].len;\n\
    \            if (j>=0 && text[j]==c) return v;\n            v=nodes[v].suffix;\n\
    \        }\n    }\n\npublic:\n    explicit Eertree(std::size_t expected=0) {\n\
    \        if (expected>std::size_t(inf-2)) throw std::length_error(\"eertree length\"\
    );\n        nodes.reserve(expected+2);\n        edges.reserve(expected);\n   \
    \     text.reserve(expected);\n        dp.reserve(expected+1);\n        nodes.push_back(Node{-1,odd_root,odd_root});\n\
    \        nodes.push_back(Node{0,odd_root,even_root});\n        dp.push_back(Parts{0,inf});\n\
    \    }\n\n    // Append an English lowercase letter and return the longest suffix\
    \ ID.\n    int append(char c) {\n        if (c<'a' || c>'z') throw std::invalid_argument(\"\
    lowercase letter required\");\n        int i=int(text.size());\n        if (i>=inf-2)\
    \ throw std::length_error(\"eertree length\");\n        text.push_back(c);\n \
    \       int p=extendable(last,i,c);\n        int u=next(p,c);\n        if (u==-1)\
    \ {\n            int len=nodes[p].len+2;\n            int s=len==1 ? even_root\
    \ : next(extendable(nodes[p].suffix,i,c),c);\n            int diff=len-nodes[s].len;\n\
    \            int series=diff==nodes[s].diff?nodes[s].series:s;\n            u=int(nodes.size());\n\
    \            nodes.push_back(Node{len,s,p,diff,series});\n            const int\
    \ old=nodes[p].first;\n            nodes[p].first=int(edges.size());\n       \
    \     edges.push_back({u,old,c});\n        }\n        last=u;\n        Parts answer{inf,inf};\n\
    \        for (int v=last;nodes[v].len>0;v=nodes[v].series) {\n            auto&\
    \ node=nodes[v];\n            node.best=dp[i+1-(nodes[node.series].len+node.diff)];\n\
    \            const auto& suffix=nodes[node.suffix];\n            for (int parity=0;parity<2;++parity)\
    \ {\n                if (node.diff==suffix.diff)\n                    node.best[parity]=std::min(node.best[parity],suffix.best[parity]);\n\
    \                if (node.best[parity]!=inf)\n                    answer[parity^1]=std::min(answer[parity^1],node.best[parity]+1);\n\
    \            }\n        }\n        dp.push_back(answer);\n        return last;\n\
    \    }\n    int size() const { return int(text.size()); }\n    int distinct_count()\
    \ const { return int(nodes.size())-2; }\n    int longest_suffix() const { return\
    \ last; }\n    int length(int id) const { return nodes.at(id).len; }\n    int\
    \ parent(int id) const { return nodes.at(id).parent; }\n    int suffix_link(int\
    \ id) const { return nodes.at(id).suffix; }\n\n    std::optional<int> min_parts(int\
    \ prefix,int parity) const {\n        int x=dp.at(prefix).at(parity);\n      \
    \  if (x==inf) return std::nullopt;\n        return x;\n    }\n    bool factorable(int\
    \ prefix,int k) const {\n        const auto& p=dp.at(prefix);\n        return\
    \ 0<=k && k<=prefix && p[k%2]<=k;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/Eertree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/Eertree.hpp.html\n\n#include\
    \ <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass Eertree {\npublic:\n    static constexpr int odd_root=0, even_root=1;\n\
    \nprivate:\n    static constexpr int inf=std::numeric_limits<int>::max();\n  \
    \  using Parts=std::array<int,2>;\n    struct Node {\n        int len, suffix,\
    \ parent, diff=0, series=0, first=-1;\n        Parts best{inf,inf};\n    };\n\
    \    struct Edge { int to,next; char ch; };\n    std::vector<Node> nodes;\n  \
    \  std::vector<Edge> edges;\n    std::vector<char> text;\n    std::vector<Parts>\
    \ dp;\n    int last=even_root;\n\n    int next(int v,char c) const {\n       \
    \ for (int i=nodes[v].first;i!=-1;i=edges[i].next)\n            if (edges[i].ch==c)\
    \ return edges[i].to;\n        return -1;\n    }\n    int extendable(int v,int\
    \ i,char c) const {\n        for (;;) {\n            int j=i-1-nodes[v].len;\n\
    \            if (j>=0 && text[j]==c) return v;\n            v=nodes[v].suffix;\n\
    \        }\n    }\n\npublic:\n    explicit Eertree(std::size_t expected=0) {\n\
    \        if (expected>std::size_t(inf-2)) throw std::length_error(\"eertree length\"\
    );\n        nodes.reserve(expected+2);\n        edges.reserve(expected);\n   \
    \     text.reserve(expected);\n        dp.reserve(expected+1);\n        nodes.push_back(Node{-1,odd_root,odd_root});\n\
    \        nodes.push_back(Node{0,odd_root,even_root});\n        dp.push_back(Parts{0,inf});\n\
    \    }\n\n    // Append an English lowercase letter and return the longest suffix\
    \ ID.\n    int append(char c) {\n        if (c<'a' || c>'z') throw std::invalid_argument(\"\
    lowercase letter required\");\n        int i=int(text.size());\n        if (i>=inf-2)\
    \ throw std::length_error(\"eertree length\");\n        text.push_back(c);\n \
    \       int p=extendable(last,i,c);\n        int u=next(p,c);\n        if (u==-1)\
    \ {\n            int len=nodes[p].len+2;\n            int s=len==1 ? even_root\
    \ : next(extendable(nodes[p].suffix,i,c),c);\n            int diff=len-nodes[s].len;\n\
    \            int series=diff==nodes[s].diff?nodes[s].series:s;\n            u=int(nodes.size());\n\
    \            nodes.push_back(Node{len,s,p,diff,series});\n            const int\
    \ old=nodes[p].first;\n            nodes[p].first=int(edges.size());\n       \
    \     edges.push_back({u,old,c});\n        }\n        last=u;\n        Parts answer{inf,inf};\n\
    \        for (int v=last;nodes[v].len>0;v=nodes[v].series) {\n            auto&\
    \ node=nodes[v];\n            node.best=dp[i+1-(nodes[node.series].len+node.diff)];\n\
    \            const auto& suffix=nodes[node.suffix];\n            for (int parity=0;parity<2;++parity)\
    \ {\n                if (node.diff==suffix.diff)\n                    node.best[parity]=std::min(node.best[parity],suffix.best[parity]);\n\
    \                if (node.best[parity]!=inf)\n                    answer[parity^1]=std::min(answer[parity^1],node.best[parity]+1);\n\
    \            }\n        }\n        dp.push_back(answer);\n        return last;\n\
    \    }\n    int size() const { return int(text.size()); }\n    int distinct_count()\
    \ const { return int(nodes.size())-2; }\n    int longest_suffix() const { return\
    \ last; }\n    int length(int id) const { return nodes.at(id).len; }\n    int\
    \ parent(int id) const { return nodes.at(id).parent; }\n    int suffix_link(int\
    \ id) const { return nodes.at(id).suffix; }\n\n    std::optional<int> min_parts(int\
    \ prefix,int parity) const {\n        int x=dp.at(prefix).at(parity);\n      \
    \  if (x==inf) return std::nullopt;\n        return x;\n    }\n    bool factorable(int\
    \ prefix,int k) const {\n        const auto& p=dp.at(prefix);\n        return\
    \ 0<=k && k<=prefix && p[k%2]<=k;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/Eertree.hpp
  requiredBy:
  - daily/string/WeightedPalindromePartition.hpp
  - tests/daily_weighted_palindrome_partition.cpp
  - tests/eertree.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-string/yosupo-eertree.test.cpp
documentation_of: daily/string/Eertree.hpp
layout: document
title: "\u56DE\u6587\u6728\u3068\u56DE\u6587\u5206\u5272 (Eertree)"
---

英小文字を末尾に1文字ずつ追加する列に対して、現在の最長回文接尾辞と、異なる非空回文の個数を求める。各接頭辞を非空の回文で分割するとき、偶数個・奇数個それぞれの最小個数と、ちょうど $k$ 個に分けられるかも求める。

```cpp
#include "daily/string/Eertree.hpp"

int main() {
    eez::daily::Eertree e(3);
    e.append('a');
    e.append('b');
    e.append('a');
    if (e.min_parts(3, 1) != 1 || e.factorable(3, 2)) return 1;
    return !e.factorable(3, 3);
}
```

## API

型名は `eez::daily::Eertree` です。対象は英小文字 `a`〜`z` で、
登録できない文字は `std::invalid_argument` を送出します。

- `Eertree(std::size_t expected=0)`: 空文字列で初期化します。
  文字数の見積もりを渡すと内部領域を予約します。
  見積もりは容量の予約だけで、予約を超える追加もできる。ただし、見積もりと追加後の長さは `INT_MAX - 2` 以下（超過は `std::length_error`）。
- `int append(char c)`: 末尾に c を加え、最長回文接尾辞の ID を返します。
- `int size() const` / `int distinct_count() const`:
  現在の文字数 / 空でない異なる回文部分文字列の個数です。
- `int longest_suffix() const`: 現在の最長回文接尾辞の ID。
  空文字列では `even_root` です。
- `int length(int id) const` / `int parent(int id) const` /
  `int suffix_link(int id) const`: ID に対応する長さ、両端を取り除いた親、
  真に短い最長回文接尾辞へのリンクです。長さ 1 の親は `odd_root` です。
- `std::optional<int> min_parts(int prefix, int parity) const`:
  長さ prefix の接頭辞を非空回文に分割するとき、
  偶数（0）または奇数（1）個に限定した最小個数です。
  不可能なら `std::nullopt` を返します。
- `bool factorable(int prefix, int k) const`: 指定の接頭辞を
  ちょうど $k$ 個の非空回文に分割できるかを返す。正しい接頭辞長に対して $k<0$ または $k>\mathrm{prefix}$ は偽。分割位置を復元する API ではない。

特殊ノードは長さ -1 の `odd_root = 0`、長さ 0 の `even_root = 1` です。
各根の親は自身で、リンクはどちらも奇数根です。
通常の ID は最初の出現順に 2 から割り当て、一度決まると変更しません。
空接頭辞は 0 個にだけ分割できます。不正な ID・接頭辞長・偶奇は
`std::out_of_range` を送出します。

同じ長さ差の接尾辞リンクを series link でまとめ、
各グループの分割遷移の最小値を再利用します。
系列リンクについては [Rubinchik・Shur の論文 §4.1](https://arxiv.org/abs/1506.04862) を参照してください。
長さ 3 以上の回文から両端を外すと、分割数を 2 増やせます。
長さ 1 と 2 だけになっても、長さ 2 の回文を二つ選んで割れば 2 増やせます。
そのため同じ偶奇の最小個数以上、接頭辞長以下の個数はすべて実現できます。

最終長 $N\ge2$ まで末尾追加する全体の時間は $O(N\log N)$（各追加の最悪上界ではない）、使用要素数は $O(N)$。予約の見積もりが大きければ確保容量にも反映される。構築済み接頭辞の照会は $O(1)$。
C++20 で動作し、SIMD は不要です。
