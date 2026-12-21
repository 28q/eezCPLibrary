---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/CartesianTreeMatching.hpp
    title: "Cartesian\u6728\u306E\u5F62\u304C\u7B49\u3057\u3044\u9023\u7D9A\u90E8\u5206\
      \u5217\u306E\u7167\u5408"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/CartesianTreeMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/CartesianTreeMatching.hpp.html\n\
    #include <cstddef>\n#include <deque>\n#include <functional>\n#include <limits>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Stable Cartesian trees use the leftmost minimum\
    \ on ties.\ntemplate<class Token,class Compare=std::less<>>\nclass CartesianTreeMatcher\
    \ {\npublic:\n    template<class Pattern>\n    explicit CartesianTreeMatcher(const\
    \ Pattern& pattern,Compare compare={})\n        : cmp_(std::move(compare)),distance_(pattern.size()),failure_(pattern.size())\
    \ {\n        std::vector<Id> stack;\n        for (Id i=0;i<distance_.size();++i)\
    \ {\n            while (!stack.empty() && cmp_(pattern[i],pattern[stack.back()]))\
    \ stack.pop_back();\n            if (!stack.empty()) distance_[i]=i-stack.back();\n\
    \            stack.push_back(i);\n        }\n        for (Id i=1;i<distance_.size();++i)\
    \ {\n            Id k=failure_[i-1];\n            while (k && !same(distance_[i],k))\
    \ k=failure_[k-1];\n            failure_[i]=k+same(distance_[i],k);\n        }\n\
    \    }\n\n    std::size_t pattern_size() const {return distance_.size();}\n  \
    \  std::size_t processed() const {return processed_;}\n\n    void reset() {\n\
    \        processed_=matched_=0;\n        active_.clear();\n    }\n\n    // True\
    \ if a complete match ends just after the newly appended token.\n    bool push(const\
    \ Token& token) {\n        if (processed_==std::numeric_limits<Id>::max())\n \
    \           throw std::length_error(\"Cartesian tree matching stream too long\"\
    );\n        const auto i=processed_++;\n        const auto m=distance_.size();\n\
    \        if (!m) return true;\n        while (!active_.empty() && i-active_.front().first>=m)\
    \ active_.pop_front();\n        while (!active_.empty() && cmp_(token,active_.back().second))\
    \ active_.pop_back();\n        const Id d=active_.empty() ? 0 : i-active_.back().first;\n\
    \        active_.emplace_back(i,token);\n        while (matched_ && !same(d,matched_))\
    \ matched_=failure_[matched_-1];\n        matched_+=same(d,matched_);\n      \
    \  if (matched_!=m) return false;\n        matched_=failure_[matched_-1];\n  \
    \      return true;\n    }\n\nprivate:\n    using Id=std::size_t;\n    Compare\
    \ cmp_;\n    std::vector<Id> distance_,failure_;\n    std::deque<std::pair<Id,Token>>\
    \ active_;\n    Id processed_=0,matched_=0;\n\n    bool same(Id d,Id k) const\
    \ {return distance_[k]==(d>k ? 0 : d);}\n};\n\ntemplate<class Text,class Pattern,class\
    \ Compare=std::less<>>\nstd::vector<std::size_t>\ncartesian_tree_occurrences(const\
    \ Text& text,const Pattern& pattern,Compare cmp={}) {\n    using Token=std::remove_cvref_t<decltype(text[std::size_t(0)])>;\n\
    \    CartesianTreeMatcher<Token,Compare> matcher(pattern,std::move(cmp));\n  \
    \  std::vector<std::size_t> out;\n    if (!matcher.pattern_size()) out.push_back(0);\n\
    \    const std::size_t n=text.size();\n    for (std::size_t i=0;i<n;++i)\n   \
    \     if (matcher.push(text[i])) out.push_back(i+1-matcher.pattern_size());\n\
    \    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_cartesian_tree_matching.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <numeric>\n\nusing namespace\
    \ eez::daily;\nusing Id=std::size_t;\nusing Seq=std::vector<int>;\n\ntemplate<class\
    \ Compare>\nstatic bool same(const Seq& a,Id i,const Seq& b,Id j,Id n,Compare\
    \ cmp) {\n    if (!n) return true;\n    Id x=0,y=0;\n    for (Id k=1;k<n;++k)\
    \ {\n        if (cmp(a[i+k],a[i+x])) x=k;\n        if (cmp(b[j+k],b[j+y])) y=k;\n\
    \    }\n    return x==y && same(a,i,b,j,x,cmp) && same(a,i+x+1,b,j+y+1,n-x-1,cmp);\n\
    }\n\ntemplate<class Compare>\nstatic void verify(const Seq& text,const Seq& pattern,Compare\
    \ cmp) {\n    std::vector<Id> want;\n    for (Id i=0;i+pattern.size()<=text.size();++i)\n\
    \        if (same(text,i,pattern,0,pattern.size(),cmp)) want.push_back(i);\n \
    \   assert(cartesian_tree_occurrences(text,pattern,cmp)==want);\n    CartesianTreeMatcher<int,Compare>\
    \ stream(pattern,cmp);\n    for (int t=0;t<2;++t) {\n        std::vector<Id> got;\n\
    \        if (pattern.empty()) got.push_back(0);\n        for (const auto x:text)\
    \ {\n            if (stream.push(x)) got.push_back(stream.processed()-pattern.size());\n\
    \        }\n        assert(stream.processed()==text.size() && stream.pattern_size()==pattern.size());\n\
    \        assert(got==want);\n        stream.reset();\n        assert(stream.processed()==0);\n\
    \    }\n}\n\nint main() {\n    const Seq text{7,3,5,1,4},pat{2,1,4};\n    assert((cartesian_tree_occurrences(text,pat)==std::vector<Id>{0,2}));\n\
    \    assert((cartesian_tree_occurrences(Seq{1,1},Seq{1,2})==std::vector<Id>{0}));\n\
    \    assert(cartesian_tree_occurrences(Seq{1,1},Seq{2,1}).empty());\n    for (unsigned\
    \ u=1;u<256;++u) {\n        Seq a;\n        for (auto z=u;z>1;z>>=1) a.push_back(z&1);\n\
    \        for (unsigned v=1;v<32;++v) {\n            Seq b;\n            for (auto\
    \ z=v;z>1;z>>=1) b.push_back(z&1);\n            verify(a,b,std::less<>{});\n \
    \       }\n    }\n    std::mt19937 rng(75278);\n    for (int t=0;t<15400;++t)\
    \ {\n        Seq a(rng()%112),b(rng()%42);\n        for (auto& x:a) x=rng()%31;\n\
    \        for (auto& x:b) x=rng()%31;\n        if (t%3==0) for (auto& x:a) x%=3;\n\
    \        if (t%3==0) for (auto& x:b) x%=3;\n        if (t%5==0 && !a.empty())\
    \ {\n            const auto l=rng()%a.size(),r=std::min<Id>(a.size(),l+rng()%40);\n\
    \            b.assign(a.begin()+l,a.begin()+r);\n        }\n        if (t%2==0)\
    \ verify(a,b,std::less<>{});\n        else verify(a,b,std::greater<>{});\n   \
    \     if (t%17==0) verify(a,b,[](int x,int y){return x%3<y%3;});\n    }\n    const\
    \ std::vector<short> other{3,2,3};\n    assert((cartesian_tree_occurrences(text,other)==std::vector<Id>{0,2}));\n\
    \    Seq long_text(180000),long_pattern(129);\n    std::iota(long_text.begin(),long_text.end(),0);\n\
    \    std::iota(long_pattern.begin(),long_pattern.end(),0);\n    const auto many=cartesian_tree_occurrences(long_text,long_pattern);\n\
    \    assert(many.size()==long_text.size()-long_pattern.size()+1 && many.back()==long_text.size()-long_pattern.size());\n\
    }\n"
  code: "#include \"../daily/string/CartesianTreeMatching.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <numeric>\n\nusing namespace eez::daily;\nusing Id=std::size_t;\n\
    using Seq=std::vector<int>;\n\ntemplate<class Compare>\nstatic bool same(const\
    \ Seq& a,Id i,const Seq& b,Id j,Id n,Compare cmp) {\n    if (!n) return true;\n\
    \    Id x=0,y=0;\n    for (Id k=1;k<n;++k) {\n        if (cmp(a[i+k],a[i+x]))\
    \ x=k;\n        if (cmp(b[j+k],b[j+y])) y=k;\n    }\n    return x==y && same(a,i,b,j,x,cmp)\
    \ && same(a,i+x+1,b,j+y+1,n-x-1,cmp);\n}\n\ntemplate<class Compare>\nstatic void\
    \ verify(const Seq& text,const Seq& pattern,Compare cmp) {\n    std::vector<Id>\
    \ want;\n    for (Id i=0;i+pattern.size()<=text.size();++i)\n        if (same(text,i,pattern,0,pattern.size(),cmp))\
    \ want.push_back(i);\n    assert(cartesian_tree_occurrences(text,pattern,cmp)==want);\n\
    \    CartesianTreeMatcher<int,Compare> stream(pattern,cmp);\n    for (int t=0;t<2;++t)\
    \ {\n        std::vector<Id> got;\n        if (pattern.empty()) got.push_back(0);\n\
    \        for (const auto x:text) {\n            if (stream.push(x)) got.push_back(stream.processed()-pattern.size());\n\
    \        }\n        assert(stream.processed()==text.size() && stream.pattern_size()==pattern.size());\n\
    \        assert(got==want);\n        stream.reset();\n        assert(stream.processed()==0);\n\
    \    }\n}\n\nint main() {\n    const Seq text{7,3,5,1,4},pat{2,1,4};\n    assert((cartesian_tree_occurrences(text,pat)==std::vector<Id>{0,2}));\n\
    \    assert((cartesian_tree_occurrences(Seq{1,1},Seq{1,2})==std::vector<Id>{0}));\n\
    \    assert(cartesian_tree_occurrences(Seq{1,1},Seq{2,1}).empty());\n    for (unsigned\
    \ u=1;u<256;++u) {\n        Seq a;\n        for (auto z=u;z>1;z>>=1) a.push_back(z&1);\n\
    \        for (unsigned v=1;v<32;++v) {\n            Seq b;\n            for (auto\
    \ z=v;z>1;z>>=1) b.push_back(z&1);\n            verify(a,b,std::less<>{});\n \
    \       }\n    }\n    std::mt19937 rng(75278);\n    for (int t=0;t<15400;++t)\
    \ {\n        Seq a(rng()%112),b(rng()%42);\n        for (auto& x:a) x=rng()%31;\n\
    \        for (auto& x:b) x=rng()%31;\n        if (t%3==0) for (auto& x:a) x%=3;\n\
    \        if (t%3==0) for (auto& x:b) x%=3;\n        if (t%5==0 && !a.empty())\
    \ {\n            const auto l=rng()%a.size(),r=std::min<Id>(a.size(),l+rng()%40);\n\
    \            b.assign(a.begin()+l,a.begin()+r);\n        }\n        if (t%2==0)\
    \ verify(a,b,std::less<>{});\n        else verify(a,b,std::greater<>{});\n   \
    \     if (t%17==0) verify(a,b,[](int x,int y){return x%3<y%3;});\n    }\n    const\
    \ std::vector<short> other{3,2,3};\n    assert((cartesian_tree_occurrences(text,other)==std::vector<Id>{0,2}));\n\
    \    Seq long_text(180000),long_pattern(129);\n    std::iota(long_text.begin(),long_text.end(),0);\n\
    \    std::iota(long_pattern.begin(),long_pattern.end(),0);\n    const auto many=cartesian_tree_occurrences(long_text,long_pattern);\n\
    \    assert(many.size()==long_text.size()-long_pattern.size()+1 && many.back()==long_text.size()-long_pattern.size());\n\
    }\n"
  dependsOn:
  - daily/string/CartesianTreeMatching.hpp
  isVerificationFile: false
  path: tests/daily_cartesian_tree_matching.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_cartesian_tree_matching.cpp
layout: document
redirect_from:
- /library/tests/daily_cartesian_tree_matching.cpp
- /library/tests/daily_cartesian_tree_matching.cpp.html
title: tests/daily_cartesian_tree_matching.cpp
---
