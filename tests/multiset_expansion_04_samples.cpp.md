---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CededBerryBaskets.hpp
    title: "\u6574\u6570\u3092\u5206\u5272\u3057\u3066\u4E0B\u4F4D\u534A\u6570\u306E\
      \u548C\u3092\u6700\u5927\u5316\uFF08\u7570\u306A\u308B\u5143\u8981\u7D20\u306F\
      \u6DF7\u5408\u4E0D\u53EF\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/GuestHeightPairing.hpp
    title: "\u4E00\u8981\u7D20\u3092\u8FFD\u52A0\u3057\u3066\u5168\u8981\u7D20\u3092\
      \u30DA\u30A2\u306B\u3059\u308B\u7D76\u5BFE\u5DEE\u7DCF\u548C\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/UniformPlateDepletion.hpp
    title: "\u5404\u8981\u7D20\u3092\u4E00\u69D8\u306B\u9078\u3093\u3067\u6B63\u306A\
      \u3089 1 \u6E1B\u3089\u3059\u5168\u96F6\u5316\u306E\u671F\u5F85\u56DE\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/GuestHeightPairing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GuestHeightPairing.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::pair<std::uint64_t,std::size_t>>\
    \ best_guest_height_pair(std::span<const std::int32_t> heights,std::span<const\
    \ std::int32_t> guests){\n    const auto n=heights.size();if(n%2!=1)throw std::invalid_argument(\"\
    odd original group required\");\n    std::vector<std::int32_t> a(heights.begin(),heights.end());std::sort(a.begin(),a.end());\n\
    \    std::vector<std::uint64_t> l(n/2+1),r(n/2+1);\n    for(std::size_t i=0;i<n/2;++i)l[i+1]=l[i]+(std::int64_t(a[2*i+1])-a[2*i]);\n\
    \    for(std::size_t i=n/2;i>0;--i)r[i-1]=r[i]+(std::int64_t(a[2*i])-a[2*i-1]);\n\
    \    std::optional<std::pair<std::uint64_t,std::size_t>> best;\n    for(std::size_t\
    \ j=0;j<guests.size();++j){const auto p=std::size_t(std::lower_bound(a.begin(),a.end(),guests[j])-a.begin())/2;\n\
    \        auto d=std::int64_t(a[2*p])-guests[j];std::uint64_t cost=l[p]+r[p]+(d<0?-d:d);\n\
    \        if(!best || cost<best->first)best=std::pair{cost,j};}\n    return best;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CededBerryBaskets.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CededBerryBaskets.hpp.html\n\
    #line 6 \"daily/algorithm/CededBerryBaskets.hpp\"\n#include <functional>\n#line\
    \ 10 \"daily/algorithm/CededBerryBaskets.hpp\"\n\nnamespace eez::daily {\ninline\
    \ std::uint64_t after_ceding_largest_baskets(std::span<const std::uint32_t> trees,std::uint32_t\
    \ k){\n    if(!k || k%2)throw std::invalid_argument(\"positive even basket count\
    \ required\");\n    if(trees.empty())return 0;\n    using U=std::uint64_t;U best=0,max=*std::max_element(trees.begin(),trees.end());std::vector<std::uint32_t>\
    \ rem;\n    for(U t=1;t<=max;++t){\n        U full=0;rem.clear();for(auto v:trees){full=std::min<U>(k,full+v/t);rem.push_back(std::uint32_t(v%t));}\n\
    \        if(full<k/2)break;\n        U score=(full-k/2)*t;\n        if(full<k){std::sort(rem.begin(),rem.end(),std::greater<>{});for(std::size_t\
    \ i=0;i<rem.size() && i<k-full;++i)score+=rem[i];}\n        best=std::max(best,score);\n\
    \    }\n    return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/UniformPlateDepletion.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformPlateDepletion.hpp.html\n\
    #line 4 \"daily/algorithm/UniformPlateDepletion.hpp\"\n#include <array>\n#line\
    \ 10 \"daily/algorithm/UniformPlateDepletion.hpp\"\n\nnamespace eez::daily {\n\
    inline long double expected_plate_draws(std::span<const std::uint8_t> plates,std::size_t\
    \ max_nonempty=350){\n    std::array<std::size_t,4> count{};for(auto x:plates){if(x>3)throw\
    \ std::invalid_argument(\"at most three per plate\");++count[x];}\n    const auto\
    \ m=plates.size()-count[0];if(!m)return 0;\n    if(m>max_nonempty || m>=std::vector<long\
    \ double>().max_size() || m+1>std::vector<long double>().max_size()/(m+1))throw\
    \ std::length_error(\"plate states\");\n    const auto stride=m+1;std::vector<long\
    \ double> prev(stride*stride),cur(prev);\n    for(std::size_t c=0;c<=count[3];++c){\n\
    \        for(std::size_t b=0;b<=m-c;++b)for(std::size_t a=0;a<=m-b-c;++a){\n \
    \           const auto t=b*stride+a;auto num=static_cast<long double>(plates.size());\n\
    \            if(a)num+=a*cur[t-1];\n            if(b)num+=b*cur[t-stride+1];\n\
    \            if(c)num+=c*prev[t+stride];\n            cur[t]=a+b+c?num/(a+b+c):0;\n\
    \        }\n        prev.swap(cur);\n    }\n    return prev[count[2]*stride+count[1]];\n\
    }\n} // namespace eez::daily\n#line 4 \"tests/multiset_expansion_04_samples.cpp\"\
    \n#include <iomanip>\n#include <iostream>\n#include <string_view>\nint main(int\
    \ argc,char**argv){\n    using namespace eez::daily;if(argc!=2)return 1;\n   \
    \ std::string_view task=argv[1];std::size_t n;std::cin>>n;\n    if(task==\"abc181_e\"\
    ){std::size_t m;std::cin>>m;std::vector<std::int32_t> x(n),g(m);\n        for(auto&\
    \ v:x)std::cin>>v;\n        for(auto& v:g)std::cin>>v;\n        std::cout<<best_guest_height_pair(x,g).value().first<<'\\\
    n';\n    }else if(task==\"berries\"){std::uint32_t k;std::cin>>k;std::vector<std::uint32_t>\
    \ t(n);for(auto& x:t)std::cin>>x;\n        std::cout<<after_ceding_largest_baskets(t,k)<<'\\\
    n';\n    }else if(task==\"dp_j\"){std::vector<std::uint8_t> plates;for(std::size_t\
    \ i=0;i<n;++i){unsigned x;std::cin>>x;plates.push_back(x);}\n        std::cout<<std::setprecision(17)<<expected_plate_draws(plates)<<'\\\
    n';\n    }else return 1;\n}\n"
  code: "#include \"daily/algorithm/GuestHeightPairing.hpp\"\n#include \"daily/algorithm/CededBerryBaskets.hpp\"\
    \n#include \"daily/algorithm/UniformPlateDepletion.hpp\"\n#include <iomanip>\n\
    #include <iostream>\n#include <string_view>\nint main(int argc,char**argv){\n\
    \    using namespace eez::daily;if(argc!=2)return 1;\n    std::string_view task=argv[1];std::size_t\
    \ n;std::cin>>n;\n    if(task==\"abc181_e\"){std::size_t m;std::cin>>m;std::vector<std::int32_t>\
    \ x(n),g(m);\n        for(auto& v:x)std::cin>>v;\n        for(auto& v:g)std::cin>>v;\n\
    \        std::cout<<best_guest_height_pair(x,g).value().first<<'\\n';\n    }else\
    \ if(task==\"berries\"){std::uint32_t k;std::cin>>k;std::vector<std::uint32_t>\
    \ t(n);for(auto& x:t)std::cin>>x;\n        std::cout<<after_ceding_largest_baskets(t,k)<<'\\\
    n';\n    }else if(task==\"dp_j\"){std::vector<std::uint8_t> plates;for(std::size_t\
    \ i=0;i<n;++i){unsigned x;std::cin>>x;plates.push_back(x);}\n        std::cout<<std::setprecision(17)<<expected_plate_draws(plates)<<'\\\
    n';\n    }else return 1;\n}\n"
  dependsOn:
  - daily/algorithm/GuestHeightPairing.hpp
  - daily/algorithm/CededBerryBaskets.hpp
  - daily/algorithm/UniformPlateDepletion.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_04_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_04_samples.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_04_samples.cpp
- /library/tests/multiset_expansion_04_samples.cpp.html
title: tests/multiset_expansion_04_samples.cpp
---
