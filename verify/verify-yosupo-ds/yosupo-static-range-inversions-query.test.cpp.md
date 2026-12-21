---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/data-structure/InversionTable.hpp
    title: "\u9759\u7684\u533A\u9593\u306E\u91CD\u307F\u4ED8\u304D\u8EE2\u5012\u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/static_range_inversions_query
    links:
    - https://judge.yosupo.jp/problem/static_range_inversions_query
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-static-range-inversions-query.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_inversions_query\"\
    \n#line 2 \"fast/data-structure/InversionTable.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/InversionTable.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <functional>\n\
    #include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n// Static, arbitrary query order. For i<j with key[j]<key[i], add\n// left[i]*right[j]\
    \ in this order. Multiplication need not commute.\ntemplate<class F>\nclass InversionTable\
    \ {\n    int n_, width_;\n    std::vector<int> rank_, ordered_;\n    std::vector<F>\
    \ left_, right_;\n    std::vector<std::vector<F>> table_;\n\n    int end(int base)\
    \ const { return base+std::min(width_,n_-base); }\n    // Each interval lies within\
    \ one sorted block.\n    F fringe(int l, int r, int a, int b) const {\n      \
    \  F sum(0), result(0);\n        if (l==r || a==b) return result;\n        int\
    \ first=l/width_*width_, last=end(first);\n        int p=a/width_*width_, stop=end(p);\n\
    \        for (int i=first;i<last;++i) {\n            int x=ordered_[i];\n    \
    \        if (x<l || x>=r) continue;\n            while (p<stop && rank_[ordered_[p]]<rank_[x])\
    \ {\n                int y=ordered_[p++];\n                if (a<=y && y<b) sum=sum+right_[y];\n\
    \            }\n            result=result+left_[x]*sum;\n        }\n        return\
    \ result;\n    }\n\npublic:\n    template<class Key, class Compare = std::less<>>\n\
    \    InversionTable(const std::vector<Key>& key,const std::vector<F>& left,\n\
    \                   const std::vector<F>& right,int block=512,\n             \
    \      std::size_t cell_budget=32'000'000,Compare less={}) {\n        if (block<=0\
    \ || left.size()!=key.size() || right.size()!=key.size())\n            throw std::invalid_argument(\"\
    inversion dimensions\");\n        if (key.size()>INT_MAX/2) throw std::length_error(\"\
    inversion size\");\n        n_=int(key.size());\n        width_=block;\n     \
    \   int m=n_ ? (n_-1)/width_+1 : 0;\n        if (std::size_t(m+1)>cell_budget/std::size_t(n_+1))\n\
    \            throw std::length_error(\"inversion table budget\");\n        left_=left;\n\
    \        right_=right;\n        rank_.resize(n_);\n        ordered_.resize(n_);\n\
    \        table_.resize(m+1);\n        for (auto& row:table_) row.assign(n_+1,F(0));\n\
    \        std::vector<int> order(n_), cursor(m);\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::sort(order.begin(),order.end(),[&](int i,int j){return less(key[i],key[j]);});\n\
    \        for (int t=0;t<m;++t) cursor[t]=t*width_;\n        int classes=0, prev=-1;\n\
    \        for (int i:order) {\n            if (prev<0 || less(key[prev],key[i]))\
    \ ++classes;\n            rank_[i]=classes;\n            ordered_[cursor[i/width_]++]=i;\n\
    \            prev=i;\n        }\n\n        // table_[t][i] is the inversion sum\
    \ between boundary t and i,\n        // always taken in increasing index order.\
    \ Initialize within blocks.\n        std::vector<F> bit(classes+1,F(0));\n   \
    \     auto prefix=[&](int p){\n            F x(0);\n            for (;p;p-=p&-p)\
    \ x=x+bit[p];\n            return x;\n        };\n        auto insert=[&](int\
    \ p,const F& x){\n            for (;p<=classes;p+=p&-p) bit[p]=bit[p]+x;\n   \
    \     };\n        auto clear=[&](int a,int b) {\n            for (int i=a;i<b;++i)\n\
    \                for (int p=rank_[i];p<=classes;p+=p&-p) bit[p]=F(0);\n      \
    \  };\n        for (int t=0;t<m;++t) {\n            int a=t*width_, b=end(a);\n\
    \            F sum(0);\n            for (int i=a;i<b;++i) {\n                table_[t][i+1]=table_[t][i]+(sum-prefix(rank_[i]))*right_[i];\n\
    \                insert(rank_[i],left_[i]);\n                sum=sum+left_[i];\n\
    \            }\n            clear(a,b);\n            for (int i=b-1;i>=a;--i)\
    \ {\n                table_[t+1][i]=table_[t+1][i+1]+left_[i]*prefix(rank_[i]-1);\n\
    \                insert(rank_[i],right_[i]);\n            }\n            clear(a,b);\n\
    \        }\n\n        // Extend every interval by one whole block. A sweep through\
    \ all\n        // keys gives its cross contributions with no search per element.\n\
    \        std::vector<F> delta(n_,F(0));\n        for (int t=1;t<m;++t) {\n   \
    \         int a=t*width_, b=end(a), j=a;\n            F sum(0), total=table_[t][b];\n\
    \            for (int i:order) if (i<a) {\n                while (j<b && rank_[ordered_[j]]<rank_[i])\
    \ sum=sum+right_[ordered_[j++]];\n                delta[i]=left_[i]*sum;\n   \
    \         }\n            for (int i=a-1;i>=0;--i) {\n                total=total+delta[i];\n\
    \                table_[t+1][i]=table_[t][i]+total;\n            }\n        }\n\
    \        for (int t=m-2;t>=0;--t) {\n            int a=t*width_, b=end(a), j=b;\n\
    \            F sum(0), total=table_[t][b];\n            for (int q=n_-1;q>=0;--q)\
    \ {\n                int i=order[q];\n                if (i<b) continue;\n   \
    \             while (j>a && rank_[ordered_[j-1]]>rank_[i]) sum=sum+left_[ordered_[--j]];\n\
    \                delta[i]=sum*right_[i];\n            }\n            for (int\
    \ i=b;i<n_;++i) {\n                total=total+delta[i];\n                table_[t][i+1]=table_[t+1][i+1]+total;\n\
    \            }\n        }\n    }\n\n    F query(int l,int r) const {\n       \
    \ if (l<0 || l>r || r>n_) throw std::out_of_range(\"inversion interval\");\n \
    \       if (r-l<2) return F(0);\n        int a=l/width_, b=(r-1)/width_;\n   \
    \     if (a==b) {\n            int low=a*width_, high=end(low);\n            return\
    \ table_[a+1][l]+table_[a][r]-table_[a][high]+fringe(low,l,r,high);\n        }\n\
    \        int p=(a+1)*width_, q=b*width_;\n        return table_[b][l]+table_[a+1][r]-table_[b][p]+fringe(l,p,q,r);\n\
    \    }\n    F cross(int a,int b,int c,int d) const {\n        if (a<0 || a>b ||\
    \ b>c || c>d || d>n_)\n            throw std::out_of_range(\"ordered disjoint\
    \ inversion intervals\");\n        return query(a,d)-query(a,c)-query(b,d)+query(b,c);\n\
    \    }\n};\n} // namespace eez::fast\n#line 3 \"verify/verify-yosupo-ds/yosupo-static-range-inversions-query.test.cpp\"\
    \n#include <iostream>\n#line 5 \"verify/verify-yosupo-ds/yosupo-static-range-inversions-query.test.cpp\"\
    \nint main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int n,q;std::cin>>n>>q;std::vector<int>\
    \ a(n);for(auto& x:a)std::cin>>x;std::vector<long long>w(n,1);eez::fast::InversionTable<long\
    \ long> d(a,w,w,512);while(q--){int l,r;std::cin>>l>>r;std::cout<<d.query(l,r)<<'\\\
    n';}}\n"
  code: '#define PROBLEM "https://judge.yosupo.jp/problem/static_range_inversions_query"

    #include "../../fast/data-structure/InversionTable.hpp"

    #include <iostream>

    #include <vector>

    int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int n,q;std::cin>>n>>q;std::vector<int>
    a(n);for(auto& x:a)std::cin>>x;std::vector<long long>w(n,1);eez::fast::InversionTable<long
    long> d(a,w,w,512);while(q--){int l,r;std::cin>>l>>r;std::cout<<d.query(l,r)<<''\n'';}}

    '
  dependsOn:
  - fast/data-structure/InversionTable.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-static-range-inversions-query.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-static-range-inversions-query.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-static-range-inversions-query.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-static-range-inversions-query.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-static-range-inversions-query.test.cpp
---
