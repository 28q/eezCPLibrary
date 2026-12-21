---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/SternBrocotPath.hpp
    title: "Stern\u2013Brocot \u6728\u306E\u5727\u7E2E\u30D1\u30B9"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/stern_brocot_tree
    links:
    - https://judge.yosupo.jp/problem/stern_brocot_tree
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-daily-stern-brocot.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/stern_brocot_tree\"\n#line\
    \ 2 \"daily/math/SternBrocotPath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SternBrocotPath.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct SternBrocotFraction {\n\
    \    std::uint64_t numerator,denominator;\n    friend bool operator==(const SternBrocotFraction&,const\
    \ SternBrocotFraction&)=default;\n};\nstruct SternBrocotRun {\n    bool right;\n\
    \    std::uint64_t count;\n    friend bool operator==(const SternBrocotRun&,const\
    \ SternBrocotRun&)=default;\n};\n\ninline std::vector<SternBrocotRun> stern_brocot_encode(std::uint64_t\
    \ a,std::uint64_t b) {\n    if(!a||!b)throw std::invalid_argument(\"Stern-Brocot\
    \ needs positive numerator and denominator\");\n    std::vector<SternBrocotRun>\
    \ path;\n    while(a!=b){\n        if(a>b){const auto t=(a-1)/b;path.push_back({true,t});a-=t*b;}\n\
    \        else {const auto t=(b-1)/a;path.push_back({false,t});b-=t*a;}\n    }\n\
    \    return path;\n}\n\nnamespace stern_brocot_detail {\ninline void validate(std::span<const\
    \ SternBrocotRun> path) {\n    for(std::size_t i=0;i<path.size();++i)\n      \
    \  if(!path[i].count||(i&&path[i-1].right==path[i].right))\n            throw\
    \ std::invalid_argument(\"noncanonical Stern-Brocot path\");\n}\ninline std::uint64_t\
    \ mul_add(std::uint64_t into,std::uint64_t src,std::uint64_t count) {\n    if(src&&count>(std::numeric_limits<std::uint64_t>::max()-into)/src)\n\
    \        throw std::overflow_error(\"Stern-Brocot fraction exceeds uint64_t\"\
    );\n    return into+src*count;\n}\n}\n\ninline std::pair<SternBrocotFraction,SternBrocotFraction>\
    \ stern_brocot_bounds(\n    std::span<const SternBrocotRun> path) {\n    stern_brocot_detail::validate(path);\n\
    \    SternBrocotFraction low{0,1},high{1,0};\n    for(const auto [right,k]:path){\n\
    \        auto& into=right?low:high;\n        const auto src=right?high:low;\n\
    \        into.numerator=stern_brocot_detail::mul_add(into.numerator,src.numerator,k);\n\
    \        into.denominator=stern_brocot_detail::mul_add(into.denominator,src.denominator,k);\n\
    \    }\n    return {low,high};\n}\ninline SternBrocotFraction stern_brocot_decode(std::span<const\
    \ SternBrocotRun> path) {\n    const auto [low,high]=stern_brocot_bounds(path);\n\
    \    return {stern_brocot_detail::mul_add(low.numerator,high.numerator,1),\n \
    \           stern_brocot_detail::mul_add(low.denominator,high.denominator,1)};\n\
    }\ninline std::vector<SternBrocotRun> stern_brocot_common_prefix(\n    std::span<const\
    \ SternBrocotRun> a,std::span<const SternBrocotRun> b) {\n    stern_brocot_detail::validate(a);stern_brocot_detail::validate(b);\n\
    \    std::vector<SternBrocotRun> out;\n    for(std::size_t i=0;i<std::min(a.size(),b.size())&&a[i].right==b[i].right;++i){\n\
    \        out.push_back({a[i].right,std::min(a[i].count,b[i].count)});\n      \
    \  if(a[i].count!=b[i].count)break;\n    }\n    return out;\n}\ninline std::optional<std::vector<SternBrocotRun>>\
    \ stern_brocot_ancestor_path(\n    std::span<const SternBrocotRun> path,std::uint64_t\
    \ depth) {\n    stern_brocot_detail::validate(path);\n    std::vector<SternBrocotRun>\
    \ out;\n    for(const auto [right,k]:path){\n        if(!depth)break;\n      \
    \  const auto used=std::min(depth,k);\n        out.push_back({right,used});\n\
    \        depth-=used;\n    }\n    if(depth)return std::nullopt;\n    return out;\n\
    }\n\n} // namespace eez::daily\n#line 4 \"verify/verify-yosupo-math/yosupo-daily-stern-brocot.test.cpp\"\
    \n#include <iostream>\n#include <string>\n#line 7 \"verify/verify-yosupo-math/yosupo-daily-stern-brocot.test.cpp\"\
    \nusing U=std::uint64_t;\nint main(){\n    using namespace eez::daily;\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    unsigned q;\n    if(!(std::cin>>q))return 0;\n\
    \    const auto read_node=[]{\n        U a,b;\n        std::cin>>a>>b;\n     \
    \   return stern_brocot_encode(a,b);\n    };\n    const auto print=[](SternBrocotFraction\
    \ f){std::cout<<f.numerator<<' '<<f.denominator;};\n    while(q--){\n        std::string\
    \ kind;\n        std::cin>>kind;\n        if(kind==\"ENCODE_PATH\"){\n       \
    \     auto p=read_node();\n            std::cout<<p.size();\n            for(const\
    \ auto& [right,k]:p)std::cout<<' '<<(right?'R':'L')<<' '<<k;\n        }else if(kind==\"\
    DECODE_PATH\"){\n            unsigned k;std::cin>>k;\n            std::vector<SternBrocotRun>\
    \ p;\n            while(k--){char d;U n;std::cin>>d>>n;p.push_back({d=='R',n});}\n\
    \            print(stern_brocot_decode(p));\n        }else if(kind==\"LCA\"){\n\
    \            auto a=read_node(),b=read_node();\n            print(stern_brocot_decode(stern_brocot_common_prefix(a,b)));\n\
    \        }else if(kind==\"ANCESTOR\"){\n            U k;std::cin>>k;\n       \
    \     auto p=stern_brocot_ancestor_path(read_node(),k);\n            if(p)print(stern_brocot_decode(*p));else\
    \ std::cout<<-1;\n        }else if(kind==\"RANGE\"){\n            auto [l,r]=stern_brocot_bounds(read_node());\n\
    \            print(l);std::cout<<' ';print(r);\n        }\n        std::cout<<'\\\
    n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/stern_brocot_tree\"\n#include\
    \ \"../../daily/math/SternBrocotPath.hpp\"\n#include <cstdint>\n#include <iostream>\n\
    #include <string>\n#include <vector>\nusing U=std::uint64_t;\nint main(){\n  \
    \  using namespace eez::daily;\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    unsigned q;\n    if(!(std::cin>>q))return 0;\n    const auto read_node=[]{\n\
    \        U a,b;\n        std::cin>>a>>b;\n        return stern_brocot_encode(a,b);\n\
    \    };\n    const auto print=[](SternBrocotFraction f){std::cout<<f.numerator<<'\
    \ '<<f.denominator;};\n    while(q--){\n        std::string kind;\n        std::cin>>kind;\n\
    \        if(kind==\"ENCODE_PATH\"){\n            auto p=read_node();\n       \
    \     std::cout<<p.size();\n            for(const auto& [right,k]:p)std::cout<<'\
    \ '<<(right?'R':'L')<<' '<<k;\n        }else if(kind==\"DECODE_PATH\"){\n    \
    \        unsigned k;std::cin>>k;\n            std::vector<SternBrocotRun> p;\n\
    \            while(k--){char d;U n;std::cin>>d>>n;p.push_back({d=='R',n});}\n\
    \            print(stern_brocot_decode(p));\n        }else if(kind==\"LCA\"){\n\
    \            auto a=read_node(),b=read_node();\n            print(stern_brocot_decode(stern_brocot_common_prefix(a,b)));\n\
    \        }else if(kind==\"ANCESTOR\"){\n            U k;std::cin>>k;\n       \
    \     auto p=stern_brocot_ancestor_path(read_node(),k);\n            if(p)print(stern_brocot_decode(*p));else\
    \ std::cout<<-1;\n        }else if(kind==\"RANGE\"){\n            auto [l,r]=stern_brocot_bounds(read_node());\n\
    \            print(l);std::cout<<' ';print(r);\n        }\n        std::cout<<'\\\
    n';\n    }\n}\n"
  dependsOn:
  - daily/math/SternBrocotPath.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-daily-stern-brocot.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-daily-stern-brocot.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-daily-stern-brocot.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-daily-stern-brocot.test.cpp.html
title: verify/verify-yosupo-math/yosupo-daily-stern-brocot.test.cpp
---
