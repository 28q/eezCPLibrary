---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/LexicographicWithinAdjacentSwaps.hpp
    title: "\u96A3\u63A5\u4EA4\u63DB\u56DE\u6570\u3092\u5236\u9650\u3057\u305F\u8F9E\
      \u66F8\u9806\u6700\u5C0F\u5316"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/LexicographicWithinAdjacentSwaps.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/string/LexicographicWithinAdjacentSwaps.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct LexicographicAdjacentSwapOrder {\n    std::vector<std::size_t> indices;\n\
    \    std::uint64_t swaps_used = 0;\n};\n\n// Lexicographically smallest order\
    \ reachable within the given unit-cost swap budget.\ntemplate<class Seq, class\
    \ Compare = std::less<>>\nLexicographicAdjacentSwapOrder\nlexicographic_within_adjacent_swaps(const\
    \ Seq& seq,std::uint64_t budget,Compare cmp={}) {\n    using Id=std::size_t;\n\
    \    using U=std::uint64_t;\n    const Id n=seq.size();\n    LexicographicAdjacentSwapOrder\
    \ out;\n    if (!n) return out;\n    const auto minimum=[&](Id a,Id b) {\n   \
    \     if (a==n) return b;\n        if (b==n) return a;\n        if (a>b) std::swap(a,b);\n\
    \        return cmp(seq[b],seq[a]) ? b : a;\n    };\n    struct Node { Id live,\
    \ min_id; };\n    std::vector<Node> tree;\n    Id base=1;\n    while (base<n)\
    \ {\n        if (base>std::numeric_limits<Id>::max()/2)\n            throw std::length_error(\"\
    lexicographic adjacent swap order too large\");\n        base*=2;\n    }\n   \
    \ if (base>tree.max_size()/2) throw std::length_error(\"lexicographic adjacent\
    \ swap order too large\");\n    tree.resize(2*base,{0,n});\n    for (Id i=0;i<n;++i)\
    \ tree[base+i]={1,i};\n    const auto pull=[&](Id v) {\n        const auto a=tree[2*v],b=tree[2*v+1];\n\
    \        tree[v]={a.live+b.live,minimum(a.min_id,b.min_id)};\n    };\n    for\
    \ (Id v=base;v-- >1;) pull(v);\n\n    out.indices.reserve(n);\n    for (Id live=n;live>0;--live)\
    \ {\n        Id want=budget>=live-1 ? live : static_cast<Id>(budget)+1;\n    \
    \    Id id=n,v=1;\n        while (want) {\n            if (want>=tree[v].live)\
    \ {\n                id=minimum(id,tree[v].min_id);\n                break;\n\
    \            }\n            const auto a=tree[2*v];\n            v*=2;\n     \
    \       if (want>=a.live) {\n                want-=a.live;\n                id=minimum(id,a.min_id);\n\
    \                ++v;\n            }\n        }\n        out.indices.push_back(id);\n\
    \        v=base+id;\n        tree[v]={0,n};\n        U rank=0;\n        while\
    \ (v>1) {\n            if (v&1) rank+=tree[v-1].live;\n            v/=2;\n   \
    \         pull(v);\n        }\n        out.swaps_used+=rank;\n        budget-=rank;\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_lexicographic_within_adjacent_swaps.cpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <random>\n#include <string>\n\
    #include <string_view>\n#include <tuple>\n#include <unordered_map>\n\nusing namespace\
    \ eez::daily;\nusing Id=std::size_t;\nusing U=std::uint64_t;\n\nstatic std::string\
    \ materialize_order(std::string_view s,const LexicographicAdjacentSwapOrder& p)\
    \ {\n    std::string out;\n    for (const auto i:p.indices) out.push_back(s[i]);\n\
    \    return out;\n}\n\nstatic void verify(const std::string& s) {\n    std::unordered_map<std::string,unsigned>\
    \ dist{{s,0}};\n    std::vector<std::string> queue{s};\n    unsigned max_distance=0;\n\
    \    for (Id i=0;i<queue.size();++i) {\n        auto v=queue[i];\n        const\
    \ auto d=dist.at(v);\n        for (Id j=1;j<v.size();++j) {\n            std::swap(v[j-1],v[j]);\n\
    \            if (dist.emplace(v,d+1).second) {\n                queue.push_back(v);\n\
    \                max_distance=std::max(max_distance,d+1);\n            }\n   \
    \         std::swap(v[j-1],v[j]);\n        }\n    }\n    for (bool reverse:{false,true})\
    \ {\n        const auto cmp=[=](char x,char y){return reverse ? x>y : x<y;};\n\
    \        const auto better=[&](const auto& x,const auto& y) {\n            return\
    \ std::lexicographical_compare(x.begin(),x.end(),y.begin(),y.end(),cmp);\n   \
    \     };\n        std::vector<std::string> best(max_distance+3,s);\n        for\
    \ (const auto& [v,d]:dist) if (better(v,best[d])) best[d]=v;\n        for (unsigned\
    \ k=0;k<best.size();++k) {\n            if (k && better(best[k-1],best[k])) best[k]=best[k-1];\n\
    \            const auto out=lexicographic_within_adjacent_swaps(s,k,cmp);\n  \
    \          assert(out.indices.size()==s.size());\n            std::vector<bool>\
    \ used(s.size());\n            U cost=0;\n            for (Id i=0;i<out.indices.size();++i)\
    \ {\n                const auto x=out.indices[i];\n                assert(x<s.size()\
    \ && !used[x]);\n                used[x]=true;\n                for (Id j=0;j<i;++j)\
    \ {\n                    const auto y=out.indices[j];\n                    if\
    \ (y>x) {++cost;assert(s[x]!=s[y]);}\n                }\n            }\n     \
    \       const auto word=materialize_order(s,out);\n            assert(word==best[k]\
    \ && out.swaps_used==cost && cost==dist.at(word));\n        }\n    }\n}\n\nint\
    \ main() {\n    for (const auto& [s,k,want]:{std::tuple{\"4321\",4,\"1342\"},std::tuple{\"\
    100\",1,\"010\"},\n                                std::tuple{\"36789\",1000,\"\
    36789\"}}) {\n        const std::string_view text=s;\n        assert(materialize_order(text,lexicographic_within_adjacent_swaps(text,k))==want);\n\
    \    }\n    verify(\"\");\n    for (unsigned mask=1;mask<512;++mask) {\n     \
    \   std::string s;\n        for (unsigned bits=mask;bits>1;bits>>=1) s.push_back('a'+(bits&1));\n\
    \        verify(s);\n    }\n    std::mt19937 rng(611505);\n    for (int t=0;t<2100;++t)\
    \ {\n        std::string s(rng()%9,'\\0');\n        const auto alpha=1+rng()%5;\n\
    \        for (char& c:s) c='a'+rng()%alpha;\n        verify(s);\n    }\n    const\
    \ std::vector<int> values{7,6,5,4,3,2,1,0};\n    const auto odd=[&](int x,int\
    \ y){return (x&1)<(y&1);};\n    const auto eq=lexicographic_within_adjacent_swaps(values,~U(0),odd);\n\
    \    const std::vector<Id> parity{1,3,5,7,0,2,4,6};\n    assert(eq.indices==parity\
    \ && eq.swaps_used==10);\n\n    std::vector<int> many(200000);\n    for (Id i=0;i<many.size();++i)\
    \ many[i]=many.size()-i;\n    const auto z=lexicographic_within_adjacent_swaps(many,~U(0));\n\
    \    assert(z.indices.size()==many.size() && z.swaps_used==U(many.size())*(many.size()-1)/2);\n\
    \    for (Id i=0;i<many.size();++i) assert(z.indices[i]==many.size()-1-i);\n}\n"
  code: "#include \"../daily/string/LexicographicWithinAdjacentSwaps.hpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#include <random>\n#include <string>\n#include\
    \ <string_view>\n#include <tuple>\n#include <unordered_map>\n\nusing namespace\
    \ eez::daily;\nusing Id=std::size_t;\nusing U=std::uint64_t;\n\nstatic std::string\
    \ materialize_order(std::string_view s,const LexicographicAdjacentSwapOrder& p)\
    \ {\n    std::string out;\n    for (const auto i:p.indices) out.push_back(s[i]);\n\
    \    return out;\n}\n\nstatic void verify(const std::string& s) {\n    std::unordered_map<std::string,unsigned>\
    \ dist{{s,0}};\n    std::vector<std::string> queue{s};\n    unsigned max_distance=0;\n\
    \    for (Id i=0;i<queue.size();++i) {\n        auto v=queue[i];\n        const\
    \ auto d=dist.at(v);\n        for (Id j=1;j<v.size();++j) {\n            std::swap(v[j-1],v[j]);\n\
    \            if (dist.emplace(v,d+1).second) {\n                queue.push_back(v);\n\
    \                max_distance=std::max(max_distance,d+1);\n            }\n   \
    \         std::swap(v[j-1],v[j]);\n        }\n    }\n    for (bool reverse:{false,true})\
    \ {\n        const auto cmp=[=](char x,char y){return reverse ? x>y : x<y;};\n\
    \        const auto better=[&](const auto& x,const auto& y) {\n            return\
    \ std::lexicographical_compare(x.begin(),x.end(),y.begin(),y.end(),cmp);\n   \
    \     };\n        std::vector<std::string> best(max_distance+3,s);\n        for\
    \ (const auto& [v,d]:dist) if (better(v,best[d])) best[d]=v;\n        for (unsigned\
    \ k=0;k<best.size();++k) {\n            if (k && better(best[k-1],best[k])) best[k]=best[k-1];\n\
    \            const auto out=lexicographic_within_adjacent_swaps(s,k,cmp);\n  \
    \          assert(out.indices.size()==s.size());\n            std::vector<bool>\
    \ used(s.size());\n            U cost=0;\n            for (Id i=0;i<out.indices.size();++i)\
    \ {\n                const auto x=out.indices[i];\n                assert(x<s.size()\
    \ && !used[x]);\n                used[x]=true;\n                for (Id j=0;j<i;++j)\
    \ {\n                    const auto y=out.indices[j];\n                    if\
    \ (y>x) {++cost;assert(s[x]!=s[y]);}\n                }\n            }\n     \
    \       const auto word=materialize_order(s,out);\n            assert(word==best[k]\
    \ && out.swaps_used==cost && cost==dist.at(word));\n        }\n    }\n}\n\nint\
    \ main() {\n    for (const auto& [s,k,want]:{std::tuple{\"4321\",4,\"1342\"},std::tuple{\"\
    100\",1,\"010\"},\n                                std::tuple{\"36789\",1000,\"\
    36789\"}}) {\n        const std::string_view text=s;\n        assert(materialize_order(text,lexicographic_within_adjacent_swaps(text,k))==want);\n\
    \    }\n    verify(\"\");\n    for (unsigned mask=1;mask<512;++mask) {\n     \
    \   std::string s;\n        for (unsigned bits=mask;bits>1;bits>>=1) s.push_back('a'+(bits&1));\n\
    \        verify(s);\n    }\n    std::mt19937 rng(611505);\n    for (int t=0;t<2100;++t)\
    \ {\n        std::string s(rng()%9,'\\0');\n        const auto alpha=1+rng()%5;\n\
    \        for (char& c:s) c='a'+rng()%alpha;\n        verify(s);\n    }\n    const\
    \ std::vector<int> values{7,6,5,4,3,2,1,0};\n    const auto odd=[&](int x,int\
    \ y){return (x&1)<(y&1);};\n    const auto eq=lexicographic_within_adjacent_swaps(values,~U(0),odd);\n\
    \    const std::vector<Id> parity{1,3,5,7,0,2,4,6};\n    assert(eq.indices==parity\
    \ && eq.swaps_used==10);\n\n    std::vector<int> many(200000);\n    for (Id i=0;i<many.size();++i)\
    \ many[i]=many.size()-i;\n    const auto z=lexicographic_within_adjacent_swaps(many,~U(0));\n\
    \    assert(z.indices.size()==many.size() && z.swaps_used==U(many.size())*(many.size()-1)/2);\n\
    \    for (Id i=0;i<many.size();++i) assert(z.indices[i]==many.size()-1-i);\n}\n"
  dependsOn:
  - daily/string/LexicographicWithinAdjacentSwaps.hpp
  isVerificationFile: false
  path: tests/daily_lexicographic_within_adjacent_swaps.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_lexicographic_within_adjacent_swaps.cpp
layout: document
redirect_from:
- /library/tests/daily_lexicographic_within_adjacent_swaps.cpp
- /library/tests/daily_lexicographic_within_adjacent_swaps.cpp.html
title: tests/daily_lexicographic_within_adjacent_swaps.cpp
---
