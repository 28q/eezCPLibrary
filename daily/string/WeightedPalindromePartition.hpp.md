---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/Eertree.hpp
    title: "\u56DE\u6587\u6728\u3068\u56DE\u6587\u5206\u5272 (Eertree)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_weighted_palindrome_partition.cpp
    title: tests/daily_weighted_palindrome_partition.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WeightedPalindromePartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WeightedPalindromePartition.hpp
  bundledCode: "#line 2 \"daily/string/WeightedPalindromePartition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WeightedPalindromePartition.hpp.html\n\
    #line 2 \"daily/string/Eertree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/Eertree.hpp.html\n\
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
    \ 0<=k && k<=prefix && p[k%2]<=k;\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 6 \"daily/string/WeightedPalindromePartition.hpp\"\n#include <cstdint>\n#line\
    \ 9 \"daily/string/WeightedPalindromePartition.hpp\"\n#include <span>\n#line 11\
    \ \"daily/string/WeightedPalindromePartition.hpp\"\n#include <string_view>\n#line\
    \ 13 \"daily/string/WeightedPalindromePartition.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct WeightedPalindromePartition {\n    std::int64_t cost;\n    std::vector<std::size_t>\
    \ boundaries;\n};\n\ninline std::optional<WeightedPalindromePartition>\nweighted_palindrome_partition(std::string_view\
    \ text,\n                              std::span<const std::optional<std::int64_t>>\
    \ start_cost) {\n    if (text.size() != start_cost.size())\n        throw std::invalid_argument(\"\
    weighted palindrome partition cost length mismatch\");\n    if (text.size() >\
    \ 9000000)\n        throw std::length_error(\"weighted palindrome partition length\
    \ limit\");\n    constexpr auto limit = 1000000000000LL;\n    constexpr auto inf\
    \ = std::numeric_limits<std::int64_t>::max();\n    for (std::size_t i = 0; i <\
    \ text.size(); ++i) {\n        const auto c = start_cost[i];\n        if (text[i]\
    \ < 'a' || text[i] > 'z' || (c && (*c < -limit || *c > limit)))\n            throw\
    \ std::invalid_argument(\"weighted palindrome partition requires lowercase and\
    \ bounded costs\");\n    }\n    if (text.empty()) return WeightedPalindromePartition{0,\
    \ {0}};\n    if (!start_cost[0]) return std::nullopt;\n    const int n = static_cast<int>(text.size());\n\
    \    Eertree tree(text.size());\n    struct Choice { std::int64_t cost = inf;\
    \ int start = -1; };\n    struct Series { int diff = 0, next = 0; Choice best;\
    \ };\n    std::vector<Series> meta(2);\n    std::vector<std::int64_t> ready(n,inf);\n\
    \    std::vector<int> parents(n+1,-1);\n    ready[0] = *start_cost[0];\n    std::int64_t\
    \ cost = inf;\n    const auto improve = [](Choice& dst, Choice src) {\n      \
    \  if (src.cost < dst.cost || (src.cost == dst.cost && src.start < dst.start))\
    \ dst = src;\n    };\n\n    for (int r = 1; r <= n; ++r) {\n        const int\
    \ last = tree.append(text[r-1]);\n        if (std::size_t(last) == meta.size())\
    \ {\n            const int s = tree.suffix_link(last), d = tree.length(last) -\
    \ tree.length(s);\n            meta.push_back({d, d == meta[s].diff ? meta[s].next\
    \ : s, {}});\n        }\n        Choice answer;\n        for (int v = last; tree.length(v)\
    \ > 0; v = meta[v].next) {\n            auto& series = meta[v];\n            const\
    \ int start = r - tree.length(series.next) - series.diff;\n            series.best\
    \ = ready[start] == inf ? Choice{} : Choice{ready[start], start};\n          \
    \  const auto& suff = meta[tree.suffix_link(v)];\n            // This same-difference\
    \ cache represents shifted suffix lengths at the\n            // current endpoint;\
    \ their left endpoints (and costs) have not changed.\n            if (series.diff\
    \ == suff.diff) improve(series.best,suff.best);\n            improve(answer,series.best);\n\
    \        }\n        cost = answer.cost;\n        parents[r] = answer.start;\n\
    \        if (r < n && cost != inf && start_cost[r]) ready[r] = cost + *start_cost[r];\n\
    \    }\n    if (cost == inf) return std::nullopt;\n    WeightedPalindromePartition\
    \ out{cost,{text.size()}};\n    for (int r = n; r != 0;)\n        out.boundaries.push_back(static_cast<std::size_t>(r\
    \ = parents[r]));\n    std::reverse(out.boundaries.begin(),out.boundaries.end());\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WeightedPalindromePartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WeightedPalindromePartition.hpp.html\n\
    #include \"Eertree.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <string_view>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct\
    \ WeightedPalindromePartition {\n    std::int64_t cost;\n    std::vector<std::size_t>\
    \ boundaries;\n};\n\ninline std::optional<WeightedPalindromePartition>\nweighted_palindrome_partition(std::string_view\
    \ text,\n                              std::span<const std::optional<std::int64_t>>\
    \ start_cost) {\n    if (text.size() != start_cost.size())\n        throw std::invalid_argument(\"\
    weighted palindrome partition cost length mismatch\");\n    if (text.size() >\
    \ 9000000)\n        throw std::length_error(\"weighted palindrome partition length\
    \ limit\");\n    constexpr auto limit = 1000000000000LL;\n    constexpr auto inf\
    \ = std::numeric_limits<std::int64_t>::max();\n    for (std::size_t i = 0; i <\
    \ text.size(); ++i) {\n        const auto c = start_cost[i];\n        if (text[i]\
    \ < 'a' || text[i] > 'z' || (c && (*c < -limit || *c > limit)))\n            throw\
    \ std::invalid_argument(\"weighted palindrome partition requires lowercase and\
    \ bounded costs\");\n    }\n    if (text.empty()) return WeightedPalindromePartition{0,\
    \ {0}};\n    if (!start_cost[0]) return std::nullopt;\n    const int n = static_cast<int>(text.size());\n\
    \    Eertree tree(text.size());\n    struct Choice { std::int64_t cost = inf;\
    \ int start = -1; };\n    struct Series { int diff = 0, next = 0; Choice best;\
    \ };\n    std::vector<Series> meta(2);\n    std::vector<std::int64_t> ready(n,inf);\n\
    \    std::vector<int> parents(n+1,-1);\n    ready[0] = *start_cost[0];\n    std::int64_t\
    \ cost = inf;\n    const auto improve = [](Choice& dst, Choice src) {\n      \
    \  if (src.cost < dst.cost || (src.cost == dst.cost && src.start < dst.start))\
    \ dst = src;\n    };\n\n    for (int r = 1; r <= n; ++r) {\n        const int\
    \ last = tree.append(text[r-1]);\n        if (std::size_t(last) == meta.size())\
    \ {\n            const int s = tree.suffix_link(last), d = tree.length(last) -\
    \ tree.length(s);\n            meta.push_back({d, d == meta[s].diff ? meta[s].next\
    \ : s, {}});\n        }\n        Choice answer;\n        for (int v = last; tree.length(v)\
    \ > 0; v = meta[v].next) {\n            auto& series = meta[v];\n            const\
    \ int start = r - tree.length(series.next) - series.diff;\n            series.best\
    \ = ready[start] == inf ? Choice{} : Choice{ready[start], start};\n          \
    \  const auto& suff = meta[tree.suffix_link(v)];\n            // This same-difference\
    \ cache represents shifted suffix lengths at the\n            // current endpoint;\
    \ their left endpoints (and costs) have not changed.\n            if (series.diff\
    \ == suff.diff) improve(series.best,suff.best);\n            improve(answer,series.best);\n\
    \        }\n        cost = answer.cost;\n        parents[r] = answer.start;\n\
    \        if (r < n && cost != inf && start_cost[r]) ready[r] = cost + *start_cost[r];\n\
    \    }\n    if (cost == inf) return std::nullopt;\n    WeightedPalindromePartition\
    \ out{cost,{text.size()}};\n    for (int r = n; r != 0;)\n        out.boundaries.push_back(static_cast<std::size_t>(r\
    \ = parents[r]));\n    std::reverse(out.boundaries.begin(),out.boundaries.end());\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/Eertree.hpp
  isVerificationFile: false
  path: daily/string/WeightedPalindromePartition.hpp
  requiredBy:
  - tests/daily_weighted_palindrome_partition.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WeightedPalindromePartition.hpp
