---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicBoundedSubarraySums.hpp
    title: "\u70B9\u66F4\u65B0\u4ED8\u304D\u30FB\u9577\u3055\u5236\u7D04\u4ED8\u304D\
      \u90E8\u5206\u914D\u5217\u548C\u306E\u6700\u5C0F\u5024\u30FB\u6700\u5927\u5024"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DynamicBoundedSubarraySums.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicBoundedSubarraySums.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <compare>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <string>\n#include <tuple>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass DynamicBoundedSubarraySums {\npublic:\n    using\
    \ Value = std::int64_t;\n    struct Sum {\n        // Signed 128-bit value represented\
    \ by two unsigned two's-complement limbs.\n        std::uint64_t hi = 0,lo = 0;\n\
    \        static constexpr auto sign = std::uint64_t{1}<<63;\n        static Sum\
    \ from(Value x) { return {x < 0 ? std::uint64_t(-1) : 0,std::uint64_t(x)}; }\n\
    \        friend Sum operator+(Sum a,Sum b) {\n            const auto low = a.lo+b.lo;\n\
    \            return {a.hi+b.hi+(low<a.lo),low};\n        }\n        friend bool\
    \ operator==(Sum,Sum) = default;\n        friend std::strong_ordering operator<=>(Sum\
    \ a,Sum b) {\n            if (a.hi != b.hi) return (a.hi^sign) <=> (b.hi^sign);\n\
    \            return a.lo <=> b.lo;\n        }\n        std::string decimal() const\
    \ {\n            const bool negative = (hi&sign) != 0;\n            const auto\
    \ l = negative ? std::uint64_t{0}-lo : lo;\n            const auto h = negative\
    \ ? ~hi+(l==0) : hi;\n            std::array<std::uint32_t,4> digits{std::uint32_t(l),std::uint32_t(l>>32),\n\
    \                                               std::uint32_t(h),std::uint32_t(h>>32)};\n\
    \            std::string out;\n            bool more;\n            do {\n    \
    \            std::uint64_t carry = 0;\n                more = false;\n       \
    \         for (auto i = digits.size(); i--;) {\n                    const auto\
    \ v = (carry<<32)|digits[i];\n                    digits[i] = std::uint32_t(v/10);\n\
    \                    carry = v%10;\n                    more |= digits[i] != 0;\n\
    \                }\n                out.push_back(char('0'+carry));\n        \
    \    } while (more);\n            if (negative) out.push_back('-');\n        \
    \    std::reverse(out.begin(),out.end());\n            return out;\n        }\n\
    \        std::optional<Value> as_int64() const {\n            if (!hi && lo <\
    \ sign) return Value(lo);\n            if (hi == std::uint64_t(-1) && lo >= sign)\n\
    \                return std::numeric_limits<Value>::min()+Value(lo-sign);\n  \
    \          return std::nullopt;\n        }\n    };\n    struct Witness {\n   \
    \     Sum sum;\n        std::size_t left,right;\n        friend bool operator==(const\
    \ Witness&,const Witness&) = default;\n    };\n    struct Result {\n        std::optional<Witness>\
    \ minimum,maximum;\n        friend bool operator==(const Result&,const Result&)\
    \ = default;\n    };\n\nprivate:\n    struct Node {\n        std::size_t left\
    \ = 0,right = 0;\n        std::vector<Sum> prefix,suffix;\n        Result best;\n\
    \    };\n    std::size_t n_,lo_,hi_,base_ = 1;\n    std::vector<Node> tree_;\n\
    \n    static void take(std::optional<Witness>& out,Witness x,bool max) {\n   \
    \     if (!out || (max ? x.sum > out->sum : x.sum < out->sum) ||\n           \
    \ (x.sum == out->sum && std::tie(x.left,x.right) < std::tie(out->left,out->right)))\
    \ out=x;\n    }\n    Node single(std::size_t i,Value x) const {\n        const\
    \ auto y = Sum::from(x);\n        const Witness w{y,i,i+1};\n        return {i,i+1,{y},{y},lo_\
    \ == 1 ? Result{w,w} : Result{}};\n    }\n    Node join(const Node& a,const Node&\
    \ b) const {\n        if (a.left == a.right) return b;\n        if (b.left ==\
    \ b.right) return a;\n        Node s{a.left,b.right,{},{},a.best};\n        if\
    \ (b.best.minimum) take(s.best.minimum,*b.best.minimum,false);\n        if (b.best.maximum)\
    \ take(s.best.maximum,*b.best.maximum,true);\n        const auto na=a.right-a.left,\
    \ nb=b.right-b.left, k=std::min(hi_,s.right-s.left);\n        s.prefix.reserve(k);\n\
    \        s.suffix.reserve(k);\n        for (std::size_t i = 1; i <= k; ++i) {\n\
    \            s.prefix.push_back(i <= na ? a.prefix[i-1] : a.prefix.back()+b.prefix[i-na-1]);\n\
    \            s.suffix.push_back(i <= nb ? b.suffix[i-1] : a.suffix[i-nb-1]+b.suffix.back());\n\
    \        }\n        if (hi_ < 2 || s.right-s.left < lo_) return s;\n        std::vector<std::size_t>\
    \ mins,maxs;\n        mins.reserve(b.prefix.size());\n        maxs.reserve(b.prefix.size());\n\
    \        std::size_t ml=0,mh=0,j=1;\n        for (auto i = std::min(hi_-1,a.suffix.size());\
    \ i; --i) {\n            const auto l = lo_ > i ? lo_-i : 1;\n            const\
    \ auto r = std::min(hi_-i,b.prefix.size());\n            while (j <= r) {\n  \
    \              const auto x = b.prefix[j-1];\n                while (mins.size()\
    \ > ml && b.prefix[mins.back()-1] > x) mins.pop_back();\n                while\
    \ (maxs.size() > mh && b.prefix[maxs.back()-1] < x) maxs.pop_back();\n       \
    \         mins.push_back(j);\n                maxs.push_back(j++);\n         \
    \   }\n            while (ml < mins.size() && mins[ml] < l) ++ml;\n          \
    \  while (mh < maxs.size() && maxs[mh] < l) ++mh;\n            const auto x =\
    \ a.suffix[i-1];\n            if (ml < mins.size()) take(s.best.minimum,{x+b.prefix[mins[ml]-1],a.right-i,b.left+mins[ml]},false);\n\
    \            if (mh < maxs.size()) take(s.best.maximum,{x+b.prefix[maxs[mh]-1],a.right-i,b.left+maxs[mh]},true);\n\
    \        }\n        return s;\n    }\n\npublic:\n    explicit DynamicBoundedSubarraySums(std::span<const\
    \ Value> a,std::size_t min_len,std::size_t max_len)\n        : n_(a.size()),lo_(min_len),hi_(std::min(max_len,a.size()))\
    \ {\n        if (!min_len || min_len > max_len) throw std::invalid_argument(\"\
    bounded subarray lengths\");\n        if (n_ > std::numeric_limits<std::uint32_t>::max())\n\
    \            throw std::length_error(\"bounded subarray size\");\n        while\
    \ (base_ < n_) {\n            if (base_ > tree_.max_size()/4) throw std::length_error(\"\
    bounded subarray tree\");\n            base_ *= 2;\n        }\n        tree_.resize(2*base_);\n\
    \        for (std::size_t i = 0; i < n_; ++i) tree_[base_+i] = single(i,a[i]);\n\
    \        for (auto i = base_; i > 1;) { --i; tree_[i] = join(tree_[2*i],tree_[2*i+1]);\
    \ }\n    }\n    std::size_t size() const { return n_; }\n    void set(std::size_t\
    \ i,Value x) {\n        if (i >= n_) throw std::out_of_range(\"bounded subarray\
    \ point\");\n        auto p = base_+i;\n        tree_[p] = single(i,x);\n    \
    \    while ((p /= 2) != 0) tree_[p] = join(tree_[2*p],tree_[2*p+1]);\n    }\n\
    \    Result query(std::size_t l,std::size_t r) const {\n        if (l > r || r\
    \ > n_) throw std::out_of_range(\"bounded subarray range\");\n        if (r-l\
    \ < lo_) return {};\n        Node a,b;\n        for (l += base_,r += base_; l\
    \ < r; l /= 2,r /= 2) {\n            if (l%2) a = join(a,tree_[l++]);\n      \
    \      if (r%2) b = join(tree_[--r],b);\n        }\n        return join(a,b).best;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"tests/daily_dynamic_bounded_subarray_sums.cpp\"\
    \n\n#line 4 \"tests/daily_dynamic_bounded_subarray_sums.cpp\"\n#include <cassert>\n\
    #line 6 \"tests/daily_dynamic_bounded_subarray_sums.cpp\"\n#include <random>\n\
    #line 10 \"tests/daily_dynamic_bounded_subarray_sums.cpp\"\n\nusing Index = eez::daily::DynamicBoundedSubarraySums;\n\
    using V = Index::Value;\nusing U = std::uint64_t;\nconstexpr V low = std::numeric_limits<V>::min(),\
    \ high = std::numeric_limits<V>::max();\n\nstruct OracleSum {\n    V upper = 0;\n\
    \    U lower = 0;\n    void append(V x) {\n        const auto p = lower+U(x);\n\
    \        upper += (x<0 ? -1 : 0) + (p<lower);\n        lower = p;\n    }\n   \
    \ Index::Sum value() const { return {U(upper),lower}; }\n    friend auto operator<=>(const\
    \ OracleSum&,const OracleSum&) = default;\n};\nstatic void check(const Index&\
    \ d,const std::vector<V>& a,std::size_t l,std::size_t r,\n                  std::size_t\
    \ min_len,std::size_t max_len) {\n    Index::Result want;\n    OracleSum min,max;\n\
    \    for (auto i = l; i < r; ++i) {\n        OracleSum s;\n        for (auto j\
    \ = i; j < r; ++j) {\n            s.append(a[j]);\n            if (j-i+1 < min_len\
    \ || j-i+1 > max_len) continue;\n            const Index::Witness w{s.value(),i,j+1};\n\
    \            if (!want.minimum || s < min) { want.minimum=w; min=s; }\n      \
    \      if (!want.maximum || s > max) { want.maximum=w; max=s; }\n        }\n \
    \   }\n    assert(d.query(l,r) == want);\n}\nint main() {\n    Index empty({},1,3);\n\
    \    check(empty,{},0,0,1,3);\n    bool bad = false;\n    try { (void)Index({},0,3);\
    \ } catch (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n \
    \   bad = false;\n    try { empty.set(0,1); } catch (const std::out_of_range&)\
    \ { bad = true; }\n    assert(bad);\n    const auto all_ranges = [](const Index&\
    \ d,const std::vector<V>& a,std::size_t lo,std::size_t hi) {\n        for (std::size_t\
    \ l=0;l<=a.size();++l)\n            for (auto r=l;r<=a.size();++r) check(d,a,l,r,lo,hi);\n\
    \    };\n    for (int code = 0; code < 243; ++code) {\n        int x = code;\n\
    \        std::vector<V> a(5);\n        for (auto& v : a) { v=x%3==0 ? low : x%3==1\
    \ ? 0 : high; x/=3; }\n        for (std::size_t lo = 1; lo <= 6; ++lo) for (auto\
    \ hi = lo; hi <= 6; ++hi) {\n            Index d(a,lo,hi);\n            all_ranges(d,a,lo,hi);\n\
    \            for (std::size_t i = 0; i < a.size(); ++i) {\n                const\
    \ auto old = a[i];\n                d.set(i,a[i]=old==low ? high : low);\n   \
    \             all_ranges(d,a,lo,hi);\n                d.set(i,a[i]=old);\n   \
    \         }\n        }\n    }\n    const V vals[]{low,low+1,-2,-1,0,0,1,2,high-1,high};\n\
    \    std::mt19937_64 rng(561182);\n    for (int t = 0; t < 470; ++t) {\n     \
    \   const auto n = 1+rng()%100, lo = 1+rng()%(n+2), hi = lo+rng()%(n+1);\n   \
    \     std::vector<V> a(n);\n        for (auto& v : a) v = vals[rng()%10];\n  \
    \      Index d(a,lo,hi);\n        for (int j = 0; j < 120; ++j) {\n          \
    \  const auto i = rng()%n;\n            d.set(i,a[i]=vals[rng()%10]);\n      \
    \      for (int k = 0; k < 3; ++k) {\n                auto l = rng()%(n+1),r =\
    \ rng()%(n+1);\n                if (r < l) std::swap(l,r);\n                check(d,a,l,r,lo,hi);\n\
    \            }\n        }\n    }\n    const std::vector<V> sample{-1,3,-2,5,3,-5,2,2};\n\
    \    const auto s = Index(sample,1,2).query(0,sample.size());\n    assert(s.maximum->sum.as_int64()\
    \ == 8);\n    constexpr std::size_t n = 100000;\n    const std::vector<V> pos(n,high),negative(n,low);\n\
    \    Index d(pos,5,32);\n    assert(!d.query(0,n).maximum->sum.as_int64());\n\
    \    assert(d.query(0,n).maximum->sum.decimal() == \"295147905179352825824\");\n\
    \    assert(d.query(0,n).maximum->right == 32 && d.query(0,n).minimum->right ==\
    \ 5);\n    d.set(17,low);\n    assert(d.query(0,33).minimum->left == 13 && d.query(0,33).minimum->right\
    \ == 18);\n    Index e(negative,5,32);\n    assert(!e.query(0,n).minimum->sum.as_int64());\n\
    \    assert(e.query(0,n).minimum->sum.decimal() == \"-295147905179352825856\"\
    );\n    assert(e.query(0,n).minimum->right == 32 && e.query(0,n).maximum->right\
    \ == 5);\n}\n"
  code: "#include \"../daily/data-structure/DynamicBoundedSubarraySums.hpp\"\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <limits>\n#include <random>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <vector>\n\nusing Index = eez::daily::DynamicBoundedSubarraySums;\n\
    using V = Index::Value;\nusing U = std::uint64_t;\nconstexpr V low = std::numeric_limits<V>::min(),\
    \ high = std::numeric_limits<V>::max();\n\nstruct OracleSum {\n    V upper = 0;\n\
    \    U lower = 0;\n    void append(V x) {\n        const auto p = lower+U(x);\n\
    \        upper += (x<0 ? -1 : 0) + (p<lower);\n        lower = p;\n    }\n   \
    \ Index::Sum value() const { return {U(upper),lower}; }\n    friend auto operator<=>(const\
    \ OracleSum&,const OracleSum&) = default;\n};\nstatic void check(const Index&\
    \ d,const std::vector<V>& a,std::size_t l,std::size_t r,\n                  std::size_t\
    \ min_len,std::size_t max_len) {\n    Index::Result want;\n    OracleSum min,max;\n\
    \    for (auto i = l; i < r; ++i) {\n        OracleSum s;\n        for (auto j\
    \ = i; j < r; ++j) {\n            s.append(a[j]);\n            if (j-i+1 < min_len\
    \ || j-i+1 > max_len) continue;\n            const Index::Witness w{s.value(),i,j+1};\n\
    \            if (!want.minimum || s < min) { want.minimum=w; min=s; }\n      \
    \      if (!want.maximum || s > max) { want.maximum=w; max=s; }\n        }\n \
    \   }\n    assert(d.query(l,r) == want);\n}\nint main() {\n    Index empty({},1,3);\n\
    \    check(empty,{},0,0,1,3);\n    bool bad = false;\n    try { (void)Index({},0,3);\
    \ } catch (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n \
    \   bad = false;\n    try { empty.set(0,1); } catch (const std::out_of_range&)\
    \ { bad = true; }\n    assert(bad);\n    const auto all_ranges = [](const Index&\
    \ d,const std::vector<V>& a,std::size_t lo,std::size_t hi) {\n        for (std::size_t\
    \ l=0;l<=a.size();++l)\n            for (auto r=l;r<=a.size();++r) check(d,a,l,r,lo,hi);\n\
    \    };\n    for (int code = 0; code < 243; ++code) {\n        int x = code;\n\
    \        std::vector<V> a(5);\n        for (auto& v : a) { v=x%3==0 ? low : x%3==1\
    \ ? 0 : high; x/=3; }\n        for (std::size_t lo = 1; lo <= 6; ++lo) for (auto\
    \ hi = lo; hi <= 6; ++hi) {\n            Index d(a,lo,hi);\n            all_ranges(d,a,lo,hi);\n\
    \            for (std::size_t i = 0; i < a.size(); ++i) {\n                const\
    \ auto old = a[i];\n                d.set(i,a[i]=old==low ? high : low);\n   \
    \             all_ranges(d,a,lo,hi);\n                d.set(i,a[i]=old);\n   \
    \         }\n        }\n    }\n    const V vals[]{low,low+1,-2,-1,0,0,1,2,high-1,high};\n\
    \    std::mt19937_64 rng(561182);\n    for (int t = 0; t < 470; ++t) {\n     \
    \   const auto n = 1+rng()%100, lo = 1+rng()%(n+2), hi = lo+rng()%(n+1);\n   \
    \     std::vector<V> a(n);\n        for (auto& v : a) v = vals[rng()%10];\n  \
    \      Index d(a,lo,hi);\n        for (int j = 0; j < 120; ++j) {\n          \
    \  const auto i = rng()%n;\n            d.set(i,a[i]=vals[rng()%10]);\n      \
    \      for (int k = 0; k < 3; ++k) {\n                auto l = rng()%(n+1),r =\
    \ rng()%(n+1);\n                if (r < l) std::swap(l,r);\n                check(d,a,l,r,lo,hi);\n\
    \            }\n        }\n    }\n    const std::vector<V> sample{-1,3,-2,5,3,-5,2,2};\n\
    \    const auto s = Index(sample,1,2).query(0,sample.size());\n    assert(s.maximum->sum.as_int64()\
    \ == 8);\n    constexpr std::size_t n = 100000;\n    const std::vector<V> pos(n,high),negative(n,low);\n\
    \    Index d(pos,5,32);\n    assert(!d.query(0,n).maximum->sum.as_int64());\n\
    \    assert(d.query(0,n).maximum->sum.decimal() == \"295147905179352825824\");\n\
    \    assert(d.query(0,n).maximum->right == 32 && d.query(0,n).minimum->right ==\
    \ 5);\n    d.set(17,low);\n    assert(d.query(0,33).minimum->left == 13 && d.query(0,33).minimum->right\
    \ == 18);\n    Index e(negative,5,32);\n    assert(!e.query(0,n).minimum->sum.as_int64());\n\
    \    assert(e.query(0,n).minimum->sum.decimal() == \"-295147905179352825856\"\
    );\n    assert(e.query(0,n).minimum->right == 32 && e.query(0,n).maximum->right\
    \ == 5);\n}\n"
  dependsOn:
  - daily/data-structure/DynamicBoundedSubarraySums.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_bounded_subarray_sums.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_bounded_subarray_sums.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_bounded_subarray_sums.cpp
- /library/tests/daily_dynamic_bounded_subarray_sums.cpp.html
title: tests/daily_dynamic_bounded_subarray_sums.cpp
---
