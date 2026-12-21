---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/PairXorOrder.hpp
    title: "\u5168\u4F4D\u7F6E\u30DA\u30A2\u306E XOR \u306E\u9806\u4F4D\u30FB\u7D44\
      \u6570\u30FB\u7AEF\u70B9"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/PairXorOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairXorOrder.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Order statistics on XORs of unordered pairs of distinct input positions.\n\
    template<std::unsigned_integral UInt=std::uint64_t>\nrequires (!std::same_as<UInt,bool>\
    \ && std::numeric_limits<UInt>::digits<=64)\nclass PairXorOrder {\n    using I=std::size_t;\n\
    public:\n    using Count=std::uint64_t;\n    struct Witness {\n        UInt xor_value;\n\
    \        I first,second;\n        bool operator==(const Witness&) const=default;\n\
    \    };\nprivate:\n    struct Node {\n        UInt first=0,bit=0;\n        I l=0,r=0,left=0,right=0;\n\
    \    };\n    struct Pair { I a,b; };\n    struct Selection { UInt value=0; Count\
    \ rank=0; std::vector<Pair> groups; };\n    std::vector<std::pair<UInt,I>> sorted_;\n\
    \    std::vector<Node> nodes_{Node{}};\n    I root_=0;\n\n    static Count unordered_pairs(Count\
    \ n) { return n?n*(n-1)/2:0; }\n    I build(I l,I r) {\n        auto first=sorted_[l].first;\n\
    \        auto bit=std::bit_floor(static_cast<UInt>(first^sorted_[r-1].first));\n\
    \        const I p=nodes_.size();\n        nodes_.push_back({first,bit,l,r,0,0});\n\
    \        if (bit) {\n            auto it=std::partition_point(sorted_.begin()+l,sorted_.begin()+r,[&](auto\
    \ v) { return !(v.first&bit); });\n            const auto mid=static_cast<I>(it-sorted_.begin());\n\
    \            const auto a=build(l,mid),b=build(mid,r);\n            nodes_[p].left=a;\n\
    \            nodes_[p].right=b;\n        }\n        return p;\n    }\n    Count\
    \ count(I a) const { return nodes_[a].r-nodes_[a].l; }\n    Count mass(Pair p)\
    \ const {\n        return p.a==p.b?unordered_pairs(count(p.a)):count(p.a)*count(p.b);\n\
    \    }\n    std::pair<I,I> split(I a,UInt bit) const {\n        const auto& n=nodes_[a];\n\
    \        if (n.bit==bit) return {n.left,n.right};\n        return n.first&bit?std::pair{I{0},a}:std::pair{a,I{0}};\n\
    \    }\n    template<class Emit>\n    void expand(const std::vector<Pair>& a,UInt\
    \ bit,bool one,Emit emit) const {\n        for (const auto p:a) {\n          \
    \  const auto [a0,a1]=split(p.a,bit);\n            const auto [b0,b1]=split(p.b,bit);\n\
    \            auto send=[&](I x,I y) {\n                if (x && y && (x!=y ||\
    \ count(x)>1)) emit(Pair{x,y});\n            };\n            if (!one) { send(a0,b0);\
    \ send(a1,b1); }\n            else { send(a0,b1); if (p.a!=p.b) send(a1,b0); }\n\
    \        }\n    }\n    Count zeros(const std::vector<Pair>& groups,UInt bit) const\
    \ {\n        Count sum=0;\n        expand(groups,bit,false,[&](Pair p){sum+=mass(p);});\n\
    \        return sum;\n    }\n    void proceed(std::vector<Pair>& groups,std::vector<Pair>&\
    \ next,UInt bit,bool one) const {\n        next.clear();\n        expand(groups,bit,one,[&](Pair\
    \ p){next.push_back(p);});\n        groups.swap(next);\n    }\n    Selection select(Count\
    \ k) const {\n        Selection out{0,k,{{root_,root_}}};\n        std::vector<Pair>\
    \ next;\n        for (auto bit=nodes_[root_].bit;bit;bit=static_cast<UInt>(bit>>1))\
    \ {\n            const auto z=zeros(out.groups,bit);\n            const bool one=out.rank>=z;\n\
    \            if (one) { out.value|=bit; out.rank-=z; }\n            proceed(out.groups,next,bit,one);\n\
    \        }\n        return out;\n    }\npublic:\n    explicit PairXorOrder(std::span<const\
    \ UInt> values) {\n        if (values.size()>std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"pair XOR array size\");\n        sorted_.reserve(values.size());\n\
    \        for (I i=0;i<values.size();++i) sorted_.emplace_back(values[i],i);\n\
    \        std::sort(sorted_.begin(),sorted_.end());\n        if (!sorted_.empty())\
    \ root_=build(0,sorted_.size());\n    }\n    Count size() const { return unordered_pairs(sorted_.size());\
    \ }\n    Count count_below(UInt x) const {\n        if (!x || !size()) return\
    \ 0;\n        const auto top=nodes_[root_].bit;\n        if (std::bit_floor(x)>top)\
    \ return size();\n        std::vector<Pair> groups{{root_,root_}},next;\n    \
    \    Count ans=0;\n        for (auto bit=top;bit && !groups.empty();bit=static_cast<UInt>(bit>>1))\
    \ {\n            const bool one=(x&bit)!=0;\n            if (one) ans+=zeros(groups,bit);\n\
    \            proceed(groups,next,bit,one);\n        }\n        return ans;\n \
    \   }\n    Count count_at_most(UInt x) const {\n        return x==std::numeric_limits<UInt>::max()?size():count_below(static_cast<UInt>(x+1));\n\
    \    }\n    Count count_between(UInt l,UInt r) const { return l<=r?count_at_most(r)-count_below(l):0;\
    \ }\n    std::optional<UInt> kth(Count k) const {\n        if (k>=size()) return\
    \ std::nullopt;\n        return select(k).value;\n    }\n    // Ties: operand\
    \ values lexicographically, then original IDs in the\n    // corresponding operand\
    \ order (ascending IDs for equal operands).\n    std::optional<Witness> kth_pair(Count\
    \ k) const {\n        if (k>=size()) return std::nullopt;\n        auto out=select(k);\n\
    \        k=out.rank;\n        for (const auto p:out.groups) {\n            const\
    \ auto m=mass(p);\n            if (k>=m) { k-=m; continue; }\n            const\
    \ auto a=nodes_[p.a].l,b=nodes_[p.b].l;\n            if (p.a!=p.b) {\n       \
    \         const auto right=count(p.b);\n                return Witness{out.value,sorted_[a+k/right].second,sorted_[b+k%right].second};\n\
    \            }\n            const auto n=count(p.a);\n            auto before=[&](Count\
    \ i) { return m-unordered_pairs(n-i); };\n            Count l=0,r=n-1;\n     \
    \       while (r-l>1) {\n                const auto i=l+(r-l)/2;\n           \
    \     if (before(i)<=k) l=i; else r=i;\n            }\n            return Witness{out.value,sorted_[a+l].second,sorted_[a+l+1+k-before(l)].second};\n\
    \        }\n        return std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n\
    #line 3 \"tests/daily_pair_xor_order.cpp\"\n#include <cassert>\n#line 6 \"tests/daily_pair_xor_order.cpp\"\
    \n#include <random>\n#include <tuple>\n#line 9 \"tests/daily_pair_xor_order.cpp\"\
    \n\nusing eez::daily::PairXorOrder;\nusing U=std::uint64_t;\nstd::mt19937_64 rng(914943);\n\
    int pick(int n) { return static_cast<int>(rng()%n); }\n\ntemplate<class X>\nauto\
    \ pairs(const std::vector<X>& a) {\n    using W=typename PairXorOrder<X>::Witness;\n\
    \    std::vector<W> out;\n    for(std::size_t i=0;i<a.size();++i) for(std::size_t\
    \ j=i+1;j<a.size();++j) {\n        const auto x=static_cast<X>(a[i]^a[j]);\n \
    \       if(a[i]<=a[j]) out.push_back({x,i,j});\n        else out.push_back({x,j,i});\n\
    \    }\n    std::sort(out.begin(),out.end(),[&](W x,W y) {\n        return std::tie(x.xor_value,a[x.first],a[x.second],x.first,x.second)<\n\
    \               std::tie(y.xor_value,a[y.first],a[y.second],y.first,y.second);\n\
    \    });\n    return out;\n}\nvoid exhaustive() {\n    using X=unsigned char;\n\
    \    for(int code=0;code<4096;++code) {\n        std::vector<X> a(6);\n      \
    \  for(int i=0,j=code;i<6;++i,j/=4) a[i]=j%4;\n        PairXorOrder<X> ds(a);\n\
    \        const auto ref=pairs(a);\n        assert(ds.size()==ref.size() && !ds.kth(ds.size())\
    \ && !ds.kth_pair(ds.size()));\n        for(std::size_t k=0;k<ref.size();++k)\
    \ {\n            assert(ds.kth(k)==ref[k].xor_value);\n            assert(ds.kth_pair(k)==ref[k]);\n\
    \        }\n        for(int x=0;x<6;++x) {\n            const auto lt=std::count_if(ref.begin(),ref.end(),[&](auto\
    \ p){return p.xor_value<x;});\n            const auto le=std::count_if(ref.begin(),ref.end(),[&](auto\
    \ p){return p.xor_value<=x;});\n            assert(ds.count_below(x)==static_cast<U>(lt));\n\
    \            assert(ds.count_at_most(x)==static_cast<U>(le));\n        }\n   \
    \ }\n}\nvoid randomized() {\n    constexpr U max=std::numeric_limits<U>::max();\n\
    \    for(int t=0;t<950;++t) {\n        std::vector<U> a(pick(105));\n        auto\
    \ val=[&]() {\n            int k=pick(10);\n            if(k==0) return U{0};\n\
    \            if(k==1) return max;\n            if(k==2) return U{1}<<pick(64);\n\
    \            if(k==3) return U{1}<<63;\n            if(k<=5) return rng();\n \
    \           return U(pick(300))^((t%2)?(U{1}<<63):U{0});\n        };\n       \
    \ for(auto& x:a) x=val();\n        PairXorOrder<U> ds(a);\n        const auto\
    \ ref=pairs(a);\n        assert(ds.size()==ref.size() && !ds.kth(ds.size()) &&\
    \ !ds.kth_pair(ds.size()));\n        for(int q=0;q<120;++q) {\n            const\
    \ U x=q%2==0 && !ref.empty()?ref[pick(ref.size())].xor_value:val();\n        \
    \    const U y=val();\n            U before=0,through=0,in=0;\n            for(auto\
    \ w:ref) {\n                before+=w.xor_value<x; through+=w.xor_value<=x;\n\
    \                in+=(x<=w.xor_value && w.xor_value<=y);\n            }\n    \
    \        assert(ds.count_below(x)==before && ds.count_at_most(x)==through && ds.count_between(x,y)==in);\n\
    \            if(!ref.empty()) {\n                int k=pick(ref.size());\n   \
    \             assert(ds.kth(k)==ref[k].xor_value && ds.kth_pair(k)==ref[k]);\n\
    \            }\n        }\n    }\n}\nvoid edges() {\n    constexpr U max=std::numeric_limits<U>::max();\n\
    \    const std::vector<U> b{0,max,max,0};\n    PairXorOrder<U> ds(b);\n    assert(ds.count_below(max)==2\
    \ && ds.count_at_most(max)==6);\n    assert((ds.kth_pair(5)==PairXorOrder<U>::Witness{max,3,2}));\n\
    \    constexpr U n=250000;\n    const std::vector<U> flat(n,max);\n    PairXorOrder<U>\
    \ same(flat);\n    const U count=n*(n-1)/2;\n    assert(same.count_at_most(0)==count\
    \ && same.count_below(0)==0);\n    assert((same.kth_pair(count-1)==PairXorOrder<U>::Witness{0,n-2,n-1}));\n\
    \    std::vector<U> chaos(200000);\n    for(auto& x:chaos) x=rng();\n    PairXorOrder<U>\
    \ big(chaos);\n    const auto k=big.size()/2;\n    const auto witness=big.kth_pair(k);\n\
    \    assert(witness && witness->first!=witness->second);\n    assert((chaos[witness->first]^chaos[witness->second])==witness->xor_value);\n\
    \    assert(chaos[witness->first]<=chaos[witness->second]);\n    assert(big.count_below(witness->xor_value)<=k\
    \ && k<big.count_at_most(witness->xor_value));\n}\nint main(){ exhaustive(); randomized();\
    \ edges(); }\n"
  code: "#include \"../daily/algorithm/PairXorOrder.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <random>\n\
    #include <tuple>\n#include <vector>\n\nusing eez::daily::PairXorOrder;\nusing\
    \ U=std::uint64_t;\nstd::mt19937_64 rng(914943);\nint pick(int n) { return static_cast<int>(rng()%n);\
    \ }\n\ntemplate<class X>\nauto pairs(const std::vector<X>& a) {\n    using W=typename\
    \ PairXorOrder<X>::Witness;\n    std::vector<W> out;\n    for(std::size_t i=0;i<a.size();++i)\
    \ for(std::size_t j=i+1;j<a.size();++j) {\n        const auto x=static_cast<X>(a[i]^a[j]);\n\
    \        if(a[i]<=a[j]) out.push_back({x,i,j});\n        else out.push_back({x,j,i});\n\
    \    }\n    std::sort(out.begin(),out.end(),[&](W x,W y) {\n        return std::tie(x.xor_value,a[x.first],a[x.second],x.first,x.second)<\n\
    \               std::tie(y.xor_value,a[y.first],a[y.second],y.first,y.second);\n\
    \    });\n    return out;\n}\nvoid exhaustive() {\n    using X=unsigned char;\n\
    \    for(int code=0;code<4096;++code) {\n        std::vector<X> a(6);\n      \
    \  for(int i=0,j=code;i<6;++i,j/=4) a[i]=j%4;\n        PairXorOrder<X> ds(a);\n\
    \        const auto ref=pairs(a);\n        assert(ds.size()==ref.size() && !ds.kth(ds.size())\
    \ && !ds.kth_pair(ds.size()));\n        for(std::size_t k=0;k<ref.size();++k)\
    \ {\n            assert(ds.kth(k)==ref[k].xor_value);\n            assert(ds.kth_pair(k)==ref[k]);\n\
    \        }\n        for(int x=0;x<6;++x) {\n            const auto lt=std::count_if(ref.begin(),ref.end(),[&](auto\
    \ p){return p.xor_value<x;});\n            const auto le=std::count_if(ref.begin(),ref.end(),[&](auto\
    \ p){return p.xor_value<=x;});\n            assert(ds.count_below(x)==static_cast<U>(lt));\n\
    \            assert(ds.count_at_most(x)==static_cast<U>(le));\n        }\n   \
    \ }\n}\nvoid randomized() {\n    constexpr U max=std::numeric_limits<U>::max();\n\
    \    for(int t=0;t<950;++t) {\n        std::vector<U> a(pick(105));\n        auto\
    \ val=[&]() {\n            int k=pick(10);\n            if(k==0) return U{0};\n\
    \            if(k==1) return max;\n            if(k==2) return U{1}<<pick(64);\n\
    \            if(k==3) return U{1}<<63;\n            if(k<=5) return rng();\n \
    \           return U(pick(300))^((t%2)?(U{1}<<63):U{0});\n        };\n       \
    \ for(auto& x:a) x=val();\n        PairXorOrder<U> ds(a);\n        const auto\
    \ ref=pairs(a);\n        assert(ds.size()==ref.size() && !ds.kth(ds.size()) &&\
    \ !ds.kth_pair(ds.size()));\n        for(int q=0;q<120;++q) {\n            const\
    \ U x=q%2==0 && !ref.empty()?ref[pick(ref.size())].xor_value:val();\n        \
    \    const U y=val();\n            U before=0,through=0,in=0;\n            for(auto\
    \ w:ref) {\n                before+=w.xor_value<x; through+=w.xor_value<=x;\n\
    \                in+=(x<=w.xor_value && w.xor_value<=y);\n            }\n    \
    \        assert(ds.count_below(x)==before && ds.count_at_most(x)==through && ds.count_between(x,y)==in);\n\
    \            if(!ref.empty()) {\n                int k=pick(ref.size());\n   \
    \             assert(ds.kth(k)==ref[k].xor_value && ds.kth_pair(k)==ref[k]);\n\
    \            }\n        }\n    }\n}\nvoid edges() {\n    constexpr U max=std::numeric_limits<U>::max();\n\
    \    const std::vector<U> b{0,max,max,0};\n    PairXorOrder<U> ds(b);\n    assert(ds.count_below(max)==2\
    \ && ds.count_at_most(max)==6);\n    assert((ds.kth_pair(5)==PairXorOrder<U>::Witness{max,3,2}));\n\
    \    constexpr U n=250000;\n    const std::vector<U> flat(n,max);\n    PairXorOrder<U>\
    \ same(flat);\n    const U count=n*(n-1)/2;\n    assert(same.count_at_most(0)==count\
    \ && same.count_below(0)==0);\n    assert((same.kth_pair(count-1)==PairXorOrder<U>::Witness{0,n-2,n-1}));\n\
    \    std::vector<U> chaos(200000);\n    for(auto& x:chaos) x=rng();\n    PairXorOrder<U>\
    \ big(chaos);\n    const auto k=big.size()/2;\n    const auto witness=big.kth_pair(k);\n\
    \    assert(witness && witness->first!=witness->second);\n    assert((chaos[witness->first]^chaos[witness->second])==witness->xor_value);\n\
    \    assert(chaos[witness->first]<=chaos[witness->second]);\n    assert(big.count_below(witness->xor_value)<=k\
    \ && k<big.count_at_most(witness->xor_value));\n}\nint main(){ exhaustive(); randomized();\
    \ edges(); }\n"
  dependsOn:
  - daily/algorithm/PairXorOrder.hpp
  isVerificationFile: false
  path: tests/daily_pair_xor_order.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_pair_xor_order.cpp
layout: document
redirect_from:
- /library/tests/daily_pair_xor_order.cpp
- /library/tests/daily_pair_xor_order.cpp.html
title: tests/daily_pair_xor_order.cpp
---
