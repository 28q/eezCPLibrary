---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/StaticBitVector.hpp
    title: "\u9759\u7684\u30D3\u30C3\u30C8\u5217\u306E rank / select"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_indices.cpp
    title: tests/daily_text_indices.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/FMIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/FMIndex.hpp
  bundledCode: "#line 2 \"daily/string/FMIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/FMIndex.hpp.html\n\
    #line 2 \"daily/data-structure/StaticBitVector.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/StaticBitVector.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n\
    #include <cstdint>\n#include <vector>\n\nnamespace eez::daily {\n\nclass StaticBitVector\
    \ {\n    std::size_t n_;\n    std::vector<std::uint64_t> words_;\n    std::vector<std::size_t>\
    \ prefix_;\n\n    static std::uint64_t mask(std::size_t n) {\n        return n\
    \ == 64 ? ~std::uint64_t(0) : (std::uint64_t(1) << n) - 1;\n    }\n\npublic:\n\
    \    explicit StaticBitVector(const std::vector<bool>& bits)\n        : n_(bits.size()),\
    \ words_(n_ / 64 + (n_ % 64 != 0)), prefix_(words_.size() + 1) {\n        for\
    \ (std::size_t i = 0; i < n_; ++i)\n            if (bits[i]) words_[i / 64] |=\
    \ std::uint64_t(1) << (i % 64);\n        for (std::size_t i = 0; i < words_.size();\
    \ ++i)\n            prefix_[i + 1] = prefix_[i] + std::popcount(words_[i]);\n\
    \    }\n\n    std::size_t size() const { return n_; }\n    bool get(std::size_t\
    \ i) const { assert(i < n_); return (words_[i / 64] >> (i % 64)) & 1; }\n\n  \
    \  std::size_t rank(std::size_t r, bool bit = true) const {\n        assert(r\
    \ <= n_);\n        auto ones = prefix_[r / 64];\n        if (r % 64) ones += std::popcount(words_[r\
    \ / 64] & mask(r % 64));\n        return bit ? ones : r - ones;\n    }\n\n   \
    \ std::size_t select(std::size_t k, bool bit = true) const {\n        if (k >=\
    \ rank(n_, bit)) return n_;\n        auto before = [&](std::size_t b) {\n    \
    \        const auto pos = b < words_.size() ? b * 64 : n_;\n            return\
    \ bit ? prefix_[b] : pos - prefix_[b];\n        };\n        std::size_t lo = 0,\
    \ hi = words_.size();\n        while (hi - lo > 1) {\n            const auto m\
    \ = lo + (hi - lo) / 2;\n            if (before(m) <= k) lo = m; else hi = m;\n\
    \        }\n        auto w = bit ? words_[lo] : ~words_[lo] & mask(std::min<std::size_t>(64,\
    \ n_ - lo * 64));\n        for (k -= before(lo); k; --k) w &= w - 1;\n       \
    \ return lo * 64 + std::countr_zero(w);\n    }\n\n    std::size_t next(std::size_t\
    \ i, bool bit = true) const { return select(rank(i, bit), bit); }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/string/SuffixIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html\n\
    \n#line 6 \"daily/string/SuffixIndex.hpp\"\n#include <concepts>\n#line 9 \"daily/string/SuffixIndex.hpp\"\
    \n#include <limits>\n#include <numeric>\n#include <span>\n#include <stdexcept>\n\
    #include <string_view>\n#include <utility>\n#line 16 \"daily/string/SuffixIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nclass SuffixIndex {\n    static constexpr int block=64;\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/FMIndex.hpp\"\n\
    #include <array>\n#line 11 \"daily/string/FMIndex.hpp\"\n\nnamespace eez::daily\
    \ {\n\nclass FMIndex {\n    struct Level {\n        StaticBitVector bits;\n  \
    \      std::size_t zeros;\n        std::size_t step(std::size_t row, bool bit)\
    \ const {\n            return (bit ? zeros : 0) + bits.rank(row, bit);\n     \
    \   }\n    };\n    std::array<std::size_t, 257> less_{};\n    std::vector<Level>\
    \ levels_;\n    StaticBitVector sampled_{std::vector<bool>{}};\n    std::vector<std::size_t>\
    \ values_;\n    std::size_t n_;\n\n    std::size_t rank(unsigned c, std::size_t\
    \ r) const {\n        std::size_t l = 0;\n        unsigned bit = 9;\n        for\
    \ (const auto& level : levels_) {\n            const bool b = (c >> --bit) & 1;\n\
    \            l = level.step(l, b);\n            r = level.step(r, b);\n      \
    \  }\n        return r - l;\n    }\n    std::size_t lf(std::size_t row) const\
    \ {\n        unsigned c = 0;\n        std::size_t first = 0;\n        for (const\
    \ auto& level : levels_) {\n            const bool b = level.bits.get(row);\n\
    \            c = c * 2 + b;\n            first = level.step(first, b);\n     \
    \       row = level.step(row, b);\n        }\n        return less_[c] + (row -\
    \ first);\n    }\npublic:\n    // An implicit distinct sentinel is smaller than\
    \ every possible byte.\n    explicit FMIndex(std::string_view s, std::size_t period\
    \ = 32) : n_(s.size()) {\n        if (!period) throw std::invalid_argument(\"\
    FM sample period must be positive\");\n        const SuffixIndex sa(s);\n    \
    \    std::vector<unsigned short> a(n_ + 1), next(n_ + 1);\n        std::vector<bool>\
    \ marks(n_ + 1), bits(n_ + 1);\n        const auto set = [&](std::size_t row,\
    \ std::size_t pos) {\n            a[row] = pos ? static_cast<unsigned char>(s[pos\
    \ - 1]) + 1u : 0u;\n            ++less_[a[row]];\n            if (pos % period\
    \ == 0) {\n                marks[row] = true;\n                values_.push_back(pos);\n\
    \            }\n        };\n        set(0, n_);\n        const auto order = sa.suffix_array();\n\
    \        for (std::size_t i = 0; i < n_; ++i) set(i + 1, order[i]);\n        sampled_\
    \ = StaticBitVector(marks);\n        for (std::size_t sum = 0; auto& c : less_)\
    \ {\n            const auto count = c;\n            c = sum;\n            sum\
    \ += count;\n        }\n        levels_.reserve(9);\n        for (unsigned bit\
    \ = 9; bit-- > 0;) {\n            std::size_t z = 0;\n            for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n                bits[i] = (a[i] >> bit) & 1;\n\
    \                z += !bits[i];\n            }\n            levels_.push_back({StaticBitVector(bits),\
    \ z});\n            for (std::size_t i = 0, l = 0, r = z; i < a.size(); ++i)\n\
    \                next[bits[i] ? r++ : l++] = a[i];\n            a.swap(next);\n\
    \        }\n    }\n    std::size_t size() const { return n_; }\n    std::pair<std::size_t,\
    \ std::size_t> interval(std::string_view p) const {\n        std::size_t l = 0,\
    \ r = n_ + 1;\n        for (std::size_t i = p.size(); i > 0 && l < r; --i) {\n\
    \            const unsigned c = static_cast<unsigned char>(p[i - 1]) + 1u;\n \
    \           l = less_[c] + rank(c, l);\n            r = less_[c] + rank(c, r);\n\
    \        }\n        return {l, r};\n    }\n    std::size_t count(std::string_view\
    \ p) const {\n        const auto [l, r] = interval(p);\n        return r - l;\n\
    \    }\n    std::size_t locate(std::size_t row) const {\n        if (row > n_)\
    \ throw std::out_of_range(\"FM row outside index\");\n        std::size_t delta\
    \ = 0;\n        while (!sampled_.get(row)) {\n            row = lf(row);\n   \
    \         ++delta;\n        }\n        return values_[sampled_.rank(row)] + delta;\n\
    \    }\n    std::vector<std::size_t> occurrences(std::string_view p) const {\n\
    \        const auto [l, r] = interval(p);\n        std::vector<std::size_t> out;\n\
    \        out.reserve(r - l);\n        for (auto row = l; row < r; ++row) out.push_back(locate(row));\n\
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/FMIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/FMIndex.hpp.html\n#include\
    \ \"../data-structure/StaticBitVector.hpp\"\n#include \"SuffixIndex.hpp\"\n#include\
    \ <array>\n#include <cstddef>\n#include <stdexcept>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass FMIndex\
    \ {\n    struct Level {\n        StaticBitVector bits;\n        std::size_t zeros;\n\
    \        std::size_t step(std::size_t row, bool bit) const {\n            return\
    \ (bit ? zeros : 0) + bits.rank(row, bit);\n        }\n    };\n    std::array<std::size_t,\
    \ 257> less_{};\n    std::vector<Level> levels_;\n    StaticBitVector sampled_{std::vector<bool>{}};\n\
    \    std::vector<std::size_t> values_;\n    std::size_t n_;\n\n    std::size_t\
    \ rank(unsigned c, std::size_t r) const {\n        std::size_t l = 0;\n      \
    \  unsigned bit = 9;\n        for (const auto& level : levels_) {\n          \
    \  const bool b = (c >> --bit) & 1;\n            l = level.step(l, b);\n     \
    \       r = level.step(r, b);\n        }\n        return r - l;\n    }\n    std::size_t\
    \ lf(std::size_t row) const {\n        unsigned c = 0;\n        std::size_t first\
    \ = 0;\n        for (const auto& level : levels_) {\n            const bool b\
    \ = level.bits.get(row);\n            c = c * 2 + b;\n            first = level.step(first,\
    \ b);\n            row = level.step(row, b);\n        }\n        return less_[c]\
    \ + (row - first);\n    }\npublic:\n    // An implicit distinct sentinel is smaller\
    \ than every possible byte.\n    explicit FMIndex(std::string_view s, std::size_t\
    \ period = 32) : n_(s.size()) {\n        if (!period) throw std::invalid_argument(\"\
    FM sample period must be positive\");\n        const SuffixIndex sa(s);\n    \
    \    std::vector<unsigned short> a(n_ + 1), next(n_ + 1);\n        std::vector<bool>\
    \ marks(n_ + 1), bits(n_ + 1);\n        const auto set = [&](std::size_t row,\
    \ std::size_t pos) {\n            a[row] = pos ? static_cast<unsigned char>(s[pos\
    \ - 1]) + 1u : 0u;\n            ++less_[a[row]];\n            if (pos % period\
    \ == 0) {\n                marks[row] = true;\n                values_.push_back(pos);\n\
    \            }\n        };\n        set(0, n_);\n        const auto order = sa.suffix_array();\n\
    \        for (std::size_t i = 0; i < n_; ++i) set(i + 1, order[i]);\n        sampled_\
    \ = StaticBitVector(marks);\n        for (std::size_t sum = 0; auto& c : less_)\
    \ {\n            const auto count = c;\n            c = sum;\n            sum\
    \ += count;\n        }\n        levels_.reserve(9);\n        for (unsigned bit\
    \ = 9; bit-- > 0;) {\n            std::size_t z = 0;\n            for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n                bits[i] = (a[i] >> bit) & 1;\n\
    \                z += !bits[i];\n            }\n            levels_.push_back({StaticBitVector(bits),\
    \ z});\n            for (std::size_t i = 0, l = 0, r = z; i < a.size(); ++i)\n\
    \                next[bits[i] ? r++ : l++] = a[i];\n            a.swap(next);\n\
    \        }\n    }\n    std::size_t size() const { return n_; }\n    std::pair<std::size_t,\
    \ std::size_t> interval(std::string_view p) const {\n        std::size_t l = 0,\
    \ r = n_ + 1;\n        for (std::size_t i = p.size(); i > 0 && l < r; --i) {\n\
    \            const unsigned c = static_cast<unsigned char>(p[i - 1]) + 1u;\n \
    \           l = less_[c] + rank(c, l);\n            r = less_[c] + rank(c, r);\n\
    \        }\n        return {l, r};\n    }\n    std::size_t count(std::string_view\
    \ p) const {\n        const auto [l, r] = interval(p);\n        return r - l;\n\
    \    }\n    std::size_t locate(std::size_t row) const {\n        if (row > n_)\
    \ throw std::out_of_range(\"FM row outside index\");\n        std::size_t delta\
    \ = 0;\n        while (!sampled_.get(row)) {\n            row = lf(row);\n   \
    \         ++delta;\n        }\n        return values_[sampled_.rank(row)] + delta;\n\
    \    }\n    std::vector<std::size_t> occurrences(std::string_view p) const {\n\
    \        const auto [l, r] = interval(p);\n        std::vector<std::size_t> out;\n\
    \        out.reserve(r - l);\n        for (auto row = l; row < r; ++row) out.push_back(locate(row));\n\
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/StaticBitVector.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: daily/string/FMIndex.hpp
  requiredBy:
  - tests/daily_text_indices.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/FMIndex.hpp
