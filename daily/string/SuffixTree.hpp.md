---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/string/NamedWordPrefixesAndBoundaryPlans.hpp
    title: "\u63A5\u982D\u8F9E\u3078\u306E\u5358\u5C04\u5272\u5F53\u30FB\u4E00\u81F4\
      \u9806\u5E8F\u30FB\u51FA\u73FE\u983B\u5EA6\u306E\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/string/NestedWordOperationsAndSubsequenceClasses.hpp
    title: "\u5165\u308C\u5B50\u306E\u6587\u5B57\u4EA4\u63DB\u30FB\u90E8\u5206\u5217\
      \u306E\u4E00\u610F\u6027\u30FB\u518D\u5E30\u8A9E\u306E\u64CD\u4F5C"
  - icon: ':warning:'
    path: daily/string/ShortestAbsentSubstring.hpp
    title: "\u9023\u7D9A\u90E8\u5206\u6587\u5B57\u5217\u3068\u3057\u3066\u73FE\u308C\
      \u306A\u3044\u6700\u77ED\u8A9E"
  - icon: ':warning:'
    path: tests/daily_text_dynamic_dictionary_and_abbreviation.cpp
    title: tests/daily_text_dynamic_dictionary_and_abbreviation.cpp
  - icon: ':warning:'
    path: tests/daily_text_indices.cpp
    title: tests/daily_text_indices.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_34.cpp
    title: tests/sequence_text2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_34_samples.cpp
    title: tests/sequence_text2_34_samples.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_43.cpp
    title: tests/sequence_text2_43.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_43_samples.cpp
    title: tests/sequence_text2_43_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/SuffixTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/SuffixTree.hpp
  bundledCode: "#line 2 \"daily/string/SuffixTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SuffixTree.hpp.html\n\
    #line 2 \"daily/string/SuffixIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html\n\
    \n#include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass SuffixIndex {\n    static constexpr int block=64;\n\
    \    std::vector<int> sa_,rank_,lcp_;\n    std::vector<std::uint64_t> masks;\n\
    \    std::vector<std::vector<int>> top;\n\n    static int checked_size(std::size_t\
    \ n) {\n        if(n>=std::size_t(std::numeric_limits<int>::max()))\n        \
    \    throw std::length_error(\"suffix index too large\");\n        return int(n);\n\
    \    }\n    int partial(int l,int r) const {\n        const auto mask=masks[r]\
    \ & (~std::uint64_t(0) << (l%block));\n        return lcp_[r-r%block+std::countr_zero(mask)];\n\
    \    }\n    int range_min(int l,int r) const {\n        int a=l/block,b=r/block;\n\
    \        if(a==b) return partial(l,r);\n        int ans=std::min(partial(l,(a+1)*block-1),partial(b*block,r));\n\
    \        if(a+1<b) {\n            int k=std::bit_width(unsigned(b-a-1))-1;\n \
    \           ans=std::min({ans,top[k][a+1],top[k][b-(1<<k)]});\n        }\n   \
    \     return ans;\n    }\n    void build(const std::vector<int>& symbols,int alphabet)\
    \ {\n        const int n=int(symbols.size());\n        if(!n) return;\n      \
    \  sa_.resize(n);\n        rank_.resize(n);\n        {\n            std::vector<int>\
    \ tmp(n),new_rank(n),count(std::max(n,alphabet));\n            auto sort_by=[&](const\
    \ std::vector<int>& key,int classes) {\n                std::fill_n(count.begin(),classes,0);\n\
    \                for(int x:tmp) ++count[key[x]];\n                int sum=0;\n\
    \                for(int k=0;k<classes;++k) {\n                    int x=count[k];\
    \ count[k]=sum; sum+=x;\n                }\n                for(int x:tmp) sa_[count[key[x]]++]=x;\n\
    \            };\n            std::iota(tmp.begin(),tmp.end(),0);\n           \
    \ sort_by(symbols,alphabet);\n            int classes=1;\n            rank_[sa_[0]]=0;\n\
    \            for(int i=1;i<n;++i) {\n                classes+=symbols[sa_[i]]!=symbols[sa_[i-1]];\n\
    \                rank_[sa_[i]]=classes-1;\n            }\n            for(int\
    \ len=1;len<n && classes<n;) {\n                // Sort by the second half using\
    \ the previous suffix order.\n                int k=0;\n                for(int\
    \ x=n-len;x<n;++x) tmp[k++]=x;\n                for(int x:sa_) if(x>=len) tmp[k++]=x-len;\n\
    \                sort_by(rank_,classes);\n                auto second=[&](int\
    \ x){return x<n-len ? rank_[x+len] : -1;};\n                classes=1;\n     \
    \           new_rank[sa_[0]]=0;\n                for(int i=1;i<n;++i) {\n    \
    \                int x=sa_[i],y=sa_[i-1];\n                    classes+=rank_[x]!=rank_[y]\
    \ || second(x)!=second(y);\n                    new_rank[x]=classes-1;\n     \
    \           }\n                rank_.swap(new_rank);\n                if(len>=n-len)\
    \ break;\n                len*=2;\n            }\n        }\n        lcp_.resize(n-1);\n\
    \        for(int i=0,k=0;i<n;++i) {\n            int r=rank_[i];\n           \
    \ if(!r) { k=0; continue; }\n            int j=sa_[r-1];\n            while(k<n-i\
    \ && k<n-j && symbols[i+k]==symbols[j+k]) ++k;\n            lcp_[r-1]=k;\n   \
    \         if(k) --k;\n        }\n\n        const int m=n-1;\n        masks.resize(m);\n\
    \        std::vector<int> bottom;\n        for(int l=0;l<m;) {\n            int\
    \ end=l+std::min(block,m-l);\n            std::uint64_t stack=0;\n           \
    \ for(int i=l;i<end;++i) {\n                while(stack) {\n                 \
    \   int j=std::bit_width(stack)-1;\n                    if(lcp_[l+j]<lcp_[i])\
    \ break;\n                    stack^=std::uint64_t(1)<<j;\n                }\n\
    \                stack|=std::uint64_t(1)<<(i-l);\n                masks[i]=stack;\n\
    \            }\n            bottom.push_back(partial(l,end-1));\n            l=end;\n\
    \        }\n        if(bottom.empty()) return;\n        int blocks=int(bottom.size());\n\
    \        top.push_back(std::move(bottom));\n        for(int h=1;h<=blocks/2;h*=2)\
    \ {\n            const auto& prev=top.back();\n            std::vector<int> row(blocks-2*h+1);\n\
    \            for(int i=0;i<int(row.size());++i) row[i]=std::min(prev[i],prev[i+h]);\n\
    \            top.push_back(std::move(row));\n        }\n    }\n    void check_pos(int\
    \ x) const {\n        if(x<0 || x>size()) throw std::out_of_range(\"invalid suffix\
    \ position\");\n    }\n\npublic:\n    explicit SuffixIndex(std::string_view s,bool\
    \ descending=false) {\n        const int n=checked_size(s.size());\n        std::vector<int>\
    \ key(n);\n        for(int i=0;i<n;++i) {\n            int x=static_cast<unsigned\
    \ char>(s[i]);\n            key[i]=descending?255-x:x;\n        }\n        build(key,256);\n\
    \    }\n    template<std::integral I,std::size_t E>\n    explicit SuffixIndex(std::span<I,E>\
    \ s,bool descending=false) {\n        const int n=checked_size(s.size());\n  \
    \      std::vector<int> ids(n), key(n);\n        std::iota(ids.begin(),ids.end(),0);\n\
    \        std::sort(ids.begin(),ids.end(),[&](int a,int b) {\n            return\
    \ descending?s[b]<s[a]:s[a]<s[b];\n        });\n        int classes=0;\n     \
    \   for(int j=0;j<n;++j) {\n            if(j==0 || s[ids[j]]!=s[ids[j-1]]) ++classes;\n\
    \            key[ids[j]]=classes-1;\n        }\n        build(key,classes);\n\
    \    }\n\n    int size() const { return int(sa_.size()); }\n    std::span<const\
    \ int> suffix_array() const { return sa_; }\n    std::span<const int> inverse_ranks()\
    \ const { return rank_; }\n    // adjacent_lcp()[i] = LCP of suffix_array()[i]\
    \ and suffix_array()[i+1].\n    std::span<const int> adjacent_lcp() const { return\
    \ lcp_; }\n\n    int rank(int i) const { check_pos(i); return i==size()?-1:rank_[i];\
    \ }\n    int lce(int x,int y) const {\n        check_pos(x); check_pos(y);\n \
    \       if(x==size() || y==size()) return 0;\n        if(x==y) return size()-x;\n\
    \        int a=rank_[x],b=rank_[y];\n        if(a>b) std::swap(a,b);\n       \
    \ return range_min(a,b-1);\n    }\n    // Return -1, 0, +1 for lexicographic comparison\
    \ of [l,r) and [a,b).\n    int compare(int l,int r,int a,int b) const {\n    \
    \    check_pos(l); check_pos(r); check_pos(a); check_pos(b);\n        if(l>r ||\
    \ a>b) throw std::out_of_range(\"inverted substring range\");\n        int x=r-l,y=b-a;\n\
    \        if(lce(l,a)>=std::min(x,y)) return (x>y)-(x<y);\n        return rank_[l]<rank_[a]?-1:1;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 13 \"daily/string/SuffixTree.hpp\"\
    \n\nnamespace eez::daily {\n\nclass SuffixTree {\npublic:\n    struct Node {\n\
    \        int parent, depth, edge_begin, suffix_start, rank_begin, rank_end;\n\
    \        std::vector<int> children;\n    };\nprivate:\n    std::vector<Node> nodes_;\n\
    \    std::vector<int> sa_, terminal_;\n    static int checked_size(std::size_t\
    \ n) {\n        if (n > std::size_t(std::numeric_limits<int>::max() / 2 - 1))\n\
    \            throw std::length_error(\"suffix tree too large\");\n        return\
    \ int(n);\n    }\n    void build(const SuffixIndex& index, int n) {\n        sa_.reserve(std::size_t(n)\
    \ + 1);\n        sa_.push_back(n);\n        const auto nonempty = index.suffix_array(),\
    \ lcp = index.adjacent_lcp();\n        sa_.insert(sa_.end(), nonempty.begin(),\
    \ nonempty.end());\n        terminal_.resize(std::size_t(n) + 1);\n        nodes_.push_back({-1,\
    \ 0, 0, n, 0, 1, {}});\n        terminal_[n] = 0;\n        std::vector<int> path{0};\n\
    \        for (int rank = 1; rank <= n; ++rank) {\n            const int common\
    \ = rank >= 2 ? lcp[rank - 2] : 0;\n            while (nodes_[path.back()].depth\
    \ > common) path.pop_back();\n            int p = path.back();\n            if\
    \ (nodes_[p].depth < common) {\n                const int child = nodes_[p].children.back(),\
    \ mid = int(nodes_.size());\n                const int edge = nodes_[child].edge_begin,\
    \ offset = common - nodes_[p].depth;\n                nodes_[p].children.back()\
    \ = mid;\n                nodes_[child].parent = mid;\n                nodes_[child].edge_begin\
    \ += offset;\n                nodes_.push_back({p, common, edge, -1, n + 1, 0,\
    \ {child}});\n                p = mid;\n                path.push_back(mid);\n\
    \            }\n            const int start = sa_[rank], leaf = int(nodes_.size());\n\
    \            const int edge = start + nodes_[p].depth;\n            nodes_[p].children.push_back(leaf);\n\
    \            nodes_.push_back({p, n - start, edge, start, rank, rank + 1, {}});\n\
    \            path.push_back(leaf);\n            terminal_[start] = leaf;\n   \
    \     }\n        std::vector<int> order{0};\n        for (std::size_t p = 0; p\
    \ < order.size(); ++p)\n            for (int child : nodes_[order[p]].children)\
    \ order.push_back(child);\n        for (std::size_t i = order.size(); i > 1; --i)\
    \ {\n            const auto& node = nodes_[order[i - 1]];\n            auto& parent\
    \ = nodes_[node.parent];\n            parent.rank_begin = std::min(parent.rank_begin,\
    \ node.rank_begin);\n            parent.rank_end = std::max(parent.rank_end, node.rank_end);\n\
    \        }\n    }\npublic:\n    explicit SuffixTree(std::string_view s) {\n  \
    \      const int n = checked_size(s.size());\n        build(SuffixIndex(s), n);\n\
    \    }\n    template<std::integral T, std::size_t E>\n    explicit SuffixTree(std::span<T,\
    \ E> s) {\n        const int n = checked_size(s.size());\n        build(SuffixIndex(s),\
    \ n);\n    }\n    std::span<const Node> nodes() const { return nodes_; }\n   \
    \ std::span<const int> suffix_array() const { return sa_; }\n    int suffix_node(int\
    \ pos) const { return terminal_.at(pos); }\n    std::pair<int, int> edge(int v)\
    \ const {\n        const auto& x = nodes_.at(v);\n        if (v == 0) return {0,\
    \ 0};\n        return {x.edge_begin, x.edge_begin + (x.depth - nodes_[x.parent].depth)};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/SuffixTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/SuffixTree.hpp.html\n#include\
    \ \"SuffixIndex.hpp\"\n#include <algorithm>\n#include <concepts>\n#include <cstddef>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass SuffixTree\
    \ {\npublic:\n    struct Node {\n        int parent, depth, edge_begin, suffix_start,\
    \ rank_begin, rank_end;\n        std::vector<int> children;\n    };\nprivate:\n\
    \    std::vector<Node> nodes_;\n    std::vector<int> sa_, terminal_;\n    static\
    \ int checked_size(std::size_t n) {\n        if (n > std::size_t(std::numeric_limits<int>::max()\
    \ / 2 - 1))\n            throw std::length_error(\"suffix tree too large\");\n\
    \        return int(n);\n    }\n    void build(const SuffixIndex& index, int n)\
    \ {\n        sa_.reserve(std::size_t(n) + 1);\n        sa_.push_back(n);\n   \
    \     const auto nonempty = index.suffix_array(), lcp = index.adjacent_lcp();\n\
    \        sa_.insert(sa_.end(), nonempty.begin(), nonempty.end());\n        terminal_.resize(std::size_t(n)\
    \ + 1);\n        nodes_.push_back({-1, 0, 0, n, 0, 1, {}});\n        terminal_[n]\
    \ = 0;\n        std::vector<int> path{0};\n        for (int rank = 1; rank <=\
    \ n; ++rank) {\n            const int common = rank >= 2 ? lcp[rank - 2] : 0;\n\
    \            while (nodes_[path.back()].depth > common) path.pop_back();\n   \
    \         int p = path.back();\n            if (nodes_[p].depth < common) {\n\
    \                const int child = nodes_[p].children.back(), mid = int(nodes_.size());\n\
    \                const int edge = nodes_[child].edge_begin, offset = common -\
    \ nodes_[p].depth;\n                nodes_[p].children.back() = mid;\n       \
    \         nodes_[child].parent = mid;\n                nodes_[child].edge_begin\
    \ += offset;\n                nodes_.push_back({p, common, edge, -1, n + 1, 0,\
    \ {child}});\n                p = mid;\n                path.push_back(mid);\n\
    \            }\n            const int start = sa_[rank], leaf = int(nodes_.size());\n\
    \            const int edge = start + nodes_[p].depth;\n            nodes_[p].children.push_back(leaf);\n\
    \            nodes_.push_back({p, n - start, edge, start, rank, rank + 1, {}});\n\
    \            path.push_back(leaf);\n            terminal_[start] = leaf;\n   \
    \     }\n        std::vector<int> order{0};\n        for (std::size_t p = 0; p\
    \ < order.size(); ++p)\n            for (int child : nodes_[order[p]].children)\
    \ order.push_back(child);\n        for (std::size_t i = order.size(); i > 1; --i)\
    \ {\n            const auto& node = nodes_[order[i - 1]];\n            auto& parent\
    \ = nodes_[node.parent];\n            parent.rank_begin = std::min(parent.rank_begin,\
    \ node.rank_begin);\n            parent.rank_end = std::max(parent.rank_end, node.rank_end);\n\
    \        }\n    }\npublic:\n    explicit SuffixTree(std::string_view s) {\n  \
    \      const int n = checked_size(s.size());\n        build(SuffixIndex(s), n);\n\
    \    }\n    template<std::integral T, std::size_t E>\n    explicit SuffixTree(std::span<T,\
    \ E> s) {\n        const int n = checked_size(s.size());\n        build(SuffixIndex(s),\
    \ n);\n    }\n    std::span<const Node> nodes() const { return nodes_; }\n   \
    \ std::span<const int> suffix_array() const { return sa_; }\n    int suffix_node(int\
    \ pos) const { return terminal_.at(pos); }\n    std::pair<int, int> edge(int v)\
    \ const {\n        const auto& x = nodes_.at(v);\n        if (v == 0) return {0,\
    \ 0};\n        return {x.edge_begin, x.edge_begin + (x.depth - nodes_[x.parent].depth)};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: daily/string/SuffixTree.hpp
  requiredBy:
  - tests/sequence_text2_43_samples.cpp
  - tests/sequence_text2_34_samples.cpp
  - tests/daily_text_dynamic_dictionary_and_abbreviation.cpp
  - tests/sequence_text2_43.cpp
  - tests/daily_text_indices.cpp
  - tests/sequence_text2_34.cpp
  - daily/string/NamedWordPrefixesAndBoundaryPlans.hpp
  - daily/string/ShortestAbsentSubstring.hpp
  - daily/string/NestedWordOperationsAndSubsequenceClasses.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/SuffixTree.hpp
