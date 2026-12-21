---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/DistinctPalindromicSubsequences.hpp
    title: "\u533A\u9593\u306B\u542B\u307E\u308C\u308B\u7570\u306A\u308B\u56DE\u6587\
      \u90E8\u5206\u5217\u306E\u500B\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/DistinctPalindromicSubsequences.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DistinctPalindromicSubsequences.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <map>\n#include <ranges>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\n\nclass DistinctPalindromicSubsequences {\n    using Z=std::size_t;\n\
    \    using U=std::uint64_t;\n    Z n_;\n    U mod_;\n    std::vector<Z> offset_;\n\
    \    std::vector<U> dp_;\n    U get(Z l,Z r) const { return l==r?0:dp_[offset_[l]+r-l-1];\
    \ }\n    U add(U a,U b) const { return a>=mod_-b?a-(mod_-b):a+b; }\n    U sub(U\
    \ a,U b) const { return a>=b?a-b:mod_-(b-a); }\n\npublic:\n    template<class\
    \ Seq,class Less=std::less<>>\n    explicit DistinctPalindromicSubsequences(const\
    \ Seq& s,U mod=1000000007,Less less={})\n        : n_(s.size()),mod_(mod) {\n\
    \        if (!mod_) throw std::invalid_argument(\"zero palindrome count modulus\"\
    );\n        using Token=std::ranges::range_value_t<const Seq>;\n        if (n_==std::numeric_limits<Z>::max())\
    \ throw std::length_error(\"palindrome interval count too large\");\n        offset_.reserve(n_+1);\n\
    \        Z end=0;\n        for (Z i=0;i<n_;++i) {\n            offset_.push_back(end);\n\
    \            if (n_-i>dp_.max_size()-end) throw std::length_error(\"palindrome\
    \ interval count too large\");\n            end+=n_-i;\n        }\n        dp_.resize(end);\n\
    \        std::vector<Z> next(n_,n_),prev(n_,n_);\n        std::map<Token,Z,Less>\
    \ last(less);\n        for (Z j=0;j<n_;++j) {\n            auto [it,inserted]=last.try_emplace(s[j],j);\n\
    \            if (!inserted) {\n                prev[j]=it->second;\n         \
    \       next[it->second]=j;\n                it->second=j;\n            }\n  \
    \      }\n        const U one=1%mod_,two=add(one,one);\n        for (Z i=n_;i--;)\
    \ {\n            dp_[offset_[i]]=one;\n            for (Z j=i+1;j<n_;++j) {\n\
    \                const auto inner=get(i+1,j);\n                U count;\n    \
    \            if (less(s[i],s[j]) || less(s[j],s[i]))\n                    count=sub(add(get(i,j),get(i+1,j+1)),inner);\n\
    \                else {\n                    const auto l=next[i],r=prev[j];\n\
    \                    const auto doubled=add(inner,inner);\n                  \
    \  if (l>r) count=add(doubled,two);\n                    else if (l==r) count=add(doubled,one);\n\
    \                    else count=sub(doubled,get(l+1,r));\n                }\n\
    \                dp_[offset_[i]+j-i]=count;\n            }\n        }\n    }\n\
    \n    std::uint64_t count(Z l,Z r) const {\n        if (l>r || r>n_) throw std::out_of_range(\"\
    invalid distinct palindrome interval\");\n        return get(l,r);\n    }\n  \
    \  std::uint64_t count() const { return get(0,n_); }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"tests/daily_distinct_palindromic_subsequences.cpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <random>\n#include <set>\n#include <span>\n#include\
    \ <cstdlib>\n#include <string>\n#include <string_view>\nusing P=eez::daily::DistinctPalindromicSubsequences;\n\
    using U=std::uint64_t;\nusing Z=std::size_t;\nU brute(std::span<const int> a)\
    \ {\n    std::set<std::vector<int>> distinct;\n    for (unsigned m=1;m<(1U<<a.size());++m)\
    \ {\n        std::vector<int> w;\n        for (Z i=0;i<a.size();++i) if ((m>>i)&1U)\
    \ w.push_back(a[i]);\n        if (std::equal(w.begin(),w.end(),w.rbegin())) distinct.insert(std::move(w));\n\
    \    }\n    return distinct.size();\n}\nint main() {\n    using namespace std::literals;\n\
    \    assert(P(\"bccb\"sv).count()==6);\n    assert(P(\"abcdabcdabcdabcdabcdabcdabcdabcddcbadcbadcbadcbadcbadcbadcbadcba\"\
    sv).count()==104860361);\n    constexpr U top=std::numeric_limits<U>::max();\n\
    \    std::mt19937 rng(498843);\n    for (int t=0;t<4500;++t) {\n        std::vector<int>\
    \ s(rng()%13);\n        for (auto& x:s) x=int(rng()%7)-3;\n        const U mod=(t%3==0?top:t%3==1?top-28:1+rng()%180U);\n\
    \        const P idx(s,mod);\n        for (Z l=0;l<=s.size();++l) for (Z r=l;r<=s.size();++r)\n\
    \            assert(idx.count(l,r)==brute(std::span(s).subspan(l,r-l))%mod);\n\
    \        assert(idx.count()==idx.count(0,s.size()));\n    }\n    std::vector<int>\
    \ mirror;\n    for (int i=0;i<80;++i) mirror.push_back(i);\n    for (int i=79;i>=0;--i)\
    \ mirror.push_back(i);\n    assert(P(mirror,top).count()==131070 && P(mirror,top-28).count()==3801086);\n\
    \    const auto eq=[](int a,int b){return std::abs(a)<std::abs(b);};\n    const\
    \ std::vector<int> tokens={-1,2,1,-2,1}, normalized={1,2,1,2,1};\n    assert(P(tokens,top,eq).count()==brute(normalized));\n\
    \    try { P bad(\"abc\"sv,0); assert(false); } catch (const std::invalid_argument&)\
    \ {}\n    try { P(\"abc\"sv).count(3,2); assert(false); } catch (const std::out_of_range&)\
    \ {}\n    const P solid(std::string(2300,'a'));\n    assert(solid.count()==2300\
    \ && solid.count(1,2300)==2299);\n}\n"
  code: "#include \"../daily/string/DistinctPalindromicSubsequences.hpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#include <random>\n#include <set>\n#include\
    \ <span>\n#include <cstdlib>\n#include <string>\n#include <string_view>\nusing\
    \ P=eez::daily::DistinctPalindromicSubsequences;\nusing U=std::uint64_t;\nusing\
    \ Z=std::size_t;\nU brute(std::span<const int> a) {\n    std::set<std::vector<int>>\
    \ distinct;\n    for (unsigned m=1;m<(1U<<a.size());++m) {\n        std::vector<int>\
    \ w;\n        for (Z i=0;i<a.size();++i) if ((m>>i)&1U) w.push_back(a[i]);\n \
    \       if (std::equal(w.begin(),w.end(),w.rbegin())) distinct.insert(std::move(w));\n\
    \    }\n    return distinct.size();\n}\nint main() {\n    using namespace std::literals;\n\
    \    assert(P(\"bccb\"sv).count()==6);\n    assert(P(\"abcdabcdabcdabcdabcdabcdabcdabcddcbadcbadcbadcbadcbadcbadcbadcba\"\
    sv).count()==104860361);\n    constexpr U top=std::numeric_limits<U>::max();\n\
    \    std::mt19937 rng(498843);\n    for (int t=0;t<4500;++t) {\n        std::vector<int>\
    \ s(rng()%13);\n        for (auto& x:s) x=int(rng()%7)-3;\n        const U mod=(t%3==0?top:t%3==1?top-28:1+rng()%180U);\n\
    \        const P idx(s,mod);\n        for (Z l=0;l<=s.size();++l) for (Z r=l;r<=s.size();++r)\n\
    \            assert(idx.count(l,r)==brute(std::span(s).subspan(l,r-l))%mod);\n\
    \        assert(idx.count()==idx.count(0,s.size()));\n    }\n    std::vector<int>\
    \ mirror;\n    for (int i=0;i<80;++i) mirror.push_back(i);\n    for (int i=79;i>=0;--i)\
    \ mirror.push_back(i);\n    assert(P(mirror,top).count()==131070 && P(mirror,top-28).count()==3801086);\n\
    \    const auto eq=[](int a,int b){return std::abs(a)<std::abs(b);};\n    const\
    \ std::vector<int> tokens={-1,2,1,-2,1}, normalized={1,2,1,2,1};\n    assert(P(tokens,top,eq).count()==brute(normalized));\n\
    \    try { P bad(\"abc\"sv,0); assert(false); } catch (const std::invalid_argument&)\
    \ {}\n    try { P(\"abc\"sv).count(3,2); assert(false); } catch (const std::out_of_range&)\
    \ {}\n    const P solid(std::string(2300,'a'));\n    assert(solid.count()==2300\
    \ && solid.count(1,2300)==2299);\n}\n"
  dependsOn:
  - daily/string/DistinctPalindromicSubsequences.hpp
  isVerificationFile: false
  path: tests/daily_distinct_palindromic_subsequences.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_distinct_palindromic_subsequences.cpp
layout: document
redirect_from:
- /library/tests/daily_distinct_palindromic_subsequences.cpp
- /library/tests/daily_distinct_palindromic_subsequences.cpp.html
title: tests/daily_distinct_palindromic_subsequences.cpp
---
