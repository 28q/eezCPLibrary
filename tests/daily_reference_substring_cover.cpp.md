---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/ReferenceSubstringCover.hpp
    title: "\u53C2\u7167\u6587\u5B57\u5217\u306E\u9023\u7D9A\u533A\u9593\u306B\u3088\
      \u308B\u6700\u5C0F\u5206\u5272"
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
    } // namespace eez::daily\n#line 2 \"tests/daily_reference_substring_cover.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <string>\n#line 6 \"tests/daily_reference_substring_cover.cpp\"\
    \nusing namespace eez::daily;\n\nvoid check(const ReferenceSubstringCover& index,const\
    \ std::vector<std::string_view>& docs,\n           std::string_view target,bool\
    \ reverse) {\n    const auto n=target.size();\n    std::vector<std::size_t> dp(n+1,n+1);\n\
    \    dp[0]=0;\n    std::vector<std::string> rev;\n    if (reverse) for (auto d:docs)\
    \ rev.emplace_back(d.rbegin(),d.rend());\n    auto can=[&](std::string_view p)\
    \ {\n        for (auto d:docs) if (d.find(p)!=std::string_view::npos) return true;\n\
    \        for (const auto& d:rev) if (d.find(p)!=std::string::npos) return true;\n\
    \        return false;\n    };\n    for (std::size_t i=0;i<=n;++i) {\n       \
    \ auto got=index.longest_prefix(target.substr(i));\n        std::size_t longest=0;\n\
    \        for (auto r=i+1;r<=n;++r) if (can(target.substr(i,r-i))) {\n        \
    \    dp[r]=std::min(dp[r],dp[i]+1);\n            longest=r-i;\n        }\n   \
    \     assert(bool(got)==(longest>0) && (!got || got->end-got->begin==longest));\n\
    \    }\n    const auto answer=index.decompose(target);\n    assert(bool(answer)==(dp[n]<=n));\n\
    \    if (!answer) return;\n    assert(answer->size()==dp[n]);\n    std::string\
    \ result;\n    for (auto [doc,l,r,back]:*answer) {\n        assert(doc<docs.size()\
    \ && l<r && r<=docs[doc].size());\n        assert(!back || reverse);\n       \
    \ const auto s=docs[doc].substr(l,r-l);\n        if (back) result.append(s.rbegin(),s.rend());\n\
    \        else result.append(s);\n    }\n    assert(result==target);\n}\nint main()\
    \ {\n    const std::string_view lines[]={\"abc\",\"aaabrytaaa\",\"ami\"};\n  \
    \  const std::string_view targets[]={\"cbaabc\",\"ayrat\",\"no\"};\n    for (int\
    \ i=0;i<3;++i) {\n        std::vector<std::string_view> docs{lines[i]};\n    \
    \    const ReferenceSubstringCover index(docs,true);\n        check(index,docs,targets[i],true);\n\
    \        auto r=index.decompose(targets[i]);\n        if (i<2) assert(r && r->size()==std::size_t(i+2));\n\
    \        else assert(!r);\n    }\n    std::mt19937 rng(2802);\n    const unsigned\
    \ char characters[]={0,31,127,128,255};\n    for (int t=0;t<4300;++t) {\n    \
    \    std::vector<std::string> input(rng()%7);\n        for (auto& s:input) {\n\
    \            s.resize(rng()%14);\n            for (auto& c:s) c=static_cast<char>(characters[rng()%5]);\n\
    \            if (&s!=input.data() && rng()%6==0) s=input.front();\n        }\n\
    \        const std::vector<std::string_view> docs(input.begin(),input.end());\n\
    \        std::string target(rng()%27,'\\0');\n        for (auto& c:target) c=static_cast<char>(characters[rng()%5]);\n\
    \        for (bool rev:{false,true}) check(ReferenceSubstringCover(docs,rev),docs,target,rev);\n\
    \    }\n    const std::string main(200000,'a'),target(250001,'a');\n    const\
    \ std::string_view docs[]={main,\"ba\",\"\"};\n    const ReferenceSubstringCover\
    \ fast(docs,true);\n    const auto r=fast.decompose(target);\n    assert(r &&\
    \ r->size()==2 && (*r)[0].end-(*r)[0].begin==200000);\n}\n"
  code: "#include \"../daily/string/ReferenceSubstringCover.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <string>\n#include <vector>\nusing namespace eez::daily;\n\
    \nvoid check(const ReferenceSubstringCover& index,const std::vector<std::string_view>&\
    \ docs,\n           std::string_view target,bool reverse) {\n    const auto n=target.size();\n\
    \    std::vector<std::size_t> dp(n+1,n+1);\n    dp[0]=0;\n    std::vector<std::string>\
    \ rev;\n    if (reverse) for (auto d:docs) rev.emplace_back(d.rbegin(),d.rend());\n\
    \    auto can=[&](std::string_view p) {\n        for (auto d:docs) if (d.find(p)!=std::string_view::npos)\
    \ return true;\n        for (const auto& d:rev) if (d.find(p)!=std::string::npos)\
    \ return true;\n        return false;\n    };\n    for (std::size_t i=0;i<=n;++i)\
    \ {\n        auto got=index.longest_prefix(target.substr(i));\n        std::size_t\
    \ longest=0;\n        for (auto r=i+1;r<=n;++r) if (can(target.substr(i,r-i)))\
    \ {\n            dp[r]=std::min(dp[r],dp[i]+1);\n            longest=r-i;\n  \
    \      }\n        assert(bool(got)==(longest>0) && (!got || got->end-got->begin==longest));\n\
    \    }\n    const auto answer=index.decompose(target);\n    assert(bool(answer)==(dp[n]<=n));\n\
    \    if (!answer) return;\n    assert(answer->size()==dp[n]);\n    std::string\
    \ result;\n    for (auto [doc,l,r,back]:*answer) {\n        assert(doc<docs.size()\
    \ && l<r && r<=docs[doc].size());\n        assert(!back || reverse);\n       \
    \ const auto s=docs[doc].substr(l,r-l);\n        if (back) result.append(s.rbegin(),s.rend());\n\
    \        else result.append(s);\n    }\n    assert(result==target);\n}\nint main()\
    \ {\n    const std::string_view lines[]={\"abc\",\"aaabrytaaa\",\"ami\"};\n  \
    \  const std::string_view targets[]={\"cbaabc\",\"ayrat\",\"no\"};\n    for (int\
    \ i=0;i<3;++i) {\n        std::vector<std::string_view> docs{lines[i]};\n    \
    \    const ReferenceSubstringCover index(docs,true);\n        check(index,docs,targets[i],true);\n\
    \        auto r=index.decompose(targets[i]);\n        if (i<2) assert(r && r->size()==std::size_t(i+2));\n\
    \        else assert(!r);\n    }\n    std::mt19937 rng(2802);\n    const unsigned\
    \ char characters[]={0,31,127,128,255};\n    for (int t=0;t<4300;++t) {\n    \
    \    std::vector<std::string> input(rng()%7);\n        for (auto& s:input) {\n\
    \            s.resize(rng()%14);\n            for (auto& c:s) c=static_cast<char>(characters[rng()%5]);\n\
    \            if (&s!=input.data() && rng()%6==0) s=input.front();\n        }\n\
    \        const std::vector<std::string_view> docs(input.begin(),input.end());\n\
    \        std::string target(rng()%27,'\\0');\n        for (auto& c:target) c=static_cast<char>(characters[rng()%5]);\n\
    \        for (bool rev:{false,true}) check(ReferenceSubstringCover(docs,rev),docs,target,rev);\n\
    \    }\n    const std::string main(200000,'a'),target(250001,'a');\n    const\
    \ std::string_view docs[]={main,\"ba\",\"\"};\n    const ReferenceSubstringCover\
    \ fast(docs,true);\n    const auto r=fast.decompose(target);\n    assert(r &&\
    \ r->size()==2 && (*r)[0].end-(*r)[0].begin==200000);\n}\n"
  dependsOn:
  - daily/string/ReferenceSubstringCover.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: tests/daily_reference_substring_cover.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_reference_substring_cover.cpp
layout: document
redirect_from:
- /library/tests/daily_reference_substring_cover.cpp
- /library/tests/daily_reference_substring_cover.cpp.html
title: tests/daily_reference_substring_cover.cpp
---
