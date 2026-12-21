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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/data-structure/InversionTable.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/InversionTable.hpp.html\n\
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
    \    }\n};\n} // namespace eez::fast\n#line 2 \"tests/inversion_table.cpp\"\n\
    #include <array>\n#include <cassert>\n#include <random>\n\nstruct M {\n    std::array<int,4>\
    \ a;\n    M(int x=0):a{x,0,0,x}{}\n    explicit M(std::array<int,4> f):a(f){}\n\
    \    M operator+(M b) const {\n        M c;\n        for(int j=0;j<4;++j)c.a[j]=(a[j]+b.a[j])%13;\n\
    \        return c;\n    }\n    M operator-(M b) const {\n        M c;\n      \
    \  for(int j=0;j<4;++j)c.a[j]=(a[j]+13-b.a[j])%13;\n        return c;\n    }\n\
    \    M operator*(M b) const {\n        M c;\n        for(int i=0;i<2;++i)for(int\
    \ j=0;j<2;++j)\n            c.a[i*2+j]=(a[i*2]*b.a[j]+a[i*2+1]*b.a[2+j])%13;\n\
    \        return c;\n    }\n    bool operator==(const M&) const=default;\n};\n\
    int main(){\n    std::mt19937 gen(6234);\n    auto random=[&] {\n        std::array<int,4>\
    \ a{};\n        for(int& x:a)x=gen()%13;\n        return M(a);\n    };\n    for(int\
    \ t=0;t<1300;++t) {\n        int n=gen()%40;\n        std::vector<int> key(n);\n\
    \        std::vector<M> left(n),right(n);\n        for(int i=0;i<n;++i) {\n  \
    \          key[i]=int(gen()%(1+t%51))-25;\n            left[i]=random();\n   \
    \         right[i]=random();\n        }\n        auto less=[&](int a,int b){return\
    \ t%2?a<b:a>b;};\n        int B=t%7==0?INT_MAX:1+int(gen()%50);\n        eez::fast::InversionTable<M>\
    \ table(key,left,right,B,10000,less);\n        for(int q=0;q<35;++q) {\n     \
    \       std::array<int,4> p;\n            for(int& x:p)x=gen()%(n+1);\n      \
    \      std::sort(p.begin(),p.end());\n            auto [a,b,c,d]=p;\n        \
    \    M inv=0,cross=0;\n            for(int i=a;i<d;++i)for(int j=i+1;j<d;++j)if(less(key[j],key[i])){\n\
    \                M z=left[i]*right[j];\n                inv=inv+z;\n         \
    \       if(i<b&&j>=c)cross=cross+z;\n            }\n            assert(table.query(a,d)==inv);\n\
    \            assert(table.cross(a,b,c,d)==cross);\n        }\n    }\n    using\
    \ D=eez::fast::InversionTable<int>;\n    std::vector<int> x{4,3,2,1},w(4,1);\n\
    \    bool threw=false;\n    try {D d(x,w,w,2,14);}catch(const std::length_error&){threw=true;}\n\
    \    assert(threw);\n    D d(x,w,w,2,15);\n    assert(d.query(0,4)==6&&d.cross(0,2,2,4)==4);\n\
    \    threw=false;\n    try { d.cross(0,3,2,4); } catch(const std::out_of_range&){threw=true;}\n\
    \    assert(threw);\n    threw=false;\n    try { D y(x,w,w,0); } catch(const std::invalid_argument&){threw=true;}\n\
    \    assert(threw);\n}\n"
  code: "#include \"../fast/data-structure/InversionTable.hpp\"\n#include <array>\n\
    #include <cassert>\n#include <random>\n\nstruct M {\n    std::array<int,4> a;\n\
    \    M(int x=0):a{x,0,0,x}{}\n    explicit M(std::array<int,4> f):a(f){}\n   \
    \ M operator+(M b) const {\n        M c;\n        for(int j=0;j<4;++j)c.a[j]=(a[j]+b.a[j])%13;\n\
    \        return c;\n    }\n    M operator-(M b) const {\n        M c;\n      \
    \  for(int j=0;j<4;++j)c.a[j]=(a[j]+13-b.a[j])%13;\n        return c;\n    }\n\
    \    M operator*(M b) const {\n        M c;\n        for(int i=0;i<2;++i)for(int\
    \ j=0;j<2;++j)\n            c.a[i*2+j]=(a[i*2]*b.a[j]+a[i*2+1]*b.a[2+j])%13;\n\
    \        return c;\n    }\n    bool operator==(const M&) const=default;\n};\n\
    int main(){\n    std::mt19937 gen(6234);\n    auto random=[&] {\n        std::array<int,4>\
    \ a{};\n        for(int& x:a)x=gen()%13;\n        return M(a);\n    };\n    for(int\
    \ t=0;t<1300;++t) {\n        int n=gen()%40;\n        std::vector<int> key(n);\n\
    \        std::vector<M> left(n),right(n);\n        for(int i=0;i<n;++i) {\n  \
    \          key[i]=int(gen()%(1+t%51))-25;\n            left[i]=random();\n   \
    \         right[i]=random();\n        }\n        auto less=[&](int a,int b){return\
    \ t%2?a<b:a>b;};\n        int B=t%7==0?INT_MAX:1+int(gen()%50);\n        eez::fast::InversionTable<M>\
    \ table(key,left,right,B,10000,less);\n        for(int q=0;q<35;++q) {\n     \
    \       std::array<int,4> p;\n            for(int& x:p)x=gen()%(n+1);\n      \
    \      std::sort(p.begin(),p.end());\n            auto [a,b,c,d]=p;\n        \
    \    M inv=0,cross=0;\n            for(int i=a;i<d;++i)for(int j=i+1;j<d;++j)if(less(key[j],key[i])){\n\
    \                M z=left[i]*right[j];\n                inv=inv+z;\n         \
    \       if(i<b&&j>=c)cross=cross+z;\n            }\n            assert(table.query(a,d)==inv);\n\
    \            assert(table.cross(a,b,c,d)==cross);\n        }\n    }\n    using\
    \ D=eez::fast::InversionTable<int>;\n    std::vector<int> x{4,3,2,1},w(4,1);\n\
    \    bool threw=false;\n    try {D d(x,w,w,2,14);}catch(const std::length_error&){threw=true;}\n\
    \    assert(threw);\n    D d(x,w,w,2,15);\n    assert(d.query(0,4)==6&&d.cross(0,2,2,4)==4);\n\
    \    threw=false;\n    try { d.cross(0,3,2,4); } catch(const std::out_of_range&){threw=true;}\n\
    \    assert(threw);\n    threw=false;\n    try { D y(x,w,w,0); } catch(const std::invalid_argument&){threw=true;}\n\
    \    assert(threw);\n}\n"
  dependsOn:
  - fast/data-structure/InversionTable.hpp
  isVerificationFile: false
  path: tests/inversion_table.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/inversion_table.cpp
layout: document
redirect_from:
- /library/tests/inversion_table.cpp
- /library/tests/inversion_table.cpp.html
title: tests/inversion_table.cpp
---
