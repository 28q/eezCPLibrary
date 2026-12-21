---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/SuffixIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/suffix_index.cpp\"\n\n\
    #include <cassert>\n#include <climits>\n#include <random>\n#include <string>\n\
    \nusing eez::daily::SuffixIndex;\n\ntemplate<class I> static void check(const\
    \ SuffixIndex& s,std::span<const I> a,bool desc) {\n    auto cmp=[&](I x,I y){return\
    \ desc?x>y:x<y;};\n    int n=int(a.size());\n    assert(s.size()==n && int(s.suffix_array().size())==n);\n\
    \    assert(int(s.adjacent_lcp().size())==std::max(0,n-1));\n    std::vector<int>\
    \ order(n);\n    std::iota(order.begin(),order.end(),0);\n    std::sort(order.begin(),order.end(),[&](int\
    \ i,int j){\n        return std::lexicographical_compare(a.begin()+i,a.end(),a.begin()+j,a.end(),cmp);\n\
    \    });\n    for(int k=0;k<n;++k) {\n        assert(s.suffix_array()[k]==order[k]);\n\
    \        assert(s.rank(order[k])==k && s.inverse_ranks()[order[k]]==k);\n    }\n\
    \    assert(s.rank(n)==-1);\n    for(int x=0;x<=n;++x) for(int y=0;y<=n;++y) {\n\
    \        int k=0;\n        while(x+k<n && y+k<n && a[x+k]==a[y+k]) ++k;\n    \
    \    assert(s.lce(x,y)==k);\n    }\n    for(int k=0;k+1<n;++k)\n        assert(s.adjacent_lcp()[k]==s.lce(order[k],order[k+1]));\n\
    \    std::mt19937 rng(unsigned(417521+n));\n    for(int i=0;i<1600;++i) {\n  \
    \      int l=rng()%(n+1),r=rng()%(n+1),a0=rng()%(n+1),b=rng()%(n+1);\n       \
    \ if(l>r) std::swap(l,r);\n        if(a0>b) std::swap(a0,b);\n        int expected=int(std::lexicographical_compare(a.begin()+a0,a.begin()+b,a.begin()+l,a.begin()+r,cmp))\n\
    \                    -int(std::lexicographical_compare(a.begin()+l,a.begin()+r,a.begin()+a0,a.begin()+b,cmp));\n\
    \        assert(s.compare(l,r,a0,b)==expected);\n    }\n}\nint main() {\n    std::mt19937_64\
    \ rng(420117);\n    for(int t=0;t<510;++t) {\n        int n=t<140?t:int(rng()%79);\n\
    \        std::vector<long long> signed_values(n);\n        std::vector<unsigned\
    \ long long> wide(n);\n        std::vector<unsigned char> bytes(n);\n        std::string\
    \ text(n,'\\0');\n        for(int i=0;i<n;++i) {\n            auto x=rng()%8;\n\
    \            signed_values[i]=x==0?LLONG_MIN:x==1?LLONG_MAX:static_cast<long long>(x)-5;\n\
    \            wide[i]=x==0?ULLONG_MAX:x==1?0:static_cast<unsigned long long>(x)<<61;\n\
    \            bytes[i]=t%3?static_cast<unsigned char>(rng()) : static_cast<unsigned\
    \ char>(32*x);\n            text[i]=char(bytes[i]);\n        }\n        for(bool\
    \ desc:{false,true}) {\n            SuffixIndex a(std::span<const long long>(signed_values),desc);\n\
    \            SuffixIndex b(std::span<unsigned long long>(wide),desc);\n      \
    \      SuffixIndex c(std::string_view(text.data(),text.size()),desc);\n      \
    \      check(a,std::span<const long long>(signed_values),desc);\n            check(b,std::span<const\
    \ unsigned long long>(wide),desc);\n            check(c,std::span<const unsigned\
    \ char>(bytes),desc);\n        }\n    }\n    for(int n:{63,64,65,127,128,129,257,500000})\
    \ {\n        std::string s(n,'\\xff');\n        SuffixIndex x(s,true);\n     \
    \   for(int k=0;k<n;++k) {\n            assert(x.suffix_array()[k]==n-1-k);\n\
    \            assert(x.lce(k,k/3)==n-k);\n        }\n    }\n    {\n        std::string\
    \ text(24000,'a'),tile(513,'a');\n        for(char& c:tile) c=char('a'+rng()%6);\n\
    \        for(std::size_t i=0;i<text.size();++i)\n            text[i]=i%1013==0?'z':tile[i%tile.size()];\n\
    \        SuffixIndex s(text);\n        for(int q=0;q<24000;++q) {\n          \
    \  int n=int(text.size()),a=rng()%n;\n            int b=q%2?int(rng()%n):(a+513*int(rng()%40))%n;\n\
    \            int l=0;\n            while(a+l<n && b+l<n && text[a+l]==text[b+l])\
    \ ++l;\n            assert(s.lce(a,b)==l);\n        }\n    }\n    std::vector<int>\
    \ up(80000);\n    std::iota(up.begin(),up.end(),0);\n    SuffixIndex monotone{std::span<int>(up)};\n\
    \    SuffixIndex descending(std::span<int>(up),true);\n    assert(monotone.rank(0)==0\
    \ && descending.rank(up.size()-1)==0);\n    bool threw=false;\n    try { monotone.compare(3,2,2,3);\
    \ } catch(const std::out_of_range&) { threw=true; }\n    assert(threw);\n}\n"
  code: "#include \"../daily/string/SuffixIndex.hpp\"\n\n#include <cassert>\n#include\
    \ <climits>\n#include <random>\n#include <string>\n\nusing eez::daily::SuffixIndex;\n\
    \ntemplate<class I> static void check(const SuffixIndex& s,std::span<const I>\
    \ a,bool desc) {\n    auto cmp=[&](I x,I y){return desc?x>y:x<y;};\n    int n=int(a.size());\n\
    \    assert(s.size()==n && int(s.suffix_array().size())==n);\n    assert(int(s.adjacent_lcp().size())==std::max(0,n-1));\n\
    \    std::vector<int> order(n);\n    std::iota(order.begin(),order.end(),0);\n\
    \    std::sort(order.begin(),order.end(),[&](int i,int j){\n        return std::lexicographical_compare(a.begin()+i,a.end(),a.begin()+j,a.end(),cmp);\n\
    \    });\n    for(int k=0;k<n;++k) {\n        assert(s.suffix_array()[k]==order[k]);\n\
    \        assert(s.rank(order[k])==k && s.inverse_ranks()[order[k]]==k);\n    }\n\
    \    assert(s.rank(n)==-1);\n    for(int x=0;x<=n;++x) for(int y=0;y<=n;++y) {\n\
    \        int k=0;\n        while(x+k<n && y+k<n && a[x+k]==a[y+k]) ++k;\n    \
    \    assert(s.lce(x,y)==k);\n    }\n    for(int k=0;k+1<n;++k)\n        assert(s.adjacent_lcp()[k]==s.lce(order[k],order[k+1]));\n\
    \    std::mt19937 rng(unsigned(417521+n));\n    for(int i=0;i<1600;++i) {\n  \
    \      int l=rng()%(n+1),r=rng()%(n+1),a0=rng()%(n+1),b=rng()%(n+1);\n       \
    \ if(l>r) std::swap(l,r);\n        if(a0>b) std::swap(a0,b);\n        int expected=int(std::lexicographical_compare(a.begin()+a0,a.begin()+b,a.begin()+l,a.begin()+r,cmp))\n\
    \                    -int(std::lexicographical_compare(a.begin()+l,a.begin()+r,a.begin()+a0,a.begin()+b,cmp));\n\
    \        assert(s.compare(l,r,a0,b)==expected);\n    }\n}\nint main() {\n    std::mt19937_64\
    \ rng(420117);\n    for(int t=0;t<510;++t) {\n        int n=t<140?t:int(rng()%79);\n\
    \        std::vector<long long> signed_values(n);\n        std::vector<unsigned\
    \ long long> wide(n);\n        std::vector<unsigned char> bytes(n);\n        std::string\
    \ text(n,'\\0');\n        for(int i=0;i<n;++i) {\n            auto x=rng()%8;\n\
    \            signed_values[i]=x==0?LLONG_MIN:x==1?LLONG_MAX:static_cast<long long>(x)-5;\n\
    \            wide[i]=x==0?ULLONG_MAX:x==1?0:static_cast<unsigned long long>(x)<<61;\n\
    \            bytes[i]=t%3?static_cast<unsigned char>(rng()) : static_cast<unsigned\
    \ char>(32*x);\n            text[i]=char(bytes[i]);\n        }\n        for(bool\
    \ desc:{false,true}) {\n            SuffixIndex a(std::span<const long long>(signed_values),desc);\n\
    \            SuffixIndex b(std::span<unsigned long long>(wide),desc);\n      \
    \      SuffixIndex c(std::string_view(text.data(),text.size()),desc);\n      \
    \      check(a,std::span<const long long>(signed_values),desc);\n            check(b,std::span<const\
    \ unsigned long long>(wide),desc);\n            check(c,std::span<const unsigned\
    \ char>(bytes),desc);\n        }\n    }\n    for(int n:{63,64,65,127,128,129,257,500000})\
    \ {\n        std::string s(n,'\\xff');\n        SuffixIndex x(s,true);\n     \
    \   for(int k=0;k<n;++k) {\n            assert(x.suffix_array()[k]==n-1-k);\n\
    \            assert(x.lce(k,k/3)==n-k);\n        }\n    }\n    {\n        std::string\
    \ text(24000,'a'),tile(513,'a');\n        for(char& c:tile) c=char('a'+rng()%6);\n\
    \        for(std::size_t i=0;i<text.size();++i)\n            text[i]=i%1013==0?'z':tile[i%tile.size()];\n\
    \        SuffixIndex s(text);\n        for(int q=0;q<24000;++q) {\n          \
    \  int n=int(text.size()),a=rng()%n;\n            int b=q%2?int(rng()%n):(a+513*int(rng()%40))%n;\n\
    \            int l=0;\n            while(a+l<n && b+l<n && text[a+l]==text[b+l])\
    \ ++l;\n            assert(s.lce(a,b)==l);\n        }\n    }\n    std::vector<int>\
    \ up(80000);\n    std::iota(up.begin(),up.end(),0);\n    SuffixIndex monotone{std::span<int>(up)};\n\
    \    SuffixIndex descending(std::span<int>(up),true);\n    assert(monotone.rank(0)==0\
    \ && descending.rank(up.size()-1)==0);\n    bool threw=false;\n    try { monotone.compare(3,2,2,3);\
    \ } catch(const std::out_of_range&) { threw=true; }\n    assert(threw);\n}\n"
  dependsOn:
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: tests/suffix_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/suffix_index.cpp
layout: document
redirect_from:
- /library/tests/suffix_index.cpp
- /library/tests/suffix_index.cpp.html
title: tests/suffix_index.cpp
---
