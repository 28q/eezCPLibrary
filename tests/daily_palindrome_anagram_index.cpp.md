---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/PalindromeAnagramIndex.hpp
    title: "\u4E26\u3079\u66FF\u3048\u3066\u56DE\u6587\u306B\u306A\u308B\u533A\u9593\
      \u306E\u500B\u6570\u3068\u6700\u9577\u533A\u9593"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/PalindromeAnagramIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PalindromeAnagramIndex.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <ranges>\n#include\
    \ <stdexcept>\n#include <unordered_map>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass PalindromeAnagramIndex {\npublic:\n    using\
    \ U=std::uint64_t;\n    using Window=std::pair<std::size_t,std::size_t>;\n   \
    \ struct Summary { U count=0; std::optional<Window> longest; };\nprivate:\n  \
    \  std::vector<U> prefix_;\n    unsigned alphabet_=0;\n\n    template<bool OneOdd>\n\
    \    Summary summarize() const {\n        struct Seen { U count; std::size_t first;\
    \ };\n        std::unordered_map<U,Seen> freq;\n        freq.reserve(prefix_.size());\n\
    \        freq.emplace(0,Seen{1,0});\n        Summary out;\n        for (std::size_t\
    \ r=1;r<prefix_.size();++r) {\n            const auto value=prefix_[r];\n    \
    \        auto test=[&](U mask) {\n                const auto it=freq.find(mask);\n\
    \                if (it==freq.end()) return;\n                out.count+=it->second.count;\n\
    \                const auto l=it->second.first;\n                if (!out.longest\
    \ || r-l>out.longest->second-out.longest->first ||\n                    (r-l==out.longest->second-out.longest->first\
    \ && l<out.longest->first))\n                    out.longest=Window{l,r};\n  \
    \          };\n            test(value);\n            if constexpr (OneOdd)\n \
    \               for (unsigned i=0;i<alphabet_;++i) test(value^(U{1}<<i));\n  \
    \          ++freq.try_emplace(value,Seen{0,r}).first->second.count;\n        }\n\
    \        return out;\n    }\npublic:\n    template<class Seq,class Less=std::less<>>\n\
    \    explicit PalindromeAnagramIndex(const Seq& s,Less less={}) {\n        static_assert(std::numeric_limits<std::size_t>::digits<=64);\n\
    \        using T=std::ranges::range_value_t<const Seq>;\n        const U n=s.size();\n\
    \        if (n==std::numeric_limits<std::size_t>::max())\n            throw std::length_error(\"\
    palindrome anagram text too large\");\n        if (n) {\n            const U a=n%2?n:n/2,b=n%2?n/2+1:n+1;\n\
    \            if (a>std::numeric_limits<U>::max()/b)\n                throw std::length_error(\"\
    palindrome anagram interval count exceeds uint64\");\n        }\n        std::map<T,unsigned,Less>\
    \ ids(std::move(less));\n        prefix_.reserve(s.size()+1);\n        prefix_.push_back(0);\n\
    \        for (const auto& x:s) {\n            auto [it,inserted]=ids.try_emplace(x,alphabet_);\n\
    \            if (inserted && ++alphabet_>64)\n                throw std::invalid_argument(\"\
    palindrome anagram alphabet has over 64 classes\");\n            prefix_.push_back(prefix_.back()^(U{1}<<it->second));\n\
    \        }\n    }\n    unsigned odd_count(std::size_t l,std::size_t r) const {\n\
    \        if (l>r || r>=prefix_.size()) throw std::out_of_range(\"palindrome anagram\
    \ interval\");\n        return std::popcount(prefix_[l]^prefix_[r]);\n    }\n\
    \    unsigned minimum_changes(std::size_t l,std::size_t r) const { return odd_count(l,r)/2;\
    \ }\n    Summary all_even() const { return summarize<false>(); }\n    Summary\
    \ rearrangeable() const { return summarize<true>(); }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"tests/daily_palindrome_anagram_index.cpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <random>\n#include <string>\n#include <string_view>\nusing\
    \ P=eez::daily::PalindromeAnagramIndex;\nusing Z=std::size_t;\n\ntemplate<class\
    \ Seq>\nvoid check(const Seq& s) {\n    const P p(s);\n    P::Summary even,pal;\n\
    \    auto take=[](P::Summary& a,Z l,Z r) {\n        ++a.count;\n        if (!a.longest\
    \ || r-l>a.longest->second-a.longest->first)\n            a.longest=P::Window{l,r};\n\
    \    };\n    for (Z l=0;l<=s.size();++l) {\n        std::map<std::ranges::range_value_t<Seq>,unsigned>\
    \ freq;\n        for (Z r=l;r<=s.size();++r) {\n            if (r>l) ++freq[s[r-1]];\n\
    \            unsigned odd=0;\n            for (auto [x,c]:freq) odd+=c%2;\n  \
    \          assert(p.odd_count(l,r)==odd && p.minimum_changes(l,r)==odd/2);\n \
    \           if (r!=l && !odd) take(even,l,r);\n            if (r!=l && odd<=1)\
    \ take(pal,l,r);\n        }\n    }\n    const auto a=p.all_even(),b=p.rearrangeable();\n\
    \    assert(a.count==even.count && a.longest==even.longest);\n    assert(b.count==pal.count\
    \ && b.longest==pal.longest);\n}\nint main() {\n    auto even=[](std::string_view\
    \ p){return P(p).all_even().count;};\n    auto pal=[](std::string_view p){return\
    \ P(p).rearrangeable().count;};\n    assert(even(\"20230322\")==4);\n    assert(even(\"\
    0112223333444445555556666666777777778888888889999999999\")==185);\n    assert(even(\"\
    3141592653589793238462643383279502884197169399375105820974944\")==9);\n    assert(pal(\"\
    aba\")==4 && pal(\"aabb\")==9 && pal(\"he\")==2);\n\n    std::mt19937 rng(102601);\n\
    \    for (int i=0;i<3800;++i) {\n        std::vector<std::int64_t> s(rng()%28);\n\
    \        for (auto& c:s) c=int(rng()%int(1+i%23))-20;\n        check(s);\n   \
    \ }\n    std::string all(64,'\\0');\n    for (int i=0;i<64;++i) all[i]=static_cast<char>(i+128);\n\
    \    check(all);\n    all.push_back('x');\n    try { P bad(all); assert(false);\
    \ } catch (const std::invalid_argument&) {}\n    constexpr P::U n=200000;\n  \
    \  const P long_run(std::string(n,'z'));\n    assert(long_run.all_even().count==(n/2)*(n/2));\n\
    \    assert(long_run.rearrangeable().count==n*(n+1)/2);\n}\n"
  code: "#include \"../daily/string/PalindromeAnagramIndex.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <random>\n#include <string>\n#include <string_view>\n\
    using P=eez::daily::PalindromeAnagramIndex;\nusing Z=std::size_t;\n\ntemplate<class\
    \ Seq>\nvoid check(const Seq& s) {\n    const P p(s);\n    P::Summary even,pal;\n\
    \    auto take=[](P::Summary& a,Z l,Z r) {\n        ++a.count;\n        if (!a.longest\
    \ || r-l>a.longest->second-a.longest->first)\n            a.longest=P::Window{l,r};\n\
    \    };\n    for (Z l=0;l<=s.size();++l) {\n        std::map<std::ranges::range_value_t<Seq>,unsigned>\
    \ freq;\n        for (Z r=l;r<=s.size();++r) {\n            if (r>l) ++freq[s[r-1]];\n\
    \            unsigned odd=0;\n            for (auto [x,c]:freq) odd+=c%2;\n  \
    \          assert(p.odd_count(l,r)==odd && p.minimum_changes(l,r)==odd/2);\n \
    \           if (r!=l && !odd) take(even,l,r);\n            if (r!=l && odd<=1)\
    \ take(pal,l,r);\n        }\n    }\n    const auto a=p.all_even(),b=p.rearrangeable();\n\
    \    assert(a.count==even.count && a.longest==even.longest);\n    assert(b.count==pal.count\
    \ && b.longest==pal.longest);\n}\nint main() {\n    auto even=[](std::string_view\
    \ p){return P(p).all_even().count;};\n    auto pal=[](std::string_view p){return\
    \ P(p).rearrangeable().count;};\n    assert(even(\"20230322\")==4);\n    assert(even(\"\
    0112223333444445555556666666777777778888888889999999999\")==185);\n    assert(even(\"\
    3141592653589793238462643383279502884197169399375105820974944\")==9);\n    assert(pal(\"\
    aba\")==4 && pal(\"aabb\")==9 && pal(\"he\")==2);\n\n    std::mt19937 rng(102601);\n\
    \    for (int i=0;i<3800;++i) {\n        std::vector<std::int64_t> s(rng()%28);\n\
    \        for (auto& c:s) c=int(rng()%int(1+i%23))-20;\n        check(s);\n   \
    \ }\n    std::string all(64,'\\0');\n    for (int i=0;i<64;++i) all[i]=static_cast<char>(i+128);\n\
    \    check(all);\n    all.push_back('x');\n    try { P bad(all); assert(false);\
    \ } catch (const std::invalid_argument&) {}\n    constexpr P::U n=200000;\n  \
    \  const P long_run(std::string(n,'z'));\n    assert(long_run.all_even().count==(n/2)*(n/2));\n\
    \    assert(long_run.rearrangeable().count==n*(n+1)/2);\n}\n"
  dependsOn:
  - daily/string/PalindromeAnagramIndex.hpp
  isVerificationFile: false
  path: tests/daily_palindrome_anagram_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_palindrome_anagram_index.cpp
layout: document
redirect_from:
- /library/tests/daily_palindrome_anagram_index.cpp
- /library/tests/daily_palindrome_anagram_index.cpp.html
title: tests/daily_palindrome_anagram_index.cpp
---
