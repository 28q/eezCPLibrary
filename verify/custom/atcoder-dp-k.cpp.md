---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/dp/SubtractionGameGrundy.hpp
    title: "\u77F3\u53D6\u308A\u30B2\u30FC\u30E0\u306E Grundy \u6570\u3068\u5468\u671F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://atcoder.jp/contests/dp/tasks/dp_k
  bundledCode: "#line 1 \"verify/custom/atcoder-dp-k.cpp\"\n// Local sample verifier\
    \ for https://atcoder.jp/contests/dp/tasks/dp_k\n#line 2 \"daily/dp/SubtractionGameGrundy.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/dp/SubtractionGameGrundy.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <unordered_map>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass SubtractionGameGrundy\
    \ {\n    using U=std::uint64_t;\n    using I=std::size_t;\n    std::vector<I>\
    \ values_;\n    std::optional<std::pair<I,I>> period_;\n\npublic:\n    // Compute\
    \ at most max_values entries. Zero-sized moves are invalid.\n    explicit SubtractionGameGrundy(std::vector<U>\
    \ moves,I max_values) {\n        static_assert(std::numeric_limits<I>::digits<=64);\n\
    \        if(!max_values || max_values>values_.max_size())\n            throw std::invalid_argument(\"\
    invalid subtraction game budget\");\n        std::sort(moves.begin(),moves.end());\n\
    \        moves.erase(std::unique(moves.begin(),moves.end()),moves.end());\n  \
    \      if(moves.empty()) { values_.push_back(0);period_={{0,1}};return; }\n  \
    \      if(!moves[0]) throw std::invalid_argument(\"subtraction move must be positive\"\
    );\n        const auto width=moves.back()<=max_values?static_cast<I>(moves.back()):I{0};\n\
    \        constexpr U base=0xc2b2ae3d27d4eb4fULL;\n        U high=1;\n        for(auto\
    \ x=base,p=U(width);p;) {\n            if(p&1) high*=x;\n            p>>=1;\n\
    \            if(p) x*=x;\n        }\n        U hash=0;\n        std::vector<I>\
    \ mark(moves.size()+1,0);\n        std::unordered_multimap<U,I> seen;\n      \
    \  for(I i=0;i<max_values;++i) {\n            for(auto m:moves) {\n          \
    \      if(m>i) break;\n                mark[values_[i-static_cast<I>(m)]]=i+1;\n\
    \            }\n            I x=0;\n            while(mark[x]==i+1) ++x;\n   \
    \         values_.push_back(x);\n            if(!width) continue;\n          \
    \  hash=hash*base+U(x)+1;\n            if(i>=width) hash-=(U(values_[i-width])+1)*high;\n\
    \            if(i+1<width) continue;\n            const I start=i+1-width;\n \
    \           const auto [l,r]=seen.equal_range(hash);\n            for(auto it=l;it!=r;++it)\
    \ {\n                const auto before=it->second;\n                if(std::equal(values_.begin()+start,values_.end(),values_.begin()+before))\
    \ {\n                    period_={{before,start-before}};\n                  \
    \  return;\n                }\n            }\n            seen.emplace(hash,start);\n\
    \        }\n    }\n\n    I computed() const { return values_.size(); }\n\n   \
    \ // If present: first valid index, positive period length.\n    std::optional<std::pair<I,I>>\
    \ period() const { return period_; }\n\n    I grundy(U heap) const {\n       \
    \ if(heap<values_.size()) return values_[static_cast<I>(heap)];\n        if(!period_)\
    \ throw std::out_of_range(\"subtraction game beyond computed prefix\");\n    \
    \    const auto [start,length]=*period_;\n        return values_[start+static_cast<I>((heap-start)%length)];\n\
    \    }\n};\n}  // namespace eez::daily\n#line 5 \"verify/custom/atcoder-dp-k.cpp\"\
    \n#include <iostream>\n#line 8 \"verify/custom/atcoder-dp-k.cpp\"\n\nint main()\
    \ {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    std::size_t\
    \ n,k;\n    if(!(std::cin>>n>>k)) return 0;\n    std::vector<std::uint64_t> moves(n);\n\
    \    for(auto& m:moves) std::cin>>m;\n    const eez::daily::SubtractionGameGrundy\
    \ game(std::move(moves),k+1);\n    std::cout<<(game.grundy(k)?\"First\":\"Second\"\
    )<<'\\n';\n}\n"
  code: "// Local sample verifier for https://atcoder.jp/contests/dp/tasks/dp_k\n\
    #include \"../../daily/dp/SubtractionGameGrundy.hpp\"\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <iostream>\n#include <utility>\n#include <vector>\n\nint\
    \ main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n,k;\n    if(!(std::cin>>n>>k)) return 0;\n    std::vector<std::uint64_t>\
    \ moves(n);\n    for(auto& m:moves) std::cin>>m;\n    const eez::daily::SubtractionGameGrundy\
    \ game(std::move(moves),k+1);\n    std::cout<<(game.grundy(k)?\"First\":\"Second\"\
    )<<'\\n';\n}\n"
  dependsOn:
  - daily/dp/SubtractionGameGrundy.hpp
  isVerificationFile: false
  path: verify/custom/atcoder-dp-k.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verify/custom/atcoder-dp-k.cpp
layout: document
redirect_from:
- /library/verify/custom/atcoder-dp-k.cpp
- /library/verify/custom/atcoder-dp-k.cpp.html
title: verify/custom/atcoder-dp-k.cpp
---
