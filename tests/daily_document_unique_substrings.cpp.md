---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/DocumentUniqueSubstrings.hpp
    title: "\u4ED6\u306E\u6587\u66F8\u306B\u73FE\u308C\u306A\u3044\u6700\u77ED\u306E\
      \u90E8\u5206\u6587\u5B57\u5217"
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
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_document_unique_substrings.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <string>\nusing D=eez::daily::DocumentUniqueSubstrings;\n\
    using Z=std::size_t;\nbool lex_less(std::string_view a,std::string_view b) {\n\
    \    return std::lexicographical_compare(a.begin(),a.end(),b.begin(),b.end(),\n\
    \        [](unsigned char x,unsigned char y){return x<y;});\n}\nvoid check(const\
    \ std::vector<std::string_view>& docs) {\n    const D index(docs);\n    for (Z\
    \ i=0;i<docs.size();++i) {\n        std::optional<D::Interval> best;\n       \
    \ std::string_view word;\n        for (Z l=0;l<docs[i].size();++l) {\n       \
    \     std::optional<D::Interval> start;\n            for (Z r=l+1;r<=docs[i].size();++r)\
    \ {\n                const auto p=docs[i].substr(l,r-l);\n                bool\
    \ found=false;\n                for (Z j=0;j<docs.size();++j)\n              \
    \      if (j!=i && docs[j].find(p)!=std::string_view::npos) found=true;\n    \
    \            if (found) continue;\n                start=D::Interval{l,r};\n \
    \               if (!best || p.size()<word.size() || (p.size()==word.size() &&\
    \ lex_less(p,word))) {\n                    best=start; word=p;\n            \
    \    }\n                break;\n            }\n            assert(index.shortest_at(i,l)==start);\n\
    \        }\n        assert(index.shortest(i)==best);\n    }\n}\nint main() {\n\
    \    const std::vector<std::string_view> a={\"cab\",\"ad\",\"bad\",\"c\"},b={\"\
    abc\",\"bcd\",\"abcd\"};\n    check(a); check(b);\n    const D p(a),q(b);\n  \
    \  assert(p.shortest(0)==D::Interval(1,3) && !p.shortest(1) && p.shortest(2)==D::Interval(0,2));\n\
    \    assert(!q.shortest(0) && !q.shortest(1) && q.shortest(2)==D::Interval(0,4));\n\
    \    std::mt19937 rng(8808);\n    const unsigned char symbols[]={0,17,90,190,255};\n\
    \    for (int t=0;t<5300;++t) {\n        std::vector<std::string> input(rng()%9);\n\
    \        for (auto& s:input) {\n            s.resize(rng()%13);\n            for\
    \ (auto& c:s) c=static_cast<char>(symbols[rng()%5]);\n            if (&s!=input.data()\
    \ && rng()%5==0) s=input.front();\n        }\n        check({input.begin(),input.end()});\n\
    \    }\n    check({std::string_view(\"\\0\",1),std::string_view(\"\\0\\0\",2),\"\
    \",\"z\"});\n    const std::string long_text(100000,'x'),special=long_text+'a';\n\
    \    const std::vector<std::string_view> big{long_text,long_text,special};\n \
    \   const D d(big);\n    assert(!d.shortest(0) && !d.shortest(1));\n    assert(d.shortest(2)==D::Interval(100000,100001)\
    \ && d.shortest_at(2,0)==D::Interval(0,100001));\n}\n"
  code: "#include \"../daily/string/DocumentUniqueSubstrings.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <string>\nusing D=eez::daily::DocumentUniqueSubstrings;\n\
    using Z=std::size_t;\nbool lex_less(std::string_view a,std::string_view b) {\n\
    \    return std::lexicographical_compare(a.begin(),a.end(),b.begin(),b.end(),\n\
    \        [](unsigned char x,unsigned char y){return x<y;});\n}\nvoid check(const\
    \ std::vector<std::string_view>& docs) {\n    const D index(docs);\n    for (Z\
    \ i=0;i<docs.size();++i) {\n        std::optional<D::Interval> best;\n       \
    \ std::string_view word;\n        for (Z l=0;l<docs[i].size();++l) {\n       \
    \     std::optional<D::Interval> start;\n            for (Z r=l+1;r<=docs[i].size();++r)\
    \ {\n                const auto p=docs[i].substr(l,r-l);\n                bool\
    \ found=false;\n                for (Z j=0;j<docs.size();++j)\n              \
    \      if (j!=i && docs[j].find(p)!=std::string_view::npos) found=true;\n    \
    \            if (found) continue;\n                start=D::Interval{l,r};\n \
    \               if (!best || p.size()<word.size() || (p.size()==word.size() &&\
    \ lex_less(p,word))) {\n                    best=start; word=p;\n            \
    \    }\n                break;\n            }\n            assert(index.shortest_at(i,l)==start);\n\
    \        }\n        assert(index.shortest(i)==best);\n    }\n}\nint main() {\n\
    \    const std::vector<std::string_view> a={\"cab\",\"ad\",\"bad\",\"c\"},b={\"\
    abc\",\"bcd\",\"abcd\"};\n    check(a); check(b);\n    const D p(a),q(b);\n  \
    \  assert(p.shortest(0)==D::Interval(1,3) && !p.shortest(1) && p.shortest(2)==D::Interval(0,2));\n\
    \    assert(!q.shortest(0) && !q.shortest(1) && q.shortest(2)==D::Interval(0,4));\n\
    \    std::mt19937 rng(8808);\n    const unsigned char symbols[]={0,17,90,190,255};\n\
    \    for (int t=0;t<5300;++t) {\n        std::vector<std::string> input(rng()%9);\n\
    \        for (auto& s:input) {\n            s.resize(rng()%13);\n            for\
    \ (auto& c:s) c=static_cast<char>(symbols[rng()%5]);\n            if (&s!=input.data()\
    \ && rng()%5==0) s=input.front();\n        }\n        check({input.begin(),input.end()});\n\
    \    }\n    check({std::string_view(\"\\0\",1),std::string_view(\"\\0\\0\",2),\"\
    \",\"z\"});\n    const std::string long_text(100000,'x'),special=long_text+'a';\n\
    \    const std::vector<std::string_view> big{long_text,long_text,special};\n \
    \   const D d(big);\n    assert(!d.shortest(0) && !d.shortest(1));\n    assert(d.shortest(2)==D::Interval(100000,100001)\
    \ && d.shortest_at(2,0)==D::Interval(0,100001));\n}\n"
  dependsOn:
  - daily/string/DocumentUniqueSubstrings.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: tests/daily_document_unique_substrings.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_document_unique_substrings.cpp
layout: document
redirect_from:
- /library/tests/daily_document_unique_substrings.cpp
- /library/tests/daily_document_unique_substrings.cpp.html
title: tests/daily_document_unique_substrings.cpp
---
