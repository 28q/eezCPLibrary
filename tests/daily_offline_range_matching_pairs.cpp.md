---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/OfflineRangeMatchingPairs.hpp
    title: "\u4E8C\u3064\u306E\u533A\u9593\u304B\u3089\u7B49\u3057\u3044\u5024\u3092\
      \u9078\u3076\u7D44\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/OfflineRangeMatchingPairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeMatchingPairs.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <functional>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct RangeMatchingPairQuery {\
    \ std::size_t a_l,a_r,b_l,b_r; };\n\n// Sum wa[i]*wb[j] over cross pairs with\
    \ comparator-equivalent keys.\n// Vacant weight spans denote unit weights. Product\
    \ order is A then B.\ntemplate<class Key,class Ring=std::uint64_t,class Less=std::less<Key>>\n\
    std::vector<Ring> offline_range_matching_pairs(\n    std::span<const Key> a,std::span<const\
    \ Key> b,std::span<const RangeMatchingPairQuery> queries,\n    std::span<const\
    \ Ring> wa={},std::span<const Ring> wb={},Less less=Less{}) {\n    using I=std::size_t;\n\
    \    const auto n=a.size(),m=b.size();\n    if (n>std::numeric_limits<std::uint32_t>::max()\
    \ || m>std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    range matching array length\");\n    if ((!wa.empty() && wa.size()!=n) || (!wb.empty()\
    \ && wb.size()!=m))\n        throw std::invalid_argument(\"range matching weight\
    \ lengths\");\n    for (const auto& q:queries)\n        if (q.a_l>q.a_r || q.a_r>n\
    \ || q.b_l>q.b_r || q.b_r>m) throw std::out_of_range(\"range matching interval\"\
    );\n    std::vector<Ring> result(queries.size());\n    if (queries.empty() ||\
    \ !n || !m) return result;\n\n    struct Corner { I a,b,bucket,query; bool plus;\
    \ };\n    std::vector<Corner> corners;\n    if (queries.size()>corners.max_size()/4)\
    \ throw std::length_error(\"range matching corner count\");\n    corners.reserve(4*queries.size());\n\
    \    const long double guess=std::sqrt(static_cast<long double>(n)*m/(4.0L*queries.size()));\n\
    \    const auto block=static_cast<I>(std::min<long double>(n,std::max<long double>(1,guess)));\n\
    \    auto add=[&](I x,I y,I query,bool plus) {\n        if (x && y) corners.push_back({x,y,x/block,query,plus});\n\
    \    };\n    for (I i=0;i<queries.size();++i) {\n        const auto [l,r,u,v]=queries[i];\n\
    \        if (l==r || u==v) continue;\n        add(r,v,i,true); add(l,u,i,true);\n\
    \        add(l,v,i,false); add(r,u,i,false);\n    }\n    if (corners.empty())\
    \ return result;\n    std::sort(corners.begin(),corners.end(),[](const auto& x,const\
    \ auto& y) {\n        if (x.bucket!=y.bucket) return x.bucket<y.bucket;\n    \
    \    return x.bucket%2?x.b>y.b:x.b<y.b;\n    });\n    std::vector<Key> keys;\n\
    \    if (n>keys.max_size() || m>keys.max_size()-n) throw std::length_error(\"\
    range matching key count\");\n    keys.reserve(n+m);\n    keys.insert(keys.end(),a.begin(),a.end());\n\
    \    keys.insert(keys.end(),b.begin(),b.end());\n    std::sort(keys.begin(),keys.end(),less);\n\
    \    keys.erase(std::unique(keys.begin(),keys.end(),[&](const auto& x,const auto&\
    \ y) {\n        return !less(x,y) && !less(y,x);\n    }),keys.end());\n    auto\
    \ rank=[&](std::span<const Key> values) {\n        std::vector<I> id;\n      \
    \  id.reserve(values.size());\n        for (const auto& x:values) id.push_back(static_cast<I>(std::lower_bound(keys.begin(),keys.end(),x,less)-keys.begin()));\n\
    \        return id;\n    };\n    const auto ra=rank(a),rb=rank(b);\n    std::vector<Ring>\
    \ fa(keys.size()),fb(keys.size());\n    const Ring unit{1};\n    Ring dot{};\n\
    \    auto move_a=[&](I i,bool on) {\n        auto key=ra[i];\n        const auto&\
    \ w=wa.empty()?unit:wa[i];\n        if (on) { dot=dot+w*fb[key]; fa[key]=fa[key]+w;\
    \ }\n        else { dot=dot-w*fb[key]; fa[key]=fa[key]-w; }\n    };\n    auto\
    \ move_b=[&](I i,bool on) {\n        auto key=rb[i];\n        const auto& w=wb.empty()?unit:wb[i];\n\
    \        if (on) { dot=dot+fa[key]*w; fb[key]=fb[key]+w; }\n        else { dot=dot-fa[key]*w;\
    \ fb[key]=fb[key]-w; }\n    };\n    I x=0,y=0;\n    for (const auto& c:corners)\
    \ {\n        while (x<c.a) move_a(x++,true);\n        while (x>c.a) move_a(--x,false);\n\
    \        while (y<c.b) move_b(y++,true);\n        while (y>c.b) move_b(--y,false);\n\
    \        auto& ans=result[c.query];\n        ans=c.plus?ans+dot:ans-dot;\n   \
    \ }\n    return result;\n}\n\n} // namespace eez::daily\n#line 3 \"tests/daily_offline_range_matching_pairs.cpp\"\
    \n#include <array>\n#include <cassert>\n#line 7 \"tests/daily_offline_range_matching_pairs.cpp\"\
    \n#include <random>\n#line 9 \"tests/daily_offline_range_matching_pairs.cpp\"\n\
    #include <string>\n#line 11 \"tests/daily_offline_range_matching_pairs.cpp\"\n\
    \nusing eez::daily::offline_range_matching_pairs;\nusing Q=eez::daily::RangeMatchingPairQuery;\n\
    using S=std::int64_t;\nusing U=std::uint64_t;\nstd::mt19937_64 rng(701341);\n\
    int pick(int n) { return static_cast<int>(rng()%n); }\nQ query(int n,int m) {\n\
    \    std::size_t l=pick(n+1),r=pick(n+1),u=pick(m+1),v=pick(m+1);\n    if(l>r)\
    \ std::swap(l,r);\n    if(u>v) std::swap(u,v);\n    return {l,r,u,v};\n}\nvoid\
    \ counts() {\n    for(int t=0;t<460;++t) {\n        int n=pick(140),m=pick(145);\n\
    \        auto pick_value=[&]() -> S {\n            const auto x=pick(27);\n  \
    \          if(x==0) return std::numeric_limits<S>::min();\n            if(x==1)\
    \ return std::numeric_limits<S>::max();\n            if(x==2) return static_cast<S>(rng());\n\
    \            return x-12;\n        };\n        std::vector<S> a(n),b(m),wa(n),wb(m);\n\
    \        for(auto& x:a) x=pick_value();\n        for(auto& x:b) x=pick_value();\n\
    \        for(auto& x:wa) x=pick(19)-9;\n        for(auto& x:wb) x=pick(19)-9;\n\
    \        if(t%4==0) b=a,wb=wa,m=n;\n        std::vector<Q> queries;\n        std::vector<U>\
    \ cnt;\n        std::vector<S> ref;\n        for(int q=0;q<380;++q) {\n      \
    \      auto rect=query(n,m);\n            queries.push_back(rect);\n         \
    \   const auto [l,r,u,v]=rect;\n            U c=0;\n            S s=0;\n     \
    \       for(auto i=l;i<r;++i) for(auto j=u;j<v;++j) if(a[i]==b[j]) {\n       \
    \         ++c; s+=wa[i]*wb[j];\n            }\n            cnt.push_back(c); ref.push_back(s);\n\
    \        }\n        assert(offline_range_matching_pairs<S>(a,b,queries)==cnt);\n\
    \        assert((offline_range_matching_pairs<S,S>(a,b,queries,wa,wb)==ref));\n\
    \    }\n}\nstruct Mat {\n    std::array<int,4> a{};\n    explicit Mat(int x=0):a{x,0,0,x}\
    \ {}\n    explicit Mat(std::array<int,4> x):a(x) {}\n    bool operator==(const\
    \ Mat&) const=default;\n    Mat operator+(const Mat& b) const {\n        Mat x;\n\
    \        for(int i=0;i<4;++i) x.a[i]=(a[i]+b.a[i])%23;\n        return x;\n  \
    \  }\n    Mat operator-(const Mat& b) const {\n        Mat x;\n        for(int\
    \ i=0;i<4;++i) x.a[i]=(a[i]+23-b.a[i])%23;\n        return x;\n    }\n    Mat\
    \ operator*(const Mat& b) const {\n        Mat x;\n        for(int i=0;i<2;++i)\
    \ for(int j=0;j<2;++j) for(int k=0;k<2;++k)\n            x.a[i*2+j]=(x.a[i*2+j]+a[i*2+k]*b.a[k*2+j])%23;\n\
    \        return x;\n    }\n};\nvoid order() {\n    for(int t=0;t<110;++t) {\n\
    \        const int n=pick(60),m=pick(65);\n        std::vector<int> a(n),b(m);\n\
    \        for(auto& x:a) x=pick(6);\n        for(auto& x:b) x=pick(6);\n      \
    \  std::vector<Mat> wa(n),wb(m);\n        for(auto* vec:{&wa,&wb}) for(auto& x:*vec)\
    \ for(auto& c:x.a) c=pick(23);\n        std::vector<Q> queries;\n        std::vector<Mat>\
    \ ref;\n        for(int q=0;q<160;++q) {\n            const auto [l,r,u,v]=query(n,m);\n\
    \            queries.push_back({l,r,u,v});\n            Mat ans;\n           \
    \ for(auto i=l;i<r;++i) for(auto j=u;j<v;++j)\n                if(a[i]==b[j])\
    \ ans=ans+wa[i]*wb[j];\n            ref.push_back(ans);\n        }\n        assert((offline_range_matching_pairs<int,Mat>(a,b,queries,wa,wb)==ref));\n\
    \    }\n    std::vector<std::string> a{\"a\",\"bb\",\"c\",\"ddd\"},b{\"x\",\"\
    yy\",\"xxx\"};\n    const std::vector<Q> q{{0,4,0,3},{0,3,0,1}};\n    auto size_less=[](const\
    \ auto& a,const auto& b){return a.size()<b.size();};\n    assert((offline_range_matching_pairs<std::string,U>(a,b,q,{},\
    \ {},size_less)==std::vector<U>{4,2}));\n}\nvoid stress() {\n    const std::vector<int>\
    \ a(120000,7),b(80000,7);\n    const std::vector<Q> q{{0,a.size(),0,b.size()},{1200,1200,0,b.size()},{0,1,50,51}};\n\
    \    auto answer=offline_range_matching_pairs<int>(a,b,q);\n    assert(answer[0]==U{120000}*80000\
    \ && answer[1]==0 && answer[2]==1);\n    bool bad=false;\n    try {\n        const\
    \ std::vector<Q> invalid{{0,a.size(),4,b.size()+1}};\n        (void)offline_range_matching_pairs<int>(a,b,invalid);\n\
    \    } catch(const std::out_of_range&) { bad=true; }\n    assert(bad);\n}\nint\
    \ main(){counts(); order(); stress();}\n"
  code: "#include \"../daily/algorithm/OfflineRangeMatchingPairs.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n\
    #include <random>\n#include <stdexcept>\n#include <string>\n#include <vector>\n\
    \nusing eez::daily::offline_range_matching_pairs;\nusing Q=eez::daily::RangeMatchingPairQuery;\n\
    using S=std::int64_t;\nusing U=std::uint64_t;\nstd::mt19937_64 rng(701341);\n\
    int pick(int n) { return static_cast<int>(rng()%n); }\nQ query(int n,int m) {\n\
    \    std::size_t l=pick(n+1),r=pick(n+1),u=pick(m+1),v=pick(m+1);\n    if(l>r)\
    \ std::swap(l,r);\n    if(u>v) std::swap(u,v);\n    return {l,r,u,v};\n}\nvoid\
    \ counts() {\n    for(int t=0;t<460;++t) {\n        int n=pick(140),m=pick(145);\n\
    \        auto pick_value=[&]() -> S {\n            const auto x=pick(27);\n  \
    \          if(x==0) return std::numeric_limits<S>::min();\n            if(x==1)\
    \ return std::numeric_limits<S>::max();\n            if(x==2) return static_cast<S>(rng());\n\
    \            return x-12;\n        };\n        std::vector<S> a(n),b(m),wa(n),wb(m);\n\
    \        for(auto& x:a) x=pick_value();\n        for(auto& x:b) x=pick_value();\n\
    \        for(auto& x:wa) x=pick(19)-9;\n        for(auto& x:wb) x=pick(19)-9;\n\
    \        if(t%4==0) b=a,wb=wa,m=n;\n        std::vector<Q> queries;\n        std::vector<U>\
    \ cnt;\n        std::vector<S> ref;\n        for(int q=0;q<380;++q) {\n      \
    \      auto rect=query(n,m);\n            queries.push_back(rect);\n         \
    \   const auto [l,r,u,v]=rect;\n            U c=0;\n            S s=0;\n     \
    \       for(auto i=l;i<r;++i) for(auto j=u;j<v;++j) if(a[i]==b[j]) {\n       \
    \         ++c; s+=wa[i]*wb[j];\n            }\n            cnt.push_back(c); ref.push_back(s);\n\
    \        }\n        assert(offline_range_matching_pairs<S>(a,b,queries)==cnt);\n\
    \        assert((offline_range_matching_pairs<S,S>(a,b,queries,wa,wb)==ref));\n\
    \    }\n}\nstruct Mat {\n    std::array<int,4> a{};\n    explicit Mat(int x=0):a{x,0,0,x}\
    \ {}\n    explicit Mat(std::array<int,4> x):a(x) {}\n    bool operator==(const\
    \ Mat&) const=default;\n    Mat operator+(const Mat& b) const {\n        Mat x;\n\
    \        for(int i=0;i<4;++i) x.a[i]=(a[i]+b.a[i])%23;\n        return x;\n  \
    \  }\n    Mat operator-(const Mat& b) const {\n        Mat x;\n        for(int\
    \ i=0;i<4;++i) x.a[i]=(a[i]+23-b.a[i])%23;\n        return x;\n    }\n    Mat\
    \ operator*(const Mat& b) const {\n        Mat x;\n        for(int i=0;i<2;++i)\
    \ for(int j=0;j<2;++j) for(int k=0;k<2;++k)\n            x.a[i*2+j]=(x.a[i*2+j]+a[i*2+k]*b.a[k*2+j])%23;\n\
    \        return x;\n    }\n};\nvoid order() {\n    for(int t=0;t<110;++t) {\n\
    \        const int n=pick(60),m=pick(65);\n        std::vector<int> a(n),b(m);\n\
    \        for(auto& x:a) x=pick(6);\n        for(auto& x:b) x=pick(6);\n      \
    \  std::vector<Mat> wa(n),wb(m);\n        for(auto* vec:{&wa,&wb}) for(auto& x:*vec)\
    \ for(auto& c:x.a) c=pick(23);\n        std::vector<Q> queries;\n        std::vector<Mat>\
    \ ref;\n        for(int q=0;q<160;++q) {\n            const auto [l,r,u,v]=query(n,m);\n\
    \            queries.push_back({l,r,u,v});\n            Mat ans;\n           \
    \ for(auto i=l;i<r;++i) for(auto j=u;j<v;++j)\n                if(a[i]==b[j])\
    \ ans=ans+wa[i]*wb[j];\n            ref.push_back(ans);\n        }\n        assert((offline_range_matching_pairs<int,Mat>(a,b,queries,wa,wb)==ref));\n\
    \    }\n    std::vector<std::string> a{\"a\",\"bb\",\"c\",\"ddd\"},b{\"x\",\"\
    yy\",\"xxx\"};\n    const std::vector<Q> q{{0,4,0,3},{0,3,0,1}};\n    auto size_less=[](const\
    \ auto& a,const auto& b){return a.size()<b.size();};\n    assert((offline_range_matching_pairs<std::string,U>(a,b,q,{},\
    \ {},size_less)==std::vector<U>{4,2}));\n}\nvoid stress() {\n    const std::vector<int>\
    \ a(120000,7),b(80000,7);\n    const std::vector<Q> q{{0,a.size(),0,b.size()},{1200,1200,0,b.size()},{0,1,50,51}};\n\
    \    auto answer=offline_range_matching_pairs<int>(a,b,q);\n    assert(answer[0]==U{120000}*80000\
    \ && answer[1]==0 && answer[2]==1);\n    bool bad=false;\n    try {\n        const\
    \ std::vector<Q> invalid{{0,a.size(),4,b.size()+1}};\n        (void)offline_range_matching_pairs<int>(a,b,invalid);\n\
    \    } catch(const std::out_of_range&) { bad=true; }\n    assert(bad);\n}\nint\
    \ main(){counts(); order(); stress();}\n"
  dependsOn:
  - daily/algorithm/OfflineRangeMatchingPairs.hpp
  isVerificationFile: false
  path: tests/daily_offline_range_matching_pairs.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_offline_range_matching_pairs.cpp
layout: document
redirect_from:
- /library/tests/daily_offline_range_matching_pairs.cpp
- /library/tests/daily_offline_range_matching_pairs.cpp.html
title: tests/daily_offline_range_matching_pairs.cpp
---
