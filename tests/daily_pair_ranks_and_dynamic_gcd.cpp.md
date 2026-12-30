---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SortedPairSumIndex.hpp
    title: "\u4E8C\u5217\u304B\u3089\u4E00\u3064\u305A\u3064\u9078\u3076\u548C\u306E\
      \u9806\u4F4D\u3068\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/detail/SignedPrefixSum.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u7D2F\u7A4D\u548C\u306E\u5185\u90E8\u88DC\u52A9"
  - icon: ':warning:'
    path: daily/data-structure/DynamicGcdSubarrays.hpp
    title: "\u70B9\u4EE3\u5165\u4ED8\u304D\u30FBGCD \u304C\u6307\u5B9A\u5024\u306E\
      \u9023\u7D9A\u533A\u9593\u306E\u500B\u6570\u3068\u6700\u9577\u9577"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/SortedPairSumIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SortedPairSumIndex.hpp.html\n\
    #line 2 \"daily/algorithm/detail/SignedPrefixSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/SignedPrefixSum.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily::signed_prefix_detail {\nusing I = std::int64_t;\n\
    constexpr I lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();\n\
    \ninline I checked_add(I x, I y) {\n    if ((y > 0 && x > hi - y) || (y < 0 &&\
    \ x < lo - y))\n        throw std::overflow_error(\"signed prefix sum\");\n  \
    \  return x + y;\n}\n\n// Compares x-y to k without forming a potentially overflowing\
    \ difference.\ninline bool difference_less(I x, I y, I k) {\n    if (y > 0 &&\
    \ x < lo + y) return true;\n    if (y < 0 && x > hi + y) return false;\n    return\
    \ x - y < k;\n}\ninline bool difference_greater(I x, I y, I k) {\n    if (y >\
    \ 0 && x < lo + y) return false;\n    if (y < 0 && x > hi + y) return true;\n\
    \    return x - y > k;\n}\ninline I checked_difference(I x, I y) {\n    if ((y\
    \ > 0 && x < lo + y) || (y < 0 && x > hi + y))\n        throw std::overflow_error(\"\
    signed subarray sum\");\n    return x - y;\n}\ninline std::vector<I> prefix(std::span<const\
    \ I> a) {\n    std::vector<I> p{0};\n    for (auto x : a) p.push_back(checked_add(p.back(),\
    \ x));\n    return p;\n}\n} // namespace eez::daily::signed_prefix_detail\n#line\
    \ 4 \"daily/algorithm/SortedPairSumIndex.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#line 8 \"daily/algorithm/SortedPairSumIndex.hpp\"\n#include <numeric>\n\
    #include <optional>\n#line 12 \"daily/algorithm/SortedPairSumIndex.hpp\"\n#include\
    \ <utility>\n#line 14 \"daily/algorithm/SortedPairSumIndex.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass SortedPairSumIndex {\npublic:\n    using Value=std::int64_t;\n\
    \    using Count=std::uint64_t;\n    struct Pair { Value sum; std::size_t first,second;\
    \ bool operator==(const Pair&) const=default; };\nprivate:\n    std::vector<Value>\
    \ original_,a_;\n    std::vector<std::pair<Value,std::size_t>> b_;\n    Count\
    \ size_=0;\n    Value min_=0,max_=0;\n\n    Count count(Value x,bool strict) const\
    \ {\n        if (!size_ || x<min_ || (strict && x==min_)) return 0;\n        if\
    \ (x>max_ || (!strict && x==max_)) return size_;\n        auto j=b_.size();\n\
    \        Count ans=0;\n        for (auto y:a_) {\n            while (j) {\n  \
    \              const Value sum=y+b_[j-1].first;\n                if (strict?sum<x:sum<=x)\
    \ break;\n                --j;\n            }\n            if (!j) break;\n  \
    \          ans+=j;\n        }\n        return ans;\n    }\npublic:\n    SortedPairSumIndex(std::span<const\
    \ Value> a,std::span<const Value> b) {\n        if (a.empty() || b.empty()) return;\n\
    \        if (!std::in_range<Count>(a.size()) || b.size()>std::numeric_limits<Count>::max()/Count(a.size()))\n\
    \            throw std::length_error(\"pair sum multiplicity\");\n        auto\
    \ [al,ar]=std::minmax_element(a.begin(),a.end());\n        auto [bl,br]=std::minmax_element(b.begin(),b.end());\n\
    \        min_=signed_prefix_detail::checked_add(*al,*bl);\n        max_=signed_prefix_detail::checked_add(*ar,*br);\n\
    \        original_.assign(a.begin(),a.end());\n        a_=original_;\n       \
    \ std::sort(a_.begin(),a_.end());\n        b_.reserve(b.size());\n        for\
    \ (std::size_t j=0;j<b.size();++j) b_.emplace_back(b[j],j);\n        std::sort(b_.begin(),b_.end());\n\
    \        size_=Count(a.size())*Count(b.size());\n    }\n    Count size() const\
    \ { return size_; }\n    Count count_below(Value x) const { return count(x,true);\
    \ }\n    Count count_at_most(Value x) const { return count(x,false); }\n    Count\
    \ count_between(Value lo,Value hi) const {\n        return lo>hi?0:count_at_most(hi)-count_below(lo);\n\
    \    }\n    std::optional<Value> kth(Count k) const {\n        if (k>=size_) return\
    \ std::nullopt;\n        auto lo=min_,hi=max_;\n        while (lo<hi) {\n    \
    \        const auto m=std::midpoint(lo,hi);\n            if (count_at_most(m)>k)\
    \ hi=m;\n            else lo=m+1;\n        }\n        return lo;\n    }\n    //\
    \ Lexicographic original-position order breaks equal-sum ties.\n    std::optional<Pair>\
    \ kth_pair(Count k) const {\n        const auto x=kth(k);\n        if (!x) return\
    \ std::nullopt;\n        k-=count_below(*x);\n        for (std::size_t i=0;i<original_.size();++i)\
    \ {\n            const auto y=original_[i];\n            auto lo=std::lower_bound(b_.begin(),b_.end(),*x,[&](const\
    \ auto& p,Value v){return y+p.first<v;});\n            if (lo==b_.end() || y+lo->first!=*x)\
    \ continue;\n            auto hi=std::upper_bound(lo,b_.end(),*x,[&](Value v,const\
    \ auto& p){return v<y+p.first;});\n            const auto block=hi-lo;\n     \
    \       if (k<static_cast<Count>(block))\n                return Pair{*x,i,lo[static_cast<decltype(hi-lo)>(k)].second};\n\
    \            k-=block;\n        }\n        return std::nullopt;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 2 \"daily/data-structure/DynamicGcdSubarrays.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicGcdSubarrays.hpp.html\n\
    #line 12 \"daily/data-structure/DynamicGcdSubarrays.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Nonempty subarrays whose GCD equals one fixed target.\nclass DynamicGcdSubarrays\
    \ {\npublic:\n    using Value=std::uint64_t;\n    struct Stats { std::uint64_t\
    \ count=0; std::size_t longest=0; bool operator==(const Stats&) const=default;\
    \ };\nprivate:\n    struct Bucket { Value gcd; std::size_t count; };\n    struct\
    \ Node {\n        std::vector<Bucket> pre,suf;\n        bool all=true;\n     \
    \   Value whole=0;\n        Stats stats{};\n    };\n    Value target_;\n    std::size_t\
    \ n_,base_=1;\n    std::vector<Node> tree_;\n\n    static void push(std::vector<Bucket>&\
    \ runs,Value x,std::size_t count) {\n        if (!runs.empty() && runs.back().gcd==x)\
    \ runs.back().count+=count;\n        else runs.push_back({x,count});\n    }\n\
    \    Node leaf(Value x) const {\n        Node out;\n        if (target_?x%target_!=0:x!=0)\
    \ { out.all=false; return out; }\n        const Value v=target_?x/target_:0;\n\
    \        out.pre.push_back({v,1});\n        out.suf.push_back({v,1});\n      \
    \  out.whole=v;\n        if (v==wanted()) out.stats={1,1};\n        return out;\n\
    \    }\n    Value wanted() const { return target_?1:0; }\n\n    Node merge(const\
    \ Node& a,const Node& b) const {\n        Node out;\n        out.stats={a.stats.count+b.stats.count,std::max(a.stats.longest,b.stats.longest)};\n\
    \        std::size_t x=0;\n        for (const auto& left:a.suf) {\n          \
    \  x+=left.count;\n            std::size_t y=0;\n            for (const auto&\
    \ right:b.pre) {\n                y+=right.count;\n                if (std::gcd(left.gcd,right.gcd)!=wanted())\
    \ continue;\n                out.stats.count+=std::uint64_t(left.count)*right.count;\n\
    \                out.stats.longest=std::max(out.stats.longest,x+y);\n        \
    \    }\n        }\n        out.all=a.all && b.all;\n        if (out.all) out.whole=std::gcd(a.whole,b.whole);\n\
    \        out.pre=a.pre;\n        out.suf=b.suf;\n        if (a.all)\n        \
    \    for (const auto& e:b.pre) push(out.pre,std::gcd(a.whole,e.gcd),e.count);\n\
    \        if (b.all)\n            for (const auto& e:a.suf) push(out.suf,std::gcd(b.whole,e.gcd),e.count);\n\
    \        return out;\n    }\npublic:\n    explicit DynamicGcdSubarrays(std::span<const\
    \ Value> values,Value target)\n        :target_(target),n_(values.size()) {\n\
    \        // n(n+1)/2 is then always representable in uint64_t.\n        if (n_>std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"GCD array length\");\n        while (base_<n_) {\n\
    \            if (base_>tree_.max_size()/2) throw std::length_error(\"GCD array\
    \ length\");\n            base_*=2;\n        }\n        if (base_>tree_.max_size()/2)\
    \ throw std::length_error(\"GCD array length\");\n        tree_.resize(base_*2);\n\
    \        for (std::size_t i=0;i<n_;++i) tree_[base_+i]=leaf(values[i]);\n    \
    \    for (auto p=base_;--p;) tree_[p]=merge(tree_[2*p],tree_[2*p+1]);\n    }\n\
    \    std::size_t size() const { return n_; }\n    Stats all() const { return tree_[1].stats;\
    \ }\n    void set(std::size_t i,Value x) {\n        if (i>=n_) throw std::out_of_range(\"\
    GCD array position\");\n        auto p=base_+i;\n        tree_[p]=leaf(x);\n \
    \       while ((p/=2)!=0) tree_[p]=merge(tree_[2*p],tree_[2*p+1]);\n    }\n  \
    \  Stats query(std::size_t l,std::size_t r) const {\n        if (l>r || r>n_)\
    \ throw std::out_of_range(\"GCD array range\");\n        Node left,right;\n  \
    \      for (l+=base_,r+=base_;l<r;l/=2,r/=2) {\n            if (l%2) left=merge(left,tree_[l++]);\n\
    \            if (r%2) right=merge(tree_[--r],right);\n        }\n        return\
    \ merge(left,right).stats;\n    }\n};\n\n} // namespace eez::daily\n#line 4 \"\
    tests/daily_pair_ranks_and_dynamic_gcd.cpp\"\n#include <cassert>\n#line 8 \"tests/daily_pair_ranks_and_dynamic_gcd.cpp\"\
    \n#include <random>\n#include <tuple>\n#line 11 \"tests/daily_pair_ranks_and_dynamic_gcd.cpp\"\
    \n\nusing namespace eez::daily;\nusing S=std::int64_t;\nusing U=std::uint64_t;\n\
    std::mt19937_64 rng(983892);\nint pick(int n) { return static_cast<int>(rng()%n);\
    \ }\nvoid pairs() {\n    constexpr S lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();\n\
    \    for (int t=0;t<550;++t) {\n        std::vector<S> a(pick(23)),b(pick(26));\n\
    \        for (auto& x:a) x=pick(20)-10;\n        for (auto& y:b) y=pick(20)-10;\n\
    \        SortedPairSumIndex ds(a,b);\n        std::vector<SortedPairSumIndex::Pair>\
    \ ref;\n        for (std::size_t i=0;i<a.size();++i) for (std::size_t j=0;j<b.size();++j)\n\
    \            ref.push_back({a[i]+b[j],i,j});\n        std::sort(ref.begin(),ref.end(),[](auto\
    \ x,auto y){\n            return std::tie(x.sum,x.first,x.second)<std::tie(y.sum,y.first,y.second);\n\
    \        });\n        assert(ds.size()==ref.size() && !ds.kth(ref.size()) && !ds.kth_pair(ref.size()));\n\
    \        for (std::size_t k=0;k<ref.size();++k) {\n            assert(ds.kth_pair(k)==ref[k]\
    \ && ds.kth(k)==ref[k].sum);\n        }\n        for (int q=0;q<90;++q) {\n  \
    \          const auto x=q==0?lo:q==1?hi:pick(90)-45;\n            const auto y=q==2?hi:q==3?lo:pick(90)-45;\n\
    \            U lt=0,le=0,between=0;\n            for(const auto& p:ref) {\n  \
    \              lt+=(p.sum<x);\n                le+=(p.sum<=x);\n             \
    \   between+=(x<=p.sum && p.sum<=y);\n            }\n            assert(ds.count_below(x)==lt\
    \ && ds.count_at_most(x)==le && ds.count_between(x,y)==between);\n        }\n\
    \    }\n    std::vector<S> a{hi,0,lo,hi},b{0};\n    SortedPairSumIndex ds(a,b);\n\
    \    assert(ds.count_below(lo)==0 && ds.count_at_most(lo)==1);\n    assert(ds.count_between(lo,hi)==4\
    \ && ds.kth(2)==hi);\n    assert(ds.kth_pair(3)->first==3 && ds.kth_pair(0)->first==2);\n\
    \    for(auto z:std::vector<S>{-1,1}) {\n        b[0]=z;\n        bool bad=false;\n\
    \        try { SortedPairSumIndex invalid(a,b); } catch(const std::overflow_error&)\
    \ { bad=true; }\n        assert(bad);\n    }\n    const std::vector<S> c(80000,11),d(85000,-20);\n\
    \    SortedPairSumIndex large(c,d);\n    constexpr U k=U{80000}*85000-1;\n   \
    \ assert(large.size()==k+1 && large.kth(k)==-9);\n    assert((large.kth_pair(k)==SortedPairSumIndex::Pair{-9,79999,84999}));\n\
    }\nDynamicGcdSubarrays::Stats brute(const std::vector<U>& a,int l,int r,U target)\
    \ {\n    DynamicGcdSubarrays::Stats out;\n    for(int i=l;i<r;++i) {\n       \
    \ U g=0;\n        for(int j=i;j<r;++j) {\n            g=std::gcd(g,a[j]);\n  \
    \          if(g==target) {\n                ++out.count;\n                out.longest=std::max(out.longest,static_cast<std::size_t>(j-i+1));\n\
    \            }\n        }\n    }\n    return out;\n}\nvoid gcd_subarrays() {\n\
    \    constexpr U max=std::numeric_limits<U>::max();\n    for (int t=0;t<490;++t)\
    \ {\n        int n=pick(95);\n        U target=t%8==0?max:t%4==0?0:1+pick(30);\n\
    \        auto value=[&]() -> U {\n            const int k=pick(13);\n        \
    \    if(k==0) return 0;\n            if(k==1) return max;\n            if(k<=2)\
    \ return U{1}<<pick(64);\n            if(k<=4) return rng();\n            if(k<=10\
    \ && target<1000 && target) return (1+pick(60))*target;\n            return pick(200);\n\
    \        };\n        std::vector<U> a(n);\n        for(auto& x:a) x=value();\n\
    \        DynamicGcdSubarrays ds(a,target);\n        for(int q=0;q<450;++q) {\n\
    \            if(n && q%2==0) {\n                int i=pick(n);\n             \
    \   ds.set(i,a[i]=value());\n            }\n            int l=pick(n+1),r=pick(n+1);\n\
    \            if (l>r) std::swap(l,r);\n            assert(ds.query(l,r)==brute(a,l,r,target));\n\
    \            if (q%30==0) assert(ds.all()==brute(a,0,n,target));\n        }\n\
    \    }\n    std::vector<U> long_run(220000,0);\n    DynamicGcdSubarrays zero(long_run,0);\n\
    \    const U n=long_run.size();\n    assert((zero.all()==DynamicGcdSubarrays::Stats{n*(n+1)/2,n}));\n\
    \    zero.set(n/2,1);\n    const U a=n/2,b=n-a-1;\n    assert((zero.all()==DynamicGcdSubarrays::Stats{a*(a+1)/2+b*(b+1)/2,a}));\n\
    \    std::vector<U> levels;\n    for (int i=0;i<64;++i) levels.push_back(U{1}<<i);\n\
    \    auto more=levels;\n    std::reverse(more.begin(),more.end());\n    levels.insert(levels.end(),more.begin(),more.end());\n\
    \    DynamicGcdSubarrays power(levels,1);\n    assert(power.all()==brute(levels,0,levels.size(),1));\n\
    }\nint main(){ pairs(); gcd_subarrays(); }\n"
  code: "#include \"../daily/algorithm/SortedPairSumIndex.hpp\"\n#include \"../daily/data-structure/DynamicGcdSubarrays.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <random>\n#include <tuple>\n#include <vector>\n\n\
    using namespace eez::daily;\nusing S=std::int64_t;\nusing U=std::uint64_t;\nstd::mt19937_64\
    \ rng(983892);\nint pick(int n) { return static_cast<int>(rng()%n); }\nvoid pairs()\
    \ {\n    constexpr S lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();\n\
    \    for (int t=0;t<550;++t) {\n        std::vector<S> a(pick(23)),b(pick(26));\n\
    \        for (auto& x:a) x=pick(20)-10;\n        for (auto& y:b) y=pick(20)-10;\n\
    \        SortedPairSumIndex ds(a,b);\n        std::vector<SortedPairSumIndex::Pair>\
    \ ref;\n        for (std::size_t i=0;i<a.size();++i) for (std::size_t j=0;j<b.size();++j)\n\
    \            ref.push_back({a[i]+b[j],i,j});\n        std::sort(ref.begin(),ref.end(),[](auto\
    \ x,auto y){\n            return std::tie(x.sum,x.first,x.second)<std::tie(y.sum,y.first,y.second);\n\
    \        });\n        assert(ds.size()==ref.size() && !ds.kth(ref.size()) && !ds.kth_pair(ref.size()));\n\
    \        for (std::size_t k=0;k<ref.size();++k) {\n            assert(ds.kth_pair(k)==ref[k]\
    \ && ds.kth(k)==ref[k].sum);\n        }\n        for (int q=0;q<90;++q) {\n  \
    \          const auto x=q==0?lo:q==1?hi:pick(90)-45;\n            const auto y=q==2?hi:q==3?lo:pick(90)-45;\n\
    \            U lt=0,le=0,between=0;\n            for(const auto& p:ref) {\n  \
    \              lt+=(p.sum<x);\n                le+=(p.sum<=x);\n             \
    \   between+=(x<=p.sum && p.sum<=y);\n            }\n            assert(ds.count_below(x)==lt\
    \ && ds.count_at_most(x)==le && ds.count_between(x,y)==between);\n        }\n\
    \    }\n    std::vector<S> a{hi,0,lo,hi},b{0};\n    SortedPairSumIndex ds(a,b);\n\
    \    assert(ds.count_below(lo)==0 && ds.count_at_most(lo)==1);\n    assert(ds.count_between(lo,hi)==4\
    \ && ds.kth(2)==hi);\n    assert(ds.kth_pair(3)->first==3 && ds.kth_pair(0)->first==2);\n\
    \    for(auto z:std::vector<S>{-1,1}) {\n        b[0]=z;\n        bool bad=false;\n\
    \        try { SortedPairSumIndex invalid(a,b); } catch(const std::overflow_error&)\
    \ { bad=true; }\n        assert(bad);\n    }\n    const std::vector<S> c(80000,11),d(85000,-20);\n\
    \    SortedPairSumIndex large(c,d);\n    constexpr U k=U{80000}*85000-1;\n   \
    \ assert(large.size()==k+1 && large.kth(k)==-9);\n    assert((large.kth_pair(k)==SortedPairSumIndex::Pair{-9,79999,84999}));\n\
    }\nDynamicGcdSubarrays::Stats brute(const std::vector<U>& a,int l,int r,U target)\
    \ {\n    DynamicGcdSubarrays::Stats out;\n    for(int i=l;i<r;++i) {\n       \
    \ U g=0;\n        for(int j=i;j<r;++j) {\n            g=std::gcd(g,a[j]);\n  \
    \          if(g==target) {\n                ++out.count;\n                out.longest=std::max(out.longest,static_cast<std::size_t>(j-i+1));\n\
    \            }\n        }\n    }\n    return out;\n}\nvoid gcd_subarrays() {\n\
    \    constexpr U max=std::numeric_limits<U>::max();\n    for (int t=0;t<490;++t)\
    \ {\n        int n=pick(95);\n        U target=t%8==0?max:t%4==0?0:1+pick(30);\n\
    \        auto value=[&]() -> U {\n            const int k=pick(13);\n        \
    \    if(k==0) return 0;\n            if(k==1) return max;\n            if(k<=2)\
    \ return U{1}<<pick(64);\n            if(k<=4) return rng();\n            if(k<=10\
    \ && target<1000 && target) return (1+pick(60))*target;\n            return pick(200);\n\
    \        };\n        std::vector<U> a(n);\n        for(auto& x:a) x=value();\n\
    \        DynamicGcdSubarrays ds(a,target);\n        for(int q=0;q<450;++q) {\n\
    \            if(n && q%2==0) {\n                int i=pick(n);\n             \
    \   ds.set(i,a[i]=value());\n            }\n            int l=pick(n+1),r=pick(n+1);\n\
    \            if (l>r) std::swap(l,r);\n            assert(ds.query(l,r)==brute(a,l,r,target));\n\
    \            if (q%30==0) assert(ds.all()==brute(a,0,n,target));\n        }\n\
    \    }\n    std::vector<U> long_run(220000,0);\n    DynamicGcdSubarrays zero(long_run,0);\n\
    \    const U n=long_run.size();\n    assert((zero.all()==DynamicGcdSubarrays::Stats{n*(n+1)/2,n}));\n\
    \    zero.set(n/2,1);\n    const U a=n/2,b=n-a-1;\n    assert((zero.all()==DynamicGcdSubarrays::Stats{a*(a+1)/2+b*(b+1)/2,a}));\n\
    \    std::vector<U> levels;\n    for (int i=0;i<64;++i) levels.push_back(U{1}<<i);\n\
    \    auto more=levels;\n    std::reverse(more.begin(),more.end());\n    levels.insert(levels.end(),more.begin(),more.end());\n\
    \    DynamicGcdSubarrays power(levels,1);\n    assert(power.all()==brute(levels,0,levels.size(),1));\n\
    }\nint main(){ pairs(); gcd_subarrays(); }\n"
  dependsOn:
  - daily/algorithm/SortedPairSumIndex.hpp
  - daily/algorithm/detail/SignedPrefixSum.hpp
  - daily/data-structure/DynamicGcdSubarrays.hpp
  isVerificationFile: false
  path: tests/daily_pair_ranks_and_dynamic_gcd.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_pair_ranks_and_dynamic_gcd.cpp
layout: document
redirect_from:
- /library/tests/daily_pair_ranks_and_dynamic_gcd.cpp
- /library/tests/daily_pair_ranks_and_dynamic_gcd.cpp.html
title: tests/daily_pair_ranks_and_dynamic_gcd.cpp
---
