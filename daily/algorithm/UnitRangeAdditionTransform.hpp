#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitRangeAdditionTransform.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UnitRangeAdditionTransform.hpp.html
#include <algorithm>
#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::daily {

enum class UnitRangeAdditionMode { signed_unit, increment_only };

// Total = hi * 2^64 + lo. Individual batch multiplicities fit in uint64_t.
struct UnitRangeAdditionCount {
    std::uint64_t hi = 0, lo = 0;
    bool operator==(const UnitRangeAdditionCount&) const = default;

    std::string decimal() const {
        if (!hi) return std::to_string(lo);
        std::array<std::uint32_t, 4> words{std::uint32_t(hi >> 32), std::uint32_t(hi),
                                           std::uint32_t(lo >> 32), std::uint32_t(lo)};
        std::string s;
        bool more;
        do {
            more = false;
            std::uint64_t rem = 0;
            for (auto& word : words) {
                const auto x = (rem << 32) | word;
                word = std::uint32_t(x / 10);
                rem = x % 10;
                more |= word != 0;
            }
            s.push_back(char('0' + rem));
        } while (more);
        std::reverse(s.begin(), s.end());
        return s;
    }
};

struct UnitRangeAdditionBatch {
    std::size_t left, right;    // [left, right)
    int delta;                 // +1 or -1
    std::uint64_t repeat;      // apply this unit operation repeat times
};

struct UnitRangeAdditionPlan {
    UnitRangeAdditionCount count;
    std::vector<UnitRangeAdditionBatch> batches;
};

namespace unit_range_addition_detail {
template<bool Witness, bool Unit, class P, class Q>
std::optional<UnitRangeAdditionPlan> solve(const P& p, const Q& q, std::uint64_t magnitude,
                                          int allowed_sign) {
    using A = std::remove_cvref_t<decltype(p[0])>;
    using B = std::remove_cvref_t<decltype(q[0])>;
    static_assert(std::signed_integral<A> && std::signed_integral<B>
                  && std::numeric_limits<A>::digits <= 63 && std::numeric_limits<B>::digits <= 63);
    static_assert(std::numeric_limits<std::size_t>::digits <= 64);
    if (p.size() != q.size()) return std::nullopt;

    UnitRangeAdditionPlan result;
    std::vector<std::pair<std::size_t, std::uint64_t>> open;
    int sign = 0;
    std::uint64_t height = 0;
    auto boundary = [&](std::size_t i, int next_sign, std::uint64_t next) {
        const auto keep = sign == next_sign ? std::min(height, next) : std::uint64_t{0};
        if constexpr (Witness) {
            auto close = height - keep;
            while (close) {
                auto& [left, remaining] = open.back();
                const auto take = std::min(close, remaining);
                result.batches.push_back({left, i, sign, take});
                close -= take;
                remaining -= take;
                if (!remaining) open.pop_back();
            }
        }
        if (next > keep) {
            const auto start = next - keep;
            result.count.lo += start;
            result.count.hi += result.count.lo < start;
            if constexpr (Witness) open.emplace_back(i, start);
        }
        height = next;
        sign = next_sign;
    };

    for (std::size_t i = 0; i < p.size(); ++i) {
        const std::int64_t a = p[i], b = q[i];
        const int s = (b > a) - (b < a);
        if (allowed_sign && s && s != allowed_sign) return std::nullopt;
        // Subtract in unsigned arithmetic only after choosing the larger signed value.
        const auto x = std::uint64_t(a), y = std::uint64_t(b);
        auto d = s < 0 ? x - y : y - x;
        if constexpr (!Unit) {
            if (!magnitude) { if (d) return std::nullopt; }
            else {
                if (d % magnitude) return std::nullopt;
                d /= magnitude;
            }
        }
        boundary(i, s, d);
    }
    boundary(p.size(), 0, 0);
    return result;
}
}  // namespace unit_range_addition_detail

// Minimum number of +/-1 (or +1 only) operations on nonempty subarrays.
// A length mismatch or an unreachable goal returns nullopt. No witness allocated.
template<class P, class Q>
std::optional<UnitRangeAdditionCount> unit_range_addition_count(
        const P& p, const Q& q, UnitRangeAdditionMode mode = UnitRangeAdditionMode::signed_unit) {
    const auto plan = unit_range_addition_detail::solve<false,true>(p, q, 1, mode == UnitRangeAdditionMode::increment_only ? 1 : 0);
    if (!plan) return std::nullopt;
    return plan->count;
}

// Compressed optimum; no coordinate is ever changed away from its target.
template<class P, class Q>
std::optional<UnitRangeAdditionPlan> unit_range_addition_plan(
        const P& p, const Q& q, UnitRangeAdditionMode mode = UnitRangeAdditionMode::signed_unit) {
    return unit_range_addition_detail::solve<true,true>(p, q, 1, mode == UnitRangeAdditionMode::increment_only ? 1 : 0);
}


// Fixed literal h (independent of array values), on any nonempty interval.
enum class FixedStepRangeAdditionMode { both_signs, literal_only };