layout: document
title: "\u958B\u59CB\u4F4D\u7F6E\u306B\u8CBB\u7528\u304C\u3042\u308B\u56DE\u6587\u5206\
  \u5272"
---

## 問題

小文字英字列 $S$ と各位置で区間を開始する費用・可否に対して、$S$ を空でない回文の連続区間に分割する最小費用と、分割の一例を求める。

## API

- `eez::daily::weighted_palindrome_partition(text,start_cost)`：ASCIIの `a` から `z` だけの `string_view` と、同じ長さの `span<const optional<int64_t>>` を渡す。
- `start_cost[i]` は区間の左端が $i$ のときの費用。`nullopt` はその位置からの区間開始を禁止する。先頭0も費用に含み、末尾 $N$ は費用を持たない。
- 解があれば `WeightedPalindromePartition{cost,boundaries}`。境界列は0と $N$ を含む昇順で、隣り合う境界から半開区間を得る。解がなければ `nullopt`。空列は費用0、境界は0のみ。
- 負の費用も許す。先頭の開始を禁止すると、空でない文字列に解はない。費用は $[-10^{12},10^{12}]$。文字種・費用・配列長が不正なら `invalid_argument`、文字列長が $9\times10^6$ を超えると `length_error`。

~~~cpp
#include "daily/string/WeightedPalindromePartition.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::optional<std::int64_t> costs[]{0, std::nullopt, 7, -2};
    const auto res = weighted_palindrome_partition("abba",costs);
    assert(res && res->cost == 0 && res->boundaries.size() == 2);
}
~~~

## 計算量

接頭辞から次の区間を始める最小費用を保持する。回文木の series link で、末尾回文の長さが等差になるまとまりごとに候補を集約する。
費用は左端だけで決まるので、同じ左端を表すキャッシュを再利用できる。

長さ $N$ に対して時間 $O(N\log N)$、領域 $O(N)$。$N\le1$ の場合は定数時間。

## 検証問題

- [LeetCode 132: Palindrome Partitioning II](https://leetcode.com/problems/palindrome-partitioning-ii/)（先頭の費用0、他の費用1）
