#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PythagoreanTriples.hpp
// https://28q.github.io/eezCPLibrary/daily/math/PythagoreanTriples.hpp.html
#include <algorithm>
#include <cstdint>
#include <optional>
#include <vector>

namespace eez::daily {

struct PythagoreanTriple { std::uint64_t a,b,c; };
enum class PythagoreanBound { hypotenuse,perimeter };
enum class PythagoreanMode { primitive,all };

namespace pythagorean_detail {
using U=std::uint64_t;

// Input preserves the Berggren orientation: a odd, b even.
inline std::optional<PythagoreanTriple> child(PythagoreanTriple p,int branch,U limit) {
    const auto [a,b,c]=p;
    const U room=(limit-c)/2;
    const U x=branch==2?b:a;
    const U y=branch==0?c-b:branch==1?b:c-a;
    const U z=branch==1?c:0;
    if (x>room||y>room-x||z>room-x-y) return std::nullopt;
    const U sum=x+y+z,next_c=c+2*sum;
    if (branch==0) return PythagoreanTriple{a+2*(c-b),b+2*sum,next_c};
    if (branch==1) return PythagoreanTriple{a+2*(b+c),b+2*(a+c),next_c};
    return PythagoreanTriple{a+2*sum,b+2*(c-a),next_c};
}

inline U weight(PythagoreanTriple p,PythagoreanBound bound,U limit) {
    if (bound==PythagoreanBound::hypotenuse) return p.c<=limit?p.c:0;
    if (p.c>limit||p.a>limit-p.c||p.b>limit-p.c-p.a) return 0;
    return p.a+p.b+p.c;
}

} // namespace pythagorean_detail

// Calls visit(triple) with a <= b, no specified output order. False stops the walk.
template<class Callback>
bool for_each_pythagorean_triple(std::uint64_t limit,PythagoreanBound bound,
                                PythagoreanMode mode,Callback&& visit) {
    using U=std::uint64_t;
    const PythagoreanTriple root{3,4,5};
    if (!pythagorean_detail::weight(root,bound,limit)) return true;
    std::vector<PythagoreanTriple> stack{root};
    while (!stack.empty()) {
        const auto p=stack.back();
        stack.pop_back();
        const U w=pythagorean_detail::weight(p,bound,limit);
        const auto a=std::min(p.a,p.b),b=std::max(p.a,p.b);
        const U scales=mode==PythagoreanMode::primitive?1:limit/w;
        for (U k=1;k<=scales;++k)
            if (!visit(PythagoreanTriple{a*k,b*k,p.c*k})) return false;
        for (int branch=2;branch>=0;--branch)
            if (const auto next=pythagorean_detail::child(p,branch,limit);
                next&&pythagorean_detail::weight(*next,bound,limit))
                stack.push_back(*next);
    }
    return true;
}

} // namespace eez::daily
