---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_string_matching.cpp
    title: tests/daily_string_matching.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/HammingMatching.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/HammingMatching.hpp
  bundledCode: "#line 2 \"daily/string/HammingMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/HammingMatching.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 8 \"daily/string/HammingMatching.hpp\"\
    \n#include <optional>\n#line 11 \"daily/string/HammingMatching.hpp\"\n#include\
    \ <string>\n#line 14 \"daily/string/HammingMatching.hpp\"\n\nnamespace eez::daily\
    \ {\n\nclass HammingIndex {\n    SuffixIndex index_;\n\n    template<class Visit>\n\
    \    std::optional<int> scan(int a, int b, int length, int limit, Visit&& visit)\
    \ const {\n        if (a < 0 || b < 0 || length < 0 || a > size() - length ||\
    \ b > size() - length || limit < 0)\n            throw std::out_of_range(\"substring\
    \ or mismatch limit\");\n        int count = 0;\n        for (int k = 0; k < length;)\
    \ {\n            const auto equal = index_.lce(a + k, b + k);\n            if\
    \ (equal >= length - k) break;\n            k += equal;\n            if (count\
    \ == limit) return std::nullopt;\n            ++count;\n            visit(k++);\n\
    \        }\n        return count;\n    }\n\npublic:\n    explicit HammingIndex(std::string_view\
    \ s) : index_(s) {}\n    template<std::integral T, std::size_t Extent>\n    explicit\
    \ HammingIndex(std::span<T, Extent> s) : index_(s) {}\n    int size() const {\
    \ return index_.size(); }\n    std::optional<int> distance_at_most(int a, int\
    \ b, int length, int limit) const {\n        return scan(a, b, length, limit,\
    \ [](int) {});\n    }\n    std::optional<std::vector<int>> mismatch_positions(int\
    \ a, int b, int length, int limit) const {\n        std::vector<int> out;\n  \
    \      if (!scan(a, b, length, limit, [&](int k) { out.push_back(k); })) return\
    \ std::nullopt;\n        return out;\n    }\n};\n\ninline std::vector<int> hamming_matches(std::string_view\
    \ text, std::string_view pattern, int limit) {\n    if (limit < 0) throw std::out_of_range(\"\
    mismatch limit\");\n    const auto n = text.size(), m = pattern.size();\n    if\
    \ (m > n) return {};\n    constexpr std::size_t max = std::numeric_limits<int>::max()\
    \ - 1;\n    if (n > max) throw std::length_error(\"text too large\");\n    if\
    \ (std::size_t(limit) >= m) {\n        std::vector<int> out(n - m + 1);\n    \
    \    std::iota(out.begin(), out.end(), 0);\n        return out;\n    }\n    if\
    \ (m > max - n) throw std::length_error(\"combined text and pattern too large\"\
    );\n    std::string joined(text);\n    joined.append(pattern);\n    const HammingIndex\
    \ index(joined);\n    std::vector<int> out;\n    for (auto i = 0; i <= static_cast<int>(n\
    \ - m); ++i)\n        if (index.distance_at_most(i, static_cast<int>(n), static_cast<int>(m),\
    \ limit)) out.push_back(i);\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/HammingMatching.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/HammingMatching.hpp.html\n\
    #include \"SuffixIndex.hpp\"\n#include <concepts>\n#include <cstddef>\n#include\
    \ <limits>\n#include <numeric>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <vector>\n\n\
    namespace eez::daily {\n\nclass HammingIndex {\n    SuffixIndex index_;\n\n  \
    \  template<class Visit>\n    std::optional<int> scan(int a, int b, int length,\
    \ int limit, Visit&& visit) const {\n        if (a < 0 || b < 0 || length < 0\
    \ || a > size() - length || b > size() - length || limit < 0)\n            throw\
    \ std::out_of_range(\"substring or mismatch limit\");\n        int count = 0;\n\
    \        for (int k = 0; k < length;) {\n            const auto equal = index_.lce(a\
    \ + k, b + k);\n            if (equal >= length - k) break;\n            k +=\
    \ equal;\n            if (count == limit) return std::nullopt;\n            ++count;\n\
    \            visit(k++);\n        }\n        return count;\n    }\n\npublic:\n\
    \    explicit HammingIndex(std::string_view s) : index_(s) {}\n    template<std::integral\
    \ T, std::size_t Extent>\n    explicit HammingIndex(std::span<T, Extent> s) :\
    \ index_(s) {}\n    int size() const { return index_.size(); }\n    std::optional<int>\
    \ distance_at_most(int a, int b, int length, int limit) const {\n        return\
    \ scan(a, b, length, limit, [](int) {});\n    }\n    std::optional<std::vector<int>>\
    \ mismatch_positions(int a, int b, int length, int limit) const {\n        std::vector<int>\
    \ out;\n        if (!scan(a, b, length, limit, [&](int k) { out.push_back(k);\
    \ })) return std::nullopt;\n        return out;\n    }\n};\n\ninline std::vector<int>\
    \ hamming_matches(std::string_view text, std::string_view pattern, int limit)\
    \ {\n    if (limit < 0) throw std::out_of_range(\"mismatch limit\");\n    const\
    \ auto n = text.size(), m = pattern.size();\n    if (m > n) return {};\n    constexpr\
    \ std::size_t max = std::numeric_limits<int>::max() - 1;\n    if (n > max) throw\
    \ std::length_error(\"text too large\");\n    if (std::size_t(limit) >= m) {\n\
    \        std::vector<int> out(n - m + 1);\n        std::iota(out.begin(), out.end(),\
    \ 0);\n        return out;\n    }\n    if (m > max - n) throw std::length_error(\"\
    combined text and pattern too large\");\n    std::string joined(text);\n    joined.append(pattern);\n\
    \    const HammingIndex index(joined);\n    std::vector<int> out;\n    for (auto\
    \ i = 0; i <= static_cast<int>(n - m); ++i)\n        if (index.distance_at_most(i,\
    \ static_cast<int>(n), static_cast<int>(m), limit)) out.push_back(i);\n    return\
    \ out;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: daily/string/HammingMatching.hpp
  requiredBy:
  - tests/daily_string_matching.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/HammingMatching.hpp
