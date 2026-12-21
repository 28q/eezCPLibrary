#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/WidePrefixSum.hpp
// https://28q.github.io/eezCPLibrary/fast/data-structure/WidePrefixSum.hpp.html
#include <array>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <vector>
#if defined(__AVX2__)
#include <immintrin.h>
#endif

namespace eez::fast {

// Point addition and half-open range sums modulo 2^32/2^64.
// Store each node's *exclusive* child prefixes in one aligned cache line.
template<class U = std::uint64_t>
class WidePrefixSum {
    static_assert(std::is_same_v<U, std::uint32_t> || std::is_same_v<U, std::uint64_t>);
    static constexpr unsigned B = 64 / sizeof(U);
    static constexpr unsigned LOG = B == 8 ? 3 : 4;
    static constexpr int MAX_LEVELS = (31 + LOG - 1) / LOG;
    struct alignas(64) Block { U value[B]{}; };
    std::vector<Block> data_;
    std::array<unsigned, MAX_LEVELS> offset_{};
    int n_ = 0, levels_ = 0;
    void init(int n) {
        if (n < 0) throw std::length_error("WidePrefixSum: negative size");
        n_ = n;
        // Materialise a sentinel slot for prefix_sum(n), even on a block boundary.
        unsigned slots = static_cast<unsigned>(n) + 1, total = 0;
        do {
            unsigned blocks = (slots - 1) / B + 1;
            offset_[levels_++] = total;
            total += blocks;
            slots = blocks;
        } while (slots > 1);
        data_.resize(total);
    }
    static constexpr auto masks() {
        std::array<Block, B> a{};
        for (unsigned j = 0; j < B; ++j)
            for (unsigned k = j + 1; k < B; ++k) a[j].value[k] = ~U(0);
        return a;
    }
    static inline void add_block(Block& b, unsigned j, U delta) noexcept {
#if defined(__AVX2__)
        alignas(64) static constexpr auto mask = masks();
        __m256i val;
        if constexpr (sizeof(U) == 8) val = _mm256_set1_epi64x(std::bit_cast<std::int64_t>(delta));
        else val = _mm256_set1_epi32(std::bit_cast<std::int32_t>(delta));
        auto* dst = reinterpret_cast<__m256i*>(b.value);
        auto* bits = reinterpret_cast<const __m256i*>(mask[j].value);
        for (unsigned k = 0; k < 2; ++k) {
            __m256i a = _mm256_load_si256(dst+k);
            __m256i d = _mm256_and_si256(val, _mm256_load_si256(bits+k));
            if constexpr (sizeof(U) == 8) a = _mm256_add_epi64(a,d);
            else a = _mm256_add_epi32(a,d);
            _mm256_store_si256(dst+k,a);
        }
#else
        for (unsigned k=j+1; k<B; ++k) b.value[k] += delta;
#endif
    }
    template<unsigned L>
    U get_level(unsigned x) const noexcept {
        if constexpr (L >= MAX_LEVELS) return 0;
        else {
            unsigned p = x >> (L*LOG);
            return data_[offset_[L] + p/B].value[p % B];
        }
    }
    template<unsigned L>
    void add_level(unsigned x, U delta) noexcept {
        if constexpr (L < MAX_LEVELS) {
            unsigned p = x >> (L*LOG);
            add_block(data_[offset_[L] + p/B], p % B, delta);
        }
    }
    template<class F> static void visit(int levels, F f) noexcept {
        // A fixed shift per level exposes independent loads to the processor.
        switch (levels) {
        case 11: f.template operator()<10>(); [[fallthrough]];
        case 10: f.template operator()<9>(); [[fallthrough]];
        case 9: f.template operator()<8>(); [[fallthrough]];
        case 8: f.template operator()<7>(); [[fallthrough]];
        case 7: f.template operator()<6>(); [[fallthrough]];
        case 6: f.template operator()<5>(); [[fallthrough]];
        case 5: f.template operator()<4>(); [[fallthrough]];
        case 4: f.template operator()<3>(); [[fallthrough]];
        case 3: f.template operator()<2>(); [[fallthrough]];
        case 2: f.template operator()<1>(); [[fallthrough]];
        case 1: f.template operator()<0>(); break;
        }
    }
public:
    explicit WidePrefixSum(int n = 0) { init(n); }
    explicit WidePrefixSum(const std::vector<U>& a) {
        if (a.size() > std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("WidePrefixSum: size exceeds int");
        init(static_cast<int>(a.size()));
        for (std::size_t i=0; i<a.size(); ++i) data_[i/B].value[i%B] = a[i];
        for (int l=0; l<levels_; ++l) {
            unsigned start=offset_[l], end=l+1<levels_ ? offset_[l+1] : static_cast<unsigned>(data_.size());
            for (unsigned b=0;b<end-start;++b) {
                U sum=0;
                for (U& v : data_[start+b].value) { U t=v; v=sum; sum+=t; }
                if (l+1<levels_) data_[end+b/B].value[b%B]=sum;
            }
        }
    }
    int size() const noexcept { return n_; }
    std::size_t storage_bytes() const noexcept { return sizeof(Block)*data_.capacity(); }
    void add(int i, U delta) noexcept {
        assert(0<=i && i<n_);
        visit(levels_, [&]<unsigned L>() { add_level<L>(static_cast<unsigned>(i),delta); });
    }
    U prefix_sum(int r) const noexcept {
        assert(0<=r && r<=n_);
        U sum=0;
        visit(levels_, [&]<unsigned L>() { sum+=get_level<L>(static_cast<unsigned>(r)); });
        return sum;
    }
    U sum(int l, int r) const noexcept {
        assert(0<=l && l<=r && r<=n_);
        // Ancestor prefix terms above the highest differing digit cancel.
        unsigned diff = static_cast<unsigned>(l ^ r);
        if (diff < B) {
            const U* v = data_[static_cast<unsigned>(l)/B].value;
            return v[static_cast<unsigned>(r)%B] - v[static_cast<unsigned>(l)%B];
        }
        const int levels = (std::bit_width(diff) + LOG - 1) / LOG;
        U left=0,right=0;
        visit(levels, [&]<unsigned L>() {
            left+=get_level<L>(static_cast<unsigned>(l));
            right+=get_level<L>(static_cast<unsigned>(r));
        });
        return right-left;
    }
};

} // namespace eez::fast
