---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/RangeAddValueOrder.hpp
    title: "\u533A\u9593\u52A0\u7B97\u3064\u304D\u306E\u5024\u57DF\u500B\u6570\u30FB\
      \u9806\u4F4D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/RangeAddValueOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeAddValueOrder.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass RangeAddValueOrder {\n    using U = std::uint64_t;\n    using I =\
    \ std::int64_t;\n    static constexpr U sign = U{1} << 63;\n    static constexpr\
    \ U umax = std::numeric_limits<U>::max();\n    struct Block {\n        std::vector<U>\
    \ keys, sorted;\n        U shift = 0;\n        void sort_keys() {\n          \
    \  std::copy(keys.begin(), keys.end(), sorted.begin());\n            std::sort(sorted.begin(),\
    \ sorted.end());\n        }\n        void push() {\n            for (auto& x :\
    \ keys) x += shift;\n            shift = 0;\n        }\n    };\n    std::size_t\
    \ n_, width_;\n    std::vector<Block> blocks_;\n\n    static U encode(I x) { return\
    \ static_cast<U>(x) + sign; }\n    static I decode(U x) {\n        return x <\
    \ sign ? std::numeric_limits<I>::min() + static_cast<I>(x)\n                 \
    \       : static_cast<I>(x - sign);\n    }\n    static std::size_t default_width(std::size_t\
    \ n) {\n        std::size_t s = 1;\n        while (s < n / s) ++s;\n        return\
    \ s;\n    }\n    void check(std::size_t l, std::size_t r) const {\n        if\
    \ (l > r || r > n_) throw std::out_of_range(\"RangeAddValueOrder range\");\n \
    \   }\n\n    // All actual updates were checked; the translated sorted keys keep\
    \ their order\n    // even when the cumulative (unsigned) block shift wraps around.\n\
    \    template<bool Inclusive>\n    static std::size_t bound(const Block& b, U\
    \ value) {\n        std::size_t lo = 0, hi = b.sorted.size();\n        while (lo\
    \ < hi) {\n            const auto m = lo + (hi - lo) / 2;\n            const U\
    \ x = b.sorted[m] + b.shift;\n            if (x < value || (Inclusive && x ==\
    \ value)) lo = m + 1;\n            else hi = m;\n        }\n        return lo;\n\
    \    }\n\n    template<bool Inclusive>\n    std::size_t count(std::size_t l, std::size_t\
    \ r, U value) const {\n        std::size_t answer = 0;\n        while (l < r)\
    \ {\n            const auto& b = blocks_[l / width_];\n            const auto\
    \ at = l % width_;\n            const auto len = std::min(r - l, b.keys.size()\
    \ - at);\n            if (at == 0 && len == b.keys.size()) answer += bound<Inclusive>(b,\
    \ value);\n            else for (std::size_t j = at; j < at + len; ++j) {\n  \
    \              const U x = b.keys[j] + b.shift;\n                answer += x <\
    \ value || (Inclusive && x == value);\n            }\n            l += len;\n\
    \        }\n        return answer;\n    }\n\npublic:\n    explicit RangeAddValueOrder(const\
    \ std::vector<I>& values, std::size_t block_size = 0)\n        : n_(values.size()),\
    \ width_(block_size ? block_size : default_width(n_)) {\n        for (std::size_t\
    \ l = 0; l < n_;) {\n            const auto len = std::min(n_ - l, width_);\n\
    \            auto& b = blocks_.emplace_back();\n            b.keys.reserve(len);\n\
    \            b.sorted.resize(len);\n            for (std::size_t j = 0; j < len;\
    \ ++j) b.keys.push_back(encode(values[l + j]));\n            b.sort_keys();\n\
    \            l += len;\n        }\n    }\n    std::size_t size() const { return\
    \ n_; }\n    I get(std::size_t i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    RangeAddValueOrder index\");\n        const auto& b = blocks_[i / width_];\n \
    \       return decode(b.keys[i % width_] + b.shift);\n    }\n\n    // If even\
    \ one value would overflow int64_t, leave the whole array unchanged.\n    void\
    \ add(std::size_t l, std::size_t r, I delta) {\n        check(l, r);\n       \
    \ if (delta == 0) return;\n        const U shift = static_cast<U>(delta);\n  \
    \      const auto fits = [delta, shift](U x) {\n            return delta > 0 ?\
    \ x <= umax - shift : x >= U{0} - shift;\n        };\n        for (auto i = l;\
    \ i < r;) {\n            const auto& b = blocks_[i / width_];\n            const\
    \ auto at = i % width_, len = std::min(r - i, b.keys.size() - at);\n         \
    \   if (at == 0 && len == b.keys.size()) {\n                if (!fits((delta >\
    \ 0 ? b.sorted.back() : b.sorted.front()) + b.shift))\n                    throw\
    \ std::overflow_error(\"RangeAddValueOrder overflow\");\n            } else {\n\
    \                for (std::size_t j = at; j < at + len; ++j)\n               \
    \     if (!fits(b.keys[j] + b.shift))\n                        throw std::overflow_error(\"\
    RangeAddValueOrder overflow\");\n            }\n            i += len;\n      \
    \  }\n        while (l < r) {\n            auto& b = blocks_[l / width_];\n  \
    \          const auto at = l % width_, len = std::min(r - l, b.keys.size() - at);\n\
    \            if (at == 0 && len == b.keys.size()) b.shift += shift;\n        \
    \    else {\n                b.push();\n                for (std::size_t j = at;\
    \ j < at + len; ++j) b.keys[j] += shift;\n                b.sort_keys();\n   \
    \         }\n            l += len;\n        }\n    }\n\n    std::size_t count_less(std::size_t\
    \ l, std::size_t r, I value) const {\n        check(l, r);\n        return count<false>(l,\
    \ r, encode(value));\n    }\n\n    std::size_t count_band(std::size_t l, std::size_t\
    \ r, I low, I high) const {\n        check(l, r);\n        if (low > high) return\
    \ 0;\n        return count<true>(l, r, encode(high)) - count<false>(l, r, encode(low));\n\
    \    }\n\n    std::optional<I> kth(std::size_t l, std::size_t r, std::size_t k)\
    \ const {\n        check(l, r);\n        if (k >= r - l) return std::nullopt;\n\
    \        U low = 0, high = umax;\n        while (low < high) {\n            const\
    \ U m = low + (high - low) / 2;\n            if (count<true>(l, r, m) > k) high\
    \ = m;\n            else low = m + 1;\n        }\n        return decode(low);\n\
    \    }\n\n    std::optional<std::size_t> first_in_band(std::size_t l, std::size_t\
    \ r, I low, I high) const {\n        check(l, r);\n        if (low > high) return\
    \ std::nullopt;\n        const U lo = encode(low), hi = encode(high);\n      \
    \  while (l < r) {\n            const auto& b = blocks_[l / width_];\n       \
    \     const auto at = l % width_, len = std::min(r - l, b.keys.size() - at);\n\
    \            if (at != 0 || len != b.keys.size() || bound<false>(b, lo) != bound<true>(b,\
    \ hi))\n                for (std::size_t j = at; j < at + len; ++j) {\n      \
    \              const U x = b.keys[j] + b.shift;\n                    if (lo <=\
    \ x && x <= hi) return l + (j - at);\n                }\n            l += len;\n\
    \        }\n        return std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n\
    #line 3 \"tests/daily_range_add_value_order.cpp\"\n#include <array>\n#include\
    \ <bit>\n#include <cassert>\n#line 8 \"tests/daily_range_add_value_order.cpp\"\
    \n#include <random>\n#line 10 \"tests/daily_range_add_value_order.cpp\"\n\nusing\
    \ eez::daily::RangeAddValueOrder;\nusing I = std::int64_t;\nconstexpr I low =\
    \ std::numeric_limits<I>::min();\nconstexpr I high = std::numeric_limits<I>::max();\n\
    int main() {\n    std::mt19937_64 gen(7572223);\n    const auto value = [&] {\n\
    \        switch (gen() % 5) {\n            case 0: return low + static_cast<I>(gen()\
    \ % 30);\n            case 1: return high - static_cast<I>(gen() % 30);\n    \
    \        case 2: return std::bit_cast<I>(gen());\n            default: return\
    \ static_cast<I>(gen() % 101) - 50;\n        }\n    };\n    for (unsigned t =\
    \ 0; t < 380; ++t) {\n        const std::size_t n = t % 83;\n        std::vector<I>\
    \ a(n);\n        for (auto& x : a) x = value();\n        RangeAddValueOrder ds(a,\
    \ t % 18);\n        for (int iter = 0; iter < 90; ++iter) {\n            auto\
    \ l = gen() % (n + 1), r = gen() % (n + 1);\n            if (l > r) std::swap(l,\
    \ r);\n            if (iter % 7 == 0) l = 0, r = n;\n            if (iter % 2\
    \ == 0) {\n                I d = value();\n                bool rejected = false,\
    \ expected = false;\n                for (auto i = l; i < r; ++i)\n          \
    \          expected |= (d > 0 && a[i] > high - d) || (d < 0 && a[i] < low - d);\n\
    \                try { ds.add(l, r, d); }\n                catch (const std::overflow_error&)\
    \ { rejected = true; }\n                assert(rejected == expected);\n      \
    \          if (!rejected) for (auto i = l; i < r; ++i) a[i] += d;\n          \
    \      for (std::size_t i = 0; i < n; ++i) assert(ds.get(i) == a[i]);\n      \
    \      }\n            I lo = value(), hi = value();\n            if (lo > hi &&\
    \ iter % 4 != 0) std::swap(lo, hi);\n            std::vector<I> sorted;\n    \
    \        std::size_t count = 0;\n            std::optional<std::size_t> first;\n\
    \            for (auto i = l; i < r; ++i) {\n                sorted.push_back(a[i]);\n\
    \                if (lo <= a[i] && a[i] <= hi) {\n                    ++count;\n\
    \                    if (!first) first = i;\n                }\n            }\n\
    \            std::sort(sorted.begin(), sorted.end());\n            assert(ds.count_band(l,\
    \ r, lo, hi) == count);\n            assert(ds.count_less(l, r, lo) ==\n     \
    \           static_cast<std::size_t>(std::lower_bound(sorted.begin(), sorted.end(),\
    \ lo) - sorted.begin()));\n            assert(ds.first_in_band(l, r, lo, hi) ==\
    \ first);\n            auto k = gen() % (r - l + 1);\n            if (k == sorted.size())\
    \ assert(!ds.kth(l, r, k));\n            else assert(ds.kth(l, r, k) == sorted[k]);\n\
    \        }\n    }\n\n    // Translate all the way across the signed domain before\
    \ materializing.\n    RangeAddValueOrder across({low, low + 1, low + 2, low +\
    \ 3}, 4);\n    across.add(0, 4, high);\n    across.add(0, 4, high - 3);\n    assert(across.kth(0,\
    \ 4, 0) == high - 4);\n    assert(across.kth(0, 4, 3) == high - 1);\n    across.add(1,\
    \ 2, low);\n    assert(across.get(1) == -4);\n    across.add(0, 4, low + 4);\n\
    \    assert(across.get(1) == low);\n    assert(across.count_band(0, 4, low, high)\
    \ == 4);\n    assert(across.first_in_band(0, 4, low, low) == 1);\n    try { across.add(0,\
    \ 4, -1); assert(false); }\n    catch (const std::overflow_error&) {}\n    assert(across.kth(0,\
    \ 4, 0) == low);\n    assert(across.kth(0, 4, 3) == 2);\n\n    RangeAddValueOrder\
    \ atomic({0, 1, 2, 3, 4, high}, 2);\n    try { atomic.add(0, 6, 1); assert(false);\
    \ }\n    catch (const std::overflow_error&) {}\n    assert(atomic.get(0) == 0\
    \ && atomic.get(5) == high);\n    try { atomic.add(1, 6, 1); assert(false); }\n\
    \    catch (const std::overflow_error&) {}\n    assert(atomic.get(1) == 1);\n\
    \    try { (void)atomic.count_band(2, 1, 4, 3); assert(false); }\n    catch (const\
    \ std::out_of_range&) {}\n\n    // Projection: prefix sums under point changes;\
    \ first integral equal-sum cut.\n    std::vector<I> a(80), prefix(81);\n    RangeAddValueOrder\
    \ cuts(prefix);\n    for (int iter = 0; iter < 1500; ++iter) {\n        const\
    \ auto i = gen() % a.size();\n        const I d = static_cast<I>(gen() % 41) -\
    \ 20;\n        a[i] += d;\n        cuts.add(i + 1, cuts.size(), d);\n        for\
    \ (std::size_t j = 0; j < a.size(); ++j) prefix[j + 1] = prefix[j] + a[j];\n \
    \       if (prefix.back() % 2) continue;\n        auto it = std::find(prefix.begin()\
    \ + 1, prefix.end() - 1, prefix.back() / 2);\n        auto got = cuts.first_in_band(1,\
    \ a.size(), prefix.back() / 2, prefix.back() / 2);\n        assert(got == (it\
    \ == prefix.end() - 1 ? std::nullopt :\n                          std::optional<std::size_t>(it\
    \ - prefix.begin())));\n    }\n    std::vector<I> large(140000);\n    RangeAddValueOrder\
    \ many(large);\n    for (int i = 1; i <= 1000; ++i) many.add(i, large.size() -\
    \ i, 1);\n    assert(many.count_band(0, large.size(), 1000, high) == 138000);\n\
    \    assert(many.first_in_band(0, large.size(), 999, 999) == 999);\n}\n"
  code: "#include \"../daily/data-structure/RangeAddValueOrder.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cassert>\n#include <cstdint>\n#include\
    \ <limits>\n#include <random>\n#include <vector>\n\nusing eez::daily::RangeAddValueOrder;\n\
    using I = std::int64_t;\nconstexpr I low = std::numeric_limits<I>::min();\nconstexpr\
    \ I high = std::numeric_limits<I>::max();\nint main() {\n    std::mt19937_64 gen(7572223);\n\
    \    const auto value = [&] {\n        switch (gen() % 5) {\n            case\
    \ 0: return low + static_cast<I>(gen() % 30);\n            case 1: return high\
    \ - static_cast<I>(gen() % 30);\n            case 2: return std::bit_cast<I>(gen());\n\
    \            default: return static_cast<I>(gen() % 101) - 50;\n        }\n  \
    \  };\n    for (unsigned t = 0; t < 380; ++t) {\n        const std::size_t n =\
    \ t % 83;\n        std::vector<I> a(n);\n        for (auto& x : a) x = value();\n\
    \        RangeAddValueOrder ds(a, t % 18);\n        for (int iter = 0; iter <\
    \ 90; ++iter) {\n            auto l = gen() % (n + 1), r = gen() % (n + 1);\n\
    \            if (l > r) std::swap(l, r);\n            if (iter % 7 == 0) l = 0,\
    \ r = n;\n            if (iter % 2 == 0) {\n                I d = value();\n \
    \               bool rejected = false, expected = false;\n                for\
    \ (auto i = l; i < r; ++i)\n                    expected |= (d > 0 && a[i] > high\
    \ - d) || (d < 0 && a[i] < low - d);\n                try { ds.add(l, r, d); }\n\
    \                catch (const std::overflow_error&) { rejected = true; }\n   \
    \             assert(rejected == expected);\n                if (!rejected) for\
    \ (auto i = l; i < r; ++i) a[i] += d;\n                for (std::size_t i = 0;\
    \ i < n; ++i) assert(ds.get(i) == a[i]);\n            }\n            I lo = value(),\
    \ hi = value();\n            if (lo > hi && iter % 4 != 0) std::swap(lo, hi);\n\
    \            std::vector<I> sorted;\n            std::size_t count = 0;\n    \
    \        std::optional<std::size_t> first;\n            for (auto i = l; i < r;\
    \ ++i) {\n                sorted.push_back(a[i]);\n                if (lo <= a[i]\
    \ && a[i] <= hi) {\n                    ++count;\n                    if (!first)\
    \ first = i;\n                }\n            }\n            std::sort(sorted.begin(),\
    \ sorted.end());\n            assert(ds.count_band(l, r, lo, hi) == count);\n\
    \            assert(ds.count_less(l, r, lo) ==\n                static_cast<std::size_t>(std::lower_bound(sorted.begin(),\
    \ sorted.end(), lo) - sorted.begin()));\n            assert(ds.first_in_band(l,\
    \ r, lo, hi) == first);\n            auto k = gen() % (r - l + 1);\n         \
    \   if (k == sorted.size()) assert(!ds.kth(l, r, k));\n            else assert(ds.kth(l,\
    \ r, k) == sorted[k]);\n        }\n    }\n\n    // Translate all the way across\
    \ the signed domain before materializing.\n    RangeAddValueOrder across({low,\
    \ low + 1, low + 2, low + 3}, 4);\n    across.add(0, 4, high);\n    across.add(0,\
    \ 4, high - 3);\n    assert(across.kth(0, 4, 0) == high - 4);\n    assert(across.kth(0,\
    \ 4, 3) == high - 1);\n    across.add(1, 2, low);\n    assert(across.get(1) ==\
    \ -4);\n    across.add(0, 4, low + 4);\n    assert(across.get(1) == low);\n  \
    \  assert(across.count_band(0, 4, low, high) == 4);\n    assert(across.first_in_band(0,\
    \ 4, low, low) == 1);\n    try { across.add(0, 4, -1); assert(false); }\n    catch\
    \ (const std::overflow_error&) {}\n    assert(across.kth(0, 4, 0) == low);\n \
    \   assert(across.kth(0, 4, 3) == 2);\n\n    RangeAddValueOrder atomic({0, 1,\
    \ 2, 3, 4, high}, 2);\n    try { atomic.add(0, 6, 1); assert(false); }\n    catch\
    \ (const std::overflow_error&) {}\n    assert(atomic.get(0) == 0 && atomic.get(5)\
    \ == high);\n    try { atomic.add(1, 6, 1); assert(false); }\n    catch (const\
    \ std::overflow_error&) {}\n    assert(atomic.get(1) == 1);\n    try { (void)atomic.count_band(2,\
    \ 1, 4, 3); assert(false); }\n    catch (const std::out_of_range&) {}\n\n    //\
    \ Projection: prefix sums under point changes; first integral equal-sum cut.\n\
    \    std::vector<I> a(80), prefix(81);\n    RangeAddValueOrder cuts(prefix);\n\
    \    for (int iter = 0; iter < 1500; ++iter) {\n        const auto i = gen() %\
    \ a.size();\n        const I d = static_cast<I>(gen() % 41) - 20;\n        a[i]\
    \ += d;\n        cuts.add(i + 1, cuts.size(), d);\n        for (std::size_t j\
    \ = 0; j < a.size(); ++j) prefix[j + 1] = prefix[j] + a[j];\n        if (prefix.back()\
    \ % 2) continue;\n        auto it = std::find(prefix.begin() + 1, prefix.end()\
    \ - 1, prefix.back() / 2);\n        auto got = cuts.first_in_band(1, a.size(),\
    \ prefix.back() / 2, prefix.back() / 2);\n        assert(got == (it == prefix.end()\
    \ - 1 ? std::nullopt :\n                          std::optional<std::size_t>(it\
    \ - prefix.begin())));\n    }\n    std::vector<I> large(140000);\n    RangeAddValueOrder\
    \ many(large);\n    for (int i = 1; i <= 1000; ++i) many.add(i, large.size() -\
    \ i, 1);\n    assert(many.count_band(0, large.size(), 1000, high) == 138000);\n\
    \    assert(many.first_in_band(0, large.size(), 999, 999) == 999);\n}\n"
  dependsOn:
  - daily/data-structure/RangeAddValueOrder.hpp
  isVerificationFile: false
  path: tests/daily_range_add_value_order.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_range_add_value_order.cpp
layout: document
redirect_from:
- /library/tests/daily_range_add_value_order.cpp
- /library/tests/daily_range_add_value_order.cpp.html
title: tests/daily_range_add_value_order.cpp
---
