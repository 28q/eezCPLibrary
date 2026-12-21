#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/CyclotomicPolynomial.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/CyclotomicPolynomial.hpp.html
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Monic Phi_n coefficients, stored in increasing degree order. Only + and - are needed.
template<class Ring>
std::vector<Ring> cyclotomic_polynomial(std::uint32_t n,std::size_t max_degree=1000000) {
    if (!n) throw std::invalid_argument("cyclotomic index must be positive");
    std::vector<std::uint32_t> primes;
    std::uint32_t remaining=n,phi=n;
    for (std::uint32_t p=2;p<=remaining/p;++p) if (remaining%p==0) {
        primes.push_back(p);
        phi-=phi/p;
        do { remaining/=p; } while (remaining%p==0);
    }
    if (remaining>1) {
        primes.push_back(remaining);
        phi-=phi/remaining;
    }
    if (phi>max_degree || phi>=std::vector<Ring>{}.max_size())
        throw std::length_error("cyclotomic degree budget");
    if (n==1) return {Ring{}-Ring{1},Ring{1}};
    std::vector<std::pair<std::uint32_t,bool>> squarefree{{1,true}};
    for (const auto p:primes) {
        const auto m=squarefree.size();
        for (std::size_t j=0;j<m;++j) {
            const auto [d,positive]=squarefree[j];
            squarefree.emplace_back(d*p,!positive);
        }
    }
    const auto degree=static_cast<std::size_t>(phi);
    std::vector<Ring> result(degree+1);
    result[0]=Ring{1};
    for (const auto& [divisor,positive]:squarefree) {
        const auto shift=n/divisor;
        if (shift>phi) continue;
        if (positive) {
            // Multiply by 1-x^shift while reading only old coefficients.
            for (std::size_t i=degree+1;i-->shift;) result[i]=result[i]-result[i-shift];
        } else {
            // Divide by 1-x^shift as a formal series, reading reconstructed coefficients.
            for (std::size_t i=shift;i<=degree;++i) result[i]=result[i]+result[i-shift];
        }
    }
    return result;
}

} // namespace eez::daily
