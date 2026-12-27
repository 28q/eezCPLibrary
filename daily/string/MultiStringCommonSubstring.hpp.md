---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/string/FixedWordBuildAndRewrite.hpp
    title: "\u5168\u6587\u8907\u88FD\u30FB\u4E00\u62EC\u6607\u683C\u30FB\u30ED\u30B0\
      \u5FA9\u5143\u306A\u3069\u306E\u6587\u5B57\u5217\u69CB\u7BC9"
  - icon: ':warning:'
    path: tests/daily_substring_queries.cpp
    title: tests/daily_substring_queries.cpp
  - icon: ':warning:'
    path: tests/fixed_string_operations_02.cpp
    title: tests/fixed_string_operations_02.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-string/yosupo-multi-string-longest-common-substring.test.cpp
    title: verify/verify-yosupo-string/yosupo-multi-string-longest-common-substring.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/MultiStringCommonSubstring.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/MultiStringCommonSubstring.hpp
  bundledCode: "#line 2 \"daily/string/MultiStringCommonSubstring.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/MultiStringCommonSubstring.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/MultiStringCommonSubstring.hpp\"\
    \n#include <deque>\n#line 11 \"daily/string/MultiStringCommonSubstring.hpp\"\n\
    \nnamespace eez::daily {\n\nstruct SharedSubstring {\n    int word = 0, start\
    \ = 0, length = 0;\n};\n\n// Counts input word IDs, not the number of occurrences\
    \ within one word.\ntemplate<class Words>\nSharedSubstring longest_shared_substring(const\
    \ Words& words, int at_least) {\n    constexpr auto max = std::size_t(std::numeric_limits<int>::max()\
    \ - 1);\n    if (at_least <= 0 || std::size_t(at_least) > words.size()) throw\
    \ std::out_of_range(\"word threshold\");\n    if (words.size() > max - 255) throw\
    \ std::length_error(\"too many words\");\n    const int q = static_cast<int>(words.size());\n\
    \    std::size_t total = words.size();\n    int nonempty = 0;\n    SharedSubstring\
    \ best;\n    for (int i = 0; i < q; ++i) {\n        const std::string_view s =\
    \ words[i];\n        if (s.size() > max - total) throw std::length_error(\"combined\
    \ text too large\");\n        total += s.size();\n        if (!s.empty()) ++nonempty;\n\
    \        if (at_least == 1 && s.size() > std::size_t(best.length))\n         \
    \   best = {i, 0, static_cast<int>(s.size())};\n    }\n    if (at_least == 1 ||\
    \ nonempty < at_least) return best;\n\n    std::vector<int> data, owner, starts;\n\
    \    data.reserve(total);\n    owner.reserve(total);\n    starts.reserve(q);\n\
    \    for (int id = 0; id < q; ++id) {\n        starts.push_back(static_cast<int>(data.size()));\n\
    \        for (unsigned char c : std::string_view(words[id])) {\n            data.push_back(q\
    \ + c);\n            owner.push_back(id);\n        }\n        data.push_back(id);\n\
    \        owner.push_back(-1);\n    }\n    const SuffixIndex index{std::span(data)};\n\
    \    const auto sa = index.suffix_array(), adj = index.adjacent_lcp();\n\n   \
    \ std::vector<int> seen(q);\n    int present = 0;\n    std::deque<int> minima;\n\
    \    // Separator suffixes form exactly the first q ranks.\n    for (int l = q,\
    \ r = q; r < index.size(); ++r) {\n        if (l < r) {\n            const int\
    \ edge = r - 1;\n            while (!minima.empty() && adj[minima.back()] >= adj[edge])\
    \ minima.pop_back();\n            minima.push_back(edge);\n        }\n       \
    \ if (++seen[owner[sa[r]]] == 1) ++present;\n        while (present >= at_least)\
    \ {\n            const int len = adj[minima.front()];\n            if (len > best.length)\
    \ {\n                const int p = sa[l], id = owner[p];\n                best\
    \ = {id, p - starts[id], len};\n            }\n            if (--seen[owner[sa[l++]]]\
    \ == 0) --present;\n            if (!minima.empty() && minima.front() < l) minima.pop_front();\n\
    \        }\n    }\n    return best;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/MultiStringCommonSubstring.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/MultiStringCommonSubstring.hpp.html\n\
    #include \"SuffixIndex.hpp\"\n#include <cstddef>\n#include <deque>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct SharedSubstring {\n    int word = 0, start\
    \ = 0, length = 0;\n};\n\n// Counts input word IDs, not the number of occurrences\
    \ within one word.\ntemplate<class Words>\nSharedSubstring longest_shared_substring(const\
    \ Words& words, int at_least) {\n    constexpr auto max = std::size_t(std::numeric_limits<int>::max()\
    \ - 1);\n    if (at_least <= 0 || std::size_t(at_least) > words.size()) throw\
    \ std::out_of_range(\"word threshold\");\n    if (words.size() > max - 255) throw\
    \ std::length_error(\"too many words\");\n    const int q = static_cast<int>(words.size());\n\
    \    std::size_t total = words.size();\n    int nonempty = 0;\n    SharedSubstring\
    \ best;\n    for (int i = 0; i < q; ++i) {\n        const std::string_view s =\
    \ words[i];\n        if (s.size() > max - total) throw std::length_error(\"combined\
    \ text too large\");\n        total += s.size();\n        if (!s.empty()) ++nonempty;\n\
    \        if (at_least == 1 && s.size() > std::size_t(best.length))\n         \
    \   best = {i, 0, static_cast<int>(s.size())};\n    }\n    if (at_least == 1 ||\
    \ nonempty < at_least) return best;\n\n    std::vector<int> data, owner, starts;\n\
    \    data.reserve(total);\n    owner.reserve(total);\n    starts.reserve(q);\n\
    \    for (int id = 0; id < q; ++id) {\n        starts.push_back(static_cast<int>(data.size()));\n\
    \        for (unsigned char c : std::string_view(words[id])) {\n            data.push_back(q\
    \ + c);\n            owner.push_back(id);\n        }\n        data.push_back(id);\n\
    \        owner.push_back(-1);\n    }\n    const SuffixIndex index{std::span(data)};\n\
    \    const auto sa = index.suffix_array(), adj = index.adjacent_lcp();\n\n   \
    \ std::vector<int> seen(q);\n    int present = 0;\n    std::deque<int> minima;\n\
    \    // Separator suffixes form exactly the first q ranks.\n    for (int l = q,\
    \ r = q; r < index.size(); ++r) {\n        if (l < r) {\n            const int\
    \ edge = r - 1;\n            while (!minima.empty() && adj[minima.back()] >= adj[edge])\
    \ minima.pop_back();\n            minima.push_back(edge);\n        }\n       \
    \ if (++seen[owner[sa[r]]] == 1) ++present;\n        while (present >= at_least)\
    \ {\n            const int len = adj[minima.front()];\n            if (len > best.length)\
    \ {\n                const int p = sa[l], id = owner[p];\n                best\
    \ = {id, p - starts[id], len};\n            }\n            if (--seen[owner[sa[l++]]]\
    \ == 0) --present;\n            if (!minima.empty() && minima.front() < l) minima.pop_front();\n\
    \        }\n    }\n    return best;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: daily/string/MultiStringCommonSubstring.hpp
  requiredBy:
  - daily/string/FixedWordBuildAndRewrite.hpp
  - tests/daily_substring_queries.cpp
  - tests/fixed_string_operations_02.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-string/yosupo-multi-string-longest-common-substring.test.cpp
