---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_arithmetic_and_cyclic.cpp
    title: tests/daily_text_arithmetic_and_cyclic.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/CyclicSubstringIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/CyclicSubstringIndex.hpp
  bundledCode: "#line 2 \"daily/string/CyclicSubstringIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/CyclicSubstringIndex.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 9 \"daily/string/CyclicSubstringIndex.hpp\"\
    \n#include <string>\n#line 13 \"daily/string/CyclicSubstringIndex.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass CyclicSubstringIndex {\n    std::string s_;\n    std::vector<int>\
    \ order_, classes_;\n    // Compare a length-n rotation to the first |p| bytes\
    \ of the pattern.\n    int compare_prefix(int i, std::string_view p) const {\n\
    \        std::size_t j = static_cast<std::size_t>(i);\n        for (unsigned char\
    \ c : p) {\n            const auto v = static_cast<unsigned char>(s_[j]);\n  \
    \          if (c != v) return v < c ? -1 : 1;\n            if (++j == s_.size())\
    \ j = 0;\n        }\n        return 0;\n    }\npublic:\n    explicit CyclicSubstringIndex(std::string_view\
    \ s) {\n        if (s.size() > std::size_t((std::numeric_limits<int>::max() -\
    \ 1) / 2))\n            throw std::length_error(\"cyclic substring index too large\"\
    );\n        s_ = s;\n        const int n = int(s.size());\n        if (!n) return;\n\
    \        std::string doubled(s);\n        doubled.append(s);\n        const SuffixIndex\
    \ suffix(doubled);\n        order_.reserve(n);\n        classes_.resize(n);\n\
    \        for (int p : suffix.suffix_array()) if (p < n) order_.push_back(p);\n\
    \        for (int l = 0, cls = 0; l < n; ++cls) {\n            int r = l + 1;\n\
    \            while (r < n && suffix.lce(order_[l], order_[r]) >= n) ++r;\n   \
    \         for (int i = l; i < r; ++i) classes_[order_[i]] = cls;\n           \
    \ std::sort(order_.begin() + l, order_.begin() + r);\n            l = r;\n   \
    \     }\n    }\n    std::size_t size() const { return s_.size(); }\n    std::span<const\
    \ int> rotation_order() const { return order_; }\n    int compare_rotations(int\
    \ i, int j) const {\n        const int a = classes_.at(i), b = classes_.at(j);\n\
    \        return (a > b) - (a < b);\n    }\n    std::pair<std::size_t, std::size_t>\
    \ interval(std::string_view p) const {\n        const std::size_t n = size();\n\
    \        if (!n) return {0, 0};\n        for (std::size_t i = n; i < p.size();\
    \ ++i)\n            if (p[i] != p[i - n]) return {0, 0};\n        p = p.substr(0,\
    \ n);\n        const auto l = std::lower_bound(order_.begin(), order_.end(), p,\n\
    \            [&](int i, std::string_view q) { return compare_prefix(i, q) < 0;\
    \ });\n        const auto r = std::upper_bound(l, order_.end(), p,\n         \
    \   [&](std::string_view q, int i) { return compare_prefix(i, q) > 0; });\n  \
    \      return {static_cast<std::size_t>(l - order_.begin()), static_cast<std::size_t>(r\
    \ - order_.begin())};\n    }\n    std::span<const int> occurrences(std::string_view\
    \ p) const {\n        const auto [l, r] = interval(p);\n        return rotation_order().subspan(l,\
    \ r - l);\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/CyclicSubstringIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/CyclicSubstringIndex.hpp.html\n\
    #include \"SuffixIndex.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <limits>\n#include <span>\n#include <stdexcept>\n#include <string>\n#include\
    \ <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass CyclicSubstringIndex {\n    std::string s_;\n    std::vector<int>\
    \ order_, classes_;\n    // Compare a length-n rotation to the first |p| bytes\
    \ of the pattern.\n    int compare_prefix(int i, std::string_view p) const {\n\
    \        std::size_t j = static_cast<std::size_t>(i);\n        for (unsigned char\
    \ c : p) {\n            const auto v = static_cast<unsigned char>(s_[j]);\n  \
    \          if (c != v) return v < c ? -1 : 1;\n            if (++j == s_.size())\
    \ j = 0;\n        }\n        return 0;\n    }\npublic:\n    explicit CyclicSubstringIndex(std::string_view\
    \ s) {\n        if (s.size() > std::size_t((std::numeric_limits<int>::max() -\
    \ 1) / 2))\n            throw std::length_error(\"cyclic substring index too large\"\
    );\n        s_ = s;\n        const int n = int(s.size());\n        if (!n) return;\n\
    \        std::string doubled(s);\n        doubled.append(s);\n        const SuffixIndex\
    \ suffix(doubled);\n        order_.reserve(n);\n        classes_.resize(n);\n\
    \        for (int p : suffix.suffix_array()) if (p < n) order_.push_back(p);\n\
    \        for (int l = 0, cls = 0; l < n; ++cls) {\n            int r = l + 1;\n\
    \            while (r < n && suffix.lce(order_[l], order_[r]) >= n) ++r;\n   \
    \         for (int i = l; i < r; ++i) classes_[order_[i]] = cls;\n           \
    \ std::sort(order_.begin() + l, order_.begin() + r);\n            l = r;\n   \
    \     }\n    }\n    std::size_t size() const { return s_.size(); }\n    std::span<const\
    \ int> rotation_order() const { return order_; }\n    int compare_rotations(int\
    \ i, int j) const {\n        const int a = classes_.at(i), b = classes_.at(j);\n\
    \        return (a > b) - (a < b);\n    }\n    std::pair<std::size_t, std::size_t>\
    \ interval(std::string_view p) const {\n        const std::size_t n = size();\n\
    \        if (!n) return {0, 0};\n        for (std::size_t i = n; i < p.size();\
    \ ++i)\n            if (p[i] != p[i - n]) return {0, 0};\n        p = p.substr(0,\
    \ n);\n        const auto l = std::lower_bound(order_.begin(), order_.end(), p,\n\
    \            [&](int i, std::string_view q) { return compare_prefix(i, q) < 0;\
    \ });\n        const auto r = std::upper_bound(l, order_.end(), p,\n         \
    \   [&](std::string_view q, int i) { return compare_prefix(i, q) > 0; });\n  \
    \      return {static_cast<std::size_t>(l - order_.begin()), static_cast<std::size_t>(r\
    \ - order_.begin())};\n    }\n    std::span<const int> occurrences(std::string_view\
    \ p) const {\n        const auto [l, r] = interval(p);\n        return rotation_order().subspan(l,\
    \ r - l);\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: daily/string/CyclicSubstringIndex.hpp
  requiredBy:
  - tests/daily_text_arithmetic_and_cyclic.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/CyclicSubstringIndex.hpp
