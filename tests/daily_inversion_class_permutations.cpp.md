---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionClassPermutations.hpp
    title: "\u8EE2\u5012\u6570\u3092\u56FA\u5B9A\u3057\u305F\u9806\u5217\u306E\u500B\
      \u6570\u30FB\u8F9E\u66F8\u9806\u9806\u4F4D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/InversionClassPermutations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/InversionClassPermutations.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass InversionClassPermutations {\npublic:\n    using Rank = std::uint64_t;\n\
    \nprivate:\n    struct Wide { Rank hi = 0, lo = 0; };\n    static Wide add(Wide\
    \ a, Wide b) {\n        const auto lo = a.lo+b.lo;\n        return {a.hi+b.hi+(lo<a.lo),lo};\n\
    \    }\n    static Wide subtract(Wide a, Wide b) {\n        return {a.hi-b.hi-(a.lo<b.lo),a.lo-b.lo};\n\
    \    }\n    static Wide cap(Wide a) { return a.hi ? Wide{1,0} : a; }\n    std::size_t\
    \ n_, target_ = 0;\n    bool mirror_ = false;\n    std::vector<std::vector<Wide>>\
    \ prefix_;\n\n    static Rank max_inversions(std::size_t n) {\n        return\
    \ n ? Rank(n)*(n-1)/2 : 0;\n    }\n    // Count t-inversion orders on m+1 values\
    \ whose first Lehmer digit is in [l,r).\n    Wide digits(std::size_t m, std::size_t\
    \ t, std::size_t l, std::size_t r) const {\n        if (l >= r || l > t) return\
    \ {};\n        const auto& pref = prefix_[m];\n        const auto low = t >= r\
    \ ? t-r+1 : 0;\n        const auto high = std::min(t-l+1,pref.size()-1);\n   \
    \     return low < high ? subtract(pref[high],pref[low]) : Wide{};\n    }\n  \
    \  Wide first_digits(std::size_t m, std::size_t t, std::size_t k) const {\n  \
    \      return mirror_ ? digits(m,t,m+1-k,m+1) : digits(m,t,0,k);\n    }\n    class\
    \ Available {\n        std::vector<std::size_t> bit_;\n        static std::size_t\
    \ lowbit(std::size_t x) { return x&(0-x); }\n    public:\n        explicit Available(std::size_t\
    \ n) : bit_(n+1) {\n            for (std::size_t i = 1; i <= n; ++i) bit_[i] =\
    \ lowbit(i);\n        }\n        std::size_t less(std::size_t x) const {\n   \
    \         std::size_t v = 0;\n            for (; x; x -= lowbit(x)) v += bit_[x];\n\
    \            return v;\n        }\n        void erase(std::size_t x) {\n     \
    \       for (auto i = x+1; i < bit_.size();) {\n                --bit_[i];\n \
    \               const auto step = lowbit(i);\n                if (step >= bit_.size()-i)\
    \ break;\n                i += step;\n            }\n        }\n        std::size_t\
    \ kth(std::size_t k) const {\n            std::size_t x = 0;\n            for\
    \ (auto d = std::bit_floor(bit_.size()-1); d; d /= 2) {\n                if (d\
    \ >= bit_.size()-x) continue;\n                const auto y = x+d;\n         \
    \       if (bit_[y] <= k) { x = y; k -= bit_[y]; }\n            }\n          \
    \  return x;\n        }\n    };\n\npublic:\n    explicit InversionClassPermutations(std::size_t\
    \ n, Rank inversions) : n_(n) {\n        if (n > std::numeric_limits<std::uint32_t>::max()\
    \ ||\n            n == std::numeric_limits<std::size_t>::max())\n            throw\
    \ std::length_error(\"inversion-class permutation size\");\n        const auto\
    \ total = max_inversions(n);\n        if (inversions > total) throw std::invalid_argument(\"\
    inversion count out of range\");\n        mirror_ = inversions > total-inversions;\n\
    \        const auto target = mirror_ ? total-inversions : inversions;\n      \
    \  if (target > std::numeric_limits<std::size_t>::max()-2)\n            throw\
    \ std::length_error(\"inversion-class degree\");\n        target_ = static_cast<std::size_t>(target);\n\
    \        prefix_.reserve(n+1);\n        prefix_.push_back({Wide{},Wide{0,1}});\n\
    \        for (std::size_t m = 1; m <= n; ++m) {\n            const auto degree\
    \ = static_cast<std::size_t>(std::min(Rank(target_),max_inversions(m)));\n   \
    \         std::vector<Wide> prefix(degree+2);\n            for (std::size_t t\
    \ = 0; t <= degree; ++t)\n                prefix[t+1] = add(prefix[t],cap(digits(m-1,t,0,m)));\n\
    \            prefix_.push_back(std::move(prefix));\n        }\n    }\n\n    std::size_t\
    \ size() const { return n_; }\n    // nullopt means at least 2^64 permutations,\
    \ not zero.\n    std::optional<Rank> count() const {\n        const auto& p =\
    \ prefix_.back();\n        const auto n = subtract(p[target_+1],p[target_]);\n\
    \        if (n.hi) return std::nullopt;\n        return n.lo;\n    }\n\n    std::optional<std::vector<std::size_t>>\
    \ kth(Rank k) const {\n        if (const auto c = count(); c && k >= *c) return\
    \ std::nullopt;\n        Available available(n_);\n        std::vector<std::size_t>\
    \ a;\n        a.reserve(n_);\n        auto remaining = target_;\n        for (auto\
    \ len = n_; len; --len) {\n            std::size_t lo = 1, hi = len;\n       \
    \     while (lo < hi) {\n                const auto mid = std::midpoint(lo,hi);\n\
    \                const auto f = first_digits(len-1,remaining,mid);\n         \
    \       if (f.hi || f.lo > k) hi = mid;\n                else lo = mid+1;\n  \
    \          }\n            k -= first_digits(len-1,remaining,lo-1).lo;\n      \
    \      const auto d = mirror_ ? len-lo : lo-1;\n            const auto v = available.kth(d);\n\
    \            available.erase(v);\n            a.push_back(mirror_ ? n_-1-v : v);\n\
    \            remaining -= d;\n        }\n        return a;\n    }\n\n    // Invalid\
    \ permutations (including wrong inversion class) throw.\n    // A valid permutation\
    \ whose lexicographic rank is at least 2^64 returns nullopt.\n    std::optional<Rank>\
    \ rank(std::span<const std::size_t> p) const {\n        if (p.size() != n_) throw\
    \ std::invalid_argument(\"permutation length\");\n        Available available(n_);\n\
    \        Wide ans;\n        auto remaining = target_, len = n_;\n        for (auto\
    \ x : p) {\n            if (x >= n_) throw std::invalid_argument(\"permutation\
    \ value\");\n            const auto v = mirror_ ? n_-1-x : x, d = available.less(v);\n\
    \            if (available.less(v+1) == d) throw std::invalid_argument(\"repeated\
    \ permutation value\");\n            if (d > remaining || remaining-d > max_inversions(len-1))\n\
    \                throw std::invalid_argument(\"wrong inversion class\");\n   \
    \         ans = cap(add(ans,first_digits(len-1,remaining,mirror_ ? len-1-d : d)));\n\
    \            available.erase(v);\n            remaining -= d;\n            --len;\n\
    \        }\n        if (ans.hi) return std::nullopt;\n        return ans.lo;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"tests/daily_inversion_class_permutations.cpp\"\
    \n\n#line 4 \"tests/daily_inversion_class_permutations.cpp\"\n#include <array>\n\
    #include <cassert>\n#line 9 \"tests/daily_inversion_class_permutations.cpp\"\n\
    #include <random>\n#line 11 \"tests/daily_inversion_class_permutations.cpp\"\n\
    \nusing P = eez::daily::InversionClassPermutations;\nusing Seq = std::vector<std::size_t>;\n\
    using U = std::uint64_t;\n\nstatic U inv(const Seq& a) {\n    U ans = 0;\n   \
    \ for (std::size_t i = 0; i < a.size(); ++i)\n        for (std::size_t j = 0;\
    \ j < i; ++j) ans += a[j] > a[i];\n    return ans;\n}\nstruct Big {\n    std::array<std::uint32_t,4>\
    \ x{};\n    Big& operator+=(const Big& b) {\n        U carry = 0;\n        for\
    \ (std::size_t i = 0; i < x.size(); ++i) {\n            const U z = U(x[i])+b.x[i]+carry;\n\
    \            x[i] = std::uint32_t(z);\n            carry = z>>32;\n        }\n\
    \        assert(!carry);\n        return *this;\n    }\n    std::optional<U> narrow()\
    \ const {\n        if (x[2] || x[3]) return std::nullopt;\n        return U(x[0])\
    \ | (U(x[1])<<32);\n    }\n};\nstatic std::vector<std::vector<Big>> exact_table(std::size_t\
    \ n) {\n    std::vector<std::vector<Big>> f(n+1);\n    f[0].resize(1);\n    f[0][0].x[0]\
    \ = 1;\n    for (std::size_t d = 1; d <= n; ++d) {\n        f[d].resize(d*(d-1)/2+1);\n\
    \        for (std::size_t k = 0; k < f[d-1].size(); ++k)\n            for (std::size_t\
    \ i = 0; i < d; ++i) f[d][k+i] += f[d-1][k];\n    }\n    return f;\n}\nstatic\
    \ Big independent_rank(const std::vector<std::vector<Big>>& f, Seq p, std::size_t\
    \ k) {\n    Seq available(p.size());\n    std::iota(available.begin(),available.end(),0);\n\
    \    Big ans;\n    for (auto x : p) {\n        const auto it = std::find(available.begin(),available.end(),x);\n\
    \        assert(it != available.end());\n        const auto d = std::size_t(it-available.begin());\n\
    \        const auto& next = f[available.size()-1];\n        for (std::size_t i\
    \ = 0; i < d && i <= k; ++i)\n            if (k-i < next.size()) ans += next[k-i];\n\
    \        assert(k >= d);\n        k -= d;\n        available.erase(it);\n    }\n\
    \    assert(k == 0);\n    return ans;\n}\nint main() {\n    for (std::size_t n\
    \ = 0; n <= 8; ++n) {\n        Seq a(n);\n        std::iota(a.begin(),a.end(),0);\n\
    \        std::vector<std::vector<Seq>> bins(n ? n*(n-1)/2+1 : 1);\n        do\
    \ { bins[inv(a)].push_back(a); } while (std::next_permutation(a.begin(),a.end()));\n\
    \        for (std::size_t k = 0; k < bins.size(); ++k) {\n            const P\
    \ p(n,k);\n            assert(p.count() == bins[k].size());\n            for (std::size_t\
    \ i = 0; i < bins[k].size(); ++i) {\n                assert(p.kth(i) == bins[k][i]);\n\
    \                assert(p.rank(bins[k][i]) == i);\n            }\n           \
    \ assert(!p.kth(bins[k].size()));\n        }\n    }\n    bool bad = false;\n \
    \   try { (void)P(0,1); } catch (const std::invalid_argument&) { bad = true; }\n\
    \    assert(bad);\n    for (const Seq& a : {Seq{0,0,2},Seq{0,1},Seq{0,1,3},Seq{0,1,2}})\
    \ {\n        bad = false;\n        try { (void)P(3,1).rank(a); } catch (const\
    \ std::invalid_argument&) { bad = true; }\n        assert(bad);\n    }\n    const\
    \ auto f = exact_table(32);\n    const auto top = std::numeric_limits<U>::max();\n\
    \    std::mt19937_64 rng(3979);\n    for (std::size_t n = 18; n <= 32; ++n)\n\
    \      for (std::size_t k = 0; k < f[n].size(); ++k) {\n        const P p(n,k);\n\
    \        const auto count = f[n][k].narrow();\n        assert(p.count() == count);\n\
    \        const U variants[] = {0,count ? *count-1 : top,count ? rng()%*count :\
    \ rng()};\n        for (auto r : variants) {\n            const auto a = p.kth(r);\n\
    \            assert(a && inv(*a) == k && p.rank(*a) == r);\n            assert(independent_rank(f,*a,k).narrow()\
    \ == r);\n        }\n        if (!count) {\n            auto mirror = P(n,n*(n-1)/2-k);\n\
    \            const auto a = *mirror.kth(0);\n            auto last = a;\n    \
    \        for (auto& v : last) v = n-1-v;\n            assert(!p.rank(last));\n\
    \            assert(!independent_rank(f,last,k).narrow());\n        }\n      }\n\
    \    constexpr std::size_t n = 27000;\n    const P almost_sorted(n,1), almost_reversed(n,U(n)*(n-1)/2-1);\n\
    \    assert(almost_sorted.count() == n-1 && almost_reversed.count() == n-1);\n\
    \    auto first = almost_sorted.kth(0);\n    assert(first && first->back() ==\
    \ n-2 && almost_sorted.rank(*first) == 0);\n    const auto last = almost_reversed.kth(n-2);\n\
    \    assert(last && almost_reversed.rank(*last) == n-2);\n}\n"
  code: "#include \"../daily/algorithm/InversionClassPermutations.hpp\"\n\n#include\
    \ <algorithm>\n#include <array>\n#include <cassert>\n#include <cstdint>\n#include\
    \ <limits>\n#include <numeric>\n#include <random>\n#include <vector>\n\nusing\
    \ P = eez::daily::InversionClassPermutations;\nusing Seq = std::vector<std::size_t>;\n\
    using U = std::uint64_t;\n\nstatic U inv(const Seq& a) {\n    U ans = 0;\n   \
    \ for (std::size_t i = 0; i < a.size(); ++i)\n        for (std::size_t j = 0;\
    \ j < i; ++j) ans += a[j] > a[i];\n    return ans;\n}\nstruct Big {\n    std::array<std::uint32_t,4>\
    \ x{};\n    Big& operator+=(const Big& b) {\n        U carry = 0;\n        for\
    \ (std::size_t i = 0; i < x.size(); ++i) {\n            const U z = U(x[i])+b.x[i]+carry;\n\
    \            x[i] = std::uint32_t(z);\n            carry = z>>32;\n        }\n\
    \        assert(!carry);\n        return *this;\n    }\n    std::optional<U> narrow()\
    \ const {\n        if (x[2] || x[3]) return std::nullopt;\n        return U(x[0])\
    \ | (U(x[1])<<32);\n    }\n};\nstatic std::vector<std::vector<Big>> exact_table(std::size_t\
    \ n) {\n    std::vector<std::vector<Big>> f(n+1);\n    f[0].resize(1);\n    f[0][0].x[0]\
    \ = 1;\n    for (std::size_t d = 1; d <= n; ++d) {\n        f[d].resize(d*(d-1)/2+1);\n\
    \        for (std::size_t k = 0; k < f[d-1].size(); ++k)\n            for (std::size_t\
    \ i = 0; i < d; ++i) f[d][k+i] += f[d-1][k];\n    }\n    return f;\n}\nstatic\
    \ Big independent_rank(const std::vector<std::vector<Big>>& f, Seq p, std::size_t\
    \ k) {\n    Seq available(p.size());\n    std::iota(available.begin(),available.end(),0);\n\
    \    Big ans;\n    for (auto x : p) {\n        const auto it = std::find(available.begin(),available.end(),x);\n\
    \        assert(it != available.end());\n        const auto d = std::size_t(it-available.begin());\n\
    \        const auto& next = f[available.size()-1];\n        for (std::size_t i\
    \ = 0; i < d && i <= k; ++i)\n            if (k-i < next.size()) ans += next[k-i];\n\
    \        assert(k >= d);\n        k -= d;\n        available.erase(it);\n    }\n\
    \    assert(k == 0);\n    return ans;\n}\nint main() {\n    for (std::size_t n\
    \ = 0; n <= 8; ++n) {\n        Seq a(n);\n        std::iota(a.begin(),a.end(),0);\n\
    \        std::vector<std::vector<Seq>> bins(n ? n*(n-1)/2+1 : 1);\n        do\
    \ { bins[inv(a)].push_back(a); } while (std::next_permutation(a.begin(),a.end()));\n\
    \        for (std::size_t k = 0; k < bins.size(); ++k) {\n            const P\
    \ p(n,k);\n            assert(p.count() == bins[k].size());\n            for (std::size_t\
    \ i = 0; i < bins[k].size(); ++i) {\n                assert(p.kth(i) == bins[k][i]);\n\
    \                assert(p.rank(bins[k][i]) == i);\n            }\n           \
    \ assert(!p.kth(bins[k].size()));\n        }\n    }\n    bool bad = false;\n \
    \   try { (void)P(0,1); } catch (const std::invalid_argument&) { bad = true; }\n\
    \    assert(bad);\n    for (const Seq& a : {Seq{0,0,2},Seq{0,1},Seq{0,1,3},Seq{0,1,2}})\
    \ {\n        bad = false;\n        try { (void)P(3,1).rank(a); } catch (const\
    \ std::invalid_argument&) { bad = true; }\n        assert(bad);\n    }\n    const\
    \ auto f = exact_table(32);\n    const auto top = std::numeric_limits<U>::max();\n\
    \    std::mt19937_64 rng(3979);\n    for (std::size_t n = 18; n <= 32; ++n)\n\
    \      for (std::size_t k = 0; k < f[n].size(); ++k) {\n        const P p(n,k);\n\
    \        const auto count = f[n][k].narrow();\n        assert(p.count() == count);\n\
    \        const U variants[] = {0,count ? *count-1 : top,count ? rng()%*count :\
    \ rng()};\n        for (auto r : variants) {\n            const auto a = p.kth(r);\n\
    \            assert(a && inv(*a) == k && p.rank(*a) == r);\n            assert(independent_rank(f,*a,k).narrow()\
    \ == r);\n        }\n        if (!count) {\n            auto mirror = P(n,n*(n-1)/2-k);\n\
    \            const auto a = *mirror.kth(0);\n            auto last = a;\n    \
    \        for (auto& v : last) v = n-1-v;\n            assert(!p.rank(last));\n\
    \            assert(!independent_rank(f,last,k).narrow());\n        }\n      }\n\
    \    constexpr std::size_t n = 27000;\n    const P almost_sorted(n,1), almost_reversed(n,U(n)*(n-1)/2-1);\n\
    \    assert(almost_sorted.count() == n-1 && almost_reversed.count() == n-1);\n\
    \    auto first = almost_sorted.kth(0);\n    assert(first && first->back() ==\
    \ n-2 && almost_sorted.rank(*first) == 0);\n    const auto last = almost_reversed.kth(n-2);\n\
    \    assert(last && almost_reversed.rank(*last) == n-2);\n}\n"
  dependsOn:
  - daily/algorithm/InversionClassPermutations.hpp
  isVerificationFile: false
  path: tests/daily_inversion_class_permutations.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_inversion_class_permutations.cpp
layout: document
redirect_from:
- /library/tests/daily_inversion_class_permutations.cpp
- /library/tests/daily_inversion_class_permutations.cpp.html
title: tests/daily_inversion_class_permutations.cpp
---
