---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/OnlineRangeDistinctProfile.hpp
    title: "\u70B9\u4EE3\u5165\u3042\u308A\u306E\u30AA\u30F3\u30E9\u30A4\u30F3\u533A\
      \u9593\u7A2E\u985E\u6570\u3068\u4E00\u5EA6\u3060\u3051\u73FE\u308C\u308B\u5024"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/OnlineRangeDistinctProfile.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineRangeDistinctProfile.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <functional>\n\
    #include <iterator>\n#include <limits>\n#include <map>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// Fully online point assignments and range counts of distinct/singleton\n\
    // keys. Blocks sort the first and second previous occurrence positions.\ntemplate<class\
    \ Key,class Less=std::less<Key>>\nclass OnlineRangeDistinctProfile {\npublic:\n\
    \    struct Stats {\n        int distinct=0,singletons=0,repeated=0;\n       \
    \ bool operator==(const Stats&) const=default;\n    };\nprivate:\n    using Positions=std::set<int>;\n\
    \    struct Block { std::vector<int> first,second; };\n    std::vector<Key> values_;\n\
    \    std::map<Key,Positions,Less> sets_;\n    int width_;\n    std::vector<int>\
    \ before_,before2_;\n    std::vector<Block> blocks_;\n\n    static std::vector<Key>\
    \ input(std::span<const Key> a) {\n        if (a.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"distinct profile length\");\n        return {a.begin(),a.end()};\n\
    \    }\n    static int block_width(int n,int width) {\n        if (width<0) throw\
    \ std::invalid_argument(\"distinct profile block length\");\n        return width?width:std::max(1,static_cast<int>(std::sqrt(n)));\n\
    \    }\n    static std::pair<int,int> previous(const Positions& a,Positions::const_iterator\
    \ i) {\n        if (i==a.begin()) return {-1,-1};\n        const auto j=std::prev(i);\n\
    \        return {*j,j==a.begin()?-1:*std::prev(j)};\n    }\n    static void edit(std::vector<int>&\
    \ sorted,int old,int value) {\n        if (old==value) return;\n        sorted.erase(std::lower_bound(sorted.begin(),sorted.end(),old));\n\
    \        sorted.insert(std::lower_bound(sorted.begin(),sorted.end(),value),value);\n\
    \    }\n    void refresh(const Positions& a,Positions::const_iterator it) {\n\
    \        if (it==a.end()) return;\n        const auto i=*it;\n        const auto\
    \ [x,y]=previous(a,it);\n        auto& b=blocks_[i/width_];\n        edit(b.first,before_[i],x);\n\
    \        edit(b.second,before2_[i],y);\n        before_[i]=x;\n        before2_[i]=y;\n\
    \    }\n    void refresh_two(const Positions& a,Positions::const_iterator it)\
    \ {\n        if (it==a.end()) return;\n        refresh(a,it);\n        refresh(a,std::next(it));\n\
    \    }\n    template<bool Both>\n    std::pair<int,int> scan(int l,int r) const\
    \ {\n        if (l<0 || l>r || r>size()) throw std::out_of_range(\"distinct profile\
    \ range\");\n        int first=0,second=0,i=l;\n        auto one=[&](int p) {\n\
    \            first+=before_[p]<l;\n            if constexpr (Both) second+=before2_[p]<l;\n\
    \        };\n        while (i<r && i%width_) one(i++);\n        while (r-i>=width_)\
    \ {\n            const auto& b=blocks_[i/width_];\n            first+=static_cast<int>(std::lower_bound(b.first.begin(),b.first.end(),l)-b.first.begin());\n\
    \            if constexpr (Both)\n                second+=static_cast<int>(std::lower_bound(b.second.begin(),b.second.end(),l)-b.second.begin());\n\
    \            i+=width_;\n        }\n        while (i<r) one(i++);\n        return\
    \ {first,second};\n    }\npublic:\n    explicit OnlineRangeDistinctProfile(std::span<const\
    \ Key> a,int width=0,Less less=Less{})\n        :values_(input(a)),sets_(std::move(less)),width_(block_width(size(),width)),\n\
    \         before_(a.size()),before2_(a.size()),blocks_(size()/width_+(size()%width_!=0))\
    \ {\n        for (int i=0;i<size();++i) {\n            auto& p=sets_[values_[i]];\n\
    \            const auto it=p.emplace_hint(p.end(),i);\n            const auto\
    \ [x,y]=previous(p,it);\n            before_[i]=x; before2_[i]=y;\n          \
    \  auto& b=blocks_[i/width_];\n            b.first.push_back(x);\n           \
    \ b.second.push_back(y);\n        }\n        for (auto& b:blocks_) {\n       \
    \     std::sort(b.first.begin(),b.first.end());\n            std::sort(b.second.begin(),b.second.end());\n\
    \        }\n    }\n    int size() const { return static_cast<int>(values_.size());\
    \ }\n    Key get(int i) const { return values_.at(i); }\n    bool set(int i,const\
    \ Key& x) {\n        auto& old=values_.at(i);\n        auto a=sets_.find(old);\n\
    \        auto b=sets_.try_emplace(x).first;\n        if (a==b) return false;\n\
    \        auto& previous_group=a->second;\n        const auto after=previous_group.erase(previous_group.find(i));\n\
    \        refresh_two(previous_group,after);\n        if (previous_group.empty())\
    \ sets_.erase(a);\n\n        auto& new_group=b->second;\n        const auto it=new_group.insert(i).first;\n\
    \        refresh(new_group,it);\n        refresh_two(new_group,std::next(it));\n\
    \        old=x;\n        return true;\n    }\n    int distinct(int l,int r) const\
    \ { return scan<false>(l,r).first; }\n    Stats query(int l,int r) const {\n \
    \       const auto [first,second]=scan<true>(l,r);\n        const auto repeat=second-first;\n\
    \        return {first,first-repeat,repeat};\n    }\n};\n\n} // namespace eez::daily\n\
    #line 3 \"tests/daily_online_range_distinct_profile.cpp\"\n#include <array>\n\
    #include <cassert>\n#include <cstdint>\n#line 8 \"tests/daily_online_range_distinct_profile.cpp\"\
    \n#include <numeric>\n#include <random>\n#line 11 \"tests/daily_online_range_distinct_profile.cpp\"\
    \n#include <string>\n#line 13 \"tests/daily_online_range_distinct_profile.cpp\"\
    \n\nusing eez::daily::OnlineRangeDistinctProfile;\nusing S=std::int64_t;\nstd::mt19937_64\
    \ rng(270897);\nint pick(int n) { return static_cast<int>(rng()%n); }\n\ntemplate<class\
    \ T>\nauto brute(const std::vector<T>& a,int l,int r) {\n    std::map<T,int> counts;\n\
    \    for (int i=l;i<r;++i) ++counts[a[i]];\n    int single=0;\n    for(auto [key,n]:counts)\
    \ single+=n==1;\n    const auto n=static_cast<int>(counts.size());\n    return\
    \ typename OnlineRangeDistinctProfile<T>::Stats{n,single,n-single};\n}\nvoid random_model()\
    \ {\n    for(int t=0;t<460;++t) {\n        const int n=pick(210);\n        std::vector<S>\
    \ a(n);\n        auto val=[&]() -> S {\n            int x=pick(25);\n        \
    \    if(x==0) return std::numeric_limits<S>::min();\n            if(x==1) return\
    \ std::numeric_limits<S>::max();\n            if(x<=4) return static_cast<S>(rng());\n\
    \            return x-15;\n        };\n        for(auto& v:a) v=val();\n     \
    \   const std::array<int,7> widths{0,1,2,9,41,400,std::numeric_limits<int>::max()};\n\
    \        OnlineRangeDistinctProfile<S> ds(a,widths[t%widths.size()]);\n      \
    \  int previous=0;\n        for(int q=0;q<790;++q) {\n            if(n && q%2==0)\
    \ {\n                int i=(pick(n)+previous)%n;\n                auto x=q%6==0?a[i]:val();\n\
    \                assert(ds.set(i,x)==(a[i]!=x));\n                assert(ds.get(i)==x);\n\
    \                a[i]=x;\n            }\n            int l=(pick(n+1)+previous)%(n+1),r=pick(n+1);\n\
    \            if(r<l) std::swap(l,r);\n            const auto ref=brute(a,l,r);\n\
    \            assert(ds.query(l,r)==ref && ds.distinct(l,r)==ref.distinct);\n \
    \           previous=ref.singletons;\n        }\n    }\n}\nvoid exhaustive() {\n\
    \    for(int c=0;c<729;++c) {\n        std::vector<int> a(6);\n        for(int\
    \ i=0,x=c;i<6;++i,x/=3) a[i]=x%3;\n        const OnlineRangeDistinctProfile<int>\
    \ start(a,c%5+1);\n        for(int i=0;i<6;++i) for(int k=0;k<3;++k) {\n     \
    \       auto ds=start;\n            auto x=a;\n            ds.set(i,k);\n    \
    \        x[i]=k;\n            for(int l=0;l<=6;++l) for(int r=l;r<=6;++r)\n  \
    \              assert(ds.query(l,r)==brute(x,l,r));\n        }\n    }\n}\nvoid\
    \ limits() {\n    using D=OnlineRangeDistinctProfile<int>;\n    constexpr int\
    \ n=220000;\n    std::vector<int> a(n);\n    std::iota(a.begin(),a.end(),0);\n\
    \    D ds(a);\n    assert((ds.query(0,n)==D::Stats{n,n,0}));\n    for(int i=2;i<n;i+=2)\
    \ ds.set(i,0);\n    assert((ds.query(0,n)==D::Stats{n/2+1,n/2,1}));\n    assert((ds.query(n-3,n)==D::Stats{3,3,0}));\n\
    \    for(int i=0;i<n;i+=2) ds.set(i,i);\n    assert((ds.query(0,n)==D::Stats{n,n,0}));\n\
    \    const std::vector<std::string> labels{\"a\",\"ab\",\"x\",\"zzz\",\"yy\",\"\
    abc\"};\n    auto compare=[](const auto& a,const auto& b){return a.size()<b.size();};\n\
    \    using C=OnlineRangeDistinctProfile<std::string,decltype(compare)>;\n    C\
    \ eq(labels,1,compare);\n    assert((eq.query(0,6)==C::Stats{3,0,3}));\n    assert(!eq.set(0,\"\
    z\") && eq.set(0,\"zz\"));\n    assert((eq.query(0,6)==C::Stats{3,1,2}));\n  \
    \  bool bad=false;\n    try { (void)eq.query(-1,3); } catch(const std::out_of_range&)\
    \ { bad=true; }\n    assert(bad);\n}\nint main(){ random_model(); exhaustive();\
    \ limits(); }\n"
  code: "#include \"../daily/data-structure/OnlineRangeDistinctProfile.hpp\"\n#include\
    \ <algorithm>\n#include <array>\n#include <cassert>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <numeric>\n#include <random>\n#include <stdexcept>\n\
    #include <string>\n#include <vector>\n\nusing eez::daily::OnlineRangeDistinctProfile;\n\
    using S=std::int64_t;\nstd::mt19937_64 rng(270897);\nint pick(int n) { return\
    \ static_cast<int>(rng()%n); }\n\ntemplate<class T>\nauto brute(const std::vector<T>&\
    \ a,int l,int r) {\n    std::map<T,int> counts;\n    for (int i=l;i<r;++i) ++counts[a[i]];\n\
    \    int single=0;\n    for(auto [key,n]:counts) single+=n==1;\n    const auto\
    \ n=static_cast<int>(counts.size());\n    return typename OnlineRangeDistinctProfile<T>::Stats{n,single,n-single};\n\
    }\nvoid random_model() {\n    for(int t=0;t<460;++t) {\n        const int n=pick(210);\n\
    \        std::vector<S> a(n);\n        auto val=[&]() -> S {\n            int\
    \ x=pick(25);\n            if(x==0) return std::numeric_limits<S>::min();\n  \
    \          if(x==1) return std::numeric_limits<S>::max();\n            if(x<=4)\
    \ return static_cast<S>(rng());\n            return x-15;\n        };\n      \
    \  for(auto& v:a) v=val();\n        const std::array<int,7> widths{0,1,2,9,41,400,std::numeric_limits<int>::max()};\n\
    \        OnlineRangeDistinctProfile<S> ds(a,widths[t%widths.size()]);\n      \
    \  int previous=0;\n        for(int q=0;q<790;++q) {\n            if(n && q%2==0)\
    \ {\n                int i=(pick(n)+previous)%n;\n                auto x=q%6==0?a[i]:val();\n\
    \                assert(ds.set(i,x)==(a[i]!=x));\n                assert(ds.get(i)==x);\n\
    \                a[i]=x;\n            }\n            int l=(pick(n+1)+previous)%(n+1),r=pick(n+1);\n\
    \            if(r<l) std::swap(l,r);\n            const auto ref=brute(a,l,r);\n\
    \            assert(ds.query(l,r)==ref && ds.distinct(l,r)==ref.distinct);\n \
    \           previous=ref.singletons;\n        }\n    }\n}\nvoid exhaustive() {\n\
    \    for(int c=0;c<729;++c) {\n        std::vector<int> a(6);\n        for(int\
    \ i=0,x=c;i<6;++i,x/=3) a[i]=x%3;\n        const OnlineRangeDistinctProfile<int>\
    \ start(a,c%5+1);\n        for(int i=0;i<6;++i) for(int k=0;k<3;++k) {\n     \
    \       auto ds=start;\n            auto x=a;\n            ds.set(i,k);\n    \
    \        x[i]=k;\n            for(int l=0;l<=6;++l) for(int r=l;r<=6;++r)\n  \
    \              assert(ds.query(l,r)==brute(x,l,r));\n        }\n    }\n}\nvoid\
    \ limits() {\n    using D=OnlineRangeDistinctProfile<int>;\n    constexpr int\
    \ n=220000;\n    std::vector<int> a(n);\n    std::iota(a.begin(),a.end(),0);\n\
    \    D ds(a);\n    assert((ds.query(0,n)==D::Stats{n,n,0}));\n    for(int i=2;i<n;i+=2)\
    \ ds.set(i,0);\n    assert((ds.query(0,n)==D::Stats{n/2+1,n/2,1}));\n    assert((ds.query(n-3,n)==D::Stats{3,3,0}));\n\
    \    for(int i=0;i<n;i+=2) ds.set(i,i);\n    assert((ds.query(0,n)==D::Stats{n,n,0}));\n\
    \    const std::vector<std::string> labels{\"a\",\"ab\",\"x\",\"zzz\",\"yy\",\"\
    abc\"};\n    auto compare=[](const auto& a,const auto& b){return a.size()<b.size();};\n\
    \    using C=OnlineRangeDistinctProfile<std::string,decltype(compare)>;\n    C\
    \ eq(labels,1,compare);\n    assert((eq.query(0,6)==C::Stats{3,0,3}));\n    assert(!eq.set(0,\"\
    z\") && eq.set(0,\"zz\"));\n    assert((eq.query(0,6)==C::Stats{3,1,2}));\n  \
    \  bool bad=false;\n    try { (void)eq.query(-1,3); } catch(const std::out_of_range&)\
    \ { bad=true; }\n    assert(bad);\n}\nint main(){ random_model(); exhaustive();\
    \ limits(); }\n"
  dependsOn:
  - daily/data-structure/OnlineRangeDistinctProfile.hpp
  isVerificationFile: false
  path: tests/daily_online_range_distinct_profile.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_online_range_distinct_profile.cpp
layout: document
redirect_from:
- /library/tests/daily_online_range_distinct_profile.cpp
- /library/tests/daily_online_range_distinct_profile.cpp.html
title: tests/daily_online_range_distinct_profile.cpp
---