// Spell, for example, negative(UINT64_MAX), without a signed integer of that width.
struct FixedRangeAdditionStep {
    std::uint64_t magnitude;
    bool subtract=false;
    static constexpr FixedRangeAdditionStep negative(std::uint64_t magnitude) {return {magnitude,true};}
};
struct FixedStepRangeAdditionPlan {
    std::size_t length;
    std::uint64_t magnitude; // |h|, including |INT64_MIN| and UINT64_MAX
    UnitRangeAdditionCount count;
    std::vector<UnitRangeAdditionBatch> batches; // actual per-op change = delta * magnitude

    // Replay an unexpanded plan on signed <=64-bit initial values. Genuine
    // plans have one direction at each coordinate. Reject non-normalized,
    // malformed or out-of-range batches, including accidental unsigned wrap.
    template<class P>
    std::optional<std::vector<std::int64_t>> replay(const P& p) const {
        using A=std::remove_cvref_t<decltype(p[0])>;
        static_assert(std::signed_integral<A> && std::numeric_limits<A>::digits<=63);
        using U=std::uint64_t;
        constexpr U mx=std::numeric_limits<U>::max(), mid=U{1}<<63;
        if (p.size()!=length) return std::nullopt;
        std::vector<std::int64_t> out;out.reserve(length);
        for(std::size_t i=0;i<length;++i)out.push_back(static_cast<std::int64_t>(p[i]));
        if(batches.empty())return out;
        // event[i][direction][start/end], still in units of |h|
        std::vector<std::array<std::array<U,2>,2>> event(length);
        auto add=[](U& v,U w){ if(w>std::numeric_limits<U>::max()-v)return false;v+=w;return true; };
        for (auto [l,r,s,k]:batches) {
            if(l>=r || r>length || (s!=1 && s!=-1) || !magnitude || !k)return std::nullopt;
            const int side=s<0;
            if(!add(event[l][side][0],k) || (r<length && !add(event[r][side][1],k)))
                return std::nullopt;
        }
        U active[2]={};
        for(std::size_t i=0;i<length;++i){
            for(int d=0;d<2;++d){
                const auto [start,finish]=event[i][d];
                if(finish>active[d])return std::nullopt;
                active[d]-=finish;
                if(!add(active[d],start))return std::nullopt;
            }
            if(active[0] && active[1])return std::nullopt;
            const U units=active[0]?active[0]:active[1];
            if(units && magnitude>mx/units)return std::nullopt;
            const U jump=units*magnitude;
            // Translate all of signed64 to ordered unsigned ranks [0, UINT64_MAX].
            U rank=static_cast<U>(out[i])^mid;
            if(active[1]){if(jump>rank)return std::nullopt;rank-=jump;}
            else {if(jump>mx-rank)return std::nullopt;rank+=jump;}
            out[i]=rank<mid ? std::numeric_limits<std::int64_t>::min()+std::int64_t(rank)
                            : std::int64_t(rank-mid);
        }
        return out;
    }
};

namespace unit_range_addition_detail {
template<class H>
concept LiteralStep = std::same_as<std::remove_cv_t<H>,FixedRangeAdditionStep> ||
    (std::integral<H> && !std::same_as<std::remove_cv_t<H>,bool> &&
     std::numeric_limits<H>::digits<=(std::signed_integral<H>?63:64));
template<LiteralStep H>
std::pair<int,std::uint64_t> step(H h){
    if constexpr(std::same_as<std::remove_cv_t<H>,FixedRangeAdditionStep>) {
        return {h.subtract?-1:1,h.magnitude};
    } else {
        const auto u=static_cast<std::uint64_t>(h);
        if constexpr(std::signed_integral<H>)if(h<0)return {-1,std::uint64_t{0}-u};
        return {1,u};
    }
}
template<bool Witness,class P,class Q,LiteralStep H>
std::optional<UnitRangeAdditionPlan> fixed(const P& p,const Q& q,H h,FixedStepRangeAdditionMode mode){
    const auto [sign,mag]=step(h);
    const int allowed=mode==FixedStepRangeAdditionMode::literal_only?sign:0;
    return mag==1 ? solve<Witness,true>(p,q,1,allowed) : solve<Witness,false>(p,q,mag,allowed);
}
} // namespace unit_range_addition_detail

template<class P,class Q,unit_range_addition_detail::LiteralStep H>
std::optional<UnitRangeAdditionCount> fixed_step_range_addition_count(
        const P& p,const Q& q,H h,FixedStepRangeAdditionMode mode=FixedStepRangeAdditionMode::both_signs) {
    const auto x=unit_range_addition_detail::fixed<false>(p,q,h,mode);
    if(!x)return std::nullopt;
    return x->count;
}
template<class P,class Q,unit_range_addition_detail::LiteralStep H>
std::optional<FixedStepRangeAdditionPlan> fixed_step_range_addition_plan(
        const P& p,const Q& q,H h,FixedStepRangeAdditionMode mode=FixedStepRangeAdditionMode::both_signs) {
    auto x=unit_range_addition_detail::fixed<true>(p,q,h,mode);
    if(!x)return std::nullopt;
    return FixedStepRangeAdditionPlan{p.size(),unit_range_addition_detail::step(h).second,
                                      x->count,std::move(x->batches)};
}

}  // namespace eez::daily
