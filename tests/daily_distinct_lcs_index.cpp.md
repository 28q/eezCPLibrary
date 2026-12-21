---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/DistinctLcsIndex.hpp
    title: "\u7570\u306A\u308B\u6700\u9577\u5171\u901A\u90E8\u5206\u5217\u306E\u500B\
      \u6570\u3068\u8F9E\u66F8\u9806"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/DistinctLcsIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DistinctLcsIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <iterator>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass DistinctLcsIndex {\npublic:\n    using Token=std::int64_t;\n    struct\
    \ Count { std::uint64_t value=0; bool overflow=false; };\n\nprivate:\n    struct\
    \ Cell { std::size_t length=0; Count count; };\n    std::size_t n_,m_;\n    std::vector<Token>\
    \ alphabet_;\n    std::vector<std::size_t> next_a_,next_b_;\n    std::vector<Cell>\
    \ table_;\n\n    static std::vector<Token> bytes(std::string_view s) {\n     \
    \   std::vector<Token> out;\n        out.reserve(s.size());\n        for (unsigned\
    \ char c:s) out.push_back(c);\n        return out;\n    }\n    static std::vector<Token>\
    \ symbols(std::span<const Token> a) {\n        std::vector<Token> out(a.begin(),a.end());\n\
    \        std::sort(out.begin(),out.end());\n        out.erase(std::unique(out.begin(),out.end()),out.end());\n\
    \        return out;\n    }\n    Cell& at(std::size_t i,std::size_t j) { return\
    \ table_[i*(m_+1)+j]; }\n    const Cell& at(std::size_t i,std::size_t j) const\
    \ { return table_[i*(m_+1)+j]; }\n    static void add(Count& a,Count b) {\n  \
    \      constexpr auto max=std::numeric_limits<std::uint64_t>::max();\n       \
    \ if (a.overflow || b.overflow || b.value>max-a.value) a={max,true};\n       \
    \ else a.value+=b.value;\n    }\n    std::vector<std::size_t> next_table(std::span<const\
    \ Token> a) const {\n        std::vector<std::size_t> out;\n        const auto\
    \ k=alphabet_.size(),n=a.size();\n        if (!k) return out;\n        if (n+1>out.max_size()/k)\
    \ throw std::length_error(\"LCS transition table too large\");\n        out.resize((n+1)*k,n);\n\
    \        for (auto i=n;i;) {\n            --i;\n            std::copy_n(out.begin()+(i+1)*k,k,out.begin()+i*k);\n\
    \            auto c=std::lower_bound(alphabet_.begin(),alphabet_.end(),a[i]);\n\
    \            if (c!=alphabet_.end() && *c==a[i]) out[i*k+(c-alphabet_.begin())]=i;\n\
    \        }\n        return out;\n    }\n    struct Step { std::size_t i,j; };\n\
    \    std::optional<Step> step(std::size_t i,std::size_t j,std::size_t c) const\
    \ {\n        const auto k=alphabet_.size();\n        auto x=next_a_[i*k+c],y=next_b_[j*k+c];\n\
    \        if (x==n_ || y==m_ || at(x+1,y+1).length+1!=at(i,j).length) return std::nullopt;\n\
    \        return Step{x+1,y+1};\n    }\n\npublic:\n    DistinctLcsIndex(std::span<const\
    \ Token> a,std::span<const Token> b) : n_(a.size()),m_(b.size()) {\n        constexpr\
    \ auto max=std::numeric_limits<std::size_t>::max();\n        if (n_==max || m_==max\
    \ || n_+1>table_.max_size()/(m_+1))\n            throw std::length_error(\"LCS\
    \ table too large\");\n        const auto x=symbols(a),y=symbols(b);\n       \
    \ std::set_intersection(x.begin(),x.end(),y.begin(),y.end(),std::back_inserter(alphabet_));\n\
    \        next_a_=next_table(a); next_b_=next_table(b);\n        table_.resize((n_+1)*(m_+1));\n\
    \        for (auto ii=n_+1;ii;) {\n            const auto i=--ii;\n          \
    \  for (auto jj=m_+1;jj;) {\n                const auto j=--jj;\n            \
    \    auto& cell=at(i,j);\n                if (i<n_ && j<m_) cell.length=a[i]==b[j]\n\
    \                    ? at(i+1,j+1).length+1\n                    : std::max(at(i+1,j).length,at(i,j+1).length);\n\
    \                if (!cell.length) { cell.count={1,false}; continue; }\n     \
    \           for (std::size_t c=0;c<alphabet_.size();++c)\n                   \
    \ if (auto s=step(i,j,c)) add(cell.count,at(s->i,s->j).count);\n            }\n\
    \        }\n    }\n    DistinctLcsIndex(std::string_view a,std::string_view b)\n\
    \        : DistinctLcsIndex(std::span<const Token>(bytes(a)),std::span<const Token>(bytes(b)))\
    \ {}\n\n    std::size_t length() const { return at(0,0).length; }\n    Count count()\
    \ const { return at(0,0).count; }\n    std::optional<std::vector<Token>> kth(std::uint64_t\
    \ k) const {\n        auto total=count();\n        if (!total.overflow && k>=total.value)\
    \ return std::nullopt;\n        std::size_t i=0,j=0;\n        std::vector<Token>\
    \ word;\n        word.reserve(length());\n        while (at(i,j).length)\n   \
    \         for (std::size_t c=0;c<alphabet_.size();++c) if (auto s=step(i,j,c))\
    \ {\n                const auto block=at(s->i,s->j).count;\n                if\
    \ (!block.overflow && k>=block.value) { k-=block.value; continue; }\n        \
    \        word.push_back(alphabet_[c]);\n                i=s->i; j=s->j;\n    \
    \            break;\n            }\n        return word;\n    }\n    std::optional<Count>\
    \ rank(std::span<const Token> word) const {\n        if (word.size()!=length())\
    \ return std::nullopt;\n        Count out;\n        std::size_t i=0,j=0;\n   \
    \     for (auto token:word) {\n            std::size_t c=0;\n            for (;c<alphabet_.size()\
    \ && alphabet_[c]<token;++c)\n                if (auto s=step(i,j,c)) add(out,at(s->i,s->j).count);\n\
    \            if (c==alphabet_.size() || alphabet_[c]!=token) return std::nullopt;\n\
    \            const auto s=step(i,j,c);\n            if (!s) return std::nullopt;\n\
    \            i=s->i; j=s->j;\n        }\n        return out;\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"tests/daily_distinct_lcs_index.cpp\"\n#include\
    \ <cassert>\n#include <random>\n#include <set>\n#include <string>\n#line 7 \"\
    tests/daily_distinct_lcs_index.cpp\"\n\nusing L=eez::daily::DistinctLcsIndex;\n\
    using I=L::Token;\nstd::set<std::vector<I>> subsets(const std::vector<I>& s) {\n\
    \    std::set<std::vector<I>> out;\n    for (unsigned mask=0;mask<(1U<<s.size());++mask)\
    \ {\n        std::vector<I> word;\n        for (std::size_t i=0;i<s.size();++i)\
    \ if ((mask>>i)&1U) word.push_back(s[i]);\n        out.insert(word);\n    }\n\
    \    return out;\n}\nvoid check(const std::vector<I>& a,const std::vector<I>&\
    \ b) {\n    const L index(a,b);\n    const auto x=subsets(a),y=subsets(b);\n \
    \   std::vector<std::vector<I>> expected;\n    std::size_t len=0;\n    for (const\
    \ auto& w:x) if (w.size()>=len && y.contains(w)) {\n        if (w.size()>len)\
    \ { len=w.size(); expected.clear(); }\n        expected.push_back(w);\n    }\n\
    \    std::sort(expected.begin(),expected.end());\n    assert(index.length()==len\
    \ && index.count().value==expected.size() && !index.count().overflow);\n    for\
    \ (std::size_t i=0;i<expected.size();++i) {\n        assert(index.kth(i)==expected[i]);\n\
    \        auto r=index.rank(expected[i]);\n        assert(r && r->value==i && !r->overflow);\n\
    \    }\n    assert(!index.kth(expected.size()));\n    assert(!index.rank(std::vector<I>(len+1,0)));\n\
    \    if (len) assert(!index.rank(std::vector<I>(len,5)));\n}\nint main() {\n \
    \   std::mt19937 rng(7800);\n    for (int t=0;t<6500;++t) {\n        std::vector<I>\
    \ a(rng()%10),b(rng()%10);\n        const I tokens[]={std::numeric_limits<I>::min(),-2,0,std::numeric_limits<I>::max()};\n\
    \        for (auto& x:a) x=tokens[rng()%4];\n        for (auto& x:b) x=tokens[rng()%4];\n\
    \        check(a,b);\n    }\n    for (int blocks=63;blocks<=65;++blocks) {\n \
    \       std::vector<I> a,b,largest;\n        for (int k=0;k<blocks;++k) {\n  \
    \          a.insert(a.end(),{2*k,2*k+1});\n            b.insert(b.end(),{2*k+1,2*k});\n\
    \            largest.push_back(2*k+1);\n        }\n        const L index(a,b);\n\
    \        const auto max=std::numeric_limits<std::uint64_t>::max();\n        assert(index.length()==std::size_t(blocks));\n\
    \        assert(index.count().overflow==(blocks>=64));\n        assert(index.count().value==(blocks>=64?max:std::uint64_t{1}<<63));\n\
    \        auto highest=index.kth(max);\n        if (blocks==63) assert(!highest);\n\
    \        else if (blocks==64) assert(highest==largest);\n        else { assert(highest);\
    \ --largest[0]; assert(highest==largest); ++largest[0]; }\n        const auto\
    \ rank=index.rank(largest);\n        assert(rank && rank->overflow==(blocks==65));\n\
    \        assert(rank->value==(blocks>=64?max:(std::uint64_t{1}<<63)-1));\n   \
    \ }\n    const char a[]={static_cast<char>(255),0},b[]={0,static_cast<char>(255)};\n\
    \    const L bytes(std::string_view(a,2),std::string_view(b,2));\n    assert(bytes.kth(0)==std::vector<I>(1,0)\
    \ && bytes.kth(1)==std::vector<I>(1,255));\n    const L stress(std::string(1000,'x'),std::string(1800,'x'));\n\
    \    assert(stress.length()==1000 && stress.count().value==1 && stress.kth(0)->size()==1000);\n\
    }\n"
  code: "#include \"../daily/string/DistinctLcsIndex.hpp\"\n#include <cassert>\n#include\
    \ <random>\n#include <set>\n#include <string>\n#include <vector>\n\nusing L=eez::daily::DistinctLcsIndex;\n\
    using I=L::Token;\nstd::set<std::vector<I>> subsets(const std::vector<I>& s) {\n\
    \    std::set<std::vector<I>> out;\n    for (unsigned mask=0;mask<(1U<<s.size());++mask)\
    \ {\n        std::vector<I> word;\n        for (std::size_t i=0;i<s.size();++i)\
    \ if ((mask>>i)&1U) word.push_back(s[i]);\n        out.insert(word);\n    }\n\
    \    return out;\n}\nvoid check(const std::vector<I>& a,const std::vector<I>&\
    \ b) {\n    const L index(a,b);\n    const auto x=subsets(a),y=subsets(b);\n \
    \   std::vector<std::vector<I>> expected;\n    std::size_t len=0;\n    for (const\
    \ auto& w:x) if (w.size()>=len && y.contains(w)) {\n        if (w.size()>len)\
    \ { len=w.size(); expected.clear(); }\n        expected.push_back(w);\n    }\n\
    \    std::sort(expected.begin(),expected.end());\n    assert(index.length()==len\
    \ && index.count().value==expected.size() && !index.count().overflow);\n    for\
    \ (std::size_t i=0;i<expected.size();++i) {\n        assert(index.kth(i)==expected[i]);\n\
    \        auto r=index.rank(expected[i]);\n        assert(r && r->value==i && !r->overflow);\n\
    \    }\n    assert(!index.kth(expected.size()));\n    assert(!index.rank(std::vector<I>(len+1,0)));\n\
    \    if (len) assert(!index.rank(std::vector<I>(len,5)));\n}\nint main() {\n \
    \   std::mt19937 rng(7800);\n    for (int t=0;t<6500;++t) {\n        std::vector<I>\
    \ a(rng()%10),b(rng()%10);\n        const I tokens[]={std::numeric_limits<I>::min(),-2,0,std::numeric_limits<I>::max()};\n\
    \        for (auto& x:a) x=tokens[rng()%4];\n        for (auto& x:b) x=tokens[rng()%4];\n\
    \        check(a,b);\n    }\n    for (int blocks=63;blocks<=65;++blocks) {\n \
    \       std::vector<I> a,b,largest;\n        for (int k=0;k<blocks;++k) {\n  \
    \          a.insert(a.end(),{2*k,2*k+1});\n            b.insert(b.end(),{2*k+1,2*k});\n\
    \            largest.push_back(2*k+1);\n        }\n        const L index(a,b);\n\
    \        const auto max=std::numeric_limits<std::uint64_t>::max();\n        assert(index.length()==std::size_t(blocks));\n\
    \        assert(index.count().overflow==(blocks>=64));\n        assert(index.count().value==(blocks>=64?max:std::uint64_t{1}<<63));\n\
    \        auto highest=index.kth(max);\n        if (blocks==63) assert(!highest);\n\
    \        else if (blocks==64) assert(highest==largest);\n        else { assert(highest);\
    \ --largest[0]; assert(highest==largest); ++largest[0]; }\n        const auto\
    \ rank=index.rank(largest);\n        assert(rank && rank->overflow==(blocks==65));\n\
    \        assert(rank->value==(blocks>=64?max:(std::uint64_t{1}<<63)-1));\n   \
    \ }\n    const char a[]={static_cast<char>(255),0},b[]={0,static_cast<char>(255)};\n\
    \    const L bytes(std::string_view(a,2),std::string_view(b,2));\n    assert(bytes.kth(0)==std::vector<I>(1,0)\
    \ && bytes.kth(1)==std::vector<I>(1,255));\n    const L stress(std::string(1000,'x'),std::string(1800,'x'));\n\
    \    assert(stress.length()==1000 && stress.count().value==1 && stress.kth(0)->size()==1000);\n\
    }\n"
  dependsOn:
  - daily/string/DistinctLcsIndex.hpp
  isVerificationFile: false
  path: tests/daily_distinct_lcs_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_distinct_lcs_index.cpp
layout: document
redirect_from:
- /library/tests/daily_distinct_lcs_index.cpp
- /library/tests/daily_distinct_lcs_index.cpp.html
title: tests/daily_distinct_lcs_index.cpp
---
