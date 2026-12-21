---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SubarrayXorEndingIndex.hpp
    title: "\u9577\u3055\u5236\u7D04\u4ED8\u304D\u9023\u7D9A\u533A\u9593\u306E XOR\
      \ \u9806\u4F4D"
  - icon: ':warning:'
    path: daily/data-structure/StaticBitVector.hpp
    title: "\u9759\u7684\u30D3\u30C3\u30C8\u5217\u306E rank / select"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/SubarrayXorEndingIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayXorEndingIndex.hpp.html\n\
    #line 2 \"daily/data-structure/StaticBitVector.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/StaticBitVector.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n\
    #include <cstdint>\n#include <vector>\n\nnamespace eez::daily {\n\nclass StaticBitVector\
    \ {\n    std::size_t n_;\n    std::vector<std::uint64_t> words_;\n    std::vector<std::size_t>\
    \ prefix_;\n\n    static std::uint64_t mask(std::size_t n) {\n        return n\
    \ == 64 ? ~std::uint64_t(0) : (std::uint64_t(1) << n) - 1;\n    }\n\npublic:\n\
    \    explicit StaticBitVector(const std::vector<bool>& bits)\n        : n_(bits.size()),\
    \ words_(n_ / 64 + (n_ % 64 != 0)), prefix_(words_.size() + 1) {\n        for\
    \ (std::size_t i = 0; i < n_; ++i)\n            if (bits[i]) words_[i / 64] |=\
    \ std::uint64_t(1) << (i % 64);\n        for (std::size_t i = 0; i < words_.size();\
    \ ++i)\n            prefix_[i + 1] = prefix_[i] + std::popcount(words_[i]);\n\
    \    }\n\n    std::size_t size() const { return n_; }\n    bool get(std::size_t\
    \ i) const { assert(i < n_); return (words_[i / 64] >> (i % 64)) & 1; }\n\n  \
    \  std::size_t rank(std::size_t r, bool bit = true) const {\n        assert(r\
    \ <= n_);\n        auto ones = prefix_[r / 64];\n        if (r % 64) ones += std::popcount(words_[r\
    \ / 64] & mask(r % 64));\n        return bit ? ones : r - ones;\n    }\n\n   \
    \ std::size_t select(std::size_t k, bool bit = true) const {\n        if (k >=\
    \ rank(n_, bit)) return n_;\n        auto before = [&](std::size_t b) {\n    \
    \        const auto pos = b < words_.size() ? b * 64 : n_;\n            return\
    \ bit ? prefix_[b] : pos - prefix_[b];\n        };\n        std::size_t lo = 0,\
    \ hi = words_.size();\n        while (hi - lo > 1) {\n            const auto m\
    \ = lo + (hi - lo) / 2;\n            if (before(m) <= k) lo = m; else hi = m;\n\
    \        }\n        auto w = bit ? words_[lo] : ~words_[lo] & mask(std::min<std::size_t>(64,\
    \ n_ - lo * 64));\n        for (k -= before(lo); k; --k) w &= w - 1;\n       \
    \ return lo * 64 + std::countr_zero(w);\n    }\n\n    std::size_t next(std::size_t\
    \ i, bool bit = true) const { return select(rank(i, bit), bit); }\n};\n\n} //\
    \ namespace eez::daily\n#line 8 \"daily/algorithm/SubarrayXorEndingIndex.hpp\"\
    \n#include <limits>\n#include <numeric>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <tuple>\n#include <utility>\n#line 16 \"daily/algorithm/SubarrayXorEndingIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nclass SubarrayXorEndingIndex {\npublic:\n    using\
    \ Key = std::uint64_t;\n    struct Witness {\n        Key value;\n        std::size_t\
    \ left, right;\n        friend bool operator==(const Witness&, const Witness&)\
    \ = default;\n    };\n    struct Summary {\n        std::uint64_t count = 0;\n\
    \        std::optional<Witness> minimum, maximum;\n        friend bool operator==(const\
    \ Summary&, const Summary&) = default;\n    };\n\nprivate:\n    using Range =\
    \ std::pair<std::size_t,std::size_t>;\n    struct Level { StaticBitVector bits;\
    \ std::size_t zeros; };\n    std::vector<Key> pref_;\n    std::vector<Level> levels_;\n\
    \    std::vector<std::size_t> ord_;  // stable within each equal prefix XOR\n\
    \    static constexpr auto high = std::numeric_limits<Key>::max();\n    static\
    \ Range starts(std::size_t r, std::size_t min_len, std::size_t max_len) {\n  \
    \      if (min_len > r) return {0,0};\n        return {r-std::min(r,max_len),r-min_len+1};\n\
    \    }\n    void validate(std::size_t r, std::size_t min_len, std::size_t max_len)\
    \ const {\n        if (r > size()) throw std::out_of_range(\"subarray xor end\"\
    );\n        if (!min_len || min_len > max_len) throw std::invalid_argument(\"\
    subarray xor lengths\");\n    }\n    struct Children { Range zero,one; };\n  \
    \  static Children children(const Level& level, Range range) {\n        const\
    \ auto [l,r] = range;\n        const auto a = level.bits.rank(l), b = level.bits.rank(r);\n\
    \        return {{l-a,r-b},{level.zeros+a,level.zeros+b}};\n    }\n    static\
    \ std::size_t length(Range a) { return a.second-a.first; }\n    std::size_t below(Range\
    \ a, Key mask, Key bound) const {\n        if (levels_.size() < 64 && (bound >>\
    \ levels_.size())) return length(a);\n        std::size_t count = 0, bit = levels_.size();\n\
    \        for (const auto& level : levels_) {\n            auto [z,o] = children(level,a);\n\
    \            --bit;\n            if ((mask >> bit)&1) std::swap(z,o);\n      \
    \      if ((bound >> bit)&1) { count += length(z); a = o; }\n            else\
    \ a = z;\n        }\n        return count;\n    }\n    Range ranks(Range a, Key\
    \ mask, Key lo, Key hi) const {\n        const auto low = below(a,mask,lo);\n\
    \        return {low,hi == high ? length(a) : below(a,mask,hi+1)};\n    }\n  \
    \  Witness select(Range a, std::size_t r, std::size_t k, bool descending) const\
    \ {\n        const auto key = pref_[r], mask = descending ? ~key : key;\n    \
    \    auto bit = levels_.size();\n        for (const auto& level : levels_) {\n\
    \            auto [z,o] = children(level,a);\n            if ((mask >> --bit)&1)\
    \ std::swap(z,o);\n            if (k < length(z)) a = z;\n            else { k\
    \ -= length(z); a = o; }\n        }\n        const auto l = ord_[a.first+k];\n\
    \        return {pref_[l]^key,l,r};\n    }\n\npublic:\n    explicit SubarrayXorEndingIndex(std::span<const\
    \ Key> a) {\n        if (a.size() > std::numeric_limits<std::uint32_t>::max()\
    \ ||\n            a.size() == std::numeric_limits<std::size_t>::max())\n     \
    \       throw std::length_error(\"subarray xor array size\");\n        pref_.resize(a.size()+1);\n\
    \        Key all = 0;\n        for (std::size_t i = 0; i < a.size(); ++i) {\n\
    \            pref_[i+1] = pref_[i]^a[i];\n            all |= pref_[i+1];\n   \
    \     }\n        ord_.resize(pref_.size());\n        std::iota(ord_.begin(),ord_.end(),std::size_t{0});\n\
    \        auto width = std::bit_width(all);\n        levels_.reserve(width);\n\
    \        std::vector<bool> bits(ord_.size());\n        std::vector<std::size_t>\
    \ next(ord_.size());\n        while (width != 0) {\n            --width;\n   \
    \         std::size_t zeros = 0;\n            for (std::size_t j = 0; j < ord_.size();\
    \ ++j) {\n                bits[j] = ((pref_[ord_[j]] >> width)&1) != 0;\n    \
    \            zeros += !bits[j];\n            }\n            levels_.push_back({StaticBitVector(bits),zeros});\n\
    \            std::size_t z = 0, o = zeros;\n            for (std::size_t j = 0;\
    \ j < ord_.size(); ++j) next[bits[j] ? o++ : z++] = ord_[j];\n            ord_.swap(next);\n\
    \        }\n    }\n    std::size_t size() const { return pref_.size()-1; }\n\n\
    \    // XOR rank among nonempty windows ending at r, ties by smaller left endpoint.\n\
    \    std::optional<Witness> kth_ending(std::size_t r, std::size_t min_len, std::size_t\
    \ max_len,\n                                      std::size_t k, bool descending\
    \ = false) const {\n        validate(r,min_len,max_len);\n        const auto a\
    \ = starts(r,min_len,max_len);\n        if (k >= length(a)) return std::nullopt;\n\
    \        return select(a,r,k,descending);\n    }\n    std::size_t count_ending(std::size_t\
    \ r, std::size_t min_len, std::size_t max_len,\n                             Key\
    \ lo = 0, Key hi = high) const {\n        validate(r,min_len,max_len);\n     \
    \   if (lo > hi) return 0;\n        return length(ranks(starts(r,min_len,max_len),pref_[r],lo,hi));\n\
    \    }\n    Summary summarize(std::size_t min_len, std::size_t max_len, Key lo\
    \ = 0, Key hi = high) const {\n        validate(0,min_len,max_len);\n        Summary\
    \ ans;\n        if (lo > hi || min_len > size()) return ans;\n        const auto\
    \ first = [](const Witness& x, const Witness& y) {\n            return std::tie(x.left,x.right)\
    \ < std::tie(y.left,y.right);\n        };\n        for (auto r = min_len; r <=\
    \ size(); ++r) {\n            const auto a = starts(r,min_len,max_len);\n    \
    \        const auto [l,h] = ranks(a,pref_[r],lo,hi);\n            if (l == h)\
    \ continue;\n            ans.count += h-l;\n            const auto mn = select(a,r,l,false),\
    \ mx = select(a,r,length(a)-h,true);\n            if (!ans.minimum || mn.value\
    \ < ans.minimum->value ||\n                (mn.value == ans.minimum->value &&\
    \ first(mn,*ans.minimum))) ans.minimum = mn;\n            if (!ans.maximum ||\
    \ mx.value > ans.maximum->value ||\n                (mx.value == ans.maximum->value\
    \ && first(mx,*ans.maximum))) ans.maximum = mx;\n        }\n        return ans;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"tests/daily_subarray_xor_ending_index.cpp\"\
    \n\n#line 6 \"tests/daily_subarray_xor_ending_index.cpp\"\n#include <random>\n\
    #line 9 \"tests/daily_subarray_xor_ending_index.cpp\"\n\nusing Index = eez::daily::SubarrayXorEndingIndex;\n\
    using V = Index::Key;\nusing W = Index::Witness;\nstatic constexpr auto max =\
    \ std::numeric_limits<V>::max();\n\nstatic bool order(const W& a,const W& b,bool\
    \ descending) {\n    if (a.value != b.value) return descending ? a.value > b.value\
    \ : a.value < b.value;\n    return std::tie(a.left,a.right) < std::tie(b.left,b.right);\n\
    }\nstatic std::vector<W> brute(const std::vector<V>& a,std::size_t r,std::size_t\
    \ l1,std::size_t l2) {\n    std::vector<W> all;\n    for (std::size_t l = 0; l\
    \ < r; ++l) {\n        if (r-l < l1 || r-l > l2) continue;\n        V v = 0;\n\
    \        for (auto i = l; i < r; ++i) v ^= a[i];\n        all.push_back({v,l,r});\n\
    \    }\n    return all;\n}\nstatic void end_check(const Index& idx,const std::vector<V>&\
    \ a,std::size_t r,\n                      std::size_t l1,std::size_t l2,V lo,V\
    \ hi,bool full) {\n    auto all = brute(a,r,l1,l2);\n    const auto count = std::count_if(all.begin(),all.end(),[&](auto\
    \ w) {\n        return w.value >= lo && w.value <= hi;\n    });\n    assert(idx.count_ending(r,l1,l2,lo,hi)\
    \ == std::size_t(count));\n    for (bool desc : {false,true}) {\n        std::sort(all.begin(),all.end(),[&](auto\
    \ x,auto y){return order(x,y,desc);});\n        if (full) {\n            for (std::size_t\
    \ k = 0; k < all.size(); ++k)\n                assert(idx.kth_ending(r,l1,l2,k,desc)\
    \ == all[k]);\n        } else if (!all.empty()) {\n            const auto k =\
    \ all.size()/2;\n            assert(idx.kth_ending(r,l1,l2,k,desc) == all[k]);\n\
    \            assert(idx.kth_ending(r,l1,l2,0,desc) == all.front());\n        }\n\
    \        assert(!idx.kth_ending(r,l1,l2,all.size(),desc));\n    }\n}\nstatic void\
    \ summary_check(const Index& idx,const std::vector<V>& a,\n                  \
    \        std::size_t l1,std::size_t l2,V lo,V hi) {\n    Index::Summary expect;\n\
    \    for (std::size_t r = 0; r <= a.size(); ++r) for (auto w : brute(a,r,l1,l2))\
    \ {\n        if (w.value < lo || w.value > hi) continue;\n        ++expect.count;\n\
    \        if (!expect.minimum || order(w,*expect.minimum,false)) expect.minimum\
    \ = w;\n        if (!expect.maximum || order(w,*expect.maximum,true)) expect.maximum\
    \ = w;\n    }\n    assert(idx.summarize(l1,l2,lo,hi) == expect);\n}\nint main()\
    \ {\n    for (int code = 0; code < 4096; ++code) {\n        std::vector<V> a(6);\n\
    \        int v = code;\n        for (auto& x : a) { x = v%4; v /= 4; }\n     \
    \   const Index idx(a);\n        for (std::size_t l1 = 1; l1 <= 7; ++l1)\n   \
    \         for (std::size_t l2 = l1; l2 <= 7; ++l2) {\n                for (std::size_t\
    \ r = 0; r <= a.size(); ++r)\n                    end_check(idx,a,r,l1,l2,code%5,(code/5)%5,true);\n\
    \                summary_check(idx,a,l1,l2,code%5,(code/5)%5);\n            }\n\
    \    }\n    std::mt19937_64 rng(918265);\n    const V special[] = {0,0,1,2,V(1)<<63,(V(1)<<63)-1,max-1,max};\n\
    \    for (int trial = 0; trial < 320; ++trial) {\n        std::vector<V> a(rng()%61);\n\
    \        for (auto& x : a) x = trial%2 ? rng() : special[rng()%8];\n        const\
    \ Index idx(a);\n        for (int q = 0; q < 80; ++q) {\n            const auto\
    \ r = rng()%(a.size()+1);\n            const auto l1 = 1+rng()%(a.size()+2), l2\
    \ = l1+rng()%(a.size()+2);\n            const auto lo = q%3 ? special[rng()%8]\
    \ : rng(), hi = q%4 ? special[rng()%8] : max;\n            end_check(idx,a,r,l1,l2,lo,hi,false);\n\
    \            if (q%11 == 0) summary_check(idx,a,l1,l2,lo,hi);\n        }\n   \
    \ }\n    const std::vector<V> sample{5,1,5,9};\n    assert(Index(sample).summarize(1,sample.size()).maximum->value\
    \ == 13);\n    const Index empty({});\n    assert(empty.size() == 0 && empty.count_ending(0,1,1)\
    \ == 0);\n    bool bad = false;\n    try { (void)empty.count_ending(1,1,1); }\
    \ catch (const std::out_of_range&) { bad = true; }\n    assert(bad);\n    bad\
    \ = false;\n    try { (void)empty.summarize(0,1); } catch (const std::invalid_argument&)\
    \ { bad = true; }\n    assert(bad);\n    constexpr std::size_t n = 250000;\n \
    \   const std::vector<V> zeros(n,0);\n    const Index idx(zeros);\n    assert(idx.summarize(1,n).count\
    \ == V(n)*(n+1)/2);\n    assert((idx.kth_ending(n,1,n,n-1) == W{0,n-1,n}));\n\
    \    assert((idx.summarize(1,n).maximum == W{0,0,1}));\n    assert(idx.summarize(1,n,1,max).count\
    \ == 0);\n    std::vector<V> mixed(20000);\n    for (auto& x : mixed) x = rng();\n\
    \    const Index large(mixed);\n    for (int t = 0; t < 200; ++t) {\n        const\
    \ auto r = 25+rng()%(mixed.size()-24);\n        end_check(large,mixed,r,1,25,special[t%8],max,true);\n\
    \    }\n}\n"
  code: "#include \"../daily/algorithm/SubarrayXorEndingIndex.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <numeric>\n#include <random>\n#include <tuple>\n\
    #include <vector>\n\nusing Index = eez::daily::SubarrayXorEndingIndex;\nusing\
    \ V = Index::Key;\nusing W = Index::Witness;\nstatic constexpr auto max = std::numeric_limits<V>::max();\n\
    \nstatic bool order(const W& a,const W& b,bool descending) {\n    if (a.value\
    \ != b.value) return descending ? a.value > b.value : a.value < b.value;\n   \
    \ return std::tie(a.left,a.right) < std::tie(b.left,b.right);\n}\nstatic std::vector<W>\
    \ brute(const std::vector<V>& a,std::size_t r,std::size_t l1,std::size_t l2) {\n\
    \    std::vector<W> all;\n    for (std::size_t l = 0; l < r; ++l) {\n        if\
    \ (r-l < l1 || r-l > l2) continue;\n        V v = 0;\n        for (auto i = l;\
    \ i < r; ++i) v ^= a[i];\n        all.push_back({v,l,r});\n    }\n    return all;\n\
    }\nstatic void end_check(const Index& idx,const std::vector<V>& a,std::size_t\
    \ r,\n                      std::size_t l1,std::size_t l2,V lo,V hi,bool full)\
    \ {\n    auto all = brute(a,r,l1,l2);\n    const auto count = std::count_if(all.begin(),all.end(),[&](auto\
    \ w) {\n        return w.value >= lo && w.value <= hi;\n    });\n    assert(idx.count_ending(r,l1,l2,lo,hi)\
    \ == std::size_t(count));\n    for (bool desc : {false,true}) {\n        std::sort(all.begin(),all.end(),[&](auto\
    \ x,auto y){return order(x,y,desc);});\n        if (full) {\n            for (std::size_t\
    \ k = 0; k < all.size(); ++k)\n                assert(idx.kth_ending(r,l1,l2,k,desc)\
    \ == all[k]);\n        } else if (!all.empty()) {\n            const auto k =\
    \ all.size()/2;\n            assert(idx.kth_ending(r,l1,l2,k,desc) == all[k]);\n\
    \            assert(idx.kth_ending(r,l1,l2,0,desc) == all.front());\n        }\n\
    \        assert(!idx.kth_ending(r,l1,l2,all.size(),desc));\n    }\n}\nstatic void\
    \ summary_check(const Index& idx,const std::vector<V>& a,\n                  \
    \        std::size_t l1,std::size_t l2,V lo,V hi) {\n    Index::Summary expect;\n\
    \    for (std::size_t r = 0; r <= a.size(); ++r) for (auto w : brute(a,r,l1,l2))\
    \ {\n        if (w.value < lo || w.value > hi) continue;\n        ++expect.count;\n\
    \        if (!expect.minimum || order(w,*expect.minimum,false)) expect.minimum\
    \ = w;\n        if (!expect.maximum || order(w,*expect.maximum,true)) expect.maximum\
    \ = w;\n    }\n    assert(idx.summarize(l1,l2,lo,hi) == expect);\n}\nint main()\
    \ {\n    for (int code = 0; code < 4096; ++code) {\n        std::vector<V> a(6);\n\
    \        int v = code;\n        for (auto& x : a) { x = v%4; v /= 4; }\n     \
    \   const Index idx(a);\n        for (std::size_t l1 = 1; l1 <= 7; ++l1)\n   \
    \         for (std::size_t l2 = l1; l2 <= 7; ++l2) {\n                for (std::size_t\
    \ r = 0; r <= a.size(); ++r)\n                    end_check(idx,a,r,l1,l2,code%5,(code/5)%5,true);\n\
    \                summary_check(idx,a,l1,l2,code%5,(code/5)%5);\n            }\n\
    \    }\n    std::mt19937_64 rng(918265);\n    const V special[] = {0,0,1,2,V(1)<<63,(V(1)<<63)-1,max-1,max};\n\
    \    for (int trial = 0; trial < 320; ++trial) {\n        std::vector<V> a(rng()%61);\n\
    \        for (auto& x : a) x = trial%2 ? rng() : special[rng()%8];\n        const\
    \ Index idx(a);\n        for (int q = 0; q < 80; ++q) {\n            const auto\
    \ r = rng()%(a.size()+1);\n            const auto l1 = 1+rng()%(a.size()+2), l2\
    \ = l1+rng()%(a.size()+2);\n            const auto lo = q%3 ? special[rng()%8]\
    \ : rng(), hi = q%4 ? special[rng()%8] : max;\n            end_check(idx,a,r,l1,l2,lo,hi,false);\n\
    \            if (q%11 == 0) summary_check(idx,a,l1,l2,lo,hi);\n        }\n   \
    \ }\n    const std::vector<V> sample{5,1,5,9};\n    assert(Index(sample).summarize(1,sample.size()).maximum->value\
    \ == 13);\n    const Index empty({});\n    assert(empty.size() == 0 && empty.count_ending(0,1,1)\
    \ == 0);\n    bool bad = false;\n    try { (void)empty.count_ending(1,1,1); }\
    \ catch (const std::out_of_range&) { bad = true; }\n    assert(bad);\n    bad\
    \ = false;\n    try { (void)empty.summarize(0,1); } catch (const std::invalid_argument&)\
    \ { bad = true; }\n    assert(bad);\n    constexpr std::size_t n = 250000;\n \
    \   const std::vector<V> zeros(n,0);\n    const Index idx(zeros);\n    assert(idx.summarize(1,n).count\
    \ == V(n)*(n+1)/2);\n    assert((idx.kth_ending(n,1,n,n-1) == W{0,n-1,n}));\n\
    \    assert((idx.summarize(1,n).maximum == W{0,0,1}));\n    assert(idx.summarize(1,n,1,max).count\
    \ == 0);\n    std::vector<V> mixed(20000);\n    for (auto& x : mixed) x = rng();\n\
    \    const Index large(mixed);\n    for (int t = 0; t < 200; ++t) {\n        const\
    \ auto r = 25+rng()%(mixed.size()-24);\n        end_check(large,mixed,r,1,25,special[t%8],max,true);\n\
    \    }\n}\n"
  dependsOn:
  - daily/algorithm/SubarrayXorEndingIndex.hpp
  - daily/data-structure/StaticBitVector.hpp
  isVerificationFile: false
  path: tests/daily_subarray_xor_ending_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_subarray_xor_ending_index.cpp
layout: document
redirect_from:
- /library/tests/daily_subarray_xor_ending_index.cpp
- /library/tests/daily_subarray_xor_ending_index.cpp.html
title: tests/daily_subarray_xor_ending_index.cpp
---