layout: document
title: "\u5DE1\u56DE\u30B7\u30D5\u30C8\u306E\u8F9E\u66F8\u9806\u3068\u5468\u671F\u5217\
  \u3067\u306E\u7167\u5408"
---

## 問題

円環に置かれたバイト列 $S$ とパターン $P$ に対して、全開始位置の1周の回転列を辞書順に並べ、円環を繰り返し読んだ列が $P$ で始まる位置を求める。

## API

- `eez::daily::CyclicSubstringIndex(s)`：円環を前処理する。バイトの大小は符号なしで扱う。
- `rotation_order()`：開始位置を1周の辞書順で並べた参照。等しい回転は開始位置の昇順。
- `compare_rotations(i,j)`：2つの回転の比較結果 $-1,0,1$。範囲外の開始位置には `out_of_range`。
- `interval(p)`：一致する回転の辞書順の半開区間。 `occurrences(p)`：同じ範囲を開始位置の参照で返す。空円環に開始位置はなく、空パターンは全開始位置に一致する。見つからない場合、空区間の位置は保証しない。

~~~cpp
#include "daily/string/CyclicSubstringIndex.hpp"
#include <cassert>
int main() {
    const eez::daily::CyclicSubstringIndex index("abab");
    const auto hits = index.occurrences("bababab");
    assert(hits.size() == 2 && hits[0] == 1 && hits[1] == 3);
    assert(index.compare_rotations(0, 2) == 0);
}
~~~

## 計算量

円環長 $N$ に対し、構築時間は $O(N\log N)$、構築後の空間は $O(N)$。 $N\le1$ の場合は定数時間。
回転順の参照と回転の比較は $O(1)$。$N\ge2$ で空でないパターン長 $M$ の区間照会は $O(M+\min(M,N)\log N)$。
空パターンでも二分探索のため $O(\log N)$ かかる。空円環の照会は定数時間。$N=1$ の照会は高々パターン長に対して線形（空パターンなら定数時間）。
