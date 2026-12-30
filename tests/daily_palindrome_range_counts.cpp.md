---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  - icon: ':warning:'
    path: daily/string/PalindromeRangeCounts.hpp
    title: "\u533A\u9593\u306B\u542B\u307E\u308C\u308B\u56DE\u6587\u9023\u7D9A\u90E8\
      \u5206\u5217\u306E\u500B\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/PalindromeRangeCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PalindromeRangeCounts.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass FenwickTree\
    \ {\n    std::vector<T> tree_;\n    static std::size_t lowbit(std::size_t n) {\
    \ return n & (std::size_t(0) - n); }\n\npublic:\n    using size_type = std::size_t;\n\
    \    explicit FenwickTree(size_type n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T>\
    \ values) : tree_(std::move(values)) {\n        for (size_type i = 1; i <= size();\
    \ ++i) {\n            const auto step = lowbit(i);\n            if (step <= size()\
    \ - i) tree_[i + step - 1] += tree_[i - 1];\n        }\n    }\n    size_type size()\
    \ const noexcept { return tree_.size(); }\n    void add(size_type i, const T&\
    \ value) {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        for (++i;;) {\n            tree_[i - 1] += value;\n            const\
    \ auto step = lowbit(i);\n            if (step > size() - i) break;\n        \
    \    i += step;\n        }\n    }\n    T prefix_sum(size_type r) const {\n   \
    \     if (r > size()) throw std::out_of_range(\"Fenwick prefix\");\n        T\
    \ result{};\n        for (; r; r -= lowbit(r)) result += tree_[r - 1];\n     \
    \   return result;\n    }\n    T sum(size_type l, size_type r) const {\n     \
    \   if (l > r) throw std::out_of_range(\"Fenwick range\");\n        return prefix_sum(r)\
    \ - prefix_sum(l);\n    }\n    T get(size_type i) const {\n        if (i >= size())\
    \ throw std::out_of_range(\"Fenwick index\");\n        return sum(i, i + 1);\n\
    \    }\n    void set(size_type i, const T& value) { add(i, value - get(i)); }\n\
    \n    // First i with prefix_sum(i+1) >= target; size() if none.\n    // Point\
    \ values must all be nonnegative and prefix sums must not overflow.\n    size_type\
    \ lower_bound(const T& target) const {\n        if (!(T{} < target)) return 0;\n\
    \        size_type i = 0;\n        T sum{};\n        for (auto step = std::bit_floor(size());\
    \ step; step >>= 1) {\n            if (step > size() - i) continue;\n        \
    \    T next = sum + tree_[i + step - 1];\n            if (next < target) {\n \
    \               i += step;\n                sum = std::move(next);\n         \
    \   }\n        }\n        return i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree\
    \ {\n    static std::vector<T> differences(const std::vector<T>& a, bool weighted)\
    \ {\n        std::vector<T> d = a;\n        for (std::size_t i = a.size(); i >\
    \ 1; --i) d[i - 1] = a[i - 1] - a[i - 2];\n        if (weighted)\n           \
    \ for (std::size_t i = 0; i < d.size(); ++i) d[i] = d[i] * T(i);\n        return\
    \ d;\n    }\n    FenwickTree<T> diff_, weighted_;\n    void endpoint(std::size_t\
    \ i, const T& value) {\n        if (i == size()) return;\n        diff_.add(i,\
    \ value);\n        weighted_.add(i, value * T(i));\n    }\n\npublic:\n    using\
    \ size_type = std::size_t;\n    explicit RangeFenwickTree(size_type n) : diff_(n),\
    \ weighted_(n) {}\n    explicit RangeFenwickTree(const std::vector<T>& a)\n  \
    \      : diff_(differences(a, false)), weighted_(differences(a, true)) {}\n  \
    \  size_type size() const noexcept { return diff_.size(); }\n    void add(size_type\
    \ l, size_type r, const T& value) {\n        if (l > r || r > size()) throw std::out_of_range(\"\
    RangeFenwick range\");\n        if (l == r) return;\n        endpoint(l, value);\n\
    \        if (r != size()) endpoint(r, T{} - value);\n    }\n    T prefix_sum(size_type\
    \ r) const { return diff_.prefix_sum(r) * T(r) - weighted_.prefix_sum(r); }\n\
    \    T sum(size_type l, size_type r) const {\n        if (l > r) throw std::out_of_range(\"\
    RangeFenwick range\");\n        return prefix_sum(r) - prefix_sum(l);\n    }\n\
    \    T get(size_type i) const {\n        if (i >= size()) throw std::out_of_range(\"\
    RangeFenwick index\");\n        return sum(i, i + 1);\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/string/Manacher.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/Manacher.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#line 8 \"daily/string/Manacher.hpp\"\
    \n\nnamespace eez::daily {\n\nclass Manacher {\n    std::vector<std::size_t> odd_,\
    \ even_;\n\n    template<bool Odd, class Seq>\n    static std::vector<std::size_t>\
    \ radii(const Seq& s) {\n        const std::size_t n = s.size();\n        std::vector<std::size_t>\
    \ d(n);\n        for (std::size_t i = 0, l = 0, r = 0; i < n; ++i) {\n       \
    \     // [l,r) is the previously reached rightmost palindrome.\n            auto\
    \ k = i < r ? std::min(r - i, d[l + (r - 1 - i) + !Odd]) : std::size_t{Odd};\n\
    \            while (k < i + Odd && k < n - i && s[i - k - !Odd] == s[i + k]) ++k;\n\
    \            d[i] = k;\n            if (i + k > r) {\n                l = i -\
    \ (k - Odd);\n                r = i + k;\n            }\n        }\n        return\
    \ d;\n    }\n\npublic:\n    template<class Seq>\n    explicit Manacher(const Seq&\
    \ s) : odd_(radii<true>(s)), even_(radii<false>(s)) {}\n\n    const std::vector<std::size_t>&\
    \ odd() const { return odd_; }\n    const std::vector<std::size_t>& even() const\
    \ { return even_; }\n\n    bool is_palindrome(std::size_t l, std::size_t r) const\
    \ {\n        assert(l <= r && r <= odd_.size());\n        const auto len = r -\
    \ l, m = l + len / 2;\n        return !len || (len % 2 ? odd_[m] > len / 2 : even_[m]\
    \ >= len / 2);\n    }\n\n    std::pair<std::size_t, std::size_t> longest() const\
    \ {\n        std::size_t l = 0, r = 0;\n        for (std::size_t i = 0; i < odd_.size();\
    \ ++i) {\n            if (odd_[i] + (odd_[i] - 1) > r - l) {\n               \
    \ l = i - (odd_[i] - 1);\n                r = i + odd_[i];\n            }\n  \
    \          if (even_[i] + even_[i] > r - l) {\n                l = i - even_[i];\n\
    \                r = i + even_[i];\n            }\n        }\n        return {l,\
    \ r};\n    }\n};\n\n} // namespace eez::daily\n#line 6 \"daily/string/PalindromeRangeCounts.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#include <span>\n#line 12 \"daily/string/PalindromeRangeCounts.hpp\"\
    \n\nnamespace eez::daily {\n\ninline std::vector<std::uint64_t> palindrome_range_counts(\n\
    \    const Manacher& m,std::span<const std::pair<std::size_t,std::size_t>> queries)\
    \ {\n    using Z=std::size_t;\n    using U=std::uint64_t;\n    const auto n=m.odd().size();\n\
    \    if (n>std::uint64_t{2147483647}) throw std::length_error(\"palindrome range\
    \ count length\");\n    constexpr auto none=std::numeric_limits<Z>::max();\n \
    \   std::vector<U> pref(n+1,0),out(queries.size());\n    for (Z c=0;c<n;++c) pref[c+1]=pref[c]+m.odd()[c]+m.even()[c];\n\
    \    for (Z i=0;i<queries.size();++i) {\n        const auto [l,r]=queries[i];\n\
    \        if (l>r || r>n) throw std::out_of_range(\"invalid palindrome range\"\
    );\n        out[i]=pref[r]-pref[l];\n    }\n    struct Event { Z center,next;\
    \ };\n    struct Moment {\n        U count=0,sum=0;\n        Moment& operator+=(Moment\
    \ x) { count+=x.count; sum+=x.sum; return *this; }\n        Moment operator-(Moment\
    \ x) const { return {count-x.count,sum-x.sum}; }\n    };\n    auto sweep=[&](bool\
    \ right) {\n        std::vector<Z> head(n+1,none),asks(n+1,none),link(queries.size());\n\
    \        std::vector<Event> events;\n        events.reserve(2*n);\n        auto\
    \ event=[&](Z key,Z c) {\n            events.push_back({c,head[key]});\n     \
    \       head[key]=events.size()-1;\n        };\n        for (Z c=0;c<n;++c) {\n\
    \            if (!right) {\n                event(c+1-m.odd()[c],c);\n       \
    \         event(c-m.even()[c],c);\n            } else {\n                event(n-(c+m.odd()[c]),c);\n\
    \                event(n-(c+m.even()[c]),c);\n            }\n        }\n     \
    \   for (Z i=0;i<queries.size();++i) {\n            const auto [l,r]=queries[i];\n\
    \            const auto bucket=right?n-r:l;\n            link[i]=asks[bucket];\n\
    \            asks[bucket]=i;\n        }\n        FenwickTree<Moment> active(n);\n\
    \        for (Z key=0;key<=n;++key) {\n            // Strict inequality: equal\
    \ reaches have zero clipping loss.\n            for (Z i=asks[key];i!=none;i=link[i])\
    \ {\n                const auto [l,r]=queries[i];\n                const auto\
    \ mid=l+(r-l)/2+(r-l)%2;\n                const auto v=right?active.sum(mid,r):active.sum(l,mid);\n\
    \                out[i]-=U(key)*v.count-v.sum;\n            }\n            for\
    \ (Z e=head[key];e!=none;e=events[e].next) active.add(events[e].center,{1,U(key)});\n\
    \        }\n    };\n    sweep(false); sweep(true);\n    return out;\n}\n\ntemplate<class\
    \ Seq>\nstd::vector<std::uint64_t> palindrome_range_counts(\n    const Seq& s,std::span<const\
    \ std::pair<std::size_t,std::size_t>> queries) {\n    if (s.size()>std::uint64_t{2147483647})\
    \ throw std::length_error(\"palindrome range count length\");\n    return palindrome_range_counts(Manacher(s),queries);\n\
    }\n\n} // namespace eez::daily\n#line 3 \"tests/daily_palindrome_range_counts.cpp\"\
    \n#include <random>\n#include <string>\n#include <string_view>\nusing namespace\
    \ eez::daily;\nusing Z=std::size_t;\nusing Q=std::pair<Z,Z>;\nusing U=std::uint64_t;\n\
    \ntemplate<class Seq>\nvoid check(const Seq& s) {\n    const Z n=s.size();\n \
    \   std::vector<Q> queries;\n    std::vector<U> expected;\n    for (Z l=0;l<=n;++l)\
    \ for (Z r=l;r<=n;++r) {\n        U count=0;\n        for (Z a=l;a<r;++a) for\
    \ (Z b=a+1;b<=r;++b) {\n            bool pal=true;\n            for (Z k=0;k<(b-a)/2;++k)\
    \ if (s[a+k]!=s[b-1-k]) { pal=false; break; }\n            count+=pal;\n     \
    \   }\n        queries.emplace_back(l,r);\n        expected.push_back(count);\n\
    \    }\n    assert(palindrome_range_counts(s,queries)==expected);\n    const Manacher\
    \ m(s);\n    std::reverse(queries.begin(),queries.end());\n    std::reverse(expected.begin(),expected.end());\n\
    \    assert(palindrome_range_counts(m,queries)==expected);\n}\nint main() {\n\
    \    const Q sample[]={{0,1},{0,4},{1,3},{3,6},{3,5}};\n    assert(palindrome_range_counts(std::string_view(\"\
    caaaba\"),sample)==std::vector<U>({1,7,3,4,2}));\n    for (Z n=0;n<=9;++n) for\
    \ (unsigned mask=0;mask<(1U<<n);++mask) {\n        std::string s(n,'\\0');\n \
    \       for (Z i=0;i<n;++i) if ((mask>>i)&1) s[i]=static_cast<char>(255);\n  \
    \      check(s);\n    }\n    std::mt19937 rng(383);\n    for (int i=0;i<2200;++i)\
    \ {\n        const std::int64_t tokens[]={std::numeric_limits<std::int64_t>::min(),-1,0,\n\
    \                                    std::numeric_limits<std::int64_t>::max()};\n\
    \        std::vector<std::int64_t> s(rng()%22);\n        for (auto& a:s) a=tokens[rng()%4];\n\
    \        check(s);\n    }\n    const Q bad[]={{1,0}};\n    try { palindrome_range_counts(std::string_view(\"\
    z\"),bad); assert(false); }\n    catch (const std::out_of_range&) {}\n    const\
    \ Z n=220000;\n    std::vector<Q> q{{0,n}};\n    for (int i=0;i<200000;++i) {\n\
    \        const Z l=rng()%(n+1),r=rng()%(n+1);\n        q.emplace_back(std::min(l,r),std::max(l,r));\n\
    \    }\n    const auto counts=palindrome_range_counts(std::string(n,'x'),q);\n\
    \    for (Z i=0;i<q.size();++i) {\n        const U len=q[i].second-q[i].first;\n\
    \        assert(counts[i]==len*(len+1)/2);\n    }\n}\n"
  code: "#include \"../daily/string/PalindromeRangeCounts.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <string>\n#include <string_view>\nusing namespace\
    \ eez::daily;\nusing Z=std::size_t;\nusing Q=std::pair<Z,Z>;\nusing U=std::uint64_t;\n\
    \ntemplate<class Seq>\nvoid check(const Seq& s) {\n    const Z n=s.size();\n \
    \   std::vector<Q> queries;\n    std::vector<U> expected;\n    for (Z l=0;l<=n;++l)\
    \ for (Z r=l;r<=n;++r) {\n        U count=0;\n        for (Z a=l;a<r;++a) for\
    \ (Z b=a+1;b<=r;++b) {\n            bool pal=true;\n            for (Z k=0;k<(b-a)/2;++k)\
    \ if (s[a+k]!=s[b-1-k]) { pal=false; break; }\n            count+=pal;\n     \
    \   }\n        queries.emplace_back(l,r);\n        expected.push_back(count);\n\
    \    }\n    assert(palindrome_range_counts(s,queries)==expected);\n    const Manacher\
    \ m(s);\n    std::reverse(queries.begin(),queries.end());\n    std::reverse(expected.begin(),expected.end());\n\
    \    assert(palindrome_range_counts(m,queries)==expected);\n}\nint main() {\n\
    \    const Q sample[]={{0,1},{0,4},{1,3},{3,6},{3,5}};\n    assert(palindrome_range_counts(std::string_view(\"\
    caaaba\"),sample)==std::vector<U>({1,7,3,4,2}));\n    for (Z n=0;n<=9;++n) for\
    \ (unsigned mask=0;mask<(1U<<n);++mask) {\n        std::string s(n,'\\0');\n \
    \       for (Z i=0;i<n;++i) if ((mask>>i)&1) s[i]=static_cast<char>(255);\n  \
    \      check(s);\n    }\n    std::mt19937 rng(383);\n    for (int i=0;i<2200;++i)\
    \ {\n        const std::int64_t tokens[]={std::numeric_limits<std::int64_t>::min(),-1,0,\n\
    \                                    std::numeric_limits<std::int64_t>::max()};\n\
    \        std::vector<std::int64_t> s(rng()%22);\n        for (auto& a:s) a=tokens[rng()%4];\n\
    \        check(s);\n    }\n    const Q bad[]={{1,0}};\n    try { palindrome_range_counts(std::string_view(\"\
    z\"),bad); assert(false); }\n    catch (const std::out_of_range&) {}\n    const\
    \ Z n=220000;\n    std::vector<Q> q{{0,n}};\n    for (int i=0;i<200000;++i) {\n\
    \        const Z l=rng()%(n+1),r=rng()%(n+1);\n        q.emplace_back(std::min(l,r),std::max(l,r));\n\
    \    }\n    const auto counts=palindrome_range_counts(std::string(n,'x'),q);\n\
    \    for (Z i=0;i<q.size();++i) {\n        const U len=q[i].second-q[i].first;\n\
    \        assert(counts[i]==len*(len+1)/2);\n    }\n}\n"
  dependsOn:
  - daily/string/PalindromeRangeCounts.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/string/Manacher.hpp
  isVerificationFile: false
  path: tests/daily_palindrome_range_counts.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_palindrome_range_counts.cpp
layout: document
redirect_from:
- /library/tests/daily_palindrome_range_counts.cpp
- /library/tests/daily_palindrome_range_counts.cpp.html
title: tests/daily_palindrome_range_counts.cpp
---
