#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PartialFractions.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/PartialFractions.hpp.html
#include "HermitePointTree.hpp"
#include "PolynomialTools.hpp"

namespace eez::daily::fps998 {
struct Pole { mint root; usize order; };
struct PrincipalPart {
    mint root;
    Series coefficients; // index j is the coefficient of (x-root)^(-j-1)
};
struct PartialFractions {
    Series polynomial;
    std::vector<PrincipalPart> parts;

    // Rebuild an equivalent fraction with monic denominator.
    Fraction combine() const {
        std::vector<Fraction> terms;
        terms.reserve(parts.size());
        for (const auto& [root,c]:parts) {
            if (c.empty()) continue;
            Series power(c.size()+1);
            power.back()=1;
            terms.emplace_back(c.rev().shift(-root),power.shift(-root));
        }
        auto [p,q]=sum_rational(terms);
        p+=polynomial*q;
        p.trim();
        return {std::move(p),std::move(q)};
    }
};

// For a pole r of order m, Q(r+z) = z^m H(z), H(0) != 0.
// The first m terms of P(r+z)/H(z) give all the negative powers in reverse.
inline PartialFractions partial_fractions(Series p,Series q,std::span<const Pole> poles) {
    q.trim();
    if (q.empty()) throw std::invalid_argument("zero denominator");
    using Tree=HermitePointTree<mint,decltype(&ntt998::convolution)>;
    std::vector<Tree::Point> points;
    std::vector<ntt998::u32> roots;
    usize remaining=q.size()-1;
    for (const auto& [x,m]:poles) {
        if (!m || m>remaining) throw std::invalid_argument("invalid pole order");
        remaining-=m;
        points.push_back({x,2*m});
        roots.push_back(x.val());
    }
    std::sort(roots.begin(),roots.end());
    if (remaining || std::adjacent_find(roots.begin(),roots.end())!=roots.end())
        throw std::invalid_argument("incomplete or repeated poles");
    auto [poly,r]=p.divmod(q);
    PartialFractions result{std::move(poly),{}};
    if (poles.empty()) return result;
    Tree tree(points,0,1,ntt998::convolution);
    auto a=tree.evaluate(r);
    auto b=tree.evaluate(q);
    usize offset=0;
    for (const auto& [x,m]:poles) {
        for (usize i=0; i<m; ++i)
            if (b[offset+i]!=0) throw std::invalid_argument("not a root of required order");
        if (b[offset+m]==0) throw std::invalid_argument("pole order too small");
        Series num(a.begin()+offset,a.begin()+offset+m);
        Series den(b.begin()+offset+m,b.begin()+offset+2*m);
        result.parts.push_back({x,num.div(den,m).rev()});
        offset+=2*m;
    }
    return result;
}
} // namespace eez::daily::fps998