layout: document
title: "\u5727\u7E2E\u63A5\u5C3E\u8F9E\u6728\u306E\u8FBA\u3068\u63A5\u5C3E\u8F9E\u7BC4\
  \u56F2"
---

## 問題

固定列に対して、空接尾辞まで含む圧縮接尾辞木を構成し、各節点の親・辺ラベル・部分木の辞書順範囲を求める。 終端ではない一本道を1本の辺に圧縮する。

## API

- `eez::daily::SuffixTree(s)`：`std::string_view` または整数列の `std::span` を渡す。バイトは符号なし順、整数は元の値の順に比較する。根は節点0で空接尾辞の終端。辞書順では空が先頭で、一方が他方の接頭辞なら短い方が先。
- `nodes()`：節点配列。 `parent`（根は $-1$）、`depth`（根からのラベル総長）、辞書順の `children`、`suffix_start`（非終端なら $-1$）を持つ。ある接尾辞がより長い接尾辞の接頭辞なら、内部節点も終端になる。
- `edge(v)`：親からのラベルを元の列の半開区間で返す。根の辺は $[0,0)$。ラベルの実体は保持していないので、必要なら元の列を保持する。節点番号が範囲外なら `out_of_range`。
- `suffix_node(i)`：$0\le i\le N$ の接尾辞の終端節点。`suffix_node(N)==0`。範囲外は `out_of_range`。
- `suffix_array()`：空接尾辞込みの順位順の開始位置列。長さ $N+1$ で先頭要素は $N$。
- `[rank_begin,rank_end)`：節点以下の接尾辞の順位範囲。節点そのものが終端ならそれも含まれる。

~~~cpp
#include "daily/string/SuffixTree.hpp"
#include <cassert>
int main() {
    const eez::daily::SuffixTree tree("aaa");
    const int v = tree.suffix_node(2); // "a"
    assert(tree.nodes()[v].rank_begin == 1 && tree.nodes()[v].rank_end == 4);
    assert(tree.nodes()[v].children.size() == 1);
}
~~~

## 計算量

$$N>\lfloor\mathrm{INT\_MAX}/2\rfloor-1$$ の入力には `length_error`。
$N\ge2$ で構築時間 $O(N\log N)$、構築後の保持領域 $O(N)$。構築中は一時的な `SuffixIndex` の領域が別途必要で、LCPの64要素ブロック数を $B$ としてピークは $O(N+B\log(B+1))$。$N\le1$ は定数。
辺・節点・順位範囲の取得は各 $O(1)$。配列の参照は木が保持するデータを指す。
