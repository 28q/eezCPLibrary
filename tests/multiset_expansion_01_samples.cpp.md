---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ForbiddenMenuPairs.hpp
    title: "\u7981\u6B62\u3055\u308C\u305F\u30BB\u30C3\u30C8\u3092\u907F\u3051\u3066\
      \u7570\u306A\u308B\u68DA\u304B\u3089\u4E00\u54C1\u305A\u3064\u9078\u3076"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/ForbiddenMenuPairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenMenuPairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct AllowedMenuPair { std::size_t\
    \ left, right; std::uint64_t total; };\ninline std::optional<AllowedMenuPair>\
    \ best_allowed_menu_pair(std::span<const std::uint32_t> left, std::span<const\
    \ std::uint32_t> right, std::span<const std::pair<std::size_t,std::size_t>> blocked)\
    \ {\n    std::vector<std::pair<std::size_t,std::size_t>> bad(blocked.begin(),blocked.end());\n\
    \    for (auto [i,j] : bad) if (i>=left.size() || j>=right.size()) throw std::out_of_range(\"\
    blocked pair\");\n    std::sort(bad.begin(),bad.end());\n    std::vector<std::size_t>\
    \ order(right.size());\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){return right[i]>right[j];});\n\
    \    std::optional<AllowedMenuPair> best;\n    for (std::size_t i=0; i<left.size();\
    \ ++i) for (auto j : order) {\n        if (std::binary_search(bad.begin(),bad.end(),std::pair{i,j}))\
    \ continue;\n        const auto sum=std::uint64_t(left[i])+right[j];\n       \
    \ if (!best || sum>best->total) best=AllowedMenuPair{i,j,sum};\n        break;\n\
    \    }\n    return best;\n}\n} // namespace eez::daily\n#line 2 \"tests/multiset_expansion_01_samples.cpp\"\
    \n#include <iostream>\n#include <string_view>\nint main(int argc,char**argv){\n\
    \    using namespace eez::daily;\n    if(argc!=2 || std::string_view(argv[1])!=\"\
    abc331_e\")return 1;\n    std::size_t n,m,b;std::cin>>n>>m>>b;std::vector<std::uint32_t>\
    \ left(n),right(m);\n    for(auto& x:left)std::cin>>x;\n    for(auto& x:right)std::cin>>x;\n\
    \    std::vector<std::pair<std::size_t,std::size_t>> blocked(b);\n    for(auto&\
    \ [i,j]:blocked){std::cin>>i>>j;--i;--j;}\n    std::cout<<best_allowed_menu_pair(left,right,blocked).value().total<<'\\\
    n';\n}\n"
  code: "#include \"daily/algorithm/ForbiddenMenuPairs.hpp\"\n#include <iostream>\n\
    #include <string_view>\nint main(int argc,char**argv){\n    using namespace eez::daily;\n\
    \    if(argc!=2 || std::string_view(argv[1])!=\"abc331_e\")return 1;\n    std::size_t\
    \ n,m,b;std::cin>>n>>m>>b;std::vector<std::uint32_t> left(n),right(m);\n    for(auto&\
    \ x:left)std::cin>>x;\n    for(auto& x:right)std::cin>>x;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ blocked(b);\n    for(auto& [i,j]:blocked){std::cin>>i>>j;--i;--j;}\n    std::cout<<best_allowed_menu_pair(left,right,blocked).value().total<<'\\\
    n';\n}\n"
  dependsOn:
  - daily/algorithm/ForbiddenMenuPairs.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_01_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_01_samples.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_01_samples.cpp
- /library/tests/multiset_expansion_01_samples.cpp.html
title: tests/multiset_expansion_01_samples.cpp
---
