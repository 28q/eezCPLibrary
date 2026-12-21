---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_substring_queries.cpp
    title: tests/daily_substring_queries.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-string/yosupo-distinct-substring-index.test.cpp
    title: verify/verify-yosupo-string/yosupo-distinct-substring-index.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/DistinctSubstringIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/DistinctSubstringIndex.hpp
  bundledCode: "#line 2 \"daily/string/DistinctSubstringIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DistinctSubstringIndex.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 8 \"daily/string/DistinctSubstringIndex.hpp\"\
    \n#include <optional>\n#line 14 \"daily/string/DistinctSubstringIndex.hpp\"\n\n\
    namespace eez::daily {\n\nclass DistinctSubstringIndex {\n    SuffixIndex index_;\n\
    \    std::vector<std::uint64_t> sums_{0};\n\n    int before(int rank) const {\n\
    \        return rank ? index_.adjacent_lcp()[rank - 1] : 0;\n    }\n    void build()\
    \ {\n        const auto sa = index_.suffix_array();\n        sums_.reserve(sa.size()\
    \ + 1);\n        // Longer prefixes of this suffix appear here for the first time\
    \ in lexicographic order.\n        for (int r = 0; r < size(); ++r)\n        \
    \    sums_.push_back(sums_.back() + (size() - sa[r] - before(r)));\n    }\n\n\
    public:\n    explicit DistinctSubstringIndex(std::string_view s, bool descending\
    \ = false)\n        : index_(s, descending) { build(); }\n    template<std::integral\
    \ T, std::size_t Extent>\n    explicit DistinctSubstringIndex(std::span<T, Extent>\
    \ s, bool descending = false)\n        : index_(s, descending) { build(); }\n\n\
    \    int size() const { return index_.size(); }\n    std::uint64_t count() const\
    \ { return sums_.back(); }\n\n    // Returns one [l,r) representing the kth distinct\
    \ nonempty substring.\n    std::optional<std::pair<int, int>> kth(std::uint64_t\
    \ k) const {\n        if (k >= count()) return std::nullopt;\n        const int\
    \ r = static_cast<int>(std::upper_bound(sums_.begin(), sums_.end(), k) - sums_.begin()\
    \ - 1);\n        const int start = index_.suffix_array()[r];\n        const auto\
    \ len = before(r) + 1 + static_cast<int>(k - sums_[r]);\n        return std::pair{start,\
    \ start + len};\n    }\n\n    std::uint64_t rank(int l, int r) const {\n     \
    \   if (l < 0 || l >= r || r > size()) throw std::out_of_range(\"nonempty substring\"\
    );\n        const int len = r - l;\n        const auto sa = index_.suffix_array();\n\
    \        int lo = 0, hi = index_.rank(l);\n        while (lo < hi) {\n       \
    \     const int mid = lo + (hi - lo) / 2;\n            if (index_.lce(sa[mid],\
    \ l) >= len) hi = mid;\n            else lo = mid + 1;\n        }\n        return\
    \ sums_[lo] + (len - 1 - before(lo));\n    }\n\n    std::vector<std::uint64_t>\
    \ counts_by_length() const {\n        const auto sa = index_.suffix_array();\n\
    \        std::vector<int> delta(sa.size() + 2);\n        for (int r = 0; r < size();\
    \ ++r) {\n            ++delta[before(r) + 1];\n            --delta[size() - sa[r]\
    \ + 1];\n        }\n        std::vector<std::uint64_t> counts(sa.size() + 1);\n\
    \        int sum = 0;\n        for (int i = 1; i <= size(); ++i) {\n         \
    \   sum += delta[i];\n            counts[i] = static_cast<std::uint64_t>(sum);\n\
    \        }\n        return counts;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DistinctSubstringIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/DistinctSubstringIndex.hpp.html\n\
    #include \"SuffixIndex.hpp\"\n#include <algorithm>\n#include <concepts>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass DistinctSubstringIndex {\n    SuffixIndex index_;\n\
    \    std::vector<std::uint64_t> sums_{0};\n\n    int before(int rank) const {\n\
    \        return rank ? index_.adjacent_lcp()[rank - 1] : 0;\n    }\n    void build()\
    \ {\n        const auto sa = index_.suffix_array();\n        sums_.reserve(sa.size()\
    \ + 1);\n        // Longer prefixes of this suffix appear here for the first time\
    \ in lexicographic order.\n        for (int r = 0; r < size(); ++r)\n        \
    \    sums_.push_back(sums_.back() + (size() - sa[r] - before(r)));\n    }\n\n\
    public:\n    explicit DistinctSubstringIndex(std::string_view s, bool descending\
    \ = false)\n        : index_(s, descending) { build(); }\n    template<std::integral\
    \ T, std::size_t Extent>\n    explicit DistinctSubstringIndex(std::span<T, Extent>\
    \ s, bool descending = false)\n        : index_(s, descending) { build(); }\n\n\
    \    int size() const { return index_.size(); }\n    std::uint64_t count() const\
    \ { return sums_.back(); }\n\n    // Returns one [l,r) representing the kth distinct\
    \ nonempty substring.\n    std::optional<std::pair<int, int>> kth(std::uint64_t\
    \ k) const {\n        if (k >= count()) return std::nullopt;\n        const int\
    \ r = static_cast<int>(std::upper_bound(sums_.begin(), sums_.end(), k) - sums_.begin()\
    \ - 1);\n        const int start = index_.suffix_array()[r];\n        const auto\
    \ len = before(r) + 1 + static_cast<int>(k - sums_[r]);\n        return std::pair{start,\
    \ start + len};\n    }\n\n    std::uint64_t rank(int l, int r) const {\n     \
    \   if (l < 0 || l >= r || r > size()) throw std::out_of_range(\"nonempty substring\"\
    );\n        const int len = r - l;\n        const auto sa = index_.suffix_array();\n\
    \        int lo = 0, hi = index_.rank(l);\n        while (lo < hi) {\n       \
    \     const int mid = lo + (hi - lo) / 2;\n            if (index_.lce(sa[mid],\
    \ l) >= len) hi = mid;\n            else lo = mid + 1;\n        }\n        return\
    \ sums_[lo] + (len - 1 - before(lo));\n    }\n\n    std::vector<std::uint64_t>\
    \ counts_by_length() const {\n        const auto sa = index_.suffix_array();\n\
    \        std::vector<int> delta(sa.size() + 2);\n        for (int r = 0; r < size();\
    \ ++r) {\n            ++delta[before(r) + 1];\n            --delta[size() - sa[r]\
    \ + 1];\n        }\n        std::vector<std::uint64_t> counts(sa.size() + 1);\n\
    \        int sum = 0;\n        for (int i = 1; i <= size(); ++i) {\n         \
    \   sum += delta[i];\n            counts[i] = static_cast<std::uint64_t>(sum);\n\
    \        }\n        return counts;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: daily/string/DistinctSubstringIndex.hpp
  requiredBy:
  - tests/daily_substring_queries.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-string/yosupo-distinct-substring-index.test.cpp
