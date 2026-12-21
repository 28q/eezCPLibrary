#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicMaskPatternCount.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicMaskPatternCount.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class DynamicMaskPatternCount {
    using Mask = std::uint32_t;
    using U = std::uint64_t;
public:
    explicit DynamicMaskPatternCount(unsigned bits, std::span<const U> frequencies = {})
        : bits_(bits), low_bits_(bits/2) {
        if (bits > 22) throw std::invalid_argument("DynamicMaskPatternCount width");
        const Mask n = Mask{1} << bits_;
        all_ = n-1;
        low_ = (Mask{1} << low_bits_)-1;
        high_ = all_^low_;
        if (!frequencies.empty() && frequencies.size() != n)
            throw std::invalid_argument("DynamicMaskPatternCount frequencies");
        for (const U f : frequencies) {
            if (f > std::numeric_limits<U>::max()-total_)
                throw std::overflow_error("DynamicMaskPatternCount total");
            total_ += f;
        }
        exact_.resize(n);
        if (!frequencies.empty()) std::copy(frequencies.begin(),frequencies.end(),exact_.begin());
        subsets_ = supersets_ = exact_;
        if (!total_) return;
        for (unsigned bit = 0; bit < bits_; ++bit) {
            const Mask b = Mask{1} << bit;
            for (Mask i = 0; i < n; i += 2*b)
                for (Mask mask = i; mask < i+b; ++mask) {
                    if (bit < low_bits_) subsets_[mask+b] += subsets_[mask];
                    else supersets_[mask] += supersets_[mask+b];
                }
        }
    }

    unsigned bits() const { return bits_; }
    Mask universe_mask() const { return all_; }
    U size() const { return total_; }
    U frequency(Mask mask) const { check(mask); return exact_[mask]; }

    void insert(Mask mask,U copies = 1) {
        check(mask);
        if (copies > std::numeric_limits<U>::max()-total_)
            throw std::overflow_error("DynamicMaskPatternCount total");
        if (copies) shift(mask,copies,true);
    }
    bool erase(Mask mask,U copies = 1) {
        check(mask);
        if (copies > exact_[mask]) return false;
        if (copies) shift(mask,copies,false);
        return true;
    }

    // Count x with required subset of x and x subset of allowed.
    U count(Mask required,Mask allowed) const {
        check(required); check(allowed);
        return count_pattern(required,allowed);
    }

    U count_subsets(Mask bound) const { return count(0,bound); }
    U count_supersets(Mask bound) const { return count(bound,all_); }
    U count_intersection(Mask fixed,Mask value) const {
        check(fixed); check(value);
        if (value & ~fixed) return 0;
        return count_pattern(value,all_^(fixed^value));
    }

    std::optional<Mask> kth(Mask required,Mask allowed,U rank) const {
        check(required); check(allowed);
        if (rank >= count_pattern(required,allowed)) return std::nullopt;
        for (unsigned bit = bits_; bit != 0;) {
            const Mask b = Mask{1} << --bit;
            if ((required & b) || !(allowed & b)) continue;
            const U zeros = count_pattern(required,allowed^b);
            if (rank < zeros) allowed ^= b;
            else { rank -= zeros; required |= b; }
        }
        return required;
    }

private:
    unsigned bits_, low_bits_;
    Mask all_ = 0, low_ = 0, high_ = 0;
    U total_ = 0;
    std::vector<U> exact_, subsets_, supersets_;

    void check(Mask x) const {
        if (x > all_) throw std::out_of_range("DynamicMaskPatternCount mask");
    }

    template<class F>
    static void submasks(Mask mask,F op) {
        Mask s = mask;
        while (true) {
            op(s);
            if (!s) break;
            s = (s-1)&mask;
        }
    }

    void shift(Mask x,U amount,bool adding) {
        // When deleting, all affected cells contain at least amount copies.
        const U delta = adding ? amount : U{0}-amount;
        total_ += delta;
        exact_[x] += delta;
        submasks(low_ & ~x,[&](Mask m) { subsets_[x|m] += delta; });
        submasks(high_ & x,[&](Mask m) { supersets_[x^m] += delta; });
    }

    U count_pattern(Mask required,Mask allowed) const {
        if (required & ~allowed) return 0;
        const Mask free = required^allowed;
        if (!free) return exact_[required];
        const Mask free_low = free&low_, free_high = free&high_;
        const Mask required_low = required&low_;
        const Mask forbidden_high = (all_^allowed)&high_;
        const int direct = std::popcount(free),
            via_subsets = std::popcount(free_high)+std::popcount(required_low),
            via_supersets = std::popcount(free_low)+std::popcount(forbidden_high);
        U result = 0;
        // The signed inclusion-exclusion sum is evaluated modulo 2^64.
        // Its final mathematical value is a nonnegative multiplicity <= UINT64_MAX.
        if (direct <= std::min(via_subsets,via_supersets)) {
            submasks(free,[&](Mask m) { result += exact_[required|m]; });
        } else if (via_subsets <= via_supersets) {
            submasks(required_low,[&](Mask removed) {
                U term = 0;
                const Mask bound = (allowed&low_)^removed;
                submasks(free_high,[&](Mask m) { term += subsets_[(required&high_)|m|bound]; });
                if (std::popcount(removed)%2) result -= term;
                else result += term;
            });
        } else {
            submasks(forbidden_high,[&](Mask added) {
                U term = 0;
                const Mask bound = (required&high_)|added;
                submasks(free_low,[&](Mask m) { term += supersets_[(required&low_)|m|bound]; });
                if (std::popcount(added)%2) result -= term;
                else result += term;
            });
        }
        return result;
    }
};

} // namespace eez::daily
