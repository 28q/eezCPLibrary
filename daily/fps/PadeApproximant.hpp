#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PadeApproximant.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/PadeApproximant.hpp.html
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class Field>
struct PadeApproximant {
    std::vector<Field> numerator,denominator; // Low degree first; zero numerator is empty.
};

// Find normalized Q(0)=1 with deg P<=L, deg Q<=M, and Q*f=P mod x^(L+M+1).
template<class Field>
std::optional<PadeApproximant<Field>> pade_approximant(
        std::span<const Field> series,std::size_t L,std::size_t M) {
    const auto max=std::numeric_limits<std::size_t>::max();
    if (M>max-2||L>max-2-M) throw std::length_error("Pade degree bounds");
    const auto n=L+M+1;
    if (series.size()<n) throw std::invalid_argument("Pade needs L+M+1 coefficients");
    const Field zero{},one{1};
    const auto trim=[&](std::vector<Field>& p) {
        while (!p.empty()&&p.back()==zero) p.pop_back();
    };
    std::vector<Field> r0(n+1),r1(series.first(n).begin(),series.first(n).end());
    r0.back()=one;
    std::vector<Field> q0,q1{one};
    trim(r1);
    while (r1.size()>L+1) {
        const Field inv=one/r1.back();
        // Apply each term of the quotient to both halves of the Euclid pair.
        while (r0.size()>=r1.size()) {
            const auto offset=r0.size()-r1.size();
            const Field coefficient=r0.back()*inv;
            for (std::size_t j=0;j<r1.size();++j)
                r0[offset+j]=r0[offset+j]-coefficient*r1[j];
            if (q0.size()<offset+q1.size()) q0.resize(offset+q1.size());
            for (std::size_t j=0;j<q1.size();++j)
                q0[offset+j]=q0[offset+j]-coefficient*q1[j];
            trim(r0);
        }
        trim(q0);
        r0.swap(r1);
        q0.swap(q1);
    }
    if (q1.empty()||q1.front()==zero) return std::nullopt;
    const Field scale=one/q1.front();
    for (auto& x:r1) x=x*scale;
    for (auto& x:q1) x=x*scale;
    return PadeApproximant<Field>{std::move(r1),std::move(q1)};
}

} // namespace eez::daily