layout: document
title: "\u4E0D\u4E00\u81F4\u6570\u4E0A\u9650\u4ED8\u304D\u306E\u90E8\u5206\u6587\u5B57\
  \u5217\u7167\u5408"
---

## 問題

同じ長さの 2 つの連続部分列に対して、異なる要素の位置数を求める。
また、本文 $S$ に対して、パターン $P$ との不一致が高々 $K$ 個となる開始位置をすべて求める。
置換で説明できる差だけを数え、挿入や削除によるずれは許さない。

## API

名前空間は `eez::daily`。

- `HammingIndex(s)`：文字列（バイト単位）、または同じ整数型の要素を並べた `std::span` を前処理する。同一列上の複数の問い合わせに使える。
- `distance_at_most(a,b,len,k)`：$[a,a+len)$ と $[b,b+len)$ の正確な不一致数を、$k$ 以下の場合に返す。$k$ を超える場合は `std::nullopt`。
- `mismatch_positions(a,b,len,k)`：不一致になった区間先頭からの相対位置を昇順で返す。上限超過は `std::nullopt`。開始位置と長さは非負で各区間が列に収まること。負の上限を含む範囲違反は `std::out_of_range`。末尾での長さ0は可。
- `hamming_matches(text,pattern,k)`：不一致が $k$ 個以下の開始位置を昇順で返す。空パターンは全境界に一致する。本文より長いパターンの結果は空。負の上限は `std::out_of_range`。

~~~cpp
#include "daily/string/HammingMatching.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const HammingIndex index("abaabb");
    assert((index.mismatch_positions(0, 3, 3, 1) == std::vector<int>{2}));
    assert((hamming_matches("abxab", "abc", 1) == std::vector<int>{0}));
}
~~~

## 計算量

索引の長さを $N$ とし、構築は時間 $O(N\log N)$、空間 $O(N+(N/64)\log(N/64+1))$。
問い合わせでは接尾辞配列に基づく一致長で一致区間を飛ばし、長さ $L$・上限 $K$ に対し出力込みで $O(1+\min(L,K))$。
全開始位置の照合は $S,P$ の連結を構築して、位置ごとに同じ照会を行う。$K\ge|P|$ なら全開始位置をそのまま返し、連結の前処理はしない。
照合で扱う開始位置のため本文長は `INT_MAX` 未満。通常分岐で索引を作るときは連結長にも同じ上限を使う。ハッシュは使わない。
