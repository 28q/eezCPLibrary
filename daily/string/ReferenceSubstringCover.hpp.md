---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_reference_substring_cover.cpp
    title: tests/daily_reference_substring_cover.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/ReferenceSubstringCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/ReferenceSubstringCover.hpp
  bundledCode: "#line 2 \"daily/string/ReferenceSubstringCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ReferenceSubstringCover.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 8 \"daily/string/ReferenceSubstringCover.hpp\"\
    \n#include <iterator>\n#include <optional>\n#line 14 \"daily/string/ReferenceSubstringCover.hpp\"\
    \n\nnamespace eez::daily {\n\nclass ReferenceSubstringCover {\n    struct Run\
    \ { std::size_t base,length,document; bool reversed; };\n    std::vector<std::uint16_t>\
    \ corpus_;\n    std::vector<Run> runs_;\n    std::vector<int> sa_;\n\npublic:\n\
    \    struct Piece { std::size_t document,begin,end; bool reversed; };\n\n    explicit\
    \ ReferenceSubstringCover(std::span<const std::string_view> documents,\n     \
    \                                bool allow_reverse=false) {\n        constexpr\
    \ auto cap=std::size_t(std::numeric_limits<int>::max())-1;\n        const std::size_t\
    \ copies=allow_reverse?2:1;\n        std::size_t n=0;\n        for (auto s:documents)\
    \ {\n            if (s.size()>=(cap-n)/copies) throw std::length_error(\"reference\
    \ corpus too large\");\n            n+=copies*(s.size()+1);\n        }\n     \
    \   corpus_.reserve(n);\n        runs_.reserve(copies*documents.size());\n   \
    \     auto append=[&](std::string_view s,std::size_t doc,bool rev) {\n       \
    \     runs_.push_back({corpus_.size(),s.size(),doc,rev});\n            for (std::size_t\
    \ i=0;i<s.size();++i) {\n                const auto c=static_cast<unsigned char>(s[rev?s.size()-1-i:i]);\n\
    \                corpus_.push_back(unsigned(c)+1);\n            }\n          \
    \  corpus_.push_back(0);\n        };\n        for (std::size_t i=0;i<documents.size();++i)\
    \ {\n            append(documents[i],i,false);\n            if (allow_reverse)\
    \ append(documents[i],i,true);\n        }\n        const SuffixIndex index{std::span(corpus_)};\n\
    \        sa_.assign(index.suffix_array().begin(),index.suffix_array().end());\n\
    \    }\n    std::optional<Piece> longest_prefix(std::string_view pattern) const\
    \ {\n        auto lo=sa_.begin(),hi=sa_.end();\n        std::size_t length=0;\n\
    \        if (lo==hi) return std::nullopt;\n        for (unsigned char c:pattern)\
    \ {\n            auto value=[&](int pos) {\n                const auto i=std::size_t(pos)+length;\n\
    \                return i<corpus_.size()?unsigned(corpus_[i]):0U;\n          \
    \  };\n            const unsigned symbol=unsigned(c)+1;\n            const auto\
    \ l=std::partition_point(lo,hi,[&](int i){return value(i)<symbol;});\n       \
    \     const auto r=std::partition_point(l,hi,[&](int i){return value(i)<=symbol;});\n\
    \            if (l==r) break;\n            lo=l; hi=r; ++length;\n        }\n\
    \        if (!length) return std::nullopt;\n        const auto pos=std::size_t(*lo);\n\
    \        const auto& run=*std::prev(std::upper_bound(runs_.begin(),runs_.end(),pos,\n\
    \            [](std::size_t p,Run x){return p<x.base;}));\n        const auto\
    \ i=pos-run.base;\n        if (run.reversed) return Piece{run.document,run.length-i-length,run.length-i,true};\n\
    \        return Piece{run.document,i,i+length,false};\n    }\n    std::optional<std::vector<Piece>>\
    \ decompose(std::string_view target) const {\n        std::vector<Piece> out;\n\
    \        while (!target.empty()) {\n            const auto p=longest_prefix(target);\n\
    \            if (!p) return std::nullopt;\n            target.remove_prefix(p->end-p->begin);\n\
    \            out.push_back(*p);\n        }\n        return out;\n    }\n};\n\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ReferenceSubstringCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ReferenceSubstringCover.hpp.html\n\
    #include \"SuffixIndex.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <iterator>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\n\
    namespace eez::daily {\n\nclass ReferenceSubstringCover {\n    struct Run { std::size_t\
    \ base,length,document; bool reversed; };\n    std::vector<std::uint16_t> corpus_;\n\
    \    std::vector<Run> runs_;\n    std::vector<int> sa_;\n\npublic:\n    struct\
    \ Piece { std::size_t document,begin,end; bool reversed; };\n\n    explicit ReferenceSubstringCover(std::span<const\
    \ std::string_view> documents,\n                                     bool allow_reverse=false)\
    \ {\n        constexpr auto cap=std::size_t(std::numeric_limits<int>::max())-1;\n\
    \        const std::size_t copies=allow_reverse?2:1;\n        std::size_t n=0;\n\
    \        for (auto s:documents) {\n            if (s.size()>=(cap-n)/copies) throw\
    \ std::length_error(\"reference corpus too large\");\n            n+=copies*(s.size()+1);\n\
    \        }\n        corpus_.reserve(n);\n        runs_.reserve(copies*documents.size());\n\
    \        auto append=[&](std::string_view s,std::size_t doc,bool rev) {\n    \
    \        runs_.push_back({corpus_.size(),s.size(),doc,rev});\n            for\
    \ (std::size_t i=0;i<s.size();++i) {\n                const auto c=static_cast<unsigned\
    \ char>(s[rev?s.size()-1-i:i]);\n                corpus_.push_back(unsigned(c)+1);\n\
    \            }\n            corpus_.push_back(0);\n        };\n        for (std::size_t\
    \ i=0;i<documents.size();++i) {\n            append(documents[i],i,false);\n \
    \           if (allow_reverse) append(documents[i],i,true);\n        }\n     \
    \   const SuffixIndex index{std::span(corpus_)};\n        sa_.assign(index.suffix_array().begin(),index.suffix_array().end());\n\
    \    }\n    std::optional<Piece> longest_prefix(std::string_view pattern) const\
    \ {\n        auto lo=sa_.begin(),hi=sa_.end();\n        std::size_t length=0;\n\
    \        if (lo==hi) return std::nullopt;\n        for (unsigned char c:pattern)\
    \ {\n            auto value=[&](int pos) {\n                const auto i=std::size_t(pos)+length;\n\
    \                return i<corpus_.size()?unsigned(corpus_[i]):0U;\n          \
    \  };\n            const unsigned symbol=unsigned(c)+1;\n            const auto\
    \ l=std::partition_point(lo,hi,[&](int i){return value(i)<symbol;});\n       \
    \     const auto r=std::partition_point(l,hi,[&](int i){return value(i)<=symbol;});\n\
    \            if (l==r) break;\n            lo=l; hi=r; ++length;\n        }\n\
    \        if (!length) return std::nullopt;\n        const auto pos=std::size_t(*lo);\n\
    \        const auto& run=*std::prev(std::upper_bound(runs_.begin(),runs_.end(),pos,\n\
    \            [](std::size_t p,Run x){return p<x.base;}));\n        const auto\
    \ i=pos-run.base;\n        if (run.reversed) return Piece{run.document,run.length-i-length,run.length-i,true};\n\
    \        return Piece{run.document,i,i+length,false};\n    }\n    std::optional<std::vector<Piece>>\
    \ decompose(std::string_view target) const {\n        std::vector<Piece> out;\n\
    \        while (!target.empty()) {\n            const auto p=longest_prefix(target);\n\
    \            if (!p) return std::nullopt;\n            target.remove_prefix(p->end-p->begin);\n\
    \            out.push_back(*p);\n        }\n        return out;\n    }\n};\n\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: daily/string/ReferenceSubstringCover.hpp
  requiredBy:
  - tests/daily_reference_substring_cover.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/ReferenceSubstringCover.hpp
