#include "../daily/math/GreedyEgyptianFraction.hpp"
#include <cassert>
#include <iostream>

int main() {
    try {
        (void)eez::daily::greedy_egyptian_fraction(1,0);
        assert(false);
    } catch (const std::invalid_argument&) {}
    std::uint64_t p,q;
    std::size_t budget;
    while (std::cin>>p>>q>>budget) {
        const auto result=eez::daily::greedy_egyptian_fraction(p,q,budget);
        std::cout<<result.integer_part<<' '<<result.remainder_numerator<<' '
                 <<result.remainder_denominator<<' '<<static_cast<int>(result.status);
        for (auto d:result.denominators) std::cout<<' '<<d;
        std::cout<<'\n';
    }
}
