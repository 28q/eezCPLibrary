---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_document_unique_substrings.cpp
    title: tests/daily_document_unique_substrings.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/DocumentUniqueSubstrings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/DocumentUniqueSubstrings.hpp
  bundledCode: "#line 2 \"daily/string/DocumentUniqueSubstrings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DocumentUniqueSubstrings.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 8 \"daily/string/DocumentUniqueSubstrings.hpp\"\
    \n#include <optional>\n#line 14 \"daily/string/DocumentUniqueSubstrings.hpp\"\n\
    \nnamespace eez::daily {\n\nclass DocumentUniqueSubstrings {\npublic:\n    using\
    \ Interval=std::pair<std::size_t,std::size_t>;\nprivate:\n    std::vector<std::vector<int>>\
    \ lengths_;\n    std::vector<std::optional<Interval>> shortest_;\n\npublic:\n\
    \    explicit DocumentUniqueSubstrings(std::span<const std::string_view> documents)\n\
    \        : lengths_(documents.size()),shortest_(documents.size()) {\n        constexpr\
    \ auto limit=std::size_t(std::numeric_limits<int>::max())-1;\n        std::size_t\
    \ n=0;\n        for (auto d:documents) {\n            if (d.size()>=limit-n) throw\
    \ std::length_error(\"unique document corpus too large\");\n            n+=d.size()+1;\n\
    \        }\n        std::vector<std::uint16_t> text;\n        std::vector<int>\
    \ owner,begin;\n        text.reserve(n); owner.reserve(n); begin.reserve(documents.size());\n\
    \        for (std::size_t i=0;i<documents.size();++i) {\n            begin.push_back(int(text.size()));\n\
    \            lengths_[i].resize(documents[i].size(),0);\n            for (unsigned\
    \ char c:documents[i]) {\n                text.push_back(unsigned(c)+1);\n   \
    \             owner.push_back(int(i));\n            }\n            text.push_back(0);\
    \ owner.push_back(-1);\n        }\n        const SuffixIndex index{std::span(text)};\n\
    \        const auto sa=index.suffix_array(),lcp=index.adjacent_lcp();\n      \
    \  // Separator suffixes precede every nonempty in-document suffix.\n        const\
    \ auto head=documents.size();\n        std::vector<int> common(n,0);\n       \
    \ for (std::size_t l=head;l<n;) {\n            const auto id=owner[sa[l]];\n \
    \           auto r=l+1;\n            while (r<n && owner[sa[r]]==id) ++r;\n  \
    \          if (l>head) {\n                int shared=lcp[l-1];\n             \
    \   for (auto i=l;i<r;++i) {\n                    shared=std::min(shared,lcp[i-1]);\n\
    \                    common[i]=shared;\n                }\n            }\n   \
    \         if (r<n) {\n                int shared=lcp[r-1];\n                for\
    \ (auto i=r;i>l;) {\n                    --i;\n                    shared=std::min(shared,lcp[i]);\n\
    \                    common[i]=std::max(common[i],shared);\n                }\n\
    \            }\n            l=r;\n        }\n        for (std::size_t i=head;i<n;++i)\
    \ {\n            const auto p=sa[i],id=owner[p],local=p-begin[id];\n         \
    \   const auto candidate=common[i]+1;\n            const auto start=std::size_t(local),len=std::size_t(candidate);\n\
    \            if (len>lengths_[id].size()-start) continue;\n            lengths_[id][start]=candidate;\n\
    \            auto& best=shortest_[id];\n            // Scan in byte-lexicographic\
    \ order; only equal contents may replace a length tie.\n            if (!best\
    \ || len<best->second-best->first ||\n                (len==best->second-best->first\
    \ && start<best->first &&\n                 index.lce(p,begin[id]+int(best->first))>=candidate))\
    \ best=Interval{start,start+len};\n        }\n    }\n\n    std::optional<Interval>\
    \ shortest(std::size_t document) const { return shortest_.at(document); }\n  \
    \  std::optional<Interval> shortest_at(std::size_t document,std::size_t begin)\
    \ const {\n        const auto d=lengths_.at(document).at(begin);\n        if (!d)\
    \ return std::nullopt;\n        return Interval{begin,begin+std::size_t(d)};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DocumentUniqueSubstrings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/DocumentUniqueSubstrings.hpp.html\n\
    #include \"SuffixIndex.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass DocumentUniqueSubstrings {\npublic:\n    using\
    \ Interval=std::pair<std::size_t,std::size_t>;\nprivate:\n    std::vector<std::vector<int>>\
    \ lengths_;\n    std::vector<std::optional<Interval>> shortest_;\n\npublic:\n\
    \    explicit DocumentUniqueSubstrings(std::span<const std::string_view> documents)\n\
    \        : lengths_(documents.size()),shortest_(documents.size()) {\n        constexpr\
    \ auto limit=std::size_t(std::numeric_limits<int>::max())-1;\n        std::size_t\
    \ n=0;\n        for (auto d:documents) {\n            if (d.size()>=limit-n) throw\
    \ std::length_error(\"unique document corpus too large\");\n            n+=d.size()+1;\n\
    \        }\n        std::vector<std::uint16_t> text;\n        std::vector<int>\
    \ owner,begin;\n        text.reserve(n); owner.reserve(n); begin.reserve(documents.size());\n\
    \        for (std::size_t i=0;i<documents.size();++i) {\n            begin.push_back(int(text.size()));\n\
    \            lengths_[i].resize(documents[i].size(),0);\n            for (unsigned\
    \ char c:documents[i]) {\n                text.push_back(unsigned(c)+1);\n   \
    \             owner.push_back(int(i));\n            }\n            text.push_back(0);\
    \ owner.push_back(-1);\n        }\n        const SuffixIndex index{std::span(text)};\n\
    \        const auto sa=index.suffix_array(),lcp=index.adjacent_lcp();\n      \
    \  // Separator suffixes precede every nonempty in-document suffix.\n        const\
    \ auto head=documents.size();\n        std::vector<int> common(n,0);\n       \
    \ for (std::size_t l=head;l<n;) {\n            const auto id=owner[sa[l]];\n \
    \           auto r=l+1;\n            while (r<n && owner[sa[r]]==id) ++r;\n  \
    \          if (l>head) {\n                int shared=lcp[l-1];\n             \
    \   for (auto i=l;i<r;++i) {\n                    shared=std::min(shared,lcp[i-1]);\n\
    \                    common[i]=shared;\n                }\n            }\n   \
    \         if (r<n) {\n                int shared=lcp[r-1];\n                for\
    \ (auto i=r;i>l;) {\n                    --i;\n                    shared=std::min(shared,lcp[i]);\n\
    \                    common[i]=std::max(common[i],shared);\n                }\n\
    \            }\n            l=r;\n        }\n        for (std::size_t i=head;i<n;++i)\
    \ {\n            const auto p=sa[i],id=owner[p],local=p-begin[id];\n         \
    \   const auto candidate=common[i]+1;\n            const auto start=std::size_t(local),len=std::size_t(candidate);\n\
    \            if (len>lengths_[id].size()-start) continue;\n            lengths_[id][start]=candidate;\n\
    \            auto& best=shortest_[id];\n            // Scan in byte-lexicographic\
    \ order; only equal contents may replace a length tie.\n            if (!best\
    \ || len<best->second-best->first ||\n                (len==best->second-best->first\
    \ && start<best->first &&\n                 index.lce(p,begin[id]+int(best->first))>=candidate))\
    \ best=Interval{start,start+len};\n        }\n    }\n\n    std::optional<Interval>\
    \ shortest(std::size_t document) const { return shortest_.at(document); }\n  \
    \  std::optional<Interval> shortest_at(std::size_t document,std::size_t begin)\
    \ const {\n        const auto d=lengths_.at(document).at(begin);\n        if (!d)\
    \ return std::nullopt;\n        return Interval{begin,begin+std::size_t(d)};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: daily/string/DocumentUniqueSubstrings.hpp
  requiredBy:
  - tests/daily_document_unique_substrings.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/DocumentUniqueSubstrings.hpp
