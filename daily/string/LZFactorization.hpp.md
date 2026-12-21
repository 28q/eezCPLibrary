---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RangeExtremumIndex.hpp
    title: "\u9759\u7684\u306A\u533A\u9593\u306E\u6700\u5C0F\u30FB\u6700\u5927\u4F4D\
      \u7F6E"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_substring_queries.cpp
    title: tests/daily_substring_queries.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/LZFactorization.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/LZFactorization.hpp
  bundledCode: "#line 2 \"daily/string/LZFactorization.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LZFactorization.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeExtremumIndex.hpp.html\n\
    // Owning O(1) static arg-extremum with stable ties.\n\n#line 8 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n#include <functional>\n#line 10 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n#include <optional>\n#line 13 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n#include <type_traits>\n#line 16 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nenum class ExtremumTie { earliest, latest };\n\n\
    template<class T, class Compare = std::less<T>, ExtremumTie Tie = ExtremumTie::earliest>\n\
    class RangeExtremumIndex {\n    static_assert(!std::is_same_v<T, bool>, \"use\
    \ a byte type instead of vector<bool>\");\n    static constexpr int block = 64;\n\
    \    std::vector<T> values_;\n    [[no_unique_address]] Compare compare_;\n  \
    \  std::vector<std::uint64_t> masks_;\n    std::vector<std::vector<int>> top_;\n\
    \n    // If equivalent, wins from the first/second range give the requested stable\
    \ tie,\n    // even when two sparse intervals overlap: the common part selects\
    \ identically.\n    int pick(int a, int b) const {\n        if constexpr (Tie\
    \ == ExtremumTie::earliest)\n            return compare_(values_[b],values_[a])\
    \ ? b : a;\n        else\n            return compare_(values_[a],values_[b]) ?\
    \ a : b;\n    }\n    int partial(int l, int r) const {\n        const auto mask\
    \ = masks_[r] & (~std::uint64_t(0) << (l % block));\n        return r-r%block+std::countr_zero(mask);\n\
    \    }\n\npublic:\n    explicit RangeExtremumIndex(std::vector<T> values = {},\
    \ Compare compare = Compare{})\n        : values_(std::move(values)), compare_(std::move(compare))\
    \ {\n        if (values_.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"range extremum index too large\");\n  \
    \      const int n = size();\n        masks_.resize(n);\n        if (n == 0) return;\n\
    \        std::vector<int> bottom;\n        bottom.reserve((n-1)/block+1);\n  \
    \      for (int l = 0; l < n;) {\n            const int end = l + std::min(block,n-l);\n\
    \            std::uint64_t stack = 0;\n            for (int i=l;i<end;++i) {\n\
    \                while (stack) {\n                    const int j = std::bit_width(stack)-1;\n\
    \                    if (pick(l+j,i) == l+j) break;\n                    stack\
    \ ^= std::uint64_t(1) << j;\n                }\n                stack |= std::uint64_t(1)\
    \ << (i-l);\n                masks_[i] = stack;\n            }\n            bottom.push_back(partial(l,end-1));\n\
    \            l=end;\n        }\n        const int blocks = int(bottom.size());\n\
    \        top_.push_back(std::move(bottom));\n        for (int h=1;h<=blocks/2;h*=2)\
    \ {\n            const auto& prev = top_.back();\n            std::vector<int>\
    \ row(blocks-2*h+1);\n            for (int i=0;i<int(row.size());++i) row[i]=pick(prev[i],prev[i+h]);\n\
    \            top_.push_back(std::move(row));\n        }\n    }\n\n    int size()\
    \ const { return int(values_.size()); }\n    std::span<const T> values() const\
    \ { return values_; }\n\n    [[nodiscard]] std::optional<int> arg_extremum(int\
    \ l, int r) const {\n        return search(l,r,[](int i){return i;},[&](int a,int\
    \ b){return pick(a,b);});\n    }\n\n    [[nodiscard]] const T* extremum(int l,\
    \ int r) const {\n        return search(l,r,[&](int i){return &values_[i];},[&](const\
    \ T* a,const T* b) {\n            if constexpr (Tie == ExtremumTie::earliest)\n\
    \                return compare_(*b,*a) ? b : a;\n            else\n         \
    \       return compare_(*a,*b) ? a : b;\n        }).value_or(nullptr);\n    }\n\
    \nprivate:\n    template<class Lift,class Choose>\n    auto search(int l,int r,Lift\
    \ lift,Choose choose) const -> std::optional<decltype(lift(0))> {\n        if\
    \ (l < 0 || l > r || r > size()) throw std::out_of_range(\"invalid extremum range\"\
    );\n        if (l == r) return std::nullopt;\n        --r;\n        const int\
    \ a=l/block, b=r/block;\n        if (a == b) return lift(partial(l,r));\n    \
    \    auto first=lift(partial(l,(a+1)*block-1)), last=lift(partial(b*block,r));\n\
    \        if (a+1 < b) {\n            const int k=std::bit_width(unsigned(b-a-1))-1;\n\
    \            const auto mid=choose(lift(top_[k][a+1]),lift(top_[k][b-(1<<k)]));\n\
    \            first=choose(first,mid);\n        }\n        return choose(first,last);\n\
    \    }\n};\n} // namespace eez::daily\n#line 12 \"daily/string/LZFactorization.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct PreviousFactor { int source = -1, length\
    \ = 0; };\nstruct LZPhrase { int start, length, source; };\n\nclass LZFactorization\
    \ {\n    SuffixIndex suffix_;\n    RangeExtremumIndex<int> earliest_;\n    std::vector<PreviousFactor>\
    \ overlap_;\n\n    void build() {\n        const auto sa = suffix_.suffix_array();\n\
    \        earliest_ = RangeExtremumIndex<int>(std::vector<int>(sa.begin(), sa.end()));\n\
    \        overlap_.resize(sa.size());\n        auto offer = [&](int p, int source)\
    \ {\n            const int d = suffix_.lce(p, source);\n            if (d > overlap_[p].length)\
    \ overlap_[p] = {source, d};\n        };\n        // Nearest smaller suffix starts\
    \ on both sides suffice: LCP decreases when the rank interval grows.\n       \
    \ std::vector<int> stack;\n        for (int p : sa) {\n            while (!stack.empty()\
    \ && stack.back() > p) {\n                offer(stack.back(), p);\n          \
    \      stack.pop_back();\n            }\n            if (!stack.empty()) offer(p,\
    \ stack.back());\n            stack.push_back(p);\n        }\n    }\n\n    int\
    \ earliest_at_least(int p, int length) const {\n        const auto sa = suffix_.suffix_array();\n\
    \        const int r = suffix_.rank(p);\n        int lo = 0, hi = r;\n       \
    \ while (lo < hi) {\n            const int mid = lo + (hi - lo) / 2;\n       \
    \     if (suffix_.lce(p, sa[mid]) >= length) hi = mid;\n            else lo =\
    \ mid + 1;\n        }\n        const int l = lo;\n        lo = r;\n        hi\
    \ = size() - 1;\n        while (lo < hi) {\n            const int mid = lo + (hi\
    \ - lo) / 2 + 1;\n            if (suffix_.lce(p, sa[mid]) >= length) lo = mid;\n\
    \            else hi = mid - 1;\n        }\n        return *earliest_.extremum(l,\
    \ lo + 1);\n    }\n\npublic:\n    explicit LZFactorization(std::string_view s)\
    \ : suffix_(s) { build(); }\n    template<std::integral T, std::size_t Extent>\n\
    \    explicit LZFactorization(std::span<T, Extent> s) : suffix_(s) { build();\
    \ }\n\n    int size() const { return suffix_.size(); }\n\n    PreviousFactor previous(int\
    \ p, bool allow_overlap = true) const {\n        if (p < 0 || p >= size()) throw\
    \ std::out_of_range(\"factor position\");\n        if (allow_overlap) return overlap_[p];\n\
    \        PreviousFactor best;\n        int lo = 1, hi = std::min(p, size() - p);\n\
    \        while (lo <= hi) {\n            const int mid = lo + (hi - lo) / 2;\n\
    \            const int q = earliest_at_least(p, mid);\n            if (q <= p\
    \ - mid) {\n                best = {q, mid};\n                lo = mid + 1;\n\
    \            } else hi = mid - 1;\n        }\n        return best;\n    }\n\n\
    \    std::vector<LZPhrase> phrases(bool allow_overlap = true) const {\n      \
    \  std::vector<LZPhrase> out;\n        for (int p = 0; p < size();) {\n      \
    \      auto [source, length] = previous(p, allow_overlap);\n            if (!length)\
    \ length = 1;\n            out.push_back({p, length, source});\n            p\
    \ += length;\n        }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LZFactorization.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/LZFactorization.hpp.html\n\
    #include \"SuffixIndex.hpp\"\n#include \"../data-structure/RangeExtremumIndex.hpp\"\
    \n#include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <span>\n\
    #include <stdexcept>\n#include <string_view>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct PreviousFactor { int source = -1, length = 0; };\nstruct LZPhrase\
    \ { int start, length, source; };\n\nclass LZFactorization {\n    SuffixIndex\
    \ suffix_;\n    RangeExtremumIndex<int> earliest_;\n    std::vector<PreviousFactor>\
    \ overlap_;\n\n    void build() {\n        const auto sa = suffix_.suffix_array();\n\
    \        earliest_ = RangeExtremumIndex<int>(std::vector<int>(sa.begin(), sa.end()));\n\
    \        overlap_.resize(sa.size());\n        auto offer = [&](int p, int source)\
    \ {\n            const int d = suffix_.lce(p, source);\n            if (d > overlap_[p].length)\
    \ overlap_[p] = {source, d};\n        };\n        // Nearest smaller suffix starts\
    \ on both sides suffice: LCP decreases when the rank interval grows.\n       \
    \ std::vector<int> stack;\n        for (int p : sa) {\n            while (!stack.empty()\
    \ && stack.back() > p) {\n                offer(stack.back(), p);\n          \
    \      stack.pop_back();\n            }\n            if (!stack.empty()) offer(p,\
    \ stack.back());\n            stack.push_back(p);\n        }\n    }\n\n    int\
    \ earliest_at_least(int p, int length) const {\n        const auto sa = suffix_.suffix_array();\n\
    \        const int r = suffix_.rank(p);\n        int lo = 0, hi = r;\n       \
    \ while (lo < hi) {\n            const int mid = lo + (hi - lo) / 2;\n       \
    \     if (suffix_.lce(p, sa[mid]) >= length) hi = mid;\n            else lo =\
    \ mid + 1;\n        }\n        const int l = lo;\n        lo = r;\n        hi\
    \ = size() - 1;\n        while (lo < hi) {\n            const int mid = lo + (hi\
    \ - lo) / 2 + 1;\n            if (suffix_.lce(p, sa[mid]) >= length) lo = mid;\n\
    \            else hi = mid - 1;\n        }\n        return *earliest_.extremum(l,\
    \ lo + 1);\n    }\n\npublic:\n    explicit LZFactorization(std::string_view s)\
    \ : suffix_(s) { build(); }\n    template<std::integral T, std::size_t Extent>\n\
    \    explicit LZFactorization(std::span<T, Extent> s) : suffix_(s) { build();\
    \ }\n\n    int size() const { return suffix_.size(); }\n\n    PreviousFactor previous(int\
    \ p, bool allow_overlap = true) const {\n        if (p < 0 || p >= size()) throw\
    \ std::out_of_range(\"factor position\");\n        if (allow_overlap) return overlap_[p];\n\
    \        PreviousFactor best;\n        int lo = 1, hi = std::min(p, size() - p);\n\
    \        while (lo <= hi) {\n            const int mid = lo + (hi - lo) / 2;\n\
    \            const int q = earliest_at_least(p, mid);\n            if (q <= p\
    \ - mid) {\n                best = {q, mid};\n                lo = mid + 1;\n\
    \            } else hi = mid - 1;\n        }\n        return best;\n    }\n\n\
    \    std::vector<LZPhrase> phrases(bool allow_overlap = true) const {\n      \
    \  std::vector<LZPhrase> out;\n        for (int p = 0; p < size();) {\n      \
    \      auto [source, length] = previous(p, allow_overlap);\n            if (!length)\
    \ length = 1;\n            out.push_back({p, length, source});\n            p\
    \ += length;\n        }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/SuffixIndex.hpp
  - daily/data-structure/RangeExtremumIndex.hpp
  isVerificationFile: false
  path: daily/string/LZFactorization.hpp
  requiredBy:
  - tests/daily_substring_queries.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/LZFactorization.hpp
