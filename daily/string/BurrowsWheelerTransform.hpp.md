---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_toolbox.cpp
    title: tests/daily_text_toolbox.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/BurrowsWheelerTransform.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/BurrowsWheelerTransform.hpp
  bundledCode: "#line 2 \"daily/string/BurrowsWheelerTransform.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/BurrowsWheelerTransform.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 4 \"daily/string/BurrowsWheelerTransform.hpp\"\
    \n#include <array>\n#line 8 \"daily/string/BurrowsWheelerTransform.hpp\"\n#include\
    \ <string>\n#line 11 \"daily/string/BurrowsWheelerTransform.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct BurrowsWheelerTransform {\n    std::string last;\n  \
    \  std::size_t primary; // Position of the removed sentinel in the full last column.\n\
    };\n\ninline BurrowsWheelerTransform burrows_wheeler_transform(std::string_view\
    \ s) {\n    if (s.empty()) return {{}, 0};\n    const SuffixIndex index(s);\n\
    \    BurrowsWheelerTransform out{{}, 0};\n    out.last.reserve(s.size());\n  \
    \  out.last.push_back(s.back()); // The sentinel-only suffix sorts first.\n  \
    \  const auto sa = index.suffix_array();\n    for (std::size_t i = 0; i < sa.size();\
    \ ++i)\n        if (sa[i]) out.last.push_back(s[sa[i] - 1]);\n        else out.primary\
    \ = i + 1;\n    return out;\n}\n\ninline std::string inverse_burrows_wheeler(const\
    \ BurrowsWheelerTransform& t) {\n    const std::size_t n = t.last.size();\n  \
    \  if (t.primary > n || n == std::numeric_limits<std::size_t>::max())\n      \
    \  throw std::invalid_argument(\"invalid Burrows-Wheeler primary row\");\n   \
    \ std::array<std::size_t, 256> count{};\n    for (unsigned char c : t.last) ++count[c];\n\
    \    for (std::size_t i = 0, sum = 1; i < count.size(); ++i) {\n        const\
    \ auto add = count[i];\n        count[i] = sum;\n        sum += add;\n    }\n\
    \    const auto last = [&](std::size_t i) { return t.last[i - (i > t.primary)];\
    \ };\n    std::vector<std::size_t> lf(n + 1);\n    for (std::size_t i = 0; i <=\
    \ n; ++i)\n        if (i != t.primary) lf[i] = count[static_cast<unsigned char>(last(i))]++;\n\
    \    std::string out(n, '\\0');\n    std::size_t row = t.primary;\n    for (std::size_t\
    \ i = n; i > 0; --i) {\n        row = lf[row];\n        if (row == t.primary)\
    \ throw std::invalid_argument(\"Burrows-Wheeler data has multiple cycles\");\n\
    \        out[i - 1] = last(row);\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/BurrowsWheelerTransform.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/BurrowsWheelerTransform.hpp.html\n\
    #include \"SuffixIndex.hpp\"\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct BurrowsWheelerTransform {\n    std::string\
    \ last;\n    std::size_t primary; // Position of the removed sentinel in the full\
    \ last column.\n};\n\ninline BurrowsWheelerTransform burrows_wheeler_transform(std::string_view\
    \ s) {\n    if (s.empty()) return {{}, 0};\n    const SuffixIndex index(s);\n\
    \    BurrowsWheelerTransform out{{}, 0};\n    out.last.reserve(s.size());\n  \
    \  out.last.push_back(s.back()); // The sentinel-only suffix sorts first.\n  \
    \  const auto sa = index.suffix_array();\n    for (std::size_t i = 0; i < sa.size();\
    \ ++i)\n        if (sa[i]) out.last.push_back(s[sa[i] - 1]);\n        else out.primary\
    \ = i + 1;\n    return out;\n}\n\ninline std::string inverse_burrows_wheeler(const\
    \ BurrowsWheelerTransform& t) {\n    const std::size_t n = t.last.size();\n  \
    \  if (t.primary > n || n == std::numeric_limits<std::size_t>::max())\n      \
    \  throw std::invalid_argument(\"invalid Burrows-Wheeler primary row\");\n   \
    \ std::array<std::size_t, 256> count{};\n    for (unsigned char c : t.last) ++count[c];\n\
    \    for (std::size_t i = 0, sum = 1; i < count.size(); ++i) {\n        const\
    \ auto add = count[i];\n        count[i] = sum;\n        sum += add;\n    }\n\
    \    const auto last = [&](std::size_t i) { return t.last[i - (i > t.primary)];\
    \ };\n    std::vector<std::size_t> lf(n + 1);\n    for (std::size_t i = 0; i <=\
    \ n; ++i)\n        if (i != t.primary) lf[i] = count[static_cast<unsigned char>(last(i))]++;\n\
    \    std::string out(n, '\\0');\n    std::size_t row = t.primary;\n    for (std::size_t\
    \ i = n; i > 0; --i) {\n        row = lf[row];\n        if (row == t.primary)\
    \ throw std::invalid_argument(\"Burrows-Wheeler data has multiple cycles\");\n\
    \        out[i - 1] = last(row);\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: daily/string/BurrowsWheelerTransform.hpp
  requiredBy:
  - tests/daily_text_toolbox.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/BurrowsWheelerTransform.hpp
layout: document
title: "Burrows\u2013Wheeler\u5909\u63DB\u3068\u9006\u5909\u63DB"
---

## 問題

バイト列の末尾に全バイトより小さい特別な番兵を1つ付け、すべての巡回シフトを辞書順に並べる。
その末尾列と番兵の位置を求める。また、この組から元のバイト列を復元する。

## API

名前空間は `eez::daily`。

- `burrows_wheeler_transform(s)`：番兵を除いた末尾列 `last` と、除く前の番兵の添字 `primary` を返す。`last` の長さは入力長 $N$。0始まりの `primary` は番兵を削除する前の位置なので $0\le\mathrm{primary}\le N$（空列では `{"",0}`）。明示的な長さの `std::string_view` を渡せば NUL も通常のバイトとして使える。
- `inverse_burrows_wheeler({last,primary})`：元の列を返す。範囲外の番兵位置や、復元経路が1周で全行を通らないデータには `std::invalid_argument`。
- バイトの大小は符号なしとして扱う。番兵なしの巡回版とは形式が異なる。

~~~cpp
#include "daily/string/BurrowsWheelerTransform.hpp"
#include <cassert>
int main() {
    const auto t = eez::daily::burrows_wheeler_transform("banana");
    assert(t.last == "annbaa" && t.primary == 4);
    assert(eez::daily::inverse_burrows_wheeler(t) == "banana");
}
~~~

## 計算量

長さ $N\ge2$ に対し変換は時間 $O(N\log N)$。構築時の空間は内部の接尾辞索引分を含めて $O(N+B\log(B+1))$、$B=\lceil(N-1)/64\rceil$。
逆変換は時間・空間ともに $O(N)$。バイト値ごとの領域は定数（256 種類）。空入力の逆変換は定数時間。