layout: document
title: "\u4ED6\u306E\u6587\u66F8\u306B\u73FE\u308C\u306A\u3044\u6700\u77ED\u306E\u90E8\
  \u5206\u6587\u5B57\u5217"
---

## 問題

複数のバイト列に対して、各列の中から、他のどの入力にも現れない最短の非空部分文字列を求める。同じ列の中で複数回現れてもよい。

## API

- `DocumentUniqueSubstrings(documents)`：`std::span<const std::string_view>` を受け取る。内容が同じ入力も別文書とし、空文書・埋め込み NUL も許す。各文書に区切り記号を1個ずつ加えた記号列の総長は `INT_MAX` 未満。超過は `std::length_error`。
- `shortest(document)`：最短の区間。長さが同じなら符号なしバイト順で辞書順最小、同じ内容なら左端が最小。
- `shortest_at(document,begin)`：指定した位置から始まる最短の区間。開始位置は文書内の有効なバイト位置。
- 区間は0始まり半開。該当なしは `std::nullopt`。文書番号や開始位置が範囲外なら `std::out_of_range`、文書末尾を開始位置にする場合も範囲外。元の本文は保持しないので、結果から文字列を取り出すには呼出側で本文を保持する。

~~~cpp
#include "daily/string/DocumentUniqueSubstrings.hpp"
#include <cassert>
int main() {
    const std::string_view docs[] = {"cab","ad","bad","c"};
    const eez::daily::DocumentUniqueSubstrings index(docs);
    const auto r=index.shortest(0);
    assert(r && r->first==1 && r->second==3 && !index.shortest(1));
}
~~~

## 計算量

区切り込みの総長 $N\ge2$ で構築時間 $O(N\log N)$、構築後の保持領域 $O(N)$。内部の接尾辞索引の区間最小値表を含む構築時の領域は $O(N+B\log(B+1))$、$B=\lceil(N-1)/64\rceil$。各照会は $O(1)$。

接尾辞配列上で対象の接尾辞に最も近い別文書の接尾辞を左右から調べる。それらとの最長共通接頭辞より1バイト長い部分列が、元の文書内に収まればその開始位置での最短の候補になる。
