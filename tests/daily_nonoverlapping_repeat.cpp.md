---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/NonOverlappingRepeat.hpp
    title: "\u91CD\u306A\u3089\u306A\u3044\u6700\u9577\u7E70\u308A\u8FD4\u3057\u9023\
      \u7D9A\u90E8\u5206\u5217"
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
  bundledCode: "#line 2 \"daily/string/NonOverlappingRepeat.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/NonOverlappingRepeat.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/NonOverlappingRepeat.hpp\"\
    \n#include <optional>\n#line 7 \"daily/string/NonOverlappingRepeat.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct NonOverlappingRepeat {\n    int first, second, length;\n\
    };\n\n// On ties choose the lexicographically first word by index order; return\n\
    // its leftmost and rightmost occurrences. gap counts unused elements.\ninline\
    \ std::optional<NonOverlappingRepeat> longest_nonoverlapping_repeat(\n    const\
    \ SuffixIndex& index, int gap = 0) {\n    if (gap < 0) throw std::invalid_argument(\"\
    negative repeat gap\");\n    const int n = index.size();\n    if (gap >= n) return\
    \ std::nullopt;\n    const auto sa = index.suffix_array(), lcp = index.adjacent_lcp();\n\
    \    auto find = [&](int length) -> std::optional<NonOverlappingRepeat> {\n  \
    \      for (int l = 0; l < n; ) {\n            int first = sa[l], last = sa[l],\
    \ r = l;\n            while (r < n - 1 && lcp[r] >= length) {\n              \
    \  ++r;\n                first = std::min(first, sa[r]);\n                last\
    \ = std::max(last, sa[r]);\n            }\n            if (last - first >= length\
    \ + gap) return NonOverlappingRepeat{first, last, length};\n            l = r\
    \ + 1;\n        }\n        return std::nullopt;\n    };\n    int low = 0, high\
    \ = (n - gap) / 2 + 1;\n    std::optional<NonOverlappingRepeat> result;\n    while\
    \ (high - low > 1) {\n        const int mid = low + (high - low) / 2;\n      \
    \  if (auto candidate = find(mid)) {\n            low = mid;\n            result\
    \ = candidate;\n        } else {\n            high = mid;\n        }\n    }\n\
    \    return result;\n}\n} // namespace eez::daily\n#line 2 \"tests/daily_nonoverlapping_repeat.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/daily_nonoverlapping_repeat.cpp\"\n#include\
    \ <random>\n#include <string>\n#line 8 \"tests/daily_nonoverlapping_repeat.cpp\"\
    \n\nusing namespace eez::daily;\n\ntemplate<class Seq>\nvoid check(const Seq&\
    \ s, const SuffixIndex& index, bool descending) {\n    const int n = index.size();\n\
    \    for (int gap = 0; gap <= n + 1; ++gap) {\n        NonOverlappingRepeat best{0,\
    \ 0, 0};\n        for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j)\
    \ {\n            int len = 0;\n            while (j + len < n && len < j - i -\
    \ gap && s[i + len] == s[j + len]) ++len;\n            if (!len) continue;\n \
    \           auto cmp = [&]() {\n                for (int k = 0; k < len; ++k)\
    \ if (s[i+k] != s[best.first+k])\n                    return (s[i+k] < s[best.first+k])\
    \ != descending ? -1 : 1;\n                return 0;\n            };\n       \
    \     if (len > best.length || (len == best.length && cmp() < 0)) best = {i, j,\
    \ len};\n            else if (len == best.length && cmp() == 0) {\n          \
    \      best.first = std::min(best.first, i);\n                best.second = std::max(best.second,\
    \ j);\n            }\n        }\n        const auto r = longest_nonoverlapping_repeat(index,\
    \ gap);\n        assert(bool(r) == (best.length != 0));\n        if (r) assert(r->length\
    \ == best.length && r->first == best.first && r->second == best.second);\n   \
    \ }\n}\nint main() {\n    for (int n = 0; n <= 10; ++n) for (unsigned mask = 0;\
    \ mask < (1U << n); ++mask) {\n        std::string s(n, '\\0');\n        for (int\
    \ i = 0; i < n; ++i) if ((mask >> i) & 1U) s[i] = static_cast<char>(255);\n  \
    \      const std::vector<unsigned char> bytes(s.begin(), s.end());\n        check(bytes,\
    \ SuffixIndex(s), false);\n        check(bytes, SuffixIndex(s, true), true);\n\
    \    }\n    std::mt19937 rng(3380);\n    for (int t = 0; t < 2500; ++t) {\n  \
    \      std::vector<std::int64_t> s(rng() % 32);\n        for (auto& v : s) {\n\
    \            v = (rng() % 4);\n            if (v == 0) v = std::numeric_limits<std::int64_t>::min();\n\
    \            if (v == 3) v = std::numeric_limits<std::int64_t>::max();\n     \
    \   }\n        check(s, SuffixIndex(std::span(s)), false);\n        check(s, SuffixIndex(std::span(s),\
    \ true), true);\n    }\n    const auto r = longest_nonoverlapping_repeat(SuffixIndex(std::string(200003,\
    \ 'x')), 3);\n    assert(r && r->first == 0 && r->second == 100003 && r->length\
    \ == 100000);\n}\n"
  code: "#include \"../daily/string/NonOverlappingRepeat.hpp\"\n#include <cassert>\n\
    #include <cstdint>\n#include <limits>\n#include <random>\n#include <string>\n\
    #include <vector>\n\nusing namespace eez::daily;\n\ntemplate<class Seq>\nvoid\
    \ check(const Seq& s, const SuffixIndex& index, bool descending) {\n    const\
    \ int n = index.size();\n    for (int gap = 0; gap <= n + 1; ++gap) {\n      \
    \  NonOverlappingRepeat best{0, 0, 0};\n        for (int i = 0; i < n; ++i) for\
    \ (int j = i + 1; j < n; ++j) {\n            int len = 0;\n            while (j\
    \ + len < n && len < j - i - gap && s[i + len] == s[j + len]) ++len;\n       \
    \     if (!len) continue;\n            auto cmp = [&]() {\n                for\
    \ (int k = 0; k < len; ++k) if (s[i+k] != s[best.first+k])\n                 \
    \   return (s[i+k] < s[best.first+k]) != descending ? -1 : 1;\n              \
    \  return 0;\n            };\n            if (len > best.length || (len == best.length\
    \ && cmp() < 0)) best = {i, j, len};\n            else if (len == best.length\
    \ && cmp() == 0) {\n                best.first = std::min(best.first, i);\n  \
    \              best.second = std::max(best.second, j);\n            }\n      \
    \  }\n        const auto r = longest_nonoverlapping_repeat(index, gap);\n    \
    \    assert(bool(r) == (best.length != 0));\n        if (r) assert(r->length ==\
    \ best.length && r->first == best.first && r->second == best.second);\n    }\n\
    }\nint main() {\n    for (int n = 0; n <= 10; ++n) for (unsigned mask = 0; mask\
    \ < (1U << n); ++mask) {\n        std::string s(n, '\\0');\n        for (int i\
    \ = 0; i < n; ++i) if ((mask >> i) & 1U) s[i] = static_cast<char>(255);\n    \
    \    const std::vector<unsigned char> bytes(s.begin(), s.end());\n        check(bytes,\
    \ SuffixIndex(s), false);\n        check(bytes, SuffixIndex(s, true), true);\n\
    \    }\n    std::mt19937 rng(3380);\n    for (int t = 0; t < 2500; ++t) {\n  \
    \      std::vector<std::int64_t> s(rng() % 32);\n        for (auto& v : s) {\n\
    \            v = (rng() % 4);\n            if (v == 0) v = std::numeric_limits<std::int64_t>::min();\n\
    \            if (v == 3) v = std::numeric_limits<std::int64_t>::max();\n     \
    \   }\n        check(s, SuffixIndex(std::span(s)), false);\n        check(s, SuffixIndex(std::span(s),\
    \ true), true);\n    }\n    const auto r = longest_nonoverlapping_repeat(SuffixIndex(std::string(200003,\
    \ 'x')), 3);\n    assert(r && r->first == 0 && r->second == 100003 && r->length\
    \ == 100000);\n}\n"
  dependsOn:
  - daily/string/NonOverlappingRepeat.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: tests/daily_nonoverlapping_repeat.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_nonoverlapping_repeat.cpp
layout: document
redirect_from:
- /library/tests/daily_nonoverlapping_repeat.cpp
- /library/tests/daily_nonoverlapping_repeat.cpp.html
title: tests/daily_nonoverlapping_repeat.cpp
---
