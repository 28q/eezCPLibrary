#include <iostream>
#include <boost/multiprecision/cpp_int.hpp>
#include "../../daily/math/RealRootIsolation.hpp"
int main(){
    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
    using Z=boost::multiprecision::cpp_int;
    std::size_t n,bits;
    while(std::cin>>n>>bits){
        std::vector<Z> p(n);
        for(auto& x:p)if(!(std::cin>>x))return 1;
        const eez::daily::RealRootIsolation<Z> index(p);
        const auto roots=index.isolate(bits);
        std::cout<<roots.size()<<'\n';
        for(const auto& r:roots)
            std::cout<<r.left.numerator<<' '<<r.left.denominator<<' '
                     <<r.right.numerator<<' '<<r.right.denominator<<' '
                     <<r.multiplicity<<' '<<r.exact<<'\n';
    }
}
