#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BernsteinPolynomial.hpp
// https://28q.github.io/eezCPLibrary/daily/math/BernsteinPolynomial.hpp.html
#include <algorithm>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class Field>
class BernsteinPolynomial {
    std::vector<Field> b_;
    using Poly=BernsteinPolynomial;

    static void blend(std::vector<Field>& row,std::size_t width,const Field& t) {
        const Field s=Field{1}-t;
        for (std::size_t i=0;i+1<width;++i) row[i]=s*row[i]+t*row[i+1];
    }

public:
    explicit BernsteinPolynomial(std::vector<Field> b):b_(std::move(b)) {
        if (b_.empty()) throw std::invalid_argument("Bernstein needs at least one coefficient");
    }

    // The basis degree n is the number of supplied coefficients minus one.
    static Poly from_power(std::span<const Field> power) {
        if (power.empty()) throw std::invalid_argument("Bernstein needs at least one coefficient");
        const auto n=power.size()-1;
        std::vector<Field> b(power.size()),inv(n+1);
        for (std::size_t j=1;j<=n;++j) inv[j]=Field{1}/Field(j);
        for (std::size_t k=0;k<=n;++k) {
            Field ratio{1};
            b[k]=power[0];
            for (std::size_t j=0;j<k;++j) {
                ratio=ratio*Field(k-j)*inv[n-j];
                b[k]=b[k]+ratio*power[j+1];
            }
        }
        return Poly(std::move(b));
    }

    const auto& coefficients() const noexcept { return b_; }

    std::vector<Field> to_power() const {
        auto row=b_;
        const auto n=b_.size()-1;
        std::vector<Field> power(b_.size());
        Field binom{1};
        for (std::size_t j=0;j<=n;++j) {
            power[j]=binom*row[0];
            for (std::size_t i=0;i<n-j;++i) row[i]=row[i+1]-row[i];
            if (j<n) binom=binom*Field(n-j)/Field(j+1);
        }
        return power;
    }

    Field evaluate(const Field& t) const {
        auto row=b_;
        for (std::size_t width=row.size();width>1;--width) blend(row,width,t);
        return row.front();
    }

    // Return p(t*u) and p(t+(1-t)*u), each in the original basis degree.
    std::pair<Poly,Poly> split(const Field& t) const {
        auto row=b_;
        std::vector<Field> l(b_.size()),r(b_.size());
        for (std::size_t width=row.size();width>0;--width) {
            l[row.size()-width]=row.front();
            r[width-1]=row[width-1];
            blend(row,width,t);
        }
        return {Poly(std::move(l)),Poly(std::move(r))};
    }

    Poly derivative() const {
        const auto n=b_.size()-1;
        if (!n) return Poly({Field{}});
        std::vector<Field> d(n);
        for (std::size_t i=0;i<n;++i) d[i]=Field(n)*(b_[i+1]-b_[i]);
        return Poly(std::move(d));
    }

    // For real ordered coefficients this interval contains every p(t), 0<=t<=1.
    std::pair<Field,Field> coefficient_bounds() const {
        const auto [l,r]=std::minmax_element(b_.begin(),b_.end());
        return {*l,*r};
    }
};

} // namespace eez::daily