documentation_of: daily/string/MultiStringCommonSubstring.hpp
layout: document
title: "K \u672C\u4EE5\u4E0A\u306E\u6587\u5B57\u5217\u306B\u5171\u901A\u3059\u308B\
  \u6700\u9577\u90E8\u5206\u6587\u5B57\u5217"
---

## 問題

$Q$ 本の文字列と整数 $K$ に対して、異なる入力 ID のうち少なくとも $K$ 本に現れる最長の連続部分列を求める。
同じ入力内の複数回の出現は、1 本と数える。同一内容でも異なる入力 ID は別々に数える。

## API

名前空間は `eez::daily`。

- `longest_shared_substring(words,k)`：$1\le k\le Q$ に対し、答えの一つを `{word,start,length}` で返す。$k$ がこの範囲外なら `std::out_of_range`。
- `word` と `start` はそれぞれ元の文字列IDとその中での開始位置（どちらも0始まり）。`length` はバイト数。
- 非空の候補がないときは `{0,0,0}`。$k=1$ では最長の入力文字列を返し、同じ長さなら入力順の最初。空文字列や NUL を含むバイト列も可。
- 全文字列の長さと区切り文字数の合計は `INT_MAX` 未満、文字列数は `INT_MAX-256` 以下。超過は `std::length_error`。

~~~cpp
#include "daily/string/MultiStringCommonSubstring.hpp"
#include <cassert>
#include <string_view>
#include <vector>
int main() {
    using namespace std::literals;
    const std::vector words{"ababc"sv, "zzabx"sv, "xabyy"sv};
    const auto [id, start, length] = eez::daily::longest_shared_substring(words, 3);
    assert(length == 2 && words[id].substr(start, length) == "ab");
}
~~~

## 計算量

区切りを含めた合計長を $T$ とする。
時間 $O(T\log T)$、領域 $O(T+(T/64)\log(T/64+1))$。$k=1$ や非空の入力が $k$ 本未満の場合は、文字列数に線形の検査だけで、接尾辞配列を作らない。
接尾辞配列上の区間を左右に動かし、含まれる入力 ID が $K$ 個以上ある間、隣接 LCP の最小値を調べる。

## 検証

[Library Checker: Longest Common Substring](https://judge.yosupo.jp/problem/longest_common_substring) は 2 本のケース。
3 本以上、重複、空列、バイト列は独立の全列挙と照合。
