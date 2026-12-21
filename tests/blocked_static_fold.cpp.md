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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/blocked_static_fold.cpp\"\n#include <cassert>\n#include\
    \ <functional>\n#include <random>\n#include <string>\n#include <vector>\n#line\
    \ 2 \"daily/data-structure/BlockedStaticFold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/BlockedStaticFold.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#line 10 \"daily/data-structure/BlockedStaticFold.hpp\"\
    \n\nnamespace eez::daily {\ntemplate<class T,class Op>\nclass BlockedStaticFold\
    \ {\n    using S=std::size_t;\n    std::vector<T> a_,pre_,suf_,blocks_;\n    std::vector<std::vector<T>>\
    \ table_;\n    [[no_unique_address]] Op op_;\n    S width_;\n\npublic:\n    explicit\
    \ BlockedStaticFold(std::vector<T> a,Op op,S block_size=32)\n        : a_(std::move(a)),pre_(a_),suf_(a_),op_(std::move(op)),width_(block_size)\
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
    \    }\n};\n} // namespace eez::daily\n#line 7 \"tests/blocked_static_fold.cpp\"\
    \n\nstruct Token {\n    std::string s;\n    explicit Token(std::string x):s(std::move(x))\
    \ {}\n};\nint main(){\n    std::mt19937 rng(875);\n    for(int t=0;t<600;++t){\n\
    \        std::vector<Token> a;\n        for(unsigned j=0,n=rng()%333;j<n;++j)\
    \ a.emplace_back(std::string(1,char('a'+rng()%26)));\n        auto width=1+rng()%90;\n\
    \        unsigned calls=0;\n        const eez::daily::BlockedStaticFold idx(a,[&](const\
    \ Token& x,const Token& y){\n            ++calls;return Token(x.s+y.s);\n    \
    \    },width);\n        for(int i=0;i<600;++i){\n            auto l=rng()%(a.size()+1),r=rng()%(a.size()+1);\n\
    \            if(l>r) std::swap(l,r);\n            std::string want;\n        \
    \    for(auto j=l;j<r;++j) want+=a[j].s;\n            calls=0;\n            auto\
    \ got=idx.fold(l,r);\n            if(l==r) assert(!got && calls==0);\n       \
    \     else{\n                assert(got && got->s==want);\n                if(l/width!=(r-1)/width)\
    \ assert(calls<=3);\n            }\n        }\n        try{(void)idx.fold(0,idx.size()+1);assert(false);}\n\
    \        catch(const std::out_of_range&){}\n    }\n    try{(void)eez::daily::BlockedStaticFold(std::vector<int>{},std::plus<int>{},0);assert(false);}\n\
    \    catch(const std::invalid_argument&){}\n}\n"
  code: "#include <cassert>\n#include <functional>\n#include <random>\n#include <string>\n\
    #include <vector>\n#include \"../daily/data-structure/BlockedStaticFold.hpp\"\n\
    \nstruct Token {\n    std::string s;\n    explicit Token(std::string x):s(std::move(x))\
    \ {}\n};\nint main(){\n    std::mt19937 rng(875);\n    for(int t=0;t<600;++t){\n\
    \        std::vector<Token> a;\n        for(unsigned j=0,n=rng()%333;j<n;++j)\
    \ a.emplace_back(std::string(1,char('a'+rng()%26)));\n        auto width=1+rng()%90;\n\
    \        unsigned calls=0;\n        const eez::daily::BlockedStaticFold idx(a,[&](const\
    \ Token& x,const Token& y){\n            ++calls;return Token(x.s+y.s);\n    \
    \    },width);\n        for(int i=0;i<600;++i){\n            auto l=rng()%(a.size()+1),r=rng()%(a.size()+1);\n\
    \            if(l>r) std::swap(l,r);\n            std::string want;\n        \
    \    for(auto j=l;j<r;++j) want+=a[j].s;\n            calls=0;\n            auto\
    \ got=idx.fold(l,r);\n            if(l==r) assert(!got && calls==0);\n       \
    \     else{\n                assert(got && got->s==want);\n                if(l/width!=(r-1)/width)\
    \ assert(calls<=3);\n            }\n        }\n        try{(void)idx.fold(0,idx.size()+1);assert(false);}\n\
    \        catch(const std::out_of_range&){}\n    }\n    try{(void)eez::daily::BlockedStaticFold(std::vector<int>{},std::plus<int>{},0);assert(false);}\n\
    \    catch(const std::invalid_argument&){}\n}\n"
  dependsOn:
  - daily/data-structure/BlockedStaticFold.hpp
  isVerificationFile: false
  path: tests/blocked_static_fold.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/blocked_static_fold.cpp
layout: document
redirect_from:
- /library/tests/blocked_static_fold.cpp
- /library/tests/blocked_static_fold.cpp.html
title: tests/blocked_static_fold.cpp
---