layout: document
title: "\u6700\u9577\u306E\u65E2\u51FA\u56E0\u5B50\u3068 LZ77 \u5206\u89E3"
---

## 問題

固定列 $S$ と位置 $i$ に対して、$i$ より前に始まる同一の区間を持つ最長の接頭因子 $S[i,i+d)$ を求める。
左からこの因子を貪欲に選ぶと、LZ77 型の分解が得られる。

## API

名前空間は `eez::daily`。

- `LZFactorization(s)`：バイト列の `std::string_view` または整数列の `std::span` を前処理する。長さが `INT_MAX` 以上なら `std::length_error`。
- `previous(i,allow_overlap=true)`：最長因子の参照元 `source` と長さ `length`。なければ `{-1,0}`。位置 $i$ は 0-indexed で、範囲外なら `std::out_of_range`。
- `phrases(allow_overlap=true)`：左から順に `{start,length,source}`。既出因子がなければ `source=-1`、長さ 1 のリテラル。リテラルの値は結果に入らないので、復元用の形式では別途保持する。空入力の分解は空。
- `allow_overlap=false` なら、参照元の区間は因子の開始位置までに終わる。重なりを許す分解を復元するときは 1 要素ずつコピーする。同じ長さでの参照元の選び方は指定しない。

~~~cpp
#include "daily/string/LZFactorization.hpp"
#include <cassert>
int main() {
    const eez::daily::LZFactorization index("aaaaa");
    assert(index.previous(2).length == 3);
    assert(index.previous(2, false).length == 2);
    assert(index.phrases().size() == 2);
}
~~~

## 計算量

$N=|S|$、分解の句数を $K$ とする。
構築は接尾辞配列を含め時間 $O(N\log N)$。
重なりありなら 1 因子 $O(1)$、分解は $O(K)$。
重なりなしなら 1 因子 $O(\log^2 N)$、分解は $O(K\log^2 N)$。
空間は $O(N+(N/64)\log(N/64+1))$。
