#include <cstdint>
#include <iostream>
#include <boost/multiprecision/cpp_int.hpp>
#include "../../daily/math/QuadraticSurdFloorMoments.hpp"

int main() {
    using Z=boost::multiprecision::cpp_int;
    using Plan=eez::daily::QuadraticSurdFloorMoments<Z>;
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::uint64_t n;
    Z d;
    Plan::Surd a,b;
    while (std::cin>>n>>d>>a.a>>a.b>>a.c>>b.a>>b.b>>b.c) {
        const auto r=Plan(d).moments(n,a,b);
        std::cout<<r.sum<<' '<<r.index_weighted<<' '<<r.binomial<<' '<<r.squares<<'\n';
    }
}
