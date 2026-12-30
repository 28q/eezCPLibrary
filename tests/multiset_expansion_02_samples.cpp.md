---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/GuaranteedTopElection.hpp
    title: "\u6B8B\u4F59\u52A0\u7B97\u306E\u4EFB\u610F\u914D\u5206\u306B\u5BFE\u3059\
      \u308B\u4E0A\u4F4D M \u4F4D\u306E\u4FDD\u8A3C\u306B\u5FC5\u8981\u306A\u52A0\u7B97\
      \u91CF"
  - icon: ':warning:'
    path: daily/algorithm/LabelSelfFrequency.hpp
    title: "\u5404\u7A2E\u985E\u306E\u983B\u5EA6\u3092\u30E9\u30D9\u30EB\u5024\u305D\
      \u306E\u3082\u306E\u306B\u305D\u308D\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ManhattanCakeSelection.hpp
    title: "K \u500B\u306E 3 \u6B21\u5143\u30D9\u30AF\u30C8\u30EB\u306E\u548C\u306E\
      \ L1 \u30CE\u30EB\u30E0\u3092\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/TradeForPrefixVolumes.hpp
    title: "\u4EFB\u610F\u306E R \u8981\u7D20\u3092\u4E00\u8981\u7D20\u306B\u4EA4\u63DB\
      \u3057\u3066\u6B63\u6574\u6570\u306E\u521D\u671F\u533A\u9593\u3092\u6700\u5927\
      \u5316"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/GuaranteedTopElection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GuaranteedTopElection.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::optional<std::uint64_t>> guaranteed_election_votes(std::span<const\
    \ std::uint64_t> votes,std::size_t seats,std::uint64_t remaining){\n    using\
    \ U=std::uint64_t;const auto n=votes.size();\n    if(!seats||seats>n) throw std::invalid_argument(\"\
    seat count\");\n    U total=remaining;for(auto v:votes){if(v>std::numeric_limits<U>::max()-total)throw\
    \ std::overflow_error(\"vote total\");total+=v;}\n    std::vector<std::optional<U>>\
    \ ans(n);\n    if(seats==n){std::fill(ans.begin(),ans.end(),0);return ans;}\n\
    \    std::vector<std::size_t> ord(n);std::iota(ord.begin(),ord.end(),std::size_t{0});\n\
    \    std::sort(ord.begin(),ord.end(),[&](auto i,auto j){return votes[i]<votes[j];});\n\
    \    std::vector<U> a(n),sum(n+1);\n    for(std::size_t i=0;i<n;++i){a[i]=votes[ord[i]];sum[i+1]=sum[i]+a[i];}\n\
    \    for(std::size_t i=0;i<n;++i){\n        const std::size_t start=n-seats-(i>=n-seats);\n\
    \        auto safe=[&](U x){\n            if(a[i]+x==std::numeric_limits<U>::max())return\
    \ true;\n            const U target=a[i]+x+1;\n            const auto end=std::size_t(std::lower_bound(a.begin()+start,a.end(),target)-a.begin());\n\
    \            U count=end-start,already=sum[end]-sum[start];\n            if(start<=i\
    \ && i<end){--count;already-=a[i];}\n            // Compare count*target > already\
    \ + (remaining-x) without multiplying.\n            return count && target>(already+remaining-x)/count;\n\
    \        };\n        if(!safe(remaining))continue;\n        U lo=0,hi=remaining;\n\
    \        while(lo<hi){const U m=lo+(hi-lo)/2;if(safe(m))hi=m;else lo=m+1;}\n \
    \       ans[ord[i]]=lo;\n    }\n    return ans;\n}\ninline std::vector<std::optional<std::uint64_t>>\
    \ guaranteed_election_votes(std::span<const std::uint32_t> votes,std::size_t seats,std::uint64_t\
    \ remaining){\n    std::vector<std::uint64_t> wide(votes.begin(),votes.end());return\
    \ guaranteed_election_votes(wide,seats,remaining);\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/LabelSelfFrequency.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LabelSelfFrequency.hpp.html\n\
    #include <cstddef>\n#line 5 \"daily/algorithm/LabelSelfFrequency.hpp\"\n#include\
    \ <map>\n#line 7 \"daily/algorithm/LabelSelfFrequency.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::size_t minimum_self_frequency_deletions(std::span<const std::uint32_t>\
    \ values){\n    std::map<std::uint32_t,std::size_t> f;for(auto x:values)++f[x];\n\
    \    auto removed=values.size();for(auto [x,c]:f)if(c>=x)removed-=x;\n    return\
    \ removed;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ManhattanCakeSelection.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ManhattanCakeSelection.hpp.html\n\
    #line 4 \"daily/algorithm/ManhattanCakeSelection.hpp\"\n#include <array>\n#line\
    \ 6 \"daily/algorithm/ManhattanCakeSelection.hpp\"\n#include <functional>\n#line\
    \ 13 \"daily/algorithm/ManhattanCakeSelection.hpp\"\n\nnamespace eez::daily {\n\
    inline std::optional<std::uint64_t> maximum_three_attribute_norm(std::span<const\
    \ std::array<std::int64_t,3>> values,std::size_t k){\n    if(k>values.size())return\
    \ std::nullopt;\n    if(!k)return 0;\n    std::uint64_t magnitude=0;\n    for(const\
    \ auto& row:values)for(auto v:row){\n        auto m=v<0?std::uint64_t(-(v+1))+1:std::uint64_t(v);\n\
    \        if(m>std::uint64_t(std::numeric_limits<std::int64_t>::max())-magnitude)throw\
    \ std::overflow_error(\"attribute magnitudes\");\n        magnitude+=m;\n    }\n\
    \    std::int64_t ans=0;std::vector<std::int64_t> s(values.size());\n    for(unsigned\
    \ bits=0;bits<8;++bits){\n        for(std::size_t i=0;i<values.size();++i){\n\
    \            s[i]=0;for(unsigned j=0;j<3;++j){const std::int64_t v=values[i][j];s[i]+=(bits>>j&1U)?v:-v;}\n\
    \        }\n        std::sort(s.begin(),s.end(),std::greater<>{});\n        auto\
    \ sum=std::accumulate(s.begin(),s.begin()+k,std::int64_t{0});ans=std::max(ans,sum);\n\
    \    }\n    return static_cast<std::uint64_t>(ans);\n}\ninline std::optional<std::uint64_t>\
    \ maximum_three_attribute_norm(std::span<const std::array<std::int32_t,3>> values,std::size_t\
    \ k){\n    std::vector<std::array<std::int64_t,3>> wide;wide.reserve(values.size());\n\
    \    for(auto v:values)wide.push_back({v[0],v[1],v[2]});\n    return maximum_three_attribute_norm(wide,k);\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TradeForPrefixVolumes.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TradeForPrefixVolumes.hpp.html\n\
    #line 9 \"daily/algorithm/TradeForPrefixVolumes.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t longest_tradable_book_prefix(std::span<const std::uint32_t>\
    \ volumes,std::uint32_t rate=2){\n    if(!rate) throw std::invalid_argument(\"\
    positive exchange rate\");\n    const auto n=volumes.size();if(n>=UINT32_MAX)throw\
    \ std::length_error(\"too many books\");\n    std::vector<bool> have(n+1);for(auto\
    \ v:volumes)if(v<=n)have[v]=true;\n    std::uint32_t s=0,k=0;\n    for(std::uint32_t\
    \ t=1;t<=n;++t){s+=have[t];if(t-s>(n-s)/rate)break;k=t;}\n    return k;\n}\n}\
    \ // namespace eez::daily\n#line 5 \"tests/multiset_expansion_02_samples.cpp\"\
    \n#include <iostream>\n#include <string_view>\nint main(int argc,char**argv){\n\
    \    using namespace eez::daily;\n    if(argc!=2)return 1;\n    std::string_view\
    \ task(argv[1]);std::size_t n;std::cin>>n;\n    if(task==\"abc100_d\"){std::size_t\
    \ k;std::cin>>k;std::vector<std::array<std::int64_t,3>> a(n);\n        for(auto&\
    \ v:a)std::cin>>v[0]>>v[1]>>v[2];\n        std::cout<<maximum_three_attribute_norm(a,k).value()<<'\\\
    n';\n    }else if(task==\"abc373_e\"){std::size_t seats;std::uint64_t votes;std::cin>>seats>>votes;std::vector<std::uint64_t>\
    \ a(n);\n        for(auto& x:a){std::cin>>x;votes-=x;}\n        for(auto x:guaranteed_election_votes(a,seats,votes)){if(x)std::cout<<*x;else\
    \ std::cout<<-1;std::cout<<' ';}\n        std::cout<<'\\n';\n    }else if(task==\"\
    arc087_a\" || task==\"abc271_c\"){std::vector<std::uint32_t> a(n);for(auto& x:a)std::cin>>x;\n\
    \        if(task==\"arc087_a\")std::cout<<minimum_self_frequency_deletions(a)<<'\\\
    n';\n        else std::cout<<longest_tradable_book_prefix(a)<<'\\n';\n    }else\
    \ return 1;\n}\n"
  code: "#include \"daily/algorithm/GuaranteedTopElection.hpp\"\n#include \"daily/algorithm/LabelSelfFrequency.hpp\"\
    \n#include \"daily/algorithm/ManhattanCakeSelection.hpp\"\n#include \"daily/algorithm/TradeForPrefixVolumes.hpp\"\
    \n#include <iostream>\n#include <string_view>\nint main(int argc,char**argv){\n\
    \    using namespace eez::daily;\n    if(argc!=2)return 1;\n    std::string_view\
    \ task(argv[1]);std::size_t n;std::cin>>n;\n    if(task==\"abc100_d\"){std::size_t\
    \ k;std::cin>>k;std::vector<std::array<std::int64_t,3>> a(n);\n        for(auto&\
    \ v:a)std::cin>>v[0]>>v[1]>>v[2];\n        std::cout<<maximum_three_attribute_norm(a,k).value()<<'\\\
    n';\n    }else if(task==\"abc373_e\"){std::size_t seats;std::uint64_t votes;std::cin>>seats>>votes;std::vector<std::uint64_t>\
    \ a(n);\n        for(auto& x:a){std::cin>>x;votes-=x;}\n        for(auto x:guaranteed_election_votes(a,seats,votes)){if(x)std::cout<<*x;else\
    \ std::cout<<-1;std::cout<<' ';}\n        std::cout<<'\\n';\n    }else if(task==\"\
    arc087_a\" || task==\"abc271_c\"){std::vector<std::uint32_t> a(n);for(auto& x:a)std::cin>>x;\n\
    \        if(task==\"arc087_a\")std::cout<<minimum_self_frequency_deletions(a)<<'\\\
    n';\n        else std::cout<<longest_tradable_book_prefix(a)<<'\\n';\n    }else\
    \ return 1;\n}\n"
  dependsOn:
  - daily/algorithm/GuaranteedTopElection.hpp
  - daily/algorithm/LabelSelfFrequency.hpp
  - daily/algorithm/ManhattanCakeSelection.hpp
  - daily/algorithm/TradeForPrefixVolumes.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_02_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_02_samples.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_02_samples.cpp
- /library/tests/multiset_expansion_02_samples.cpp.html
title: tests/multiset_expansion_02_samples.cpp
---
