---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicPrefixAverage.hpp
    title: "\u70B9\u66F4\u65B0\u3064\u304D\u306E\u6700\u5C0F\u30FB\u6700\u5927\u63A5\
      \u982D\u5E73\u5747"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DynamicPrefixAverage.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicPrefixAverage.hpp.html\n\
    #include <algorithm>\n#include <compare>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass DynamicPrefixAverage {\n\
    \    using I = std::int64_t;\n    using U = std::uint64_t;\n    using Len = std::uint32_t;\n\
    \    struct Point { Len length; I sum; };\n    struct Block {\n        I sum =\
    \ 0;\n        std::vector<Point> lower,upper;\n    };\n    struct Product {\n\
    \        U high,low;\n        auto operator<=>(const Product&) const = default;\n\
    \    };\n\npublic:\n    struct Prefix {\n        std::size_t end;    // Exclusive.\n\
    \        I sum;\n        Len length;\n    };\n    struct Extremes { Prefix minimum,maximum;\
    \ };\n\n    explicit DynamicPrefixAverage(std::vector<std::int32_t> values,std::size_t\
    \ block_size = 0)\n        : a_(std::move(values)), width_(block_size ? block_size\
    \ : default_width(size())) {\n        if (size() > std::numeric_limits<Len>::max())\
    \ throw std::length_error(\"DynamicPrefixAverage size\");\n        blocks_.resize(size()/width_+(size()%width_\
    \ != 0));\n        for (std::size_t i = 0; i < blocks_.size(); ++i) rebuild(i);\n\
    \    }\n\n    std::size_t size() const { return a_.size(); }\n    std::int32_t\
    \ get(std::size_t i) const { return a_.at(i); }\n    void set(std::size_t i,std::int32_t\
    \ x) {\n        if (a_.at(i) == x) return;\n        a_[i] = x;\n        rebuild(i/width_);\n\
    \    }\n\n    std::optional<Extremes> query(std::size_t l,std::size_t r,std::size_t\
    \ min_length = 1) const {\n        check(l,r,min_length);\n        if (min_length\
    \ > r-l) return std::nullopt;\n        std::optional<Extremes> ans;\n        const\
    \ auto update = [&](const Prefix& p) {\n            if (!ans) ans = Extremes{p,p};\n\
    \            const auto below = compare(p.sum,p.length,ans->minimum.sum,ans->minimum.length);\n\
    \            const auto above = compare(p.sum,p.length,ans->maximum.sum,ans->maximum.length);\n\
    \            if (below < 0 || (below == 0 && p.end < ans->minimum.end)) ans->minimum\
    \ = p;\n            if (above > 0 || (above == 0 && p.end < ans->maximum.end))\
    \ ans->maximum = p;\n            return false;\n        };\n        visit(l,r,min_length,[&](const\
    \ Block& b,std::size_t i,I sum) {\n            update(tangent<false>(b.lower,i,l,sum));\n\
    \            update(tangent<true>(b.upper,i,l,sum));\n            return false;\n\
    \        },update);\n        return ans;\n    }\n\n    std::optional<Prefix> first_at_least(std::size_t\
    \ l,std::size_t r,I numerator,Len denominator,\n                             \
    \            std::size_t min_length = 1) const {\n        return first<true>(l,r,numerator,denominator,min_length);\n\
    \    }\n\n    std::optional<Prefix> first_at_most(std::size_t l,std::size_t r,I\
    \ numerator,Len denominator,\n                                        std::size_t\
    \ min_length = 1) const {\n        return first<false>(l,r,numerator,denominator,min_length);\n\
    \    }\n\nprivate:\n    std::vector<std::int32_t> a_;\n    std::size_t width_;\n\
    \    std::vector<Block> blocks_;\n\n    static std::size_t default_width(std::size_t\
    \ n) {\n        std::size_t s = 1;\n        while (s < n/s) ++s;\n        return\
    \ s;\n    }\n\n    static U magnitude(I x) { return x < 0 ? U{0}-static_cast<U>(x)\
    \ : static_cast<U>(x); }\n\n    static Product multiply(U x,Len y) {\n       \
    \ const U a = (x & 0xffffffffULL)*y;\n        const U b = (x >> 32)*y;\n     \
    \   const U low = a+(b << 32);\n        return {(b >> 32)+(low < a),low};\n  \
    \  }\n\n    static int compare(I a,Len b,I c,Len d) {\n        if ((a < 0) !=\
    \ (c < 0)) return a < 0 ? -1 : 1;\n        const auto x = multiply(magnitude(a),d),y\
    \ = multiply(magnitude(c),b);\n        if (x == y) return 0;\n        return ((x\
    \ < y) != (a < 0)) ? -1 : 1;\n    }\n\n    void check(std::size_t l,std::size_t\
    \ r,std::size_t min_length) const {\n        if (l > r || r > size()) throw std::out_of_range(\"\
    DynamicPrefixAverage range\");\n        if (!min_length) throw std::invalid_argument(\"\
    DynamicPrefixAverage minimum length\");\n    }\n\n    template<bool Upper>\n \
    \   static void add_point(std::vector<Point>& hull,Point p) {\n        while (hull.size()\
    \ >= 2) {\n            const auto a = hull[hull.size()-2],b = hull.back();\n \
    \           const auto q = compare(b.sum-a.sum,b.length-a.length,p.sum-b.sum,p.length-b.length);\n\
    \            if (Upper ? q > 0 : q < 0) break;\n            hull.pop_back();\n\
    \        }\n        hull.push_back(p);\n    }\n\n    void rebuild(std::size_t\
    \ b) {\n        const auto start = b*width_,len = std::min(size()-start,width_);\n\
    \        auto& block = blocks_[b];\n        block.lower.clear();\n        block.upper.clear();\n\
    \        block.lower.reserve(len);\n        block.upper.reserve(len);\n      \
    \  I sum = 0;\n        for (std::size_t i = 0; i < len; ++i) {\n            sum\
    \ += a_[start+i];\n            const Point p{static_cast<Len>(i+1),sum};\n   \
    \         add_point<false>(block.lower,p);\n            add_point<true>(block.upper,p);\n\
    \        }\n        block.sum = sum;\n    }\n\n    template<bool Upper>\n    static\
    \ Prefix tangent(const std::vector<Point>& hull,std::size_t i,std::size_t l,I\
    \ sum) {\n        const auto make = [&](Point p) {\n            return Prefix{i+p.length,sum+p.sum,static_cast<Len>(i-l+p.length)};\n\
    \        };\n        std::size_t low = 0,high = hull.size()-1;\n        while\
    \ (low < high) {\n            const auto m = low+(high-low)/2;\n            const\
    \ auto a = make(hull[m]),b = make(hull[m+1]);\n            const auto q = compare(a.sum,a.length,b.sum,b.length);\n\
    \            if (Upper ? q < 0 : q > 0) low = m+1;\n            else high = m;\n\
    \        }\n        return make(hull[low]);\n    }\n\n    template<class Full,class\
    \ Partial>\n    void visit(std::size_t l,std::size_t r,std::size_t min_length,Full\
    \ full,Partial partial) const {\n        I sum = 0;\n        std::size_t i = l;\n\
    \        while (i < r) {\n            const auto b = i/width_,start = b*width_,end\
    \ = start+std::min(width_,size()-start);\n            const auto stop = std::min(r,end);\n\
    \            if (i == start && stop == end) {\n                if (end-l < min_length\
    \ ||\n                    (i-l+1 >= min_length && !full(blocks_[b],i,sum))) {\n\
    \                    sum += blocks_[b].sum;\n                    i = stop;\n \
    \                   continue;\n                }\n            }\n            while\
    \ (i < stop) {\n                sum += a_[i++];\n                if (i-l >= min_length\
    \ && partial(Prefix{i,sum,static_cast<Len>(i-l)})) return;\n            }\n  \
    \      }\n    }\n\n    template<bool AtLeast>\n    std::optional<Prefix> first(std::size_t\
    \ l,std::size_t r,I numerator,Len denominator,\n                             \
    \   std::size_t min_length) const {\n        check(l,r,min_length);\n        if\
    \ (!denominator) throw std::invalid_argument(\"DynamicPrefixAverage denominator\"\
    );\n        if (min_length > r-l) return std::nullopt;\n        std::optional<Prefix>\
    \ answer;\n        const auto accepts = [&](Prefix p) {\n            const auto\
    \ q = compare(p.sum,p.length,numerator,denominator);\n            return AtLeast\
    \ ? q >= 0 : q <= 0;\n        };\n        visit(l,r,min_length,[&](const Block&\
    \ b,std::size_t i,I sum) {\n            if constexpr (AtLeast) return accepts(tangent<true>(b.upper,i,l,sum));\n\
    \            else return accepts(tangent<false>(b.lower,i,l,sum));\n        },[&](Prefix\
    \ p) {\n            if (!accepts(p)) return false;\n            answer = p;\n\
    \            return true;\n        });\n        return answer;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 3 \"tests/daily_dynamic_prefix_average.cpp\"\n\
    #include <cassert>\n#line 7 \"tests/daily_dynamic_prefix_average.cpp\"\n#include\
    \ <random>\n#line 10 \"tests/daily_dynamic_prefix_average.cpp\"\n\nusing eez::daily::DynamicPrefixAverage;\n\
    using I = std::int64_t;\nusing U = std::uint64_t;\nusing P = DynamicPrefixAverage::Prefix;\n\
    \nint fraction(I a,U b,I c,U d) {\n    // Continued fractions, independent of\
    \ the header's limb multiplication.\n    if ((a < 0) != (c < 0)) return a < 0\
    \ ? -1 : 1;\n    const auto abs = [](I x) { return x < 0 ? U(-(x+1))+1 : U(x);\
    \ };\n    U x = abs(a),y = abs(c);\n    int sense = a < 0 ? -1 : 1;\n    while\
    \ (true) {\n        if (x/b != y/d) return x/b < y/d ? -sense : sense;\n     \
    \   const U r = x%b,s = y%d;\n        if (r == 0 || s == 0) return r == s ? 0\
    \ : (r == 0 ? -sense : sense);\n        x = b; b = r; y = d; d = s;\n        sense\
    \ = -sense;\n    }\n}\n\nvoid compare(const std::optional<P>& found,const std::optional<P>&\
    \ exact) {\n    assert(bool(found) == bool(exact));\n    if (found) assert(found->end\
    \ == exact->end && found->sum == exact->sum && found->length == exact->length);\n\
    }\n\nvoid check(const DynamicPrefixAverage& ds,const std::vector<std::int32_t>&\
    \ a,\n           std::size_t l,std::size_t r,std::size_t length,I threshold,std::uint32_t\
    \ denom) {\n    std::optional<P> maximum,minimum,first_hi,first_lo;\n    I sum\
    \ = 0;\n    for (auto i = l; i < r; ++i) {\n        sum += a[i];\n        if (i+1-l\
    \ < length) continue;\n        const P p{i+1,sum,static_cast<std::uint32_t>(i+1-l)};\n\
    \        if (!maximum || fraction(sum,p.length,maximum->sum,maximum->length) >\
    \ 0) maximum = p;\n        if (!minimum || fraction(sum,p.length,minimum->sum,minimum->length)\
    \ < 0) minimum = p;\n        const int relation = fraction(sum,p.length,threshold,denom);\n\
    \        if (!first_hi && relation >= 0) first_hi = p;\n        if (!first_lo\
    \ && relation <= 0) first_lo = p;\n    }\n    auto got = ds.query(l,r,length);\n\
    \    compare(got ? std::optional<P>(got->maximum) : std::nullopt,maximum);\n \
    \   compare(got ? std::optional<P>(got->minimum) : std::nullopt,minimum);\n  \
    \  compare(ds.first_at_least(l,r,threshold,denom,length),first_hi);\n    compare(ds.first_at_most(l,r,threshold,denom,length),first_lo);\n\
    }\n\nint main() {\n    for (unsigned code = 0; code < 2187; ++code) {\n      \
    \  std::vector<std::int32_t> a(7);\n        unsigned m = code;\n        for (auto&\
    \ x : a) x = static_cast<std::int32_t>(m%3)-1,m/=3;\n        const DynamicPrefixAverage\
    \ ds(a,1+code%10);\n        for (std::size_t l = 0; l <= 7; ++l) for (std::size_t\
    \ r = l; r <= 7; ++r)\n            for (std::size_t k = 1; k <= r-l+1; ++k)\n\
    \                check(ds,a,l,r,k,static_cast<I>(code%11)-5,1+code%5);\n    }\n\
    \n    std::mt19937_64 gen(8799621);\n    constexpr auto l32 = std::numeric_limits<std::int32_t>::min();\n\
    \    constexpr auto h32 = std::numeric_limits<std::int32_t>::max();\n    const\
    \ auto value = [&]() -> std::int32_t {\n        switch (gen()%7) {\n         \
    \   case 0: return l32;\n            case 1: return h32;\n            case 2:\
    \ return l32+static_cast<std::int32_t>(gen()%32);\n            case 3: return\
    \ h32-static_cast<std::int32_t>(gen()%32);\n            default: return static_cast<std::int32_t>(gen()%41)-20;\n\
    \        }\n    };\n    for (std::size_t t = 0; t < 500; ++t) {\n        const\
    \ auto n = t%130;\n        std::vector<std::int32_t> a(n);\n        for (auto&\
    \ x : a) x = value();\n        DynamicPrefixAverage ds(a,t%21);\n        for (int\
    \ q = 0; q < 100; ++q) {\n            if (n && q%3 == 0) {\n                auto\
    \ i = gen()%n;\n                ds.set(i,a[i]=value());\n                assert(ds.get(i)\
    \ == a[i]);\n            }\n            std::size_t l = gen()%(n+1),r = gen()%(n+1);\n\
    \            if (l > r) std::swap(l,r);\n            if (q%7 == 0) l = 0,r = n;\n\
    \            I threshold = value();\n            if (q%11 == 1) threshold = std::numeric_limits<I>::min();\n\
    \            if (q%11 == 2) threshold = std::numeric_limits<I>::max();\n     \
    \       const std::uint32_t denom = q%13 == 0 ? std::numeric_limits<std::uint32_t>::max()\n\
    \                                               : 1+gen()%101;\n            check(ds,a,l,r,1+gen()%(r-l+1),threshold,denom);\n\
    \        }\n    }\n\n    const std::size_t n = 180000;\n    DynamicPrefixAverage\
    \ many(std::vector<std::int32_t>(n,h32));\n    const auto tied = many.query(7,n,385);\n\
    \    assert(tied->minimum.end == 392 && tied->maximum.end == 392);\n    many.set(n-1,l32);\n\
    \    const auto ends = many.query(0,n,n-1);\n    assert(ends->minimum.end == n\
    \ && ends->maximum.end == n-1);\n    assert(many.first_at_most(7,n,I(h32)-1,1)->end\
    \ == n);\n    assert(!many.first_at_least(0,n,I(h32)+1,1));\n    assert(many.first_at_least(n,n,0,1)\
    \ == std::nullopt);\n    try { (void)many.query(0,1,0); assert(false); }\n   \
    \ catch (const std::invalid_argument&) {}\n    try { (void)many.first_at_least(0,1,0,0);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n    try { (void)many.query(0,n+1);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n}\n"
  code: "#include \"../daily/data-structure/DynamicPrefixAverage.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <random>\n#include <utility>\n#include <vector>\n\nusing eez::daily::DynamicPrefixAverage;\n\
    using I = std::int64_t;\nusing U = std::uint64_t;\nusing P = DynamicPrefixAverage::Prefix;\n\
    \nint fraction(I a,U b,I c,U d) {\n    // Continued fractions, independent of\
    \ the header's limb multiplication.\n    if ((a < 0) != (c < 0)) return a < 0\
    \ ? -1 : 1;\n    const auto abs = [](I x) { return x < 0 ? U(-(x+1))+1 : U(x);\
    \ };\n    U x = abs(a),y = abs(c);\n    int sense = a < 0 ? -1 : 1;\n    while\
    \ (true) {\n        if (x/b != y/d) return x/b < y/d ? -sense : sense;\n     \
    \   const U r = x%b,s = y%d;\n        if (r == 0 || s == 0) return r == s ? 0\
    \ : (r == 0 ? -sense : sense);\n        x = b; b = r; y = d; d = s;\n        sense\
    \ = -sense;\n    }\n}\n\nvoid compare(const std::optional<P>& found,const std::optional<P>&\
    \ exact) {\n    assert(bool(found) == bool(exact));\n    if (found) assert(found->end\
    \ == exact->end && found->sum == exact->sum && found->length == exact->length);\n\
    }\n\nvoid check(const DynamicPrefixAverage& ds,const std::vector<std::int32_t>&\
    \ a,\n           std::size_t l,std::size_t r,std::size_t length,I threshold,std::uint32_t\
    \ denom) {\n    std::optional<P> maximum,minimum,first_hi,first_lo;\n    I sum\
    \ = 0;\n    for (auto i = l; i < r; ++i) {\n        sum += a[i];\n        if (i+1-l\
    \ < length) continue;\n        const P p{i+1,sum,static_cast<std::uint32_t>(i+1-l)};\n\
    \        if (!maximum || fraction(sum,p.length,maximum->sum,maximum->length) >\
    \ 0) maximum = p;\n        if (!minimum || fraction(sum,p.length,minimum->sum,minimum->length)\
    \ < 0) minimum = p;\n        const int relation = fraction(sum,p.length,threshold,denom);\n\
    \        if (!first_hi && relation >= 0) first_hi = p;\n        if (!first_lo\
    \ && relation <= 0) first_lo = p;\n    }\n    auto got = ds.query(l,r,length);\n\
    \    compare(got ? std::optional<P>(got->maximum) : std::nullopt,maximum);\n \
    \   compare(got ? std::optional<P>(got->minimum) : std::nullopt,minimum);\n  \
    \  compare(ds.first_at_least(l,r,threshold,denom,length),first_hi);\n    compare(ds.first_at_most(l,r,threshold,denom,length),first_lo);\n\
    }\n\nint main() {\n    for (unsigned code = 0; code < 2187; ++code) {\n      \
    \  std::vector<std::int32_t> a(7);\n        unsigned m = code;\n        for (auto&\
    \ x : a) x = static_cast<std::int32_t>(m%3)-1,m/=3;\n        const DynamicPrefixAverage\
    \ ds(a,1+code%10);\n        for (std::size_t l = 0; l <= 7; ++l) for (std::size_t\
    \ r = l; r <= 7; ++r)\n            for (std::size_t k = 1; k <= r-l+1; ++k)\n\
    \                check(ds,a,l,r,k,static_cast<I>(code%11)-5,1+code%5);\n    }\n\
    \n    std::mt19937_64 gen(8799621);\n    constexpr auto l32 = std::numeric_limits<std::int32_t>::min();\n\
    \    constexpr auto h32 = std::numeric_limits<std::int32_t>::max();\n    const\
    \ auto value = [&]() -> std::int32_t {\n        switch (gen()%7) {\n         \
    \   case 0: return l32;\n            case 1: return h32;\n            case 2:\
    \ return l32+static_cast<std::int32_t>(gen()%32);\n            case 3: return\
    \ h32-static_cast<std::int32_t>(gen()%32);\n            default: return static_cast<std::int32_t>(gen()%41)-20;\n\
    \        }\n    };\n    for (std::size_t t = 0; t < 500; ++t) {\n        const\
    \ auto n = t%130;\n        std::vector<std::int32_t> a(n);\n        for (auto&\
    \ x : a) x = value();\n        DynamicPrefixAverage ds(a,t%21);\n        for (int\
    \ q = 0; q < 100; ++q) {\n            if (n && q%3 == 0) {\n                auto\
    \ i = gen()%n;\n                ds.set(i,a[i]=value());\n                assert(ds.get(i)\
    \ == a[i]);\n            }\n            std::size_t l = gen()%(n+1),r = gen()%(n+1);\n\
    \            if (l > r) std::swap(l,r);\n            if (q%7 == 0) l = 0,r = n;\n\
    \            I threshold = value();\n            if (q%11 == 1) threshold = std::numeric_limits<I>::min();\n\
    \            if (q%11 == 2) threshold = std::numeric_limits<I>::max();\n     \
    \       const std::uint32_t denom = q%13 == 0 ? std::numeric_limits<std::uint32_t>::max()\n\
    \                                               : 1+gen()%101;\n            check(ds,a,l,r,1+gen()%(r-l+1),threshold,denom);\n\
    \        }\n    }\n\n    const std::size_t n = 180000;\n    DynamicPrefixAverage\
    \ many(std::vector<std::int32_t>(n,h32));\n    const auto tied = many.query(7,n,385);\n\
    \    assert(tied->minimum.end == 392 && tied->maximum.end == 392);\n    many.set(n-1,l32);\n\
    \    const auto ends = many.query(0,n,n-1);\n    assert(ends->minimum.end == n\
    \ && ends->maximum.end == n-1);\n    assert(many.first_at_most(7,n,I(h32)-1,1)->end\
    \ == n);\n    assert(!many.first_at_least(0,n,I(h32)+1,1));\n    assert(many.first_at_least(n,n,0,1)\
    \ == std::nullopt);\n    try { (void)many.query(0,1,0); assert(false); }\n   \
    \ catch (const std::invalid_argument&) {}\n    try { (void)many.first_at_least(0,1,0,0);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n    try { (void)many.query(0,n+1);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n}\n"
  dependsOn:
  - daily/data-structure/DynamicPrefixAverage.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_prefix_average.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_prefix_average.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_prefix_average.cpp
- /library/tests/daily_dynamic_prefix_average.cpp.html
title: tests/daily_dynamic_prefix_average.cpp
---
