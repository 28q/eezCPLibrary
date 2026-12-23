---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/string/PeriodicSubstringQueries.hpp
    title: "\u9023\u7D9A\u533A\u9593\u306E\u77ED\u3044\u6700\u5C0F\u5468\u671F\u3092\
      \u4E00\u62EC\u691C\u7D22 (PeriodicSubstringQueries)"
  - icon: ':warning:'
    path: tests/periodic_substring_queries.cpp
    title: tests/periodic_substring_queries.cpp
  - icon: ':warning:'
    path: tests/periodic_substring_queries_example.cpp
    title: tests/periodic_substring_queries_example.cpp
  - icon: ':warning:'
    path: tests/runs.cpp
    title: tests/runs.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-string/yosupo-run-enumerate.test.cpp
    title: verify/verify-yosupo-string/yosupo-run-enumerate.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/Runs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/Runs.hpp
  bundledCode: "#line 2 \"daily/string/Runs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/Runs.hpp.html\n\
    \n#line 2 \"daily/string/SuffixIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/Runs.hpp\"\n\n\
    #line 7 \"daily/string/Runs.hpp\"\n#include <compare>\n#line 12 \"daily/string/Runs.hpp\"\
    \n#include <string>\n#line 14 \"daily/string/Runs.hpp\"\n#include <type_traits>\n\
    #line 16 \"daily/string/Runs.hpp\"\n\nnamespace eez::daily {\n\nstruct Run {\n\
    \    int period,left,right;\n    auto operator<=>(const Run&) const = default;\n\
    };\n\n// Longest Lyndon word starting at each position, in the index's symbol\
    \ order.\ninline std::vector<int> lyndon_prefix_lengths(const SuffixIndex& index)\
    \ {\n    const int n=index.size();\n    const auto rank=index.inverse_ranks();\n\
    \    std::vector<int> lengths(n),stack{n}; // sentinel is smaller than any suffix\n\
    \    for(int i=n;i-- > 0;) {\n        while(stack.back()!=n && rank[stack.back()]>rank[i])\
    \ stack.pop_back();\n        lengths[i]=stack.back()-i;\n        stack.push_back(i);\n\
    \    }\n    return lengths;\n}\n\nnamespace runs_detail {\ninline void collect(const\
    \ SuffixIndex& index,const SuffixIndex& reverse,std::vector<Run>& out) {\n   \
    \ const int n=index.size();\n    const auto lengths=lyndon_prefix_lengths(index);\n\
    \    for(int i=0;i<n;++i) {\n        const int p=lengths[i],j=i+p;\n        int\
    \ left=reverse.lce(n-i,n-j),right=index.lce(i,j);\n        if(left+right>=p) out.push_back({p,i-left,j+right});\n\
    \    }\n}\ntemplate<class Make>\nstd::vector<Run> enumerate(const SuffixIndex&\
    \ reverse,Make make_index) {\n    std::vector<Run> out;\n    collect(make_index(false),reverse,out);\n\
    \    collect(make_index(true),reverse,out);\n    std::sort(out.begin(),out.end());\n\
    \    out.erase(std::unique(out.begin(),out.end()),out.end());\n    return out;\n\
    }\n} // namespace runs_detail\n\n// Intervals are half-open and use their minimum\
    \ period. Returned once each,\n// sorted by (period,left,right).\ninline std::vector<Run>\
    \ enumerate_runs(std::string_view text) {\n    if(text.size()<2) return {};\n\
    \    if(text.size()>=std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"run index too large\");\n    std::string reversed(text.rbegin(),text.rend());\n\
    \    SuffixIndex rev(reversed);\n    return runs_detail::enumerate(rev,[&](bool\
    \ desc){return SuffixIndex(text,desc);});\n}\n\ntemplate<std::integral I,std::size_t\
    \ E>\nstd::vector<Run> enumerate_runs(std::span<I,E> text) {\n    if(text.size()<2)\
    \ return {};\n    if(text.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"run index too large\");\n    using Base=std::remove_cv_t<I>;\n\
    \    using Value=std::conditional_t<std::is_same_v<Base,bool>,unsigned char,Base>;\n\
    \    std::vector<Value> reversed;\n    reversed.reserve(text.size());\n    for(auto\
    \ i=text.rbegin();i!=text.rend();++i) reversed.push_back(Value(*i));\n    SuffixIndex\
    \ rev{std::span<const Value>(reversed)};\n    return runs_detail::enumerate(rev,[&](bool\
    \ desc){return SuffixIndex(text,desc);});\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/Runs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/Runs.hpp.html\n\n#include \"\
    SuffixIndex.hpp\"\n\n#include <algorithm>\n#include <compare>\n#include <concepts>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <type_traits>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct Run {\n    int period,left,right;\n    auto operator<=>(const\
    \ Run&) const = default;\n};\n\n// Longest Lyndon word starting at each position,\
    \ in the index's symbol order.\ninline std::vector<int> lyndon_prefix_lengths(const\
    \ SuffixIndex& index) {\n    const int n=index.size();\n    const auto rank=index.inverse_ranks();\n\
    \    std::vector<int> lengths(n),stack{n}; // sentinel is smaller than any suffix\n\
    \    for(int i=n;i-- > 0;) {\n        while(stack.back()!=n && rank[stack.back()]>rank[i])\
    \ stack.pop_back();\n        lengths[i]=stack.back()-i;\n        stack.push_back(i);\n\
    \    }\n    return lengths;\n}\n\nnamespace runs_detail {\ninline void collect(const\
    \ SuffixIndex& index,const SuffixIndex& reverse,std::vector<Run>& out) {\n   \
    \ const int n=index.size();\n    const auto lengths=lyndon_prefix_lengths(index);\n\
    \    for(int i=0;i<n;++i) {\n        const int p=lengths[i],j=i+p;\n        int\
    \ left=reverse.lce(n-i,n-j),right=index.lce(i,j);\n        if(left+right>=p) out.push_back({p,i-left,j+right});\n\
    \    }\n}\ntemplate<class Make>\nstd::vector<Run> enumerate(const SuffixIndex&\
    \ reverse,Make make_index) {\n    std::vector<Run> out;\n    collect(make_index(false),reverse,out);\n\
    \    collect(make_index(true),reverse,out);\n    std::sort(out.begin(),out.end());\n\
    \    out.erase(std::unique(out.begin(),out.end()),out.end());\n    return out;\n\
    }\n} // namespace runs_detail\n\n// Intervals are half-open and use their minimum\
    \ period. Returned once each,\n// sorted by (period,left,right).\ninline std::vector<Run>\
    \ enumerate_runs(std::string_view text) {\n    if(text.size()<2) return {};\n\
    \    if(text.size()>=std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"run index too large\");\n    std::string reversed(text.rbegin(),text.rend());\n\
    \    SuffixIndex rev(reversed);\n    return runs_detail::enumerate(rev,[&](bool\
    \ desc){return SuffixIndex(text,desc);});\n}\n\ntemplate<std::integral I,std::size_t\
    \ E>\nstd::vector<Run> enumerate_runs(std::span<I,E> text) {\n    if(text.size()<2)\
    \ return {};\n    if(text.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"run index too large\");\n    using Base=std::remove_cv_t<I>;\n\
    \    using Value=std::conditional_t<std::is_same_v<Base,bool>,unsigned char,Base>;\n\
    \    std::vector<Value> reversed;\n    reversed.reserve(text.size());\n    for(auto\
    \ i=text.rbegin();i!=text.rend();++i) reversed.push_back(Value(*i));\n    SuffixIndex\
    \ rev{std::span<const Value>(reversed)};\n    return runs_detail::enumerate(rev,[&](bool\
    \ desc){return SuffixIndex(text,desc);});\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: daily/string/Runs.hpp
  requiredBy:
  - tests/periodic_substring_queries_example.cpp
  - tests/periodic_substring_queries.cpp
  - tests/runs.cpp
  - daily/string/PeriodicSubstringQueries.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-string/yosupo-run-enumerate.test.cpp
