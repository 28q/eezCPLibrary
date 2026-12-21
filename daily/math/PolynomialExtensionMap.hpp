#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PolynomialExtensionMap.hpp
// https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionMap.hpp.html

#include "PolynomialExtensionField.hpp"
#include "../linear-algebra/LinearConsistencyPlan.hpp"
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// F[x]/(f) -> F[y]/(g), specified by a supplied image of x. F is an exact field.
// Does not require f or g to be irreducible. Owns the computed map, not the contexts.
template<class F>
class PolynomialExtensionMap {
public:
    using Context = PolynomialExtensionField<F>;
    using Element = typename Context::Element;

private:
    std::size_t target_degree_;
    std::vector<Element> columns_;  // 1, image, ..., image^(deg(f)-1)

    static void add_scaled(Element& a, const Element& b, const F& c) {
        if (!(c == F(0)))
            for (std::size_t i = 0; i < a.size(); ++i) a[i] = a[i] + b[i] * c;
    }

    std::vector<Element> rows() const {
        std::vector<Element> matrix(target_degree_, Element(source_degree(), F(0)));
        for (std::size_t j = 0; j < source_degree(); ++j)
            for (std::size_t i = 0; i < target_degree_; ++i)
                matrix[i][j] = columns_[j][i];
        return matrix;
    }

public:
    PolynomialExtensionMap(const Context& source, const Context& target, const Element& image)
        : target_degree_(target.degree()) {
        if (image.size() != target_degree_)
            throw std::invalid_argument("extension map: wrong generator image size");
        columns_.reserve(source.degree());
        auto power = target.one(), value = target.zero();
        const auto& f = source.modulus();
        for (std::size_t j = 0; j < source.degree(); ++j) {
            add_scaled(value, power, f[j]);
            columns_.push_back(std::move(power));
            power = target.mul(columns_.back(), image);
        }
        // f is monic: the only remaining term is image^deg(f).
        if (!(target.add(value, power) == target.zero()))
            throw std::invalid_argument("extension map: generator image does not satisfy source modulus");
    }

    std::size_t source_degree() const { return columns_.size(); }
    std::size_t target_degree() const { return target_degree_; }

    Element apply(const Element& a) const {
        if (a.size() != source_degree())
            throw std::invalid_argument("extension map: wrong source element size");
        Element y(target_degree_, F(0));
        for (std::size_t j = 0; j < source_degree(); ++j) add_scaled(y, columns_[j], a[j]);
        return y;
    }

    class PreimagePlan {
        friend class PolynomialExtensionMap;
        std::size_t s_, t_;
        LinearConsistencyPlan<F> solver_;
        explicit PreimagePlan(const PolynomialExtensionMap& map)
            : s_(map.source_degree()), t_(map.target_degree()), solver_(s_, map.rows()) {}

    public:
        std::size_t rank() const { return solver_.rank(); }
        bool is_injective() const { return rank() == s_; }
        bool is_surjective() const { return rank() == t_; }

        // One preimage with free coordinates zero, or nullopt if outside the image.
        std::optional<Element> preimage(const Element& y) const {
            auto answer = solver_.solve(y);
            if (!answer.consistent) return std::nullopt;
            return std::move(answer.particular);
        }
        std::vector<Element> kernel_basis() const { return solver_.right_kernel(); }
    };

    // Optional: no matrix elimination is performed for forward-only usage.
    PreimagePlan preimage_plan() const { return PreimagePlan(*this); }
};

}  // namespace eez::daily
