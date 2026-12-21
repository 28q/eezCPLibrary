---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicMaskPatternCount.hpp
    title: "\u52D5\u7684\u306A\u30D3\u30C3\u30C8\u30DE\u30B9\u30AF\u591A\u91CD\u96C6\
      \u5408\u306E\u6761\u4EF6\u4ED8\u304D\u500B\u6570\u30FB\u9806\u4F4D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DynamicMaskPatternCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicMaskPatternCount.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass DynamicMaskPatternCount {\n\
    \    using Mask = std::uint32_t;\n    using U = std::uint64_t;\npublic:\n    explicit\
    \ DynamicMaskPatternCount(unsigned bits, std::span<const U> frequencies = {})\n\
    \        : bits_(bits), low_bits_(bits/2) {\n        if (bits > 22) throw std::invalid_argument(\"\
    DynamicMaskPatternCount width\");\n        const Mask n = Mask{1} << bits_;\n\
    \        all_ = n-1;\n        low_ = (Mask{1} << low_bits_)-1;\n        high_\
    \ = all_^low_;\n        if (!frequencies.empty() && frequencies.size() != n)\n\
    \            throw std::invalid_argument(\"DynamicMaskPatternCount frequencies\"\
    );\n        for (const U f : frequencies) {\n            if (f > std::numeric_limits<U>::max()-total_)\n\
    \                throw std::overflow_error(\"DynamicMaskPatternCount total\");\n\
    \            total_ += f;\n        }\n        exact_.resize(n);\n        if (!frequencies.empty())\
    \ std::copy(frequencies.begin(),frequencies.end(),exact_.begin());\n        subsets_\
    \ = supersets_ = exact_;\n        if (!total_) return;\n        for (unsigned\
    \ bit = 0; bit < bits_; ++bit) {\n            const Mask b = Mask{1} << bit;\n\
    \            for (Mask i = 0; i < n; i += 2*b)\n                for (Mask mask\
    \ = i; mask < i+b; ++mask) {\n                    if (bit < low_bits_) subsets_[mask+b]\
    \ += subsets_[mask];\n                    else supersets_[mask] += supersets_[mask+b];\n\
    \                }\n        }\n    }\n\n    unsigned bits() const { return bits_;\
    \ }\n    Mask universe_mask() const { return all_; }\n    U size() const { return\
    \ total_; }\n    U frequency(Mask mask) const { check(mask); return exact_[mask];\
    \ }\n\n    void insert(Mask mask,U copies = 1) {\n        check(mask);\n     \
    \   if (copies > std::numeric_limits<U>::max()-total_)\n            throw std::overflow_error(\"\
    DynamicMaskPatternCount total\");\n        if (copies) shift(mask,copies,true);\n\
    \    }\n    bool erase(Mask mask,U copies = 1) {\n        check(mask);\n     \
    \   if (copies > exact_[mask]) return false;\n        if (copies) shift(mask,copies,false);\n\
    \        return true;\n    }\n\n    // Count x with required subset of x and x\
    \ subset of allowed.\n    U count(Mask required,Mask allowed) const {\n      \
    \  check(required); check(allowed);\n        return count_pattern(required,allowed);\n\
    \    }\n\n    U count_subsets(Mask bound) const { return count(0,bound); }\n \
    \   U count_supersets(Mask bound) const { return count(bound,all_); }\n    U count_intersection(Mask\
    \ fixed,Mask value) const {\n        check(fixed); check(value);\n        if (value\
    \ & ~fixed) return 0;\n        return count_pattern(value,all_^(fixed^value));\n\
    \    }\n\n    std::optional<Mask> kth(Mask required,Mask allowed,U rank) const\
    \ {\n        check(required); check(allowed);\n        if (rank >= count_pattern(required,allowed))\
    \ return std::nullopt;\n        for (unsigned bit = bits_; bit != 0;) {\n    \
    \        const Mask b = Mask{1} << --bit;\n            if ((required & b) || !(allowed\
    \ & b)) continue;\n            const U zeros = count_pattern(required,allowed^b);\n\
    \            if (rank < zeros) allowed ^= b;\n            else { rank -= zeros;\
    \ required |= b; }\n        }\n        return required;\n    }\n\nprivate:\n \
    \   unsigned bits_, low_bits_;\n    Mask all_ = 0, low_ = 0, high_ = 0;\n    U\
    \ total_ = 0;\n    std::vector<U> exact_, subsets_, supersets_;\n\n    void check(Mask\
    \ x) const {\n        if (x > all_) throw std::out_of_range(\"DynamicMaskPatternCount\
    \ mask\");\n    }\n\n    template<class F>\n    static void submasks(Mask mask,F\
    \ op) {\n        Mask s = mask;\n        while (true) {\n            op(s);\n\
    \            if (!s) break;\n            s = (s-1)&mask;\n        }\n    }\n\n\
    \    void shift(Mask x,U amount,bool adding) {\n        // When deleting, all\
    \ affected cells contain at least amount copies.\n        const U delta = adding\
    \ ? amount : U{0}-amount;\n        total_ += delta;\n        exact_[x] += delta;\n\
    \        submasks(low_ & ~x,[&](Mask m) { subsets_[x|m] += delta; });\n      \
    \  submasks(high_ & x,[&](Mask m) { supersets_[x^m] += delta; });\n    }\n\n \
    \   U count_pattern(Mask required,Mask allowed) const {\n        if (required\
    \ & ~allowed) return 0;\n        const Mask free = required^allowed;\n       \
    \ if (!free) return exact_[required];\n        const Mask free_low = free&low_,\
    \ free_high = free&high_;\n        const Mask required_low = required&low_;\n\
    \        const Mask forbidden_high = (all_^allowed)&high_;\n        const int\
    \ direct = std::popcount(free),\n            via_subsets = std::popcount(free_high)+std::popcount(required_low),\n\
    \            via_supersets = std::popcount(free_low)+std::popcount(forbidden_high);\n\
    \        U result = 0;\n        // The signed inclusion-exclusion sum is evaluated\
    \ modulo 2^64.\n        // Its final mathematical value is a nonnegative multiplicity\
    \ <= UINT64_MAX.\n        if (direct <= std::min(via_subsets,via_supersets)) {\n\
    \            submasks(free,[&](Mask m) { result += exact_[required|m]; });\n \
    \       } else if (via_subsets <= via_supersets) {\n            submasks(required_low,[&](Mask\
    \ removed) {\n                U term = 0;\n                const Mask bound =\
    \ (allowed&low_)^removed;\n                submasks(free_high,[&](Mask m) { term\
    \ += subsets_[(required&high_)|m|bound]; });\n                if (std::popcount(removed)%2)\
    \ result -= term;\n                else result += term;\n            });\n   \
    \     } else {\n            submasks(forbidden_high,[&](Mask added) {\n      \
    \          U term = 0;\n                const Mask bound = (required&high_)|added;\n\
    \                submasks(free_low,[&](Mask m) { term += supersets_[(required&low_)|m|bound];\
    \ });\n                if (std::popcount(added)%2) result -= term;\n         \
    \       else result += term;\n            });\n        }\n        return result;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_dynamic_mask_pattern_count.cpp\"\
    \n#include <cassert>\n#line 6 \"tests/daily_dynamic_mask_pattern_count.cpp\"\n\
    #include <random>\n#line 8 \"tests/daily_dynamic_mask_pattern_count.cpp\"\n\n\
    using eez::daily::DynamicMaskPatternCount;\nusing U = std::uint64_t;\nusing Mask\
    \ = std::uint32_t;\nconstexpr U top = std::numeric_limits<U>::max();\n\nvoid check(const\
    \ DynamicMaskPatternCount& ds,const std::vector<U>& freq,\n           Mask require,Mask\
    \ allow,U k) {\n    U count = 0;\n    std::optional<Mask> wanted;\n    for (Mask\
    \ m = 0; m < freq.size(); ++m) if ((m&require)==require && (m&allow)==m) {\n \
    \       if (!wanted && k >= count && k-count < freq[m]) wanted = m;\n        count\
    \ += freq[m];\n    }\n    assert(ds.count(require,allow) == count && ds.kth(require,allow,k)\
    \ == wanted);\n    const auto fixed = ds.universe_mask() & ~(require^allow);\n\
    \    if ((require&allow) == require) assert(ds.count_intersection(fixed,require)\
    \ == count);\n}\n\nint main() {\n    for (unsigned bits = 0; bits <= 8; ++bits)\
    \ {\n        const Mask n = Mask{1} << bits;\n        std::vector<U> freq(n);\n\
    \        for (Mask x = 0; x < n; ++x) freq[x] = (x*x+7*x+3)%11;\n        DynamicMaskPatternCount\
    \ bulk(bits,freq), incremental(bits);\n        for (Mask x = 0; x < n; ++x) incremental.insert(x,freq[x]);\n\
    \        assert(bulk.size() == incremental.size());\n        for (Mask low = 0;\
    \ low < n; ++low) for (Mask high = 0; high < n; ++high) {\n            check(bulk,freq,low,high,(low+3*high)%29);\n\
    \            check(incremental,freq,low,high,(low*high)%31);\n        }\n    }\n\
    \n    std::mt19937 gen(4638491);\n    for (unsigned trial = 0; trial < 350; ++trial)\
    \ {\n        const unsigned bits = trial%11;\n        const Mask n = Mask{1} <<\
    \ bits;\n        std::vector<U> freq(n);\n        DynamicMaskPatternCount ds(bits);\n\
    \        for (int step = 0; step < 130; ++step) {\n            const Mask x =\
    \ gen()%n;\n            const U copies = gen()%12;\n            if (step%3 !=\
    \ 0) {\n                ds.insert(x,copies);\n                freq[x] += copies;\n\
    \            } else {\n                const bool expected = freq[x] >= copies;\n\
    \                assert(ds.erase(x,copies) == expected);\n                if (expected)\
    \ freq[x] -= copies;\n            }\n            assert(ds.frequency(x) == freq[x]);\n\
    \            const Mask a = gen()%n, b = gen()%n;\n            check(ds,freq,a,b|a,gen()%400);\n\
    \            check(ds,freq,a&b,b,gen()%400);\n            if (step%11 == 0) {\n\
    \                check(ds,freq,0,a,0);\n                check(ds,freq,a,n-1,0);\n\
    \                assert(ds.count_subsets(a) == ds.count(0,a));\n             \
    \   assert(ds.count_supersets(a) == ds.count(a,n-1));\n            }\n       \
    \ }\n    }\n\n    std::vector<U> large(256);\n    large[255] = top-8;\n    large[2]\
    \ = 3;\n    large[15] = 2;\n    large[128] = 3;\n    DynamicMaskPatternCount wide(8,large);\n\
    \    assert(wide.size() == top);\n    for (Mask low = 0; low < 256; ++low) for\
    \ (Mask high = 0; high < 256; ++high)\n        check(wide,large,low,high,top-1);\n\
    \    try { wide.insert(0); assert(false); }\n    catch (const std::overflow_error&)\
    \ {}\n    assert(wide.size() == top && wide.frequency(0) == 0);\n    assert(wide.erase(255,top-8)\
    \ && wide.size() == 8);\n    assert(!wide.erase(2,4) && wide.count_supersets(2)\
    \ == 5);\n    wide.insert(0,top-8);\n    assert(wide.kth(0,255,top-1) == 128);\n\
    \    assert(!wide.kth(0,255,top));\n    assert(wide.count_intersection(3,4) ==\
    \ 0);\n    try { (void)wide.count(256,255); assert(false); }\n    catch (const\
    \ std::out_of_range&) {}\n    try { (void)DynamicMaskPatternCount(23); assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n\n    DynamicMaskPatternCount\
    \ high(18);\n    high.insert((Mask{1}<<18)-1,41);\n    high.insert(0,17);\n  \
    \  assert(high.count_subsets(0) == 17 && high.count_supersets(1) == 41);\n   \
    \ assert(high.kth(0,high.universe_mask(),17) == high.universe_mask());\n}\n"
  code: "#include \"../daily/data-structure/DynamicMaskPatternCount.hpp\"\n#include\
    \ <cassert>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <random>\n#include <vector>\n\nusing eez::daily::DynamicMaskPatternCount;\n\
    using U = std::uint64_t;\nusing Mask = std::uint32_t;\nconstexpr U top = std::numeric_limits<U>::max();\n\
    \nvoid check(const DynamicMaskPatternCount& ds,const std::vector<U>& freq,\n \
    \          Mask require,Mask allow,U k) {\n    U count = 0;\n    std::optional<Mask>\
    \ wanted;\n    for (Mask m = 0; m < freq.size(); ++m) if ((m&require)==require\
    \ && (m&allow)==m) {\n        if (!wanted && k >= count && k-count < freq[m])\
    \ wanted = m;\n        count += freq[m];\n    }\n    assert(ds.count(require,allow)\
    \ == count && ds.kth(require,allow,k) == wanted);\n    const auto fixed = ds.universe_mask()\
    \ & ~(require^allow);\n    if ((require&allow) == require) assert(ds.count_intersection(fixed,require)\
    \ == count);\n}\n\nint main() {\n    for (unsigned bits = 0; bits <= 8; ++bits)\
    \ {\n        const Mask n = Mask{1} << bits;\n        std::vector<U> freq(n);\n\
    \        for (Mask x = 0; x < n; ++x) freq[x] = (x*x+7*x+3)%11;\n        DynamicMaskPatternCount\
    \ bulk(bits,freq), incremental(bits);\n        for (Mask x = 0; x < n; ++x) incremental.insert(x,freq[x]);\n\
    \        assert(bulk.size() == incremental.size());\n        for (Mask low = 0;\
    \ low < n; ++low) for (Mask high = 0; high < n; ++high) {\n            check(bulk,freq,low,high,(low+3*high)%29);\n\
    \            check(incremental,freq,low,high,(low*high)%31);\n        }\n    }\n\
    \n    std::mt19937 gen(4638491);\n    for (unsigned trial = 0; trial < 350; ++trial)\
    \ {\n        const unsigned bits = trial%11;\n        const Mask n = Mask{1} <<\
    \ bits;\n        std::vector<U> freq(n);\n        DynamicMaskPatternCount ds(bits);\n\
    \        for (int step = 0; step < 130; ++step) {\n            const Mask x =\
    \ gen()%n;\n            const U copies = gen()%12;\n            if (step%3 !=\
    \ 0) {\n                ds.insert(x,copies);\n                freq[x] += copies;\n\
    \            } else {\n                const bool expected = freq[x] >= copies;\n\
    \                assert(ds.erase(x,copies) == expected);\n                if (expected)\
    \ freq[x] -= copies;\n            }\n            assert(ds.frequency(x) == freq[x]);\n\
    \            const Mask a = gen()%n, b = gen()%n;\n            check(ds,freq,a,b|a,gen()%400);\n\
    \            check(ds,freq,a&b,b,gen()%400);\n            if (step%11 == 0) {\n\
    \                check(ds,freq,0,a,0);\n                check(ds,freq,a,n-1,0);\n\
    \                assert(ds.count_subsets(a) == ds.count(0,a));\n             \
    \   assert(ds.count_supersets(a) == ds.count(a,n-1));\n            }\n       \
    \ }\n    }\n\n    std::vector<U> large(256);\n    large[255] = top-8;\n    large[2]\
    \ = 3;\n    large[15] = 2;\n    large[128] = 3;\n    DynamicMaskPatternCount wide(8,large);\n\
    \    assert(wide.size() == top);\n    for (Mask low = 0; low < 256; ++low) for\
    \ (Mask high = 0; high < 256; ++high)\n        check(wide,large,low,high,top-1);\n\
    \    try { wide.insert(0); assert(false); }\n    catch (const std::overflow_error&)\
    \ {}\n    assert(wide.size() == top && wide.frequency(0) == 0);\n    assert(wide.erase(255,top-8)\
    \ && wide.size() == 8);\n    assert(!wide.erase(2,4) && wide.count_supersets(2)\
    \ == 5);\n    wide.insert(0,top-8);\n    assert(wide.kth(0,255,top-1) == 128);\n\
    \    assert(!wide.kth(0,255,top));\n    assert(wide.count_intersection(3,4) ==\
    \ 0);\n    try { (void)wide.count(256,255); assert(false); }\n    catch (const\
    \ std::out_of_range&) {}\n    try { (void)DynamicMaskPatternCount(23); assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n\n    DynamicMaskPatternCount\
    \ high(18);\n    high.insert((Mask{1}<<18)-1,41);\n    high.insert(0,17);\n  \
    \  assert(high.count_subsets(0) == 17 && high.count_supersets(1) == 41);\n   \
    \ assert(high.kth(0,high.universe_mask(),17) == high.universe_mask());\n}\n"
  dependsOn:
  - daily/data-structure/DynamicMaskPatternCount.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_mask_pattern_count.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_mask_pattern_count.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_mask_pattern_count.cpp
- /library/tests/daily_dynamic_mask_pattern_count.cpp.html
title: tests/daily_dynamic_mask_pattern_count.cpp
---
