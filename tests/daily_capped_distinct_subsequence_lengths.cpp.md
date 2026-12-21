---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/CappedDistinctSubsequenceLengths.hpp
    title: "\u672B\u5C3E\u8FFD\u52A0\u3067\u304D\u308B\u9577\u3055\u5225\u306E\u7570\
      \u306A\u308B\u90E8\u5206\u5217\u306E\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/CappedDistinctSubsequenceLengths.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/string/CappedDistinctSubsequenceLengths.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <map>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class Token, class Compare\
    \ = std::less<>>\nclass CappedDistinctSubsequenceLengths {\npublic:\n    explicit\
    \ CappedDistinctSubsequenceLengths(\n        std::size_t max_length,\n       \
    \ std::uint64_t cap=std::numeric_limits<std::uint64_t>::max(), Compare compare={})\n\
    \        : max_(max_length),cap_(cap),by_last_(std::move(compare)) {\n       \
    \ if (max_>=sum_.max_size()) throw std::length_error(\"distinct subsequence length\
    \ profile too large\");\n        sum_.resize(max_+1);\n        sum_[0].low=std::min(cap_,U(1));\n\
    \    }\n\n    void append(const Token& token) {\n        if (n_==std::numeric_limits<Id>::max())\n\
    \            throw std::length_error(\"distinct subsequence length profile size\
    \ limit\");\n        if (!max_ || !cap_) { ++n_; return; }\n        auto& ends=by_last_.try_emplace(token,max_,U(0)).first->second;\n\
    \        ++n_;\n        for (Id k=std::min(n_,max_);k;--k) {\n            const\
    \ U next=capped(sum_[k-1]);\n            // Replace all length-k words ending\
    \ in this token. The previous\n            // ones are already included in all\
    \ shorter words extended today.\n            sum_[k].subtract(ends[k-1]);\n  \
    \          sum_[k].add(next);\n            ends[k-1]=next;\n        }\n    }\n\
    \n    std::size_t size() const { return n_; }\n    std::size_t max_length() const\
    \ { return max_; }\n    std::uint64_t cap() const { return cap_; }\n\n    std::uint64_t\
    \ count(std::size_t length) const {\n        return capped(sum_.at(length));\n\
    \    }\n\nprivate:\n    using Id=std::size_t;\n    using U=std::uint64_t;\n  \
    \  struct WideSum {\n        U low=0, high=0;\n        void add(U x) {\n     \
    \       low+=x;\n            high+=(low<x);\n        }\n        void subtract(U\
    \ x) {\n            high-=(low<x);\n            low-=x;\n        }\n    };\n \
    \   Id n_=0,max_;\n    U cap_;\n    std::vector<WideSum> sum_;\n    std::map<Token,std::vector<U>,Compare>\
    \ by_last_;\n\n    U capped(WideSum sum) const { return sum.high ? cap_ : std::min(cap_,sum.low);\
    \ }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_capped_distinct_subsequence_lengths.cpp\"\
    \n#include <cassert>\n#include <numeric>\n#include <random>\n#include <set>\n\
    #include <string_view>\n\nusing namespace eez::daily;\nusing U=std::uint64_t;\n\
    using Id=std::size_t;\nusing Tokens=std::vector<int>;\n\nstatic void verify(const\
    \ Tokens& text,Id k,U cap) {\n    CappedDistinctSubsequenceLengths<int> x(k,cap);\n\
    \    Tokens prefix;\n    for (const auto c:text) {\n        x.append(c);\n   \
    \     prefix.push_back(c);\n        std::vector<std::set<Tokens>> words(k+1);\n\
    \        for (unsigned mask=0;mask<(1U<<prefix.size());++mask) {\n           \
    \ Tokens word;\n            for (Id i=0;i<prefix.size();++i) if ((mask>>i)&1)\
    \ word.push_back(prefix[i]);\n            if (word.size()<=k) words[word.size()].insert(std::move(word));\n\
    \        }\n        assert(x.size()==prefix.size());\n        for (Id j=0;j<=k;++j)\
    \ assert(x.count(j)==std::min<U>(words[j].size(),cap));\n    }\n}\n\nstatic std::vector<U>\
    \ canonical(const Tokens& text,Id k,Id alphabet,U cap) {\n    const Id n=text.size();\n\
    \    std::vector<std::vector<U>> dp(n+1,std::vector<U>(k+1));\n    for (auto&\
    \ row:dp) row[0]=std::min<U>(1,cap);\n    std::vector<Id> next(alphabet,n);\n\
    \    for (Id i=n;i-- >0;) {\n        next[text[i]]=i;\n        for (Id j:next)\
    \ if (j!=n)\n            for (Id len=1;len<=k;++len) {\n                auto&\
    \ old=dp[i][len];\n                const auto add=dp[j+1][len-1];\n          \
    \      old=old>=cap-add ? cap : old+add;\n            }\n    }\n    return dp[0];\n\
    }\n\nstatic int contest(std::string_view s,U k) {\n    CappedDistinctSubsequenceLengths<char>\
    \ x(s.size(),k);\n    for (const auto c:s) x.append(c);\n    U cost=0;\n    for\
    \ (Id j=s.size()+1;j-- > 0;) {\n        const auto copies=std::min(k,x.count(j));\n\
    \        cost+=copies*(s.size()-j);\n        k-=copies;\n    }\n    return k ?\
    \ -1 : int(cost);\n}\n\nint main() {\n    assert(contest(\"asdf\",5)==4);\n  \
    \  assert(contest(\"aaaaa\",6)==15);\n    assert(contest(\"aaaaa\",7)==-1);\n\
    \    assert(contest(\"ajihiushda\",100)==233);\n    constexpr U max=std::numeric_limits<U>::max();\n\
    \    for (unsigned x=1;x<256;++x) {\n        Tokens text;\n        for (unsigned\
    \ b=x;b>1;b>>=1) text.push_back(b&1);\n        verify(text,7,max);\n        verify(text,7,3);\n\
    \    }\n    std::mt19937 rng(591183);\n    for (int tr=0;tr<5100;++tr) {\n   \
    \     Tokens text(rng()%13);\n        const int alphabet=1+rng()%9;\n        for\
    \ (auto& a:text) a=rng()%alphabet;\n        verify(text,rng()%14,tr%3==0 ? max\
    \ : U(rng()%77));\n    }\n\n    Tokens wide(150);\n    std::iota(wide.begin(),wide.end(),0);\n\
    \    for (int i=0;i<95;++i) wide.push_back(rng()%150);\n    CappedDistinctSubsequenceLengths<int>\
    \ profile(190,max);\n    for (Id i=0;i<wide.size();++i) {\n        profile.append(wide[i]);\n\
    \        if (i%25==0 || i+1==wide.size()) {\n            const Tokens p(wide.begin(),wide.begin()+i+1);\n\
    \            const auto want=canonical(p,190,150,max);\n            for (Id j=0;j<want.size();++j)\
    \ assert(profile.count(j)==want[j]);\n        }\n    }\n    assert(profile.count(63)==max);\n\
    \n    const auto parity=[](int a,int b){return a%2 < b%2;};\n    CappedDistinctSubsequenceLengths<int,decltype(parity)>\
    \ eq(5,9,parity);\n    for (int i=0;i<5;++i) eq.append(2*i);\n    for (int i=0;i<=5;++i)\
    \ assert(eq.count(i)==1);\n    CappedDistinctSubsequenceLengths<int> zero(0,100);\n\
    \    zero.append(3);\n    assert(zero.size()==1 && zero.count(0)==1);\n    bool\
    \ caught=false;\n    try { (void)zero.count(1); } catch (const std::out_of_range&)\
    \ { caught=true; }\n    assert(caught);\n\n    CappedDistinctSubsequenceLengths<int>\
    \ long_run(60,1000);\n    for (int i=0;i<200000;++i) long_run.append(47);\n  \
    \  for (int i=0;i<=60;++i) assert(long_run.count(i)==1);\n}\n"
  code: "#include \"../daily/string/CappedDistinctSubsequenceLengths.hpp\"\n#include\
    \ <cassert>\n#include <numeric>\n#include <random>\n#include <set>\n#include <string_view>\n\
    \nusing namespace eez::daily;\nusing U=std::uint64_t;\nusing Id=std::size_t;\n\
    using Tokens=std::vector<int>;\n\nstatic void verify(const Tokens& text,Id k,U\
    \ cap) {\n    CappedDistinctSubsequenceLengths<int> x(k,cap);\n    Tokens prefix;\n\
    \    for (const auto c:text) {\n        x.append(c);\n        prefix.push_back(c);\n\
    \        std::vector<std::set<Tokens>> words(k+1);\n        for (unsigned mask=0;mask<(1U<<prefix.size());++mask)\
    \ {\n            Tokens word;\n            for (Id i=0;i<prefix.size();++i) if\
    \ ((mask>>i)&1) word.push_back(prefix[i]);\n            if (word.size()<=k) words[word.size()].insert(std::move(word));\n\
    \        }\n        assert(x.size()==prefix.size());\n        for (Id j=0;j<=k;++j)\
    \ assert(x.count(j)==std::min<U>(words[j].size(),cap));\n    }\n}\n\nstatic std::vector<U>\
    \ canonical(const Tokens& text,Id k,Id alphabet,U cap) {\n    const Id n=text.size();\n\
    \    std::vector<std::vector<U>> dp(n+1,std::vector<U>(k+1));\n    for (auto&\
    \ row:dp) row[0]=std::min<U>(1,cap);\n    std::vector<Id> next(alphabet,n);\n\
    \    for (Id i=n;i-- >0;) {\n        next[text[i]]=i;\n        for (Id j:next)\
    \ if (j!=n)\n            for (Id len=1;len<=k;++len) {\n                auto&\
    \ old=dp[i][len];\n                const auto add=dp[j+1][len-1];\n          \
    \      old=old>=cap-add ? cap : old+add;\n            }\n    }\n    return dp[0];\n\
    }\n\nstatic int contest(std::string_view s,U k) {\n    CappedDistinctSubsequenceLengths<char>\
    \ x(s.size(),k);\n    for (const auto c:s) x.append(c);\n    U cost=0;\n    for\
    \ (Id j=s.size()+1;j-- > 0;) {\n        const auto copies=std::min(k,x.count(j));\n\
    \        cost+=copies*(s.size()-j);\n        k-=copies;\n    }\n    return k ?\
    \ -1 : int(cost);\n}\n\nint main() {\n    assert(contest(\"asdf\",5)==4);\n  \
    \  assert(contest(\"aaaaa\",6)==15);\n    assert(contest(\"aaaaa\",7)==-1);\n\
    \    assert(contest(\"ajihiushda\",100)==233);\n    constexpr U max=std::numeric_limits<U>::max();\n\
    \    for (unsigned x=1;x<256;++x) {\n        Tokens text;\n        for (unsigned\
    \ b=x;b>1;b>>=1) text.push_back(b&1);\n        verify(text,7,max);\n        verify(text,7,3);\n\
    \    }\n    std::mt19937 rng(591183);\n    for (int tr=0;tr<5100;++tr) {\n   \
    \     Tokens text(rng()%13);\n        const int alphabet=1+rng()%9;\n        for\
    \ (auto& a:text) a=rng()%alphabet;\n        verify(text,rng()%14,tr%3==0 ? max\
    \ : U(rng()%77));\n    }\n\n    Tokens wide(150);\n    std::iota(wide.begin(),wide.end(),0);\n\
    \    for (int i=0;i<95;++i) wide.push_back(rng()%150);\n    CappedDistinctSubsequenceLengths<int>\
    \ profile(190,max);\n    for (Id i=0;i<wide.size();++i) {\n        profile.append(wide[i]);\n\
    \        if (i%25==0 || i+1==wide.size()) {\n            const Tokens p(wide.begin(),wide.begin()+i+1);\n\
    \            const auto want=canonical(p,190,150,max);\n            for (Id j=0;j<want.size();++j)\
    \ assert(profile.count(j)==want[j]);\n        }\n    }\n    assert(profile.count(63)==max);\n\
    \n    const auto parity=[](int a,int b){return a%2 < b%2;};\n    CappedDistinctSubsequenceLengths<int,decltype(parity)>\
    \ eq(5,9,parity);\n    for (int i=0;i<5;++i) eq.append(2*i);\n    for (int i=0;i<=5;++i)\
    \ assert(eq.count(i)==1);\n    CappedDistinctSubsequenceLengths<int> zero(0,100);\n\
    \    zero.append(3);\n    assert(zero.size()==1 && zero.count(0)==1);\n    bool\
    \ caught=false;\n    try { (void)zero.count(1); } catch (const std::out_of_range&)\
    \ { caught=true; }\n    assert(caught);\n\n    CappedDistinctSubsequenceLengths<int>\
    \ long_run(60,1000);\n    for (int i=0;i<200000;++i) long_run.append(47);\n  \
    \  for (int i=0;i<=60;++i) assert(long_run.count(i)==1);\n}\n"
  dependsOn:
  - daily/string/CappedDistinctSubsequenceLengths.hpp
  isVerificationFile: false
  path: tests/daily_capped_distinct_subsequence_lengths.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_capped_distinct_subsequence_lengths.cpp
layout: document
redirect_from:
- /library/tests/daily_capped_distinct_subsequence_lengths.cpp
- /library/tests/daily_capped_distinct_subsequence_lengths.cpp.html
title: tests/daily_capped_distinct_subsequence_lengths.cpp
---
