---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SignedProductSelection.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u6574\u6570\u304B\u3089\u6307\u5B9A\u500B\u6570\
      \u3092\u9078\u3073\u7A4D\u3092\u6700\u5927\u306B\u3059\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/SignedProductSelection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedProductSelection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::size_t> max_product_indices(std::span<const\
    \ std::int32_t> a,std::size_t k){\n    if(k>a.size())throw std::invalid_argument(\"\
    selection size\");\n    std::vector<std::size_t> ids(a.size());std::iota(ids.begin(),ids.end(),std::size_t{0});\n\
    \    auto mag=[&](auto id)->std::uint64_t{auto x=std::int64_t(a[id]);return x<0?-x:x;};\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return mag(i)>mag(j);});\n\
    \    bool neg=false;std::optional<std::size_t> out[2],in[2],zero;\n    for(std::size_t\
    \ i=0;i<ids.size();++i){\n        const auto x=a[ids[i]];if(i<k){neg^=(x<0);out[x<0]=i;}\n\
    \        else if(!x)zero=i;else if(!in[x<0])in[x<0]=i;\n    }\n    if(k && a[ids[k-1]]!=0\
    \ && neg){\n        std::optional<std::pair<std::size_t,std::size_t>> best;\n\
    \        for(int s=0;s<2;++s)if(out[s] && in[1-s]){\n            auto i=*out[s],j=*in[1-s];\n\
    \            if(!best || mag(ids[j])*mag(ids[best->first])>mag(ids[best->second])*mag(ids[i]))best=std::pair{i,j};\n\
    \        }\n        if(best)std::swap(ids[best->first],ids[best->second]);\n \
    \       else if(zero)std::swap(ids[k-1],ids[*zero]);\n        else std::reverse(ids.begin(),ids.end());\n\
    \    }\n    ids.resize(k);return ids;\n}\n} // namespace eez::daily\n#line 2 \"\
    tests/multiset_expansion_03_samples.cpp\"\n#include <iostream>\n#include <string_view>\n\
    int main(int argc,char** argv){\n    if(argc!=2 || std::string_view(argv[1])!=\"\
    abc173_e\")return 1;\n    std::size_t n,k;std::cin>>n>>k;std::vector<std::int32_t>\
    \ xs(n);for(auto& x:xs)std::cin>>x;\n    constexpr std::int64_t mod=1000000007;std::int64_t\
    \ p=1;\n    for(auto j:eez::daily::max_product_indices(xs,k))p=(p*xs[j])%mod;\n\
    \    std::cout<<(p+mod)%mod<<'\\n';\n}\n"
  code: "#include \"daily/algorithm/SignedProductSelection.hpp\"\n#include <iostream>\n\
    #include <string_view>\nint main(int argc,char** argv){\n    if(argc!=2 || std::string_view(argv[1])!=\"\
    abc173_e\")return 1;\n    std::size_t n,k;std::cin>>n>>k;std::vector<std::int32_t>\
    \ xs(n);for(auto& x:xs)std::cin>>x;\n    constexpr std::int64_t mod=1000000007;std::int64_t\
    \ p=1;\n    for(auto j:eez::daily::max_product_indices(xs,k))p=(p*xs[j])%mod;\n\
    \    std::cout<<(p+mod)%mod<<'\\n';\n}\n"
  dependsOn:
  - daily/algorithm/SignedProductSelection.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_03_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_03_samples.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_03_samples.cpp
- /library/tests/multiset_expansion_03_samples.cpp.html
title: tests/multiset_expansion_03_samples.cpp
---
