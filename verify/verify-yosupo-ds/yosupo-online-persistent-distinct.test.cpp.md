---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/PersistentDistinctRange.hpp
    title: "\u7167\u4F1A\u3092\u5148\u8AAD\u307F\u3057\u306A\u3044\u9759\u7684\u533A\
      \u9593\u306E\u7A2E\u985E\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/static_range_count_distinct
    links:
    - https://judge.yosupo.jp/problem/static_range_count_distinct
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-online-persistent-distinct.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_count_distinct\"\
    \n#line 2 \"daily/data-structure/PersistentDistinctRange.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentDistinctRange.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass PersistentDistinctRange {\n    using S=std::size_t;\n\
    \    using I=std::uint32_t;\n    struct Node { I left=0,right=0,total=0; };\n\
    \    std::vector<Node> nodes_{Node{}};\n    std::vector<I> roots_{0};\n    S n_;\n\
    \n    I write(I p,S l,S r,S i,bool add) {\n        Node a=nodes_[p];\n       \
    \ if(r-l==1)a.total=add;\n        else {\n            S m=l+(r-l)/2;\n       \
    \     if(i<m)a.left=write(a.left,l,m,i,add);\n            else a.right=write(a.right,m,r,i,add);\n\
    \            a.total=nodes_[a.left].total+nodes_[a.right].total;\n        }\n\
    \        if(!a.total)return 0;\n        if(nodes_.size()>std::numeric_limits<I>::max())throw\
    \ std::length_error(\"PersistentDistinctRange node index\");\n        nodes_.push_back(a);return\
    \ static_cast<I>(nodes_.size()-1);\n    }\n    I suffix(I p,S l,S r,S cut) const\
    \ {\n        if(!p||r<=cut)return 0;\n        if(cut<=l)return nodes_[p].total;\n\
    \        S m=l+(r-l)/2;\n        return suffix(nodes_[p].left,l,m,cut)+suffix(nodes_[p].right,m,r,cut);\n\
    \    }\n\npublic:\n    template<class Seq,class Less=std::less<>>\n    explicit\
    \ PersistentDistinctRange(const Seq& a,Less less={}):n_(a.size()) {\n        if(n_>=std::numeric_limits<I>::max())throw\
    \ std::length_error(\"PersistentDistinctRange size\");\n        std::vector<S>\
    \ order(n_),old(n_,n_);\n        std::iota(order.begin(),order.end(),S(0));\n\
    \        std::sort(order.begin(),order.end(),[&](S i,S j){\n            if(less(a[i],a[j]))return\
    \ true;\n            if(less(a[j],a[i]))return false;\n            return i<j;\n\
    \        });\n        for(S k=1;k<n_;++k){\n            S i=order[k-1],j=order[k];\n\
    \            if(!less(a[i],a[j]))old[j]=i;\n        }\n        roots_.reserve(n_+1);\n\
    \        for(S i=0;i<n_;++i){\n            I p=roots_.back();\n            if(old[i]!=n_)p=write(p,0,n_,old[i],false);\n\
    \            roots_.push_back(write(p,0,n_,i,true));\n        }\n    }\n    S\
    \ size() const { return n_; }\n    S count(S l,S r) const {\n        if(l>r||r>n_)throw\
    \ std::out_of_range(\"PersistentDistinctRange range\");\n        return l==r ?\
    \ 0 : suffix(roots_[r],0,n_,l);\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 3 \"verify/verify-yosupo-ds/yosupo-online-persistent-distinct.test.cpp\"\n#include\
    \ <iostream>\n#line 5 \"verify/verify-yosupo-ds/yosupo-online-persistent-distinct.test.cpp\"\
    \nint main(){\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n,q;\n    if(!(std::cin>>n>>q))return 0;\n    std::vector<int>a(n);for(auto&\
    \ x:a)std::cin>>x;\n    const eez::daily::PersistentDistinctRange table(a);\n\
    \    while(q--){std::size_t l,r;std::cin>>l>>r;std::cout<<table.count(l,r)<<'\\\
    n';}\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_count_distinct\"\
    \n#include \"../../daily/data-structure/PersistentDistinctRange.hpp\"\n#include\
    \ <iostream>\n#include <vector>\nint main(){\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::size_t n,q;\n    if(!(std::cin>>n>>q))return\
    \ 0;\n    std::vector<int>a(n);for(auto& x:a)std::cin>>x;\n    const eez::daily::PersistentDistinctRange\
    \ table(a);\n    while(q--){std::size_t l,r;std::cin>>l>>r;std::cout<<table.count(l,r)<<'\\\
    n';}\n}\n"
  dependsOn:
  - daily/data-structure/PersistentDistinctRange.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-online-persistent-distinct.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-online-persistent-distinct.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-online-persistent-distinct.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-online-persistent-distinct.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-online-persistent-distinct.test.cpp
---
