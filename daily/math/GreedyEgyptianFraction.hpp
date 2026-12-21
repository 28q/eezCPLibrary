#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/GreedyEgyptianFraction.hpp
// https://28q.github.io/eezCPLibrary/daily/math/GreedyEgyptianFraction.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct GreedyEgyptianFraction {
    enum class Status { complete, term_limit, denominator_overflow };
    std::uint64_t integer_part;
    std::vector<std::uint64_t> denominators;
    std::uint64_t remainder_numerator, remainder_denominator;
    Status status;
};

// At each step, take the largest unit fraction not exceeding the remainder.
inline GreedyEgyptianFraction greedy_egyptian_fraction(std::uint64_t numerator,
    std::uint64_t denominator,std::size_t max_terms=64) {
    if (!denominator) throw std::invalid_argument("zero rational denominator");
    using Status=GreedyEgyptianFraction::Status;
    GreedyEgyptianFraction out{numerator/denominator,{},0,1,Status::complete};
    numerator%=denominator;
    const auto common=std::gcd(numerator,denominator);
    numerator/=common;
    denominator/=common;
    while (numerator&&out.denominators.size()<max_terms) {
        const auto tail=denominator%numerator;
        const auto term=denominator/numerator+(tail!=0);
        if (!tail) {
            out.denominators.push_back(term);
            return out;
        }
        auto next=numerator-tail;
        // Cancel from both factors before computing the product denominator.
        const auto a=std::gcd(next,denominator);
        next/=a;
        const auto q=denominator/a;
        const auto b=std::gcd(next,term);
        next/=b;
        const auto d=term/b;
        if (q>std::numeric_limits<std::uint64_t>::max()/d) {
            out.status=Status::denominator_overflow;
            break;
        }
        out.denominators.push_back(term);
        numerator=next;
        denominator=q*d;
    }
    if (numerator&&out.status==Status::complete) out.status=Status::term_limit;
    out.remainder_numerator=numerator;
    out.remainder_denominator=denominator;
    return out;
}

} // namespace eez::daily
