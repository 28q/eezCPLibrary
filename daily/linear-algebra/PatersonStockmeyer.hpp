#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/PatersonStockmeyer.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/PatersonStockmeyer.hpp.html
#include "../math/IntegerKthRoot.hpp"
#include <algorithm>
#include <cstddef>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Value is an associative algebra element. Multiplication is ordered: left * right.
template<class Value,class Multiply>
class PatersonStockmeyer {
    std::size_t max_terms_,block_;
    Multiply multiply_;
    std::vector<Value> baby_;
    std::optional<Value> giant_;

public:
    PatersonStockmeyer(Value base,Value one,std::size_t max_terms,Multiply multiply,
                       std::size_t block=0):
        max_terms_(max_terms),block_(block),multiply_(std::move(multiply)) {
        if (!max_terms_||block_>max_terms_) throw std::invalid_argument("polynomial evaluation block");
        if (!block_) {
            block_=integer_kth_root(max_terms_,2);
            if (block_*block_<max_terms_) ++block_;
        }
        baby_.reserve(block_);
        baby_.push_back(std::move(one));
        if (block_>1) {
            baby_.push_back(base);
            for (std::size_t i=2;i<block_;++i) baby_.push_back(multiply_(std::as_const(baby_.back()),std::as_const(base)));
        }
        if (max_terms_>block_) {
            if (block_==1) giant_.emplace(std::move(base));
            else giant_.emplace(multiply_(std::as_const(baby_.back()),std::as_const(base)));
        }
    }

    std::size_t block_size() const noexcept { return block_; }
    std::size_t capacity() const noexcept { return max_terms_; }

    // add_scaled(acc, coefficient, power) adds coefficient * power to acc.
    // Coefficients are low degree first and act on the LEFT; they need not commute with base.
    template<class Coefficient,class AddScaled>
    Value evaluate(std::span<const Coefficient> polynomial,Value zero,AddScaled&& add_scaled) {
        if (polynomial.size()>max_terms_) throw std::length_error("polynomial exceeds plan capacity");
        if (polynomial.empty()) return zero;
        auto groups=1+(polynomial.size()-1)/block_;
        const auto largest=groups-1;
        while (groups-->0) {
            if (groups!=largest) zero=multiply_(std::as_const(zero),std::as_const(*giant_));
            const auto offset=groups*block_;
            const auto count=std::min(polynomial.size()-offset,block_);
            for (std::size_t i=0;i<count;++i) add_scaled(zero,polynomial[offset+i],std::as_const(baby_[i]));
        }
        return zero;
    }
};

} // namespace eez::daily
