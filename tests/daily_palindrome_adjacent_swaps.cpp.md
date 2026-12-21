---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/string/PalindromeAdjacentSwaps.hpp
    title: "\u96A3\u63A5\u4EA4\u63DB\u306B\u3088\u308B\u56DE\u6587\u306E\u6700\u5C0F\
      \u69CB\u7BC9"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/PalindromeAdjacentSwaps.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PalindromeAdjacentSwaps.hpp.html\n\
    #line 2 \"daily/algorithm/InversionCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/InversionCount.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <numeric>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct InversionProfile {\n   \
    \ std::uint64_t total = 0;\n    std::vector<std::size_t> greater_before, smaller_after;\n\
    };\nnamespace inversion_detail {\ntemplate<bool profile, class Seq, class Less>\n\
    InversionProfile solve(const Seq& a, Less less) {\n    const std::size_t n = a.size();\n\
    \    std::vector<std::size_t> id(n), tmp(n);\n    std::iota(id.begin(), id.end(),\
    \ std::size_t{0});\n    InversionProfile out;\n    if constexpr (profile) { out.greater_before.resize(n);\
    \ out.smaller_after.resize(n); }\n    auto sort = [&](auto&& self, std::size_t\
    \ l, std::size_t r) -> void {\n        if (r-l < 2) return;\n        auto m =\
    \ l+(r-l)/2;\n        self(self,l,m); self(self,m,r);\n        auto i=l, j=m;\n\
    \        for (auto k=l; k<r; ++k) {\n            if (j<r && (i==m || less(a[id[j]],a[id[i]])))\
    \ {\n                out.total += m-i;\n                if constexpr (profile)\
    \ out.greater_before[id[j]] += m-i;\n                tmp[k] = id[j++];\n     \
    \       } else {\n                if constexpr (profile) out.smaller_after[id[i]]\
    \ += j-m;\n                tmp[k] = id[i++];\n            }\n        }\n     \
    \   for (auto k=l; k<r; ++k) id[k]=tmp[k];\n    };\n    sort(sort,0,n);\n    return\
    \ out;\n}\n} // namespace inversion_detail\n\ntemplate<class Seq, class Less =\
    \ std::less<>>\nstd::uint64_t inversion_count(const Seq& a, Less less = {}) {\n\
    \    return inversion_detail::solve<false>(a,less).total;\n}\ntemplate<class Seq,\
    \ class Less = std::less<>>\nInversionProfile inversion_profile(const Seq& a,\
    \ Less less = {}) {\n    return inversion_detail::solve<true>(a,less);\n}\n\n\
    } // namespace eez::daily\n#line 4 \"daily/string/PalindromeAdjacentSwaps.hpp\"\
    \n#include <algorithm>\n#include <concepts>\n#line 8 \"daily/string/PalindromeAdjacentSwaps.hpp\"\
    \n#include <limits>\n#line 10 \"daily/string/PalindromeAdjacentSwaps.hpp\"\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <string_view>\n\
    #include <utility>\n#line 16 \"daily/string/PalindromeAdjacentSwaps.hpp\"\n\n\
    namespace eez::daily {\n\nstruct PalindromeAdjacentSwaps {\n    std::uint64_t\
    \ swaps;\n    std::vector<std::size_t> source_indices;\n};\n\nnamespace palindrome_swaps_detail\
    \ {\ntemplate<class Get>\nstd::optional<PalindromeAdjacentSwaps> solve(std::size_t\
    \ n,Get get) {\n    using U=std::uint64_t;\n    static_assert(std::numeric_limits<std::size_t>::digits<=64);\n\
    \    if (n>1) {\n        const U a=n%2?n:n/2,b=n%2?(n-1)/2:n-1;\n        if (a>std::numeric_limits<U>::max()/b)\n\
    \            throw std::length_error(\"possible adjacent swap count exceeds uint64\"\
    );\n    }\n    std::vector<std::size_t> mate(n),ids(n);\n    std::iota(ids.begin(),ids.end(),std::size_t{0});\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto a,auto b) {\n        const auto\
    \ x=get(a),y=get(b);\n        return x==y?a<b:x<y;\n    });\n    bool has_center=false;\n\
    \    for (std::size_t l=0;l<n;) {\n        auto r=l+1;\n        while (r<n &&\
    \ get(ids[l])==get(ids[r])) ++r;\n        if ((r-l)%2) {\n            if (has_center)\
    \ return std::nullopt;\n            has_center=true;\n        }\n        for (auto\
    \ k=l;k<r;++k) mate[ids[k]]=ids[r-1-(k-l)];\n        l=r;\n    }\n    std::size_t\
    \ left=0;\n    for (std::size_t i=0;i<n;++i) {\n        if (i<mate[i]) {\n   \
    \         ids[left]=i;\n            ids[n-1-left]=mate[i];\n            ++left;\n\
    \        } else if (i==mate[i]) ids[n/2]=i;\n    }\n    return PalindromeAdjacentSwaps{inversion_count(ids),std::move(ids)};\n\
    }\n} // namespace palindrome_swaps_detail\n\ninline std::optional<PalindromeAdjacentSwaps>\
    \ palindrome_adjacent_swaps(std::string_view s) {\n    return palindrome_swaps_detail::solve(s.size(),[&](std::size_t\
    \ i) {\n        return static_cast<unsigned char>(s[i]);\n    });\n}\ntemplate<std::integral\
    \ T,std::size_t E>\nstd::optional<PalindromeAdjacentSwaps> palindrome_adjacent_swaps(std::span<T,E>\
    \ s) {\n    return palindrome_swaps_detail::solve(s.size(),[&](std::size_t i)\
    \ { return s[i]; });\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_palindrome_adjacent_swaps.cpp\"\
    \n#include <cassert>\n#include <array>\n#include <queue>\n#include <random>\n\
    #include <string>\n#include <unordered_set>\nusing namespace eez::daily;\n\nstd::optional<std::uint64_t>\
    \ bfs(std::string s) {\n    std::queue<std::pair<std::string,std::uint64_t>> q;\n\
    \    std::unordered_set<std::string> seen;\n    seen.insert(s);\n    q.emplace(s,0);\n\
    \    while (!q.empty()) {\n        auto [a,d]=q.front(); q.pop();\n        if\
    \ (std::equal(a.begin(),a.end(),a.rbegin())) return d;\n        for (std::size_t\
    \ i=1;i<a.size();++i) {\n            std::swap(a[i-1],a[i]);\n            if (seen.insert(a).second)\
    \ q.emplace(a,d+1);\n            std::swap(a[i-1],a[i]);\n        }\n    }\n \
    \   return std::nullopt;\n}\nvoid check(const std::string& s) {\n    const auto\
    \ want=bfs(s);\n    const auto a=palindrome_adjacent_swaps(s);\n    std::vector<std::int64_t>\
    \ v;\n    const std::array<std::int64_t,3> values={std::numeric_limits<std::int64_t>::min(),0,\n\
    \                                             std::numeric_limits<std::int64_t>::max()};\n\
    \    for (unsigned char c:s) {\n        if (c==0) v.push_back(values[0]);\n  \
    \      else if (c==255) v.push_back(values[2]);\n        else v.push_back(c);\n\
    \    }\n    const auto b=palindrome_adjacent_swaps(std::span(v));\n    assert(bool(a)==bool(want)\
    \ && bool(b)==bool(want));\n    if (!want) return;\n    assert(a->swaps==*want\
    \ && b->swaps==*want);\n    for (const auto& plan:{*a,*b}) {\n        auto ids=plan.source_indices;\n\
    \        assert(ids.size()==s.size());\n        std::sort(ids.begin(),ids.end());\n\
    \        std::string result=s;\n        std::uint64_t inv=0;\n        for (std::size_t\
    \ i=0;i<s.size();++i) {\n            assert(ids[i]==i);\n            result[i]=s[plan.source_indices[i]];\n\
    \            for (std::size_t j=0;j<i;++j) inv+=plan.source_indices[j]>plan.source_indices[i];\n\
    \        }\n        assert(std::equal(result.begin(),result.end(),result.rbegin())\
    \ && inv==plan.swaps);\n    }\n}\nint main() {\n    check(\"aabb\"); check(\"\
    letelt\"); check(\"mamad\"); check(\"asflkj\"); check(\"ntiin\");\n    assert(palindrome_adjacent_swaps(\"\
    aabb\")->swaps==2);\n    assert(palindrome_adjacent_swaps(\"letelt\")->swaps==2);\n\
    \    for (int n=0,lim=1;n<=7;++n,lim*=3) {\n        for (int mask=0;mask<lim;++mask)\
    \ {\n            std::string s(n,'x');\n            const char alphabet[]={0,'x',static_cast<char>(255)};\n\
    \            for (int i=0,v=mask;i<n;++i,v/=3) s[i]=alphabet[v%3];\n         \
    \   check(s);\n        }\n    }\n    std::mt19937 rng(488);\n    for (int i=0;i<950;++i)\
    \ {\n        std::string s(rng()%10,'a');\n        for (auto& c:s) c=char('a'+rng()%4);\n\
    \        check(s);\n    }\n    const std::string big=std::string(200000,'a')+std::string(200000,'b');\n\
    \    const auto r=palindrome_adjacent_swaps(big);\n    assert(r && r->swaps==20000000000ULL);\n\
    \    for (std::size_t i=0;i<big.size();++i)\n        assert(big[r->source_indices[i]]==big[r->source_indices[big.size()-1-i]]);\n\
    }\n"
  code: "#include \"../daily/string/PalindromeAdjacentSwaps.hpp\"\n#include <cassert>\n\
    #include <array>\n#include <queue>\n#include <random>\n#include <string>\n#include\
    \ <unordered_set>\nusing namespace eez::daily;\n\nstd::optional<std::uint64_t>\
    \ bfs(std::string s) {\n    std::queue<std::pair<std::string,std::uint64_t>> q;\n\
    \    std::unordered_set<std::string> seen;\n    seen.insert(s);\n    q.emplace(s,0);\n\
    \    while (!q.empty()) {\n        auto [a,d]=q.front(); q.pop();\n        if\
    \ (std::equal(a.begin(),a.end(),a.rbegin())) return d;\n        for (std::size_t\
    \ i=1;i<a.size();++i) {\n            std::swap(a[i-1],a[i]);\n            if (seen.insert(a).second)\
    \ q.emplace(a,d+1);\n            std::swap(a[i-1],a[i]);\n        }\n    }\n \
    \   return std::nullopt;\n}\nvoid check(const std::string& s) {\n    const auto\
    \ want=bfs(s);\n    const auto a=palindrome_adjacent_swaps(s);\n    std::vector<std::int64_t>\
    \ v;\n    const std::array<std::int64_t,3> values={std::numeric_limits<std::int64_t>::min(),0,\n\
    \                                             std::numeric_limits<std::int64_t>::max()};\n\
    \    for (unsigned char c:s) {\n        if (c==0) v.push_back(values[0]);\n  \
    \      else if (c==255) v.push_back(values[2]);\n        else v.push_back(c);\n\
    \    }\n    const auto b=palindrome_adjacent_swaps(std::span(v));\n    assert(bool(a)==bool(want)\
    \ && bool(b)==bool(want));\n    if (!want) return;\n    assert(a->swaps==*want\
    \ && b->swaps==*want);\n    for (const auto& plan:{*a,*b}) {\n        auto ids=plan.source_indices;\n\
    \        assert(ids.size()==s.size());\n        std::sort(ids.begin(),ids.end());\n\
    \        std::string result=s;\n        std::uint64_t inv=0;\n        for (std::size_t\
    \ i=0;i<s.size();++i) {\n            assert(ids[i]==i);\n            result[i]=s[plan.source_indices[i]];\n\
    \            for (std::size_t j=0;j<i;++j) inv+=plan.source_indices[j]>plan.source_indices[i];\n\
    \        }\n        assert(std::equal(result.begin(),result.end(),result.rbegin())\
    \ && inv==plan.swaps);\n    }\n}\nint main() {\n    check(\"aabb\"); check(\"\
    letelt\"); check(\"mamad\"); check(\"asflkj\"); check(\"ntiin\");\n    assert(palindrome_adjacent_swaps(\"\
    aabb\")->swaps==2);\n    assert(palindrome_adjacent_swaps(\"letelt\")->swaps==2);\n\
    \    for (int n=0,lim=1;n<=7;++n,lim*=3) {\n        for (int mask=0;mask<lim;++mask)\
    \ {\n            std::string s(n,'x');\n            const char alphabet[]={0,'x',static_cast<char>(255)};\n\
    \            for (int i=0,v=mask;i<n;++i,v/=3) s[i]=alphabet[v%3];\n         \
    \   check(s);\n        }\n    }\n    std::mt19937 rng(488);\n    for (int i=0;i<950;++i)\
    \ {\n        std::string s(rng()%10,'a');\n        for (auto& c:s) c=char('a'+rng()%4);\n\
    \        check(s);\n    }\n    const std::string big=std::string(200000,'a')+std::string(200000,'b');\n\
    \    const auto r=palindrome_adjacent_swaps(big);\n    assert(r && r->swaps==20000000000ULL);\n\
    \    for (std::size_t i=0;i<big.size();++i)\n        assert(big[r->source_indices[i]]==big[r->source_indices[big.size()-1-i]]);\n\
    }\n"
  dependsOn:
  - daily/string/PalindromeAdjacentSwaps.hpp
  - daily/algorithm/InversionCount.hpp
  isVerificationFile: false
  path: tests/daily_palindrome_adjacent_swaps.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_palindrome_adjacent_swaps.cpp
layout: document
redirect_from:
- /library/tests/daily_palindrome_adjacent_swaps.cpp
- /library/tests/daily_palindrome_adjacent_swaps.cpp.html
title: tests/daily_palindrome_adjacent_swaps.cpp
---
