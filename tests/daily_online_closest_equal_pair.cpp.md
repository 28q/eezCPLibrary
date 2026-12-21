---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/OnlineClosestEqualPair.hpp
    title: "\u70B9\u4EE3\u5165\u3042\u308A\u306E\u533A\u9593\u5185\u3067\u6700\u3082\
      \u8FD1\u3044\u540C\u5024\u30DA\u30A2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/OnlineClosestEqualPair.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineClosestEqualPair.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <functional>\n\
    #include <iterator>\n#include <limits>\n#include <map>\n#include <optional>\n\
    #include <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\n// Online point replacement and closest\
    \ pair of equal keys in a range.\n// Only edges between consecutive occurrences\
    \ of a key are needed.\ntemplate<class Key,class Less=std::less<Key>>\nclass OnlineClosestEqualPair\
    \ {\n    struct Block { std::vector<int> order,best; };\n    std::vector<Key>\
    \ values_;\n    std::map<Key,std::set<int>,Less> positions_;\n    int width_;\n\
    \    std::vector<int> prev_,next_;\n    std::vector<Block> blocks_;\n\n    static\
    \ std::vector<Key> input(std::span<const Key> a) {\n        if (a.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"closest equal length\");\n        return {a.begin(),a.end()};\n\
    \    }\n    static int block_width(int n,int b) {\n        if (b<0) throw std::invalid_argument(\"\
    closest equal block width\");\n        return b?b:std::max(1,static_cast<int>(std::sqrt(n)));\n\
    \    }\n    void check(int i) const {\n        if (i<0 || i>=size()) throw std::out_of_range(\"\
    closest equal position\");\n    }\n    bool order(int i,int j) const { return\
    \ std::pair{next_[i],i}<std::pair{next_[j],j}; }\n    int better(int i,int j)\
    \ const {\n        if (i<0) return j;\n        if (j<0) return i;\n        const\
    \ auto a=next_[i]-i,b=next_[j]-j;\n        return a<b || (a==b && i<j)?i:j;\n\
    \    }\n    void rebuild(Block& b) const {\n        b.best.resize(b.order.size());\n\
    \        int p=-1;\n        for (std::size_t i=0;i<b.order.size();++i) b.best[i]=p=better(p,b.order[i]);\n\
    \    }\n    void change_next(int i,int j) {\n        if (i<0 || next_[i]==j) return;\n\
    \        auto& b=blocks_[i/width_];\n        auto less=[&](int a,int c){return\
    \ order(a,c);};\n        if (next_[i]>=0) b.order.erase(std::lower_bound(b.order.begin(),b.order.end(),i,less));\n\
    \        next_[i]=j;\n        if (j>=0) b.order.insert(std::lower_bound(b.order.begin(),b.order.end(),i,less),i);\n\
    \        rebuild(b);\n    }\npublic:\n    struct Hit {\n        int distance,first,second;\n\
    \        bool operator==(const Hit&) const=default;\n    };\n    explicit OnlineClosestEqualPair(std::span<const\
    \ Key> a,int width=0,Less less=Less{})\n        :values_(input(a)),positions_(std::move(less)),width_(block_width(size(),width)),\n\
    \         prev_(a.size(),-1),next_(a.size(),-1),blocks_(size()/width_+(size()%width_!=0))\
    \ {\n        for(int i=0;i<size();++i) {\n            auto& p=positions_[values_[i]];\n\
    \            if(!p.empty()) { const int j=*p.rbegin(); prev_[i]=j; next_[j]=i;\
    \ }\n            p.emplace_hint(p.end(),i);\n        }\n        for (std::size_t\
    \ k=0;k<blocks_.size();++k) {\n            auto& b=blocks_[k];\n            const\
    \ int l=static_cast<int>(k)*width_,len=std::min(width_,size()-l);\n          \
    \  b.order.reserve(len);\n            b.best.reserve(len);\n            for(int\
    \ i=l;i<l+len;++i) if(next_[i]>=0) b.order.push_back(i);\n            std::sort(b.order.begin(),b.order.end(),[&](int\
    \ a,int c){return order(a,c);});\n            rebuild(b);\n        }\n    }\n\
    \    int size() const { return static_cast<int>(values_.size()); }\n    Key get(int\
    \ i) const { check(i); return values_[i]; }\n    std::optional<int> previous_equal(int\
    \ i) const {\n        check(i);\n        return prev_[i]>=0?std::optional<int>(prev_[i]):std::nullopt;\n\
    \    }\n    std::optional<int> next_equal(int i) const {\n        check(i);\n\
    \        return next_[i]>=0?std::optional<int>(next_[i]):std::nullopt;\n    }\n\
    \    bool set(int i,const Key& x) {\n        check(i);\n        auto old=positions_.find(values_[i]),added=positions_.try_emplace(x).first;\n\
    \        if (old==added) return false;\n\n        const int p=prev_[i],q=next_[i];\n\
    \        auto& dst=added->second;\n        const auto it=dst.insert(i).first,after=std::next(it);\n\
    \        const int a=it==dst.begin()?-1:*std::prev(it),b=after==dst.end()?-1:*after;\n\
    \        auto& src=old->second;\n        src.erase(i);\n        if(src.empty())\
    \ positions_.erase(old);\n\n        change_next(p,q);\n        change_next(a,i);\n\
    \        change_next(i,b);\n        if(q>=0) prev_[q]=p;\n        if(b>=0) prev_[b]=i;\n\
    \        prev_[i]=a;\n        values_[i]=x;\n        return true;\n    }\n   \
    \ std::optional<Hit> query(int l,int r) const {\n        if(l<0 || l>r || r>size())\
    \ throw std::out_of_range(\"closest equal range\");\n        int i=l,best=-1;\n\
    \        auto one=[&](int p) {\n            if(next_[p]>=0 && next_[p]<r) best=better(best,p);\n\
    \        };\n        auto hit=[&]() -> Hit { return {next_[best]-best,best,next_[best]};\
    \ };\n        auto optimal=[&]() { return best>=0 && next_[best]-best==1; };\n\
    \        while(i<r && i%width_) { one(i++); if(optimal()) return hit(); }\n  \
    \      while(r-i>=width_) {\n            const auto& block=blocks_[i/width_];\n\
    \            const auto a=std::lower_bound(block.order.begin(),block.order.end(),r,\n\
    \                                          [&](int p,int x){return next_[p]<x;});\n\
    \            if(a!=block.order.begin()) best=better(best,block.best[a-block.order.begin()-1]);\n\
    \            if(optimal()) return hit();\n            i+=width_;\n        }\n\
    \        while(i<r) { one(i++); if(optimal()) return hit(); }\n        return\
    \ best<0?std::nullopt:std::optional<Hit>(hit());\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 3 \"tests/daily_online_closest_equal_pair.cpp\"\n#include\
    \ <array>\n#include <cassert>\n#include <cstdint>\n#line 7 \"tests/daily_online_closest_equal_pair.cpp\"\
    \n#include <numeric>\n#line 9 \"tests/daily_online_closest_equal_pair.cpp\"\n\
    #include <random>\n#line 11 \"tests/daily_online_closest_equal_pair.cpp\"\n#include\
    \ <string>\n#include <tuple>\n#line 14 \"tests/daily_online_closest_equal_pair.cpp\"\
    \n\nusing eez::daily::OnlineClosestEqualPair;\nusing S=std::int64_t;\nstd::mt19937_64\
    \ rng(870941);\nint pick(int n) { return static_cast<int>(rng()%n); }\n\ntemplate<class\
    \ Key>\nauto brute(const std::vector<Key>& a,int l,int r) {\n    using Hit=typename\
    \ OnlineClosestEqualPair<Key>::Hit;\n    std::optional<Hit> best;\n    for(int\
    \ p=l;p<r;++p) for(int q=p+1;q<r;++q) if(a[p]==a[q]) {\n        const int gap=q-p;\n\
    \        if(!best || std::tie(gap,p,q)<std::tie(best->distance,best->first,best->second))\n\
    \            best=Hit{gap,p,q};\n    }\n    return best;\n}\nvoid random_model(){\n\
    \    for(int t=0;t<480;++t) {\n        int n=pick(175);\n        auto val=[&]()\
    \ -> S {\n            int x=pick(40);\n            if(x==0)return std::numeric_limits<S>::min();\n\
    \            if(x==1)return std::numeric_limits<S>::max();\n            if(x<=5)return\
    \ static_cast<S>(rng());\n            return x-20;\n        };\n        std::vector<S>\
    \ a(n);\n        for(auto& x:a)x=val();\n        const std::array<int,7> widths{0,1,2,8,43,400,std::numeric_limits<int>::max()};\n\
    \        OnlineClosestEqualPair<S> ds(a,widths[t%widths.size()]);\n        int\
    \ salt=0;\n        for(int q=0;q<720;++q) {\n            if(n && q%2==0) {\n \
    \               int i=(pick(n)+salt)%n;\n                S x=q%5?a[i]:val();\n\
    \                if(q%3==0) x=val();\n                assert(ds.set(i,x)==(a[i]!=x));\n\
    \                a[i]=x;\n            }\n            int l=(pick(n+1)+salt)%(n+1),r=pick(n+1);\n\
    \            if(l>r) std::swap(l,r);\n            const auto ans=brute(a,l,r);\n\
    \            assert(ds.query(l,r)==ans);\n            salt=ans?ans->distance:0;\n\
    \            if(n) {\n                int i=pick(n);\n                std::optional<int>\
    \ prev,next;\n                for(int j=i-1;j>=0;--j) if(a[j]==a[i]) {prev=j;break;}\n\
    \                for(int j=i+1;j<n;++j) if(a[j]==a[i]) {next=j;break;}\n     \
    \           assert(ds.previous_equal(i)==prev && ds.next_equal(i)==next && ds.get(i)==a[i]);\n\
    \            }\n        }\n    }\n}\nvoid exhaustive(){\n    for(int c=0;c<2187;++c)\
    \ {\n        std::vector<int> a(7);\n        for(int i=0,x=c;i<7;++i,x/=3) a[i]=x%3;\n\
    \        const OnlineClosestEqualPair<int> ds(a,c%4+1);\n        for(int i=0;i<7;++i)\
    \ for(int k=0;k<3;++k) {\n            auto b=a;\n            auto tested=ds;\n\
    \            tested.set(i,k);\n            b[i]=k;\n            for(int l=0;l<=7;++l)\
    \ for(int r=l;r<=7;++r)\n                assert(tested.query(l,r)==brute(b,l,r));\n\
    \        }\n    }\n}\nvoid edges(){\n    constexpr int n=220000;\n    std::vector<int>\
    \ a(n);\n    std::iota(a.begin(),a.end(),0);\n    OnlineClosestEqualPair<int>\
    \ ds(a);\n    assert(!ds.query(0,n));\n    assert(ds.set(n-1,0));\n    assert((ds.query(0,n)==OnlineClosestEqualPair<int>::Hit{n-1,0,n-1}));\n\
    \    assert(ds.set(n-2,0));\n    assert((ds.query(0,n)==OnlineClosestEqualPair<int>::Hit{1,n-2,n-1}));\n\
    \    assert(ds.set(n-1,n-1));\n    assert((ds.query(0,n)==OnlineClosestEqualPair<int>::Hit{n-2,0,n-2}));\n\
    \    std::vector<std::string> x{\"a\",\"bb\",\"c\",\"ddd\",\"ee\",\"f\"};\n  \
    \  auto less=[](const auto& a,const auto& b){return a.size()<b.size();};\n   \
    \ using D=OnlineClosestEqualPair<std::string,decltype(less)>;\n    D compare(x,2,less);\n\
    \    assert(!compare.set(0,\"z\"));\n    assert((compare.query(0,6)==D::Hit{2,0,2}));\n\
    \    assert(compare.set(4,\"xyz\") && compare.previous_equal(4)==3);\n    assert((compare.query(0,6)==D::Hit{1,3,4}));\n\
    \    bool bad=false;\n    try { (void)compare.next_equal(-1); } catch(const std::out_of_range&)\
    \ { bad=true; }\n    assert(bad);\n}\nint main(){ random_model(); exhaustive();\
    \ edges(); }\n"
  code: "#include \"../daily/data-structure/OnlineClosestEqualPair.hpp\"\n#include\
    \ <algorithm>\n#include <array>\n#include <cassert>\n#include <cstdint>\n#include\
    \ <limits>\n#include <numeric>\n#include <optional>\n#include <random>\n#include\
    \ <stdexcept>\n#include <string>\n#include <tuple>\n#include <vector>\n\nusing\
    \ eez::daily::OnlineClosestEqualPair;\nusing S=std::int64_t;\nstd::mt19937_64\
    \ rng(870941);\nint pick(int n) { return static_cast<int>(rng()%n); }\n\ntemplate<class\
    \ Key>\nauto brute(const std::vector<Key>& a,int l,int r) {\n    using Hit=typename\
    \ OnlineClosestEqualPair<Key>::Hit;\n    std::optional<Hit> best;\n    for(int\
    \ p=l;p<r;++p) for(int q=p+1;q<r;++q) if(a[p]==a[q]) {\n        const int gap=q-p;\n\
    \        if(!best || std::tie(gap,p,q)<std::tie(best->distance,best->first,best->second))\n\
    \            best=Hit{gap,p,q};\n    }\n    return best;\n}\nvoid random_model(){\n\
    \    for(int t=0;t<480;++t) {\n        int n=pick(175);\n        auto val=[&]()\
    \ -> S {\n            int x=pick(40);\n            if(x==0)return std::numeric_limits<S>::min();\n\
    \            if(x==1)return std::numeric_limits<S>::max();\n            if(x<=5)return\
    \ static_cast<S>(rng());\n            return x-20;\n        };\n        std::vector<S>\
    \ a(n);\n        for(auto& x:a)x=val();\n        const std::array<int,7> widths{0,1,2,8,43,400,std::numeric_limits<int>::max()};\n\
    \        OnlineClosestEqualPair<S> ds(a,widths[t%widths.size()]);\n        int\
    \ salt=0;\n        for(int q=0;q<720;++q) {\n            if(n && q%2==0) {\n \
    \               int i=(pick(n)+salt)%n;\n                S x=q%5?a[i]:val();\n\
    \                if(q%3==0) x=val();\n                assert(ds.set(i,x)==(a[i]!=x));\n\
    \                a[i]=x;\n            }\n            int l=(pick(n+1)+salt)%(n+1),r=pick(n+1);\n\
    \            if(l>r) std::swap(l,r);\n            const auto ans=brute(a,l,r);\n\
    \            assert(ds.query(l,r)==ans);\n            salt=ans?ans->distance:0;\n\
    \            if(n) {\n                int i=pick(n);\n                std::optional<int>\
    \ prev,next;\n                for(int j=i-1;j>=0;--j) if(a[j]==a[i]) {prev=j;break;}\n\
    \                for(int j=i+1;j<n;++j) if(a[j]==a[i]) {next=j;break;}\n     \
    \           assert(ds.previous_equal(i)==prev && ds.next_equal(i)==next && ds.get(i)==a[i]);\n\
    \            }\n        }\n    }\n}\nvoid exhaustive(){\n    for(int c=0;c<2187;++c)\
    \ {\n        std::vector<int> a(7);\n        for(int i=0,x=c;i<7;++i,x/=3) a[i]=x%3;\n\
    \        const OnlineClosestEqualPair<int> ds(a,c%4+1);\n        for(int i=0;i<7;++i)\
    \ for(int k=0;k<3;++k) {\n            auto b=a;\n            auto tested=ds;\n\
    \            tested.set(i,k);\n            b[i]=k;\n            for(int l=0;l<=7;++l)\
    \ for(int r=l;r<=7;++r)\n                assert(tested.query(l,r)==brute(b,l,r));\n\
    \        }\n    }\n}\nvoid edges(){\n    constexpr int n=220000;\n    std::vector<int>\
    \ a(n);\n    std::iota(a.begin(),a.end(),0);\n    OnlineClosestEqualPair<int>\
    \ ds(a);\n    assert(!ds.query(0,n));\n    assert(ds.set(n-1,0));\n    assert((ds.query(0,n)==OnlineClosestEqualPair<int>::Hit{n-1,0,n-1}));\n\
    \    assert(ds.set(n-2,0));\n    assert((ds.query(0,n)==OnlineClosestEqualPair<int>::Hit{1,n-2,n-1}));\n\
    \    assert(ds.set(n-1,n-1));\n    assert((ds.query(0,n)==OnlineClosestEqualPair<int>::Hit{n-2,0,n-2}));\n\
    \    std::vector<std::string> x{\"a\",\"bb\",\"c\",\"ddd\",\"ee\",\"f\"};\n  \
    \  auto less=[](const auto& a,const auto& b){return a.size()<b.size();};\n   \
    \ using D=OnlineClosestEqualPair<std::string,decltype(less)>;\n    D compare(x,2,less);\n\
    \    assert(!compare.set(0,\"z\"));\n    assert((compare.query(0,6)==D::Hit{2,0,2}));\n\
    \    assert(compare.set(4,\"xyz\") && compare.previous_equal(4)==3);\n    assert((compare.query(0,6)==D::Hit{1,3,4}));\n\
    \    bool bad=false;\n    try { (void)compare.next_equal(-1); } catch(const std::out_of_range&)\
    \ { bad=true; }\n    assert(bad);\n}\nint main(){ random_model(); exhaustive();\
    \ edges(); }\n"
  dependsOn:
  - daily/data-structure/OnlineClosestEqualPair.hpp
  isVerificationFile: false
  path: tests/daily_online_closest_equal_pair.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_online_closest_equal_pair.cpp
layout: document
redirect_from:
- /library/tests/daily_online_closest_equal_pair.cpp
- /library/tests/daily_online_closest_equal_pair.cpp.html
title: tests/daily_online_closest_equal_pair.cpp
---
