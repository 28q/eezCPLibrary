---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_cover_and_fuzzy.cpp
    title: tests/daily_text_cover_and_fuzzy.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/RepeatedSubstringProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/RepeatedSubstringProfile.hpp
  bundledCode: "#line 2 \"daily/string/RepeatedSubstringProfile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/RepeatedSubstringProfile.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
    \ n) : parent_(checked(n), -1), components_(n) {}\n\n    std::int32_t leader(std::int32_t\
    \ x) noexcept {\n        while (parent_[x] >= 0) {\n            const auto p =\
    \ parent_[x];\n            if (parent_[p] >= 0) parent_[x] = parent_[p];\n   \
    \         x = p;\n        }\n        return x;\n    }\n    bool same(std::int32_t\
    \ x, std::int32_t y) noexcept { return leader(x) == leader(y); }\n    bool merge(std::int32_t\
    \ x, std::int32_t y) noexcept {\n        x = leader(x); y = leader(y);\n     \
    \   if (x == y) return false;\n        if (parent_[x] > parent_[y]) std::swap(x,\
    \ y);\n        parent_[x] += parent_[y];\n        parent_[y] = x;\n        --components_;\n\
    \        return true;\n    }\n    std::int32_t size(std::int32_t x) noexcept {\
    \ return -parent_[leader(x)]; }\n    std::uint32_t component_count() const noexcept\
    \ { return components_; }\n\n    std::vector<std::vector<std::int32_t>> groups()\
    \ {\n        std::vector<std::vector<std::int32_t>> result;\n        result.reserve(components_);\n\
    \        std::vector<std::int32_t> id(parent_.size(), -1);\n        for (std::int32_t\
    \ v = 0; std::size_t(v) < parent_.size(); ++v) {\n            const auto r = leader(v);\n\
    \            if (id[r] < 0) {\n                id[r] = static_cast<std::int32_t>(result.size());\n\
    \                result.emplace_back().reserve(-parent_[r]);\n            }\n\
    \            result[id[r]].push_back(v);\n        }\n        return result;\n\
    \    }\n\nprivate:\n    static std::size_t checked(std::uint32_t n) {\n      \
    \  if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n        \
    \    throw std::length_error(\"UnionFind size\");\n        return n;\n    }\n\
    \    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n};\n\n\
    namespace eez::daily { using ::UnionFind; }\n#line 2 \"daily/string/SuffixIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html\n\n\
    #include <algorithm>\n#include <bit>\n#include <concepts>\n#line 10 \"daily/string/SuffixIndex.hpp\"\
    \n#include <numeric>\n#include <span>\n#line 13 \"daily/string/SuffixIndex.hpp\"\
    \n#include <string_view>\n#line 16 \"daily/string/SuffixIndex.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass SuffixIndex {\n    static constexpr int block=64;\n  \
    \  std::vector<int> sa_,rank_,lcp_;\n    std::vector<std::uint64_t> masks;\n \
    \   std::vector<std::vector<int>> top;\n\n    static int checked_size(std::size_t\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 10 \"daily/string/RepeatedSubstringProfile.hpp\"\
    \n#include <optional>\n#line 16 \"daily/string/RepeatedSubstringProfile.hpp\"\n\
    \nnamespace eez::daily {\n\nclass RepeatedSubstringProfile {\n    struct Candidate\
    \ { int rank = 0, length = 0; };\n    std::vector<int> suffixes_;\n    std::vector<Candidate>\
    \ best_;\n    static void improve(Candidate& a, Candidate b) {\n        if (b.length\
    \ > a.length || (b.length == a.length && b.rank < a.rank)) a = b;\n    }\n   \
    \ void build(const SuffixIndex& idx) {\n        const int n = idx.size();\n  \
    \      const auto sa = idx.suffix_array(), lcp = idx.adjacent_lcp();\n       \
    \ suffixes_.assign(sa.begin(), sa.end());\n        best_.resize(std::size_t(n)\
    \ + 1);\n        if (!n) return;\n        best_[1] = {idx.rank(0), n};\n     \
    \   std::vector<int> edges(lcp.size()), left(n);\n        std::iota(edges.begin(),\
    \ edges.end(), 0);\n        std::iota(left.begin(), left.end(), 0);\n        std::sort(edges.begin(),\
    \ edges.end(), [&](int a, int b) { return lcp[a] > lcp[b]; });\n        UnionFind\
    \ dsu(static_cast<std::uint32_t>(n));\n        for (int i : edges) {\n       \
    \     if (!lcp[i]) break;\n            const int a = dsu.leader(i), b = dsu.leader(i\
    \ + 1);\n            if (a == b) continue;\n            const int start = std::min(left[a],\
    \ left[b]);\n            dsu.merge(a, b);\n            left[dsu.leader(a)] = start;\n\
    \            improve(best_[dsu.size(a)], {start, lcp[i]});\n        }\n      \
    \  for (int k = n; k > 1; --k) improve(best_[k - 1], best_[k]);\n    }\npublic:\n\
    \    explicit RepeatedSubstringProfile(std::string_view s) { build(SuffixIndex(s));\
    \ }\n    template<std::integral T, std::size_t E>\n    explicit RepeatedSubstringProfile(std::span<T,\
    \ E> s) { build(SuffixIndex(s)); }\n\n    // Lexicographically smallest longest\
    \ nonempty substring with at least k occurrences.\n    std::optional<std::pair<int,\
    \ int>> query(std::size_t k) const {\n        if (!k) throw std::invalid_argument(\"\
    at least one occurrence required\");\n        if (k >= best_.size() || !best_[k].length)\
    \ return std::nullopt;\n        const auto [rank, len] = best_[k];\n        const\
    \ int start = suffixes_[rank];\n        return std::pair{start, start + len};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/RepeatedSubstringProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/RepeatedSubstringProfile.hpp.html\n\
    #include \"../data-structure/UnionFind.hpp\"\n#include \"SuffixIndex.hpp\"\n#include\
    \ <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass RepeatedSubstringProfile {\n    struct Candidate { int rank = 0,\
    \ length = 0; };\n    std::vector<int> suffixes_;\n    std::vector<Candidate>\
    \ best_;\n    static void improve(Candidate& a, Candidate b) {\n        if (b.length\
    \ > a.length || (b.length == a.length && b.rank < a.rank)) a = b;\n    }\n   \
    \ void build(const SuffixIndex& idx) {\n        const int n = idx.size();\n  \
    \      const auto sa = idx.suffix_array(), lcp = idx.adjacent_lcp();\n       \
    \ suffixes_.assign(sa.begin(), sa.end());\n        best_.resize(std::size_t(n)\
    \ + 1);\n        if (!n) return;\n        best_[1] = {idx.rank(0), n};\n     \
    \   std::vector<int> edges(lcp.size()), left(n);\n        std::iota(edges.begin(),\
    \ edges.end(), 0);\n        std::iota(left.begin(), left.end(), 0);\n        std::sort(edges.begin(),\
    \ edges.end(), [&](int a, int b) { return lcp[a] > lcp[b]; });\n        UnionFind\
    \ dsu(static_cast<std::uint32_t>(n));\n        for (int i : edges) {\n       \
    \     if (!lcp[i]) break;\n            const int a = dsu.leader(i), b = dsu.leader(i\
    \ + 1);\n            if (a == b) continue;\n            const int start = std::min(left[a],\
    \ left[b]);\n            dsu.merge(a, b);\n            left[dsu.leader(a)] = start;\n\
    \            improve(best_[dsu.size(a)], {start, lcp[i]});\n        }\n      \
    \  for (int k = n; k > 1; --k) improve(best_[k - 1], best_[k]);\n    }\npublic:\n\
    \    explicit RepeatedSubstringProfile(std::string_view s) { build(SuffixIndex(s));\
    \ }\n    template<std::integral T, std::size_t E>\n    explicit RepeatedSubstringProfile(std::span<T,\
    \ E> s) { build(SuffixIndex(s)); }\n\n    // Lexicographically smallest longest\
    \ nonempty substring with at least k occurrences.\n    std::optional<std::pair<int,\
    \ int>> query(std::size_t k) const {\n        if (!k) throw std::invalid_argument(\"\
    at least one occurrence required\");\n        if (k >= best_.size() || !best_[k].length)\
    \ return std::nullopt;\n        const auto [rank, len] = best_[k];\n        const\
    \ int start = suffixes_[rank];\n        return std::pair{start, start + len};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/UnionFind.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: daily/string/RepeatedSubstringProfile.hpp
  requiredBy:
  - tests/daily_text_cover_and_fuzzy.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/RepeatedSubstringProfile.hpp
layout: document
title: "\u51FA\u73FE\u6570\u306E\u4E0B\u9650\u3054\u3068\u306E\u6700\u9577\u90E8\u5206\
  \u6587\u5B57\u5217"
---

## 問題

固定列と出現数の下限に対して、下限以上に出現する最長の連続部分列を求める。
複数の最長解があれば、内容が辞書順で最小の解を選ぶ。出現位置は重なってよい。

## API

- `eez::daily::RepeatedSubstringProfile(s)`：バイト列または整数型の `std::span` を前処理する。バイト列は符号なしバイト順、整数列は要素の整数順で比較する。長さは `INT_MAX` 未満。
- `query(k)`：解を表す元の列の0始まり半開区間を返す。$K=0$ は `invalid_argument`。該当する非空部分列がなければ `nullopt`。同じ内容の出現なら位置は任意。
- 非空列で $K=1$ なら列全体。空列や $K>N$ なら該当なし。

~~~cpp
#include "daily/string/RepeatedSubstringProfile.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view s = "banana";
    const eez::daily::RepeatedSubstringProfile index(s);
    const auto [l, r] = *index.query(2);
    assert(s.substr(l, r - l) == "ana");
}
~~~

## 計算量

長さ $N$ に対して、構築時間 $O(N\log N)$、構築後の空間 $O(N)$、照会 $O(1)$。$N\le1$ の構築は定数時間・領域。
