---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicArithmeticSubarrays.hpp
    title: "\u70B9\u4EE3\u5165\u3042\u308A\u306E\u7B49\u5DEE\u90E8\u5206\u914D\u5217\
      \u306E\u500B\u6570\u3068\u6700\u9577\u533A\u9593"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DynamicArithmeticSubarrays.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicArithmeticSubarrays.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace segment_tree_detail\
    \ {\ninline std::size_t leaves(std::size_t n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
    \ / 2);\n    if (n > limit) throw std::length_error(\"segment tree size\");\n\
    \    return std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S,\
    \ class Op>\nclass SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n\
    \    S identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\
    \n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n   \
    \ void check(I l, I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    segment tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op\
    \ op)\n        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
    \          op_(std::move(op)), tree_(2 * base_, identity_) {}\n    SegmentTree(std::vector<S>\
    \ a, S identity, Op op)\n        : SegmentTree(a.size(), std::move(identity),\
    \ std::move(op)) {\n        for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n\
    \        for (I k = base_; --k;) pull(k);\n    }\n\n    I size() const noexcept\
    \ { return n_; }\n    S get(I i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    segment tree index\");\n        return tree_[base_ + i];\n    }\n    void set(I\
    \ i, S value) {\n        if (i >= n_) throw std::out_of_range(\"segment tree index\"\
    );\n        tree_[i += base_] = std::move(value);\n        while (i >>= 1) pull(i);\n\
    \    }\n    S fold(I l, I r) const {\n        check(l, r);\n        S left = identity_,\
    \ right = identity_;\n        for (l += base_, r += base_; l < r; l >>= 1, r >>=\
    \ 1) {\n            if (l & 1) left = op_(left, tree_[l++]);\n            if (r\
    \ & 1) right = op_(tree_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n    S all_fold() const { return tree_[1]; }\n\n    // The predicate accepts\
    \ the identity and is monotone as the range grows.\n    template<class Pred>\n\
    \    I max_right(I l, Pred ok) const {\n        check(l, n_);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"segment tree predicate\");\n        if (l == n_)\
    \ return n_;\n        S acc = identity_;\n        l += base_;\n        do {\n\
    \            while (!(l & 1)) l >>= 1;\n            S value = op_(acc, tree_[l]);\n\
    \            if (!ok(value)) {\n                while (l < base_) {\n        \
    \            l *= 2;\n                    value = op_(acc, tree_[l]);\n      \
    \              if (ok(value)) { acc = std::move(value); ++l; }\n             \
    \   }\n                return l - base_;\n            }\n            acc = std::move(value);\n\
    \            ++l;\n        } while (!std::has_single_bit(l));\n        return\
    \ n_;\n    }\n    template<class Pred>\n    I min_left(I r, Pred ok) const {\n\
    \        check(0, r);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    segment tree predicate\");\n        if (!r) return 0;\n        S acc = identity_;\n\
    \        r += base_;\n        do {\n            --r;\n            while (r > 1\
    \ && (r & 1)) r >>= 1;\n            S value = op_(tree_[r], acc);\n          \
    \  if (!ok(value)) {\n                while (r < base_) {\n                  \
    \  r = 2 * r + 1;\n                    value = op_(tree_[r], acc);\n         \
    \           if (ok(value)) { acc = std::move(value); --r; }\n                }\n\
    \                return r + 1 - base_;\n            }\n            acc = std::move(value);\n\
    \        } while (!std::has_single_bit(r));\n        return 0;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 4 \"daily/data-structure/DynamicArithmeticSubarrays.hpp\"\
    \n#include <algorithm>\n#line 6 \"daily/data-structure/DynamicArithmeticSubarrays.hpp\"\
    \n#include <cstdint>\n#line 8 \"daily/data-structure/DynamicArithmeticSubarrays.hpp\"\
    \n#include <optional>\n#include <span>\n#line 13 \"daily/data-structure/DynamicArithmeticSubarrays.hpp\"\
    \n\nnamespace eez::daily {\n\n// Point replacement; count and find the longest\
    \ nonempty arithmetic\n// subarrays wholly contained in a half-open query interval.\n\
    class DynamicArithmeticSubarrays {\npublic:\n    using Value=std::int64_t;\n \
    \   struct Stats {\n        std::uint64_t count=0;\n        std::optional<std::pair<std::size_t,std::size_t>>\
    \ longest;\n        bool operator==(const Stats&) const=default;\n    };\nprivate:\n\
    \    using N=std::uint32_t;\n    struct Difference {\n        std::uint64_t magnitude=0;\n\
    \        bool negative=false;\n        bool operator==(const Difference&) const=default;\n\
    \    };\n    static Difference difference(Value after,Value before) {\n      \
    \  const auto a=std::uint64_t(after),b=std::uint64_t(before);\n        // Magnitude\
    \ can exceed INT64_MAX. Distinct opposite signs must\n        // not collide even\
    \ if their unsigned low words are equal.\n        return after<before?Difference{b-a,true}:Difference{a-b,false};\n\
    \    }\n    struct Summary {\n        Difference first,last;\n        std::uint64_t\
    \ count=0;\n        N len=0,pre=0,suf=0,best=0,pos=0;\n        void consider(N\
    \ length,N start) {\n            if (length>best || (length==best && start<pos))\
    \ { best=length; pos=start; }\n        }\n    };\n    struct Join {\n        Summary\
    \ operator()(const Summary& a,const Summary& b) const {\n            if (!a.len)\
    \ return b;\n            if (!b.len) return a;\n            Summary c{a.first,b.last,a.count+b.count,a.len+b.len,a.pre,b.suf,a.best,a.pos};\n\
    \            c.consider(b.best,a.len+b.pos);\n            if (a.last==b.first)\
    \ {\n                c.count+=std::uint64_t(a.suf)*b.pre;\n                if\
    \ (a.pre==a.len) c.pre+=b.pre;\n                if (b.suf==b.len) c.suf+=a.suf;\n\
    \                c.consider(a.suf+b.pre,a.len-a.suf);\n            }\n       \
    \     return c;\n        }\n    };\n    static Summary leaf(Value a,Value b) {\n\
    \        auto x=difference(b,a);\n        return {x,x,1,1,1,1,1,0};\n    }\n \
    \   static std::vector<Value> initial(std::span<const Value> a) {\n        if\
    \ (a.size()>std::numeric_limits<N>::max()) throw std::length_error(\"arithmetic\
    \ subarray length\");\n        return {a.begin(),a.end()};\n    }\n    static\
    \ std::vector<Summary> make(std::span<const Value> a) {\n        std::vector<Summary>\
    \ d;\n        if (a.size()>1) d.reserve(a.size()-1);\n        for (std::size_t\
    \ i=1;i<a.size();++i) d.push_back(leaf(a[i-1],a[i]));\n        return d;\n   \
    \ }\n    static Stats stats(const Summary& d,std::size_t l,std::size_t size) {\n\
    \        if (!size) return {};\n        auto i=l+d.pos;\n        return {d.count+size,std::pair{i,i+d.best+1}};\n\
    \    }\n    std::vector<Value> values_;\n    SegmentTree<Summary,Join> tree_;\n\
    public:\n    explicit DynamicArithmeticSubarrays(std::span<const Value> a)\n \
    \       :values_(initial(a)),tree_(make(values_),Summary{},Join{}) {}\n    std::size_t\
    \ size() const { return values_.size(); }\n    Value get(std::size_t i) const\
    \ { return values_.at(i); }\n    void set(std::size_t i,Value x) {\n        auto&\
    \ v=values_.at(i);\n        if (v==x) return;\n        v=x;\n        if (i) tree_.set(i-1,leaf(values_[i-1],x));\n\
    \        if (i+1<size()) tree_.set(i,leaf(x,values_[i+1]));\n    }\n    Stats\
    \ all() const { return stats(tree_.all_fold(),0,size()); }\n    Stats query(std::size_t\
    \ l,std::size_t r) const {\n        if (l>r || r>size()) throw std::out_of_range(\"\
    arithmetic subarray range\");\n        if (l==r) return {};\n        return stats(tree_.fold(l,r-1),l,r-l);\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_dynamic_arithmetic_subarrays.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/daily_dynamic_arithmetic_subarrays.cpp\"\
    \n#include <random>\n#line 8 \"tests/daily_dynamic_arithmetic_subarrays.cpp\"\n\
    \nusing eez::daily::DynamicArithmeticSubarrays;\nusing S=std::int64_t;\nusing\
    \ U=std::uint64_t;\nconstexpr S low=std::numeric_limits<S>::min(),high=std::numeric_limits<S>::max();\n\
    std::mt19937_64 rng(896463);\nint pick(int n) { return static_cast<int>(rng()%n);\
    \ }\n\n// Two-word signed subtraction independent of the header's sign/magnitude\
    \ representation.\nstd::pair<int,U> wide_subtract(S x,S y) {\n    const U a=x,b=y;\n\
    \    return {int(y<0)-int(x<0)-int(a<b),a-b};\n}\nDynamicArithmeticSubarrays::Stats\
    \ brute(const std::vector<S>& a,std::size_t l,std::size_t r) {\n    DynamicArithmeticSubarrays::Stats\
    \ result;\n    std::size_t best=0;\n    for (auto i=l;i<r;++i) {\n        auto\
    \ j=i+1;\n        ++result.count;\n        if (j<r) {\n            const auto\
    \ d=wide_subtract(a[j],a[i]);\n            for (;j<r && wide_subtract(a[j],a[j-1])==d;++j)\
    \ ++result.count;\n        }\n        if (j-i>best) {\n            best=j-i;\n\
    \            result.longest=std::pair{i,j};\n        }\n    }\n    return result;\n\
    }\nvoid random_cases() {\n    for(int t=0;t<680;++t) {\n        const int n=pick(155);\n\
    \        auto value=[&]() -> S {\n            int z=pick(20);\n            if(z==0)\
    \ return low;\n            if(z==1) return high;\n            if(z<=5) return\
    \ static_cast<S>(rng());\n            return z-10;\n        };\n        std::vector<S>\
    \ a(n);\n        for(int i=0;i<n;++i) a[i]=t%4==0?S(i)*2-20:t%4==1?0:value();\n\
    \        DynamicArithmeticSubarrays ds(a);\n        for(int q=0;q<510;++q) {\n\
    \            if(q%3==0 && n) {\n                int i=pick(n);\n             \
    \   ds.set(i,a[i]=value());\n                assert(ds.get(i)==a[i]);\n      \
    \      }\n            int l=pick(n+1),r=pick(n+1);\n            if(l>r) std::swap(l,r);\n\
    \            assert(ds.query(l,r)==brute(a,l,r));\n            if(q%50==0) assert(ds.all()==brute(a,0,n));\n\
    \        }\n    }\n}\nvoid exhaustive() {\n    const std::vector<S> options{low,-1,0,1,high};\n\
    \    for(int c=0;c<3125;++c) {\n        int x=c;\n        std::vector<S> a(5);\n\
    \        for(auto& y:a) { y=options[x%5]; x/=5; }\n        DynamicArithmeticSubarrays\
    \ ds(a);\n        for(int l=0;l<=5;++l) for(int r=l;r<=5;++r) assert(ds.query(l,r)==brute(a,l,r));\n\
    \    }\n}\nvoid edge() {\n    std::vector<S> a{low,0,low,0};\n    DynamicArithmeticSubarrays\
    \ d(a);\n    assert((d.all()==DynamicArithmeticSubarrays::Stats{7,std::pair<std::size_t,std::size_t>{0,2}}));\n\
    \    a={low,-1,high-1};\n    DynamicArithmeticSubarrays huge(a);\n    assert((huge.all()==DynamicArithmeticSubarrays::Stats{6,std::pair<std::size_t,std::size_t>{0,3}}));\n\
    \    a={high,0,-high};\n    DynamicArithmeticSubarrays below(a);\n    assert((below.all()==DynamicArithmeticSubarrays::Stats{6,std::pair<std::size_t,std::size_t>{0,3}}));\n\
    \    a.assign(220000,0);\n    for(std::size_t i=0;i<a.size();++i) a[i]=-3*static_cast<S>(i);\n\
    \    DynamicArithmeticSubarrays big(a);\n    const U n=a.size();\n    assert(big.all().count==n*(n+1)/2);\n\
    \    big.set(n/2,low);\n    assert(big.all().longest && big.all().longest->first==0\
    \ && big.all().longest->second==n/2);\n    assert(big.query(n/2-1,n/2+2).count==5);\n\
    \    big.set(n/2,a[n/2]);\n    assert(big.all().count==n*(n+1)/2);\n}\nvoid published_samples()\
    \ {\n    // Static whole-array projections of AtCoder ABC369 C.\n    const std::vector<S>\
    \ x{3,6,9,3},y{1,1,1,1,1},z{87,42,64,86,72,58,44,30};\n    assert(DynamicArithmeticSubarrays(x).all().count==8);\n\
    \    assert(DynamicArithmeticSubarrays(y).all().count==15);\n    assert(DynamicArithmeticSubarrays(z).all().count==22);\n\
    }\nint main(){ random_cases(); exhaustive(); edge(); published_samples(); }\n"
  code: "#include \"../daily/data-structure/DynamicArithmeticSubarrays.hpp\"\n#include\
    \ <cassert>\n#include <cstdint>\n#include <limits>\n#include <random>\n#include\
    \ <utility>\n#include <vector>\n\nusing eez::daily::DynamicArithmeticSubarrays;\n\
    using S=std::int64_t;\nusing U=std::uint64_t;\nconstexpr S low=std::numeric_limits<S>::min(),high=std::numeric_limits<S>::max();\n\
    std::mt19937_64 rng(896463);\nint pick(int n) { return static_cast<int>(rng()%n);\
    \ }\n\n// Two-word signed subtraction independent of the header's sign/magnitude\
    \ representation.\nstd::pair<int,U> wide_subtract(S x,S y) {\n    const U a=x,b=y;\n\
    \    return {int(y<0)-int(x<0)-int(a<b),a-b};\n}\nDynamicArithmeticSubarrays::Stats\
    \ brute(const std::vector<S>& a,std::size_t l,std::size_t r) {\n    DynamicArithmeticSubarrays::Stats\
    \ result;\n    std::size_t best=0;\n    for (auto i=l;i<r;++i) {\n        auto\
    \ j=i+1;\n        ++result.count;\n        if (j<r) {\n            const auto\
    \ d=wide_subtract(a[j],a[i]);\n            for (;j<r && wide_subtract(a[j],a[j-1])==d;++j)\
    \ ++result.count;\n        }\n        if (j-i>best) {\n            best=j-i;\n\
    \            result.longest=std::pair{i,j};\n        }\n    }\n    return result;\n\
    }\nvoid random_cases() {\n    for(int t=0;t<680;++t) {\n        const int n=pick(155);\n\
    \        auto value=[&]() -> S {\n            int z=pick(20);\n            if(z==0)\
    \ return low;\n            if(z==1) return high;\n            if(z<=5) return\
    \ static_cast<S>(rng());\n            return z-10;\n        };\n        std::vector<S>\
    \ a(n);\n        for(int i=0;i<n;++i) a[i]=t%4==0?S(i)*2-20:t%4==1?0:value();\n\
    \        DynamicArithmeticSubarrays ds(a);\n        for(int q=0;q<510;++q) {\n\
    \            if(q%3==0 && n) {\n                int i=pick(n);\n             \
    \   ds.set(i,a[i]=value());\n                assert(ds.get(i)==a[i]);\n      \
    \      }\n            int l=pick(n+1),r=pick(n+1);\n            if(l>r) std::swap(l,r);\n\
    \            assert(ds.query(l,r)==brute(a,l,r));\n            if(q%50==0) assert(ds.all()==brute(a,0,n));\n\
    \        }\n    }\n}\nvoid exhaustive() {\n    const std::vector<S> options{low,-1,0,1,high};\n\
    \    for(int c=0;c<3125;++c) {\n        int x=c;\n        std::vector<S> a(5);\n\
    \        for(auto& y:a) { y=options[x%5]; x/=5; }\n        DynamicArithmeticSubarrays\
    \ ds(a);\n        for(int l=0;l<=5;++l) for(int r=l;r<=5;++r) assert(ds.query(l,r)==brute(a,l,r));\n\
    \    }\n}\nvoid edge() {\n    std::vector<S> a{low,0,low,0};\n    DynamicArithmeticSubarrays\
    \ d(a);\n    assert((d.all()==DynamicArithmeticSubarrays::Stats{7,std::pair<std::size_t,std::size_t>{0,2}}));\n\
    \    a={low,-1,high-1};\n    DynamicArithmeticSubarrays huge(a);\n    assert((huge.all()==DynamicArithmeticSubarrays::Stats{6,std::pair<std::size_t,std::size_t>{0,3}}));\n\
    \    a={high,0,-high};\n    DynamicArithmeticSubarrays below(a);\n    assert((below.all()==DynamicArithmeticSubarrays::Stats{6,std::pair<std::size_t,std::size_t>{0,3}}));\n\
    \    a.assign(220000,0);\n    for(std::size_t i=0;i<a.size();++i) a[i]=-3*static_cast<S>(i);\n\
    \    DynamicArithmeticSubarrays big(a);\n    const U n=a.size();\n    assert(big.all().count==n*(n+1)/2);\n\
    \    big.set(n/2,low);\n    assert(big.all().longest && big.all().longest->first==0\
    \ && big.all().longest->second==n/2);\n    assert(big.query(n/2-1,n/2+2).count==5);\n\
    \    big.set(n/2,a[n/2]);\n    assert(big.all().count==n*(n+1)/2);\n}\nvoid published_samples()\
    \ {\n    // Static whole-array projections of AtCoder ABC369 C.\n    const std::vector<S>\
    \ x{3,6,9,3},y{1,1,1,1,1},z{87,42,64,86,72,58,44,30};\n    assert(DynamicArithmeticSubarrays(x).all().count==8);\n\
    \    assert(DynamicArithmeticSubarrays(y).all().count==15);\n    assert(DynamicArithmeticSubarrays(z).all().count==22);\n\
    }\nint main(){ random_cases(); exhaustive(); edge(); published_samples(); }\n"
  dependsOn:
  - daily/data-structure/DynamicArithmeticSubarrays.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_arithmetic_subarrays.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_arithmetic_subarrays.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_arithmetic_subarrays.cpp
- /library/tests/daily_dynamic_arithmetic_subarrays.cpp.html
title: tests/daily_dynamic_arithmetic_subarrays.cpp
---
