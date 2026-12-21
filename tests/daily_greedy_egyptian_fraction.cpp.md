---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/GreedyEgyptianFraction.hpp
    title: "\u8CAA\u6B32\u30A8\u30B8\u30D7\u30C8\u5206\u6570\u5206\u89E3"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/GreedyEgyptianFraction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/GreedyEgyptianFraction.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct GreedyEgyptianFraction\
    \ {\n    enum class Status { complete, term_limit, denominator_overflow };\n \
    \   std::uint64_t integer_part;\n    std::vector<std::uint64_t> denominators;\n\
    \    std::uint64_t remainder_numerator, remainder_denominator;\n    Status status;\n\
    };\n\n// At each step, take the largest unit fraction not exceeding the remainder.\n\
    inline GreedyEgyptianFraction greedy_egyptian_fraction(std::uint64_t numerator,\n\
    \    std::uint64_t denominator,std::size_t max_terms=64) {\n    if (!denominator)\
    \ throw std::invalid_argument(\"zero rational denominator\");\n    using Status=GreedyEgyptianFraction::Status;\n\
    \    GreedyEgyptianFraction out{numerator/denominator,{},0,1,Status::complete};\n\
    \    numerator%=denominator;\n    const auto common=std::gcd(numerator,denominator);\n\
    \    numerator/=common;\n    denominator/=common;\n    while (numerator&&out.denominators.size()<max_terms)\
    \ {\n        const auto tail=denominator%numerator;\n        const auto term=denominator/numerator+(tail!=0);\n\
    \        if (!tail) {\n            out.denominators.push_back(term);\n       \
    \     return out;\n        }\n        auto next=numerator-tail;\n        // Cancel\
    \ from both factors before computing the product denominator.\n        const auto\
    \ a=std::gcd(next,denominator);\n        next/=a;\n        const auto q=denominator/a;\n\
    \        const auto b=std::gcd(next,term);\n        next/=b;\n        const auto\
    \ d=term/b;\n        if (q>std::numeric_limits<std::uint64_t>::max()/d) {\n  \
    \          out.status=Status::denominator_overflow;\n            break;\n    \
    \    }\n        out.denominators.push_back(term);\n        numerator=next;\n \
    \       denominator=q*d;\n    }\n    if (numerator&&out.status==Status::complete)\
    \ out.status=Status::term_limit;\n    out.remainder_numerator=numerator;\n   \
    \ out.remainder_denominator=denominator;\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"tests/daily_greedy_egyptian_fraction.cpp\"\n#include <cassert>\n\
    #include <iostream>\n\nint main() {\n    try {\n        (void)eez::daily::greedy_egyptian_fraction(1,0);\n\
    \        assert(false);\n    } catch (const std::invalid_argument&) {}\n    std::uint64_t\
    \ p,q;\n    std::size_t budget;\n    while (std::cin>>p>>q>>budget) {\n      \
    \  const auto result=eez::daily::greedy_egyptian_fraction(p,q,budget);\n     \
    \   std::cout<<result.integer_part<<' '<<result.remainder_numerator<<' '\n   \
    \              <<result.remainder_denominator<<' '<<static_cast<int>(result.status);\n\
    \        for (auto d:result.denominators) std::cout<<' '<<d;\n        std::cout<<'\\\
    n';\n    }\n}\n"
  code: "#include \"../daily/math/GreedyEgyptianFraction.hpp\"\n#include <cassert>\n\
    #include <iostream>\n\nint main() {\n    try {\n        (void)eez::daily::greedy_egyptian_fraction(1,0);\n\
    \        assert(false);\n    } catch (const std::invalid_argument&) {}\n    std::uint64_t\
    \ p,q;\n    std::size_t budget;\n    while (std::cin>>p>>q>>budget) {\n      \
    \  const auto result=eez::daily::greedy_egyptian_fraction(p,q,budget);\n     \
    \   std::cout<<result.integer_part<<' '<<result.remainder_numerator<<' '\n   \
    \              <<result.remainder_denominator<<' '<<static_cast<int>(result.status);\n\
    \        for (auto d:result.denominators) std::cout<<' '<<d;\n        std::cout<<'\\\
    n';\n    }\n}\n"
  dependsOn:
  - daily/math/GreedyEgyptianFraction.hpp
  isVerificationFile: false
  path: tests/daily_greedy_egyptian_fraction.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_greedy_egyptian_fraction.cpp
layout: document
redirect_from:
- /library/tests/daily_greedy_egyptian_fraction.cpp
- /library/tests/daily_greedy_egyptian_fraction.cpp.html
title: tests/daily_greedy_egyptian_fraction.cpp
---