layout: document
title: "FM-index\u306B\u3088\u308B\u30D0\u30A4\u30C8\u5217\u306E\u7167\u5408\u3068\
  \u51FA\u73FE\u4F4D\u7F6E"
---

## 問題

固定バイト列 $S$ を前処理し、照会パターン $P$ が現れる位置の数と、各位置を求める。
前処理後は元の列や接尾辞配列の全体を持たない。

## API

- `eez::daily::FMIndex(s,period=32)`：文字列中の開始位置が $R=\mathrm{period}$ の倍数である接尾辞をサンプリングする。順位の倍数ではない。$R=0$ は `std::invalid_argument`。入力・パターンともに `std::string_view` で、NUL を含む全バイトを使える。
- `interval(p)`：一致する接尾辞の辞書順の半開区間。順位は0始まりで、順位0は空接尾辞。見つからない場合は空区間（挿入位置は保証しない）。
- `count(p)`：出現数。 `locate(row)`：順位 $[0,N]$ に対して開始位置を返す。順位0は位置 $N$ に対応し、範囲外は `std::out_of_range`。 `occurrences(p)`：出現開始位置を接尾辞の辞書順で返す。空パターンは全境界に一致するので `count("") == size()+1`。位置は数値順ではない。

~~~cpp
#include "daily/string/FMIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::FMIndex index("banana", 2);
    assert(index.count("ana") == 2);
    assert((index.occurrences("ana") == std::vector<std::size_t>{3, 1}));
}
~~~

## 計算量

長さ $N\ge2$ で構築時間 $O(N\log N)$。構築後の空間は $O(\lceil(N+1)/64\rceil+\lfloor N/R\rfloor)$ ワード（固定長のバイト頻度表を除く）。
長さ $M>0$ の `interval`・`count` は $O(M)$（各バイトで9段の rank）、空パターンは定数時間。
`locate` の LF 遷移は高々 $\min(R-1,N)$ 回。`occurrences` は一致数を $K$ として $O(M+K\min(R,N+1))$ 時間（$M=K=0$ では定数時間）。