documentation_of: daily/string/DistinctSubstringIndex.hpp
layout: document
title: "\u7570\u306A\u308B\u90E8\u5206\u6587\u5B57\u5217\u306E\u500B\u6570\u30FB\u8F9E\
  \u66F8\u9806\u9806\u4F4D"
---

## 問題

固定列 $S$ の空でない連続部分列を、内容が同じものは 1 個と数えて辞書順に並べる。
総数と長さ別の個数、指定部分列の順位、指定順位の部分列を求める。

## API

名前空間は `eez::daily`。

- `DistinctSubstringIndex(s, descending=false)`：`string_view` または整数列の `span` を前処理する。`size()` は入力の長さ。`descending=true` は各要素の大小だけを逆にする。接頭辞なら短い列が先。
- `count()`：全長さの総数。`counts_by_length()[k]`：長さ $k$ の種類数。添字 $0$ の値は $0$。総数と長さ別の個数は `uint64_t`。空入力で総数0・長さ別 `[0]`。
- `rank(l,r)`：非空の $[l,r)$ の内容が辞書順で何番目かを0始まりで返す。空区間や範囲外は `std::out_of_range`。
- `kth(k)`：0始まりの順位 $k$ の内容を表す半開区間を 1 つ返す。範囲外は `nullopt`。最左の出現に限らない。

~~~cpp
#include "daily/string/DistinctSubstringIndex.hpp"
#include <cassert>
#include <string_view>
int main() {
    std::string_view s = "aba";
    const eez::daily::DistinctSubstringIndex index(s);
    assert(index.count() == 5 && index.rank(0, 3) == 2);
    auto [l, r] = *index.kth(3);
    assert(s.substr(l, r - l) == "b");
}
~~~

## 計算量

構築は時間 $O(N\log N)$、空間 $O(N+(N/64)\log(N/64+1))$。
総数は $O(1)$、長さ別の全種類数は $O(N)$、順位・選択は各 $O(\log N)$。

## 検証

[Library Checker: Number of Substrings](https://judge.yosupo.jp/problem/number_of_substrings) は総数のみを検証。順位・選択・長さ別個数は独立の全列挙と照合。
