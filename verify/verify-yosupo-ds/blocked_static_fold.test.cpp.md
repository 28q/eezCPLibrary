---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/BlockedStaticFold.hpp
    title: "\u9759\u7684\u533A\u9593\u306E\u9806\u5E8F\u4ED8\u304D\u96C6\u7D04"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/static_range_sum
    links:
    - https://judge.yosupo.jp/problem/static_range_sum
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/blocked_static_fold.test.cpp\"\n\
    #define PROBLEM \"https://judge.yosupo.jp/problem/static_range_sum\"\n#line 2\
    \ \"daily/data-structure/BlockedStaticFold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/BlockedStaticFold.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ntemplate<class T,class Op>\nclass BlockedStaticFold {\n    using S=std::size_t;\n\
    \    std::vector<T> a_,pre_,suf_,blocks_;\n    std::vector<std::vector<T>> table_;\n\
    \    [[no_unique_address]] Op op_;\n    S width_;\n\npublic:\n    explicit BlockedStaticFold(std::vector<T>\
    \ a,Op op,S block_size=32)\n        : a_(std::move(a)),pre_(a_),suf_(a_),op_(std::move(op)),width_(block_size)\
    \ {\n        if (!width_) throw std::invalid_argument(\"zero fold block size\"\
    );\n        for (S l=0;l<a_.size();) {\n            const S r=l+std::min(width_,a_.size()-l);\n\
    \            for (S i=l+1;i<r;++i) pre_[i]=op_(pre_[i-1],a_[i]);\n           \
    \ for (S i=r-1;i>l;--i) suf_[i-1]=op_(a_[i-1],suf_[i]);\n            blocks_.push_back(pre_[r-1]);\n\
    \            l=r;\n        }\n        const S n=blocks_.size();\n        for (S\
    \ half=1;half<n;) {\n            auto& row=table_.emplace_back(blocks_);\n   \
    \         for (S l=0;l<n;) {\n                const S m=l+std::min(half,n-l),\
    \ r=m+std::min(half,n-m);\n                for (S i=m-1;i>l;--i) row[i-1]=op_(blocks_[i-1],row[i]);\n\
    \                if (m<r) for (S i=m+1;i<r;++i) row[i]=op_(row[i-1],blocks_[i]);\n\
    \                l=r;\n            }\n            if (half>=n-half) break;\n \
    \           half*=2;\n        }\n    }\n\n    S size() const { return a_.size();\
    \ }\n\n    [[nodiscard]] std::optional<T> fold(S l,S r) const {\n        if (l>r\
    \ || r>size()) throw std::out_of_range(\"invalid static fold range\");\n     \
    \   if (l==r) return std::nullopt;\n        --r;\n        const S x=l/width_,\
    \ y=r/width_;\n        if (x==y) {\n            T acc=a_[l];\n            for\
    \ (S i=l+1;i<=r;++i) acc=op_(acc,a_[i]);\n            return acc;\n        }\n\
    \        if (y-x==1) return op_(suf_[l],pre_[r]);\n        const S i=x+1,j=y-1;\n\
    \        if (i==j) return op_(op_(suf_[l],blocks_[i]),pre_[r]);\n        const\
    \ auto& row=table_[std::bit_width(i^j)-1];\n        return op_(op_(suf_[l],op_(row[i],row[j])),pre_[r]);\n\
    \    }\n};\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-ds/blocked_static_fold.test.cpp\"\
    \n#include <cstdint>\n#include <functional>\n#include <iostream>\n\nint main(){\n\
    \    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    std::size_t\
    \ n,q;\n    if(!(std::cin>>n>>q)) return 0;\n    std::vector<std::uint64_t> a(n);\n\
    \    for(auto& x:a) std::cin>>x;\n    const eez::daily::BlockedStaticFold idx(std::move(a),std::plus<std::uint64_t>{});\n\
    \    while(q--){\n        std::size_t l,r;\n        std::cin>>l>>r;\n        std::cout<<idx.fold(l,r).value_or(0)<<'\\\
    n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_sum\"\n#include\
    \ \"../../daily/data-structure/BlockedStaticFold.hpp\"\n#include <cstdint>\n#include\
    \ <functional>\n#include <iostream>\n\nint main(){\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::size_t n,q;\n    if(!(std::cin>>n>>q)) return\
    \ 0;\n    std::vector<std::uint64_t> a(n);\n    for(auto& x:a) std::cin>>x;\n\
    \    const eez::daily::BlockedStaticFold idx(std::move(a),std::plus<std::uint64_t>{});\n\
    \    while(q--){\n        std::size_t l,r;\n        std::cin>>l>>r;\n        std::cout<<idx.fold(l,r).value_or(0)<<'\\\
    n';\n    }\n}\n"
  dependsOn:
  - daily/data-structure/BlockedStaticFold.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/blocked_static_fold.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/blocked_static_fold.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/blocked_static_fold.test.cpp
- /verify/verify/verify-yosupo-ds/blocked_static_fold.test.cpp.html
title: verify/verify-yosupo-ds/blocked_static_fold.test.cpp
---