documentation_of: daily/string/Runs.hpp
layout: document
title: "\u6700\u5927\u5468\u671F\u533A\u9593\uFF08runs\uFF09\u3068\u6700\u9577 Lyndon\
  \ \u63A5\u982D\u8F9E"
---

列 $S$ に対して、区間の最小周期を $p$ としたとき、長さが $2p$ 以上で、その周期を保ったまま左右どちらにも1要素延ばせない区間を列挙する。区間長が $p$ の倍数である必要はない。
例えば列全体が同じ文字だけで長さ 2 以上なら、その全体が周期 1 の
一つの run になります。

```cpp
#include "daily/string/Runs.hpp"

int main() {
    auto runs = eez::daily::enumerate_runs("ababa");
    // ab の繰り返しを保つ最大区間は [0, 5)、最小周期は 2。
    return runs.size() != 1 || runs[0] != eez::daily::Run{2, 0, 5};
}
```

## API

- `eez::daily::enumerate_runs(text)`: `std::string_view` または
  整数型を要素とする `std::span` を受け取ります。`Run` のフィールドは
  `period, left, right` で、周期は最小周期、区間は半開 `[left,right)` です。
  結果は重複なしで `(period,left,right)` の順に整列した `std::vector<Run>`。`left` と `right` は0始まりの境界。列長が `INT_MAX` 以上なら `std::length_error`。
  空の列や一要素の列には run がありません。
- `eez::daily::lyndon_prefix_lengths(const SuffixIndex& index)`:
  各位置から始まる最長 Lyndon 語の長さを返します。
  Lyndon 語は非空で、自身の任意の真の非空接尾辞より辞書順で小さい語です。
  文字順は渡した `SuffixIndex` の順序に従います。

文字列は符号なしバイト列。NUL があれば、長さを明示した `std::string_view` を渡す。
整数列の比較は値の順序に従います。二つの文字順を使いますが、
列挙される周期区間そのものは順序に依存しません。

[Bannai et al. の L-root の性質](https://arxiv.org/abs/1406.0263)を用い、
通常・逆順それぞれの文字順で最長 Lyndon 語を調べます。
直後と比較し、周期を保てる限界まで左右それぞれに延ばします。
長さが周期の 2 倍以上なら出力候補です。
候補内の Lyndon 語は同じ周期長を持ち、真の接頭辞と接尾辞が一致しないため、
候補の周期より短い周期を持つことはありません。
左右へ伸ばせる限り伸ばしたため、得られた区間は極大です。

`lyndon_prefix_lengths` は単調スタックで O(N) 時間・領域です。
`enumerate_runs` は `SuffixIndex` を用いて O(N log N) 時間、
O(N + (N/64) log(N/64+1)) 領域です。空列・1要素の runs の列挙は定数時間。C++20・SIMD 不要です。