layout: document
title: "\u53C2\u7167\u6587\u5B57\u5217\u306E\u9023\u7D9A\u533A\u9593\u306B\u3088\u308B\
  \u6700\u5C0F\u5206\u5272"
---

## 問題

参照となるバイト列の集合と対象列が与えられる。参照列の連続部分列を何度でも使い、対象列を表す最小個数の分割を求める。各部分を逆順で使用できる場合にも対応する。

## API

- `ReferenceSubstringCover(documents, allow_reverse=false)`：参照列を `string_view` の列で渡す。文書境界をまたいだ区間は使わない。逆順を許すかは構築時に指定し、各断片で独立に正順・逆順を選べる。
- `longest_prefix(text)`：使える最長の非空接頭辞の参照箇所。接頭辞がないか入力が空なら `std::nullopt`。
- `decompose(target)`：最小個数の分割を左から順に返す。不可能なら `nullopt`。空の対象列の分割は0個。
- `Piece` の `document` は参照列の 0-indexed 入力番号、`begin,end` は元の列での半開区間。`reversed` が真ならその区間を逆順で使用する。

~~~cpp
#include "daily/string/ReferenceSubstringCover.hpp"
#include <cassert>
int main() {
    const std::string_view docs[] = {"abc"};
    const eez::daily::ReferenceSubstringCover index(docs,true);
    const auto parts=index.decompose("cbaabc");
    assert(parts && parts->size()==2 && (*parts)[0].reversed);
}
~~~

## 計算量

参照列・区切り・有効なら逆順コピーを含めた合計長 $D$（`INT_MAX` 未満）に対して、構築時間 $O(D\log D)$、索引領域 $O(D)$。
照会は長さ $M>0$ の対象列に対して $O(M\log(D+2))$、$M=0$ なら定数。最長接頭辞照会は照合できた長さを $L$ として $O((L+1)\log(D+2))$。構築中だけ接尾辞索引の作業領域が追加で必要。

各位置から使える最長部分を選ぶ。より短い部分で区切った最適解があっても、最長部分の終端まで覆うパーツを捨て、最後のパーツの残りを使えば個数は増えない。
