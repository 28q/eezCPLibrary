#include <iostream>
#include <boost/multiprecision/cpp_int.hpp>
#include "../../daily/math/PellOrbits.hpp"

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    using Z=boost::multiprecision::cpp_int;
    using P=eez::daily::PellOrbits<Z>;
    std::uint64_t d,budget;
    Z norm;
    while(std::cin>>d>>norm>>budget){
        const P plan(d);
        const auto& a=plan.positive_unit();
        std::cout<<a.x<<' '<<a.y<<'\n';
        if(const auto& u=plan.negative_unit())std::cout<<u->x<<' '<<u->y<<'\n';
        else std::cout<<"NONE\n";
        try{
            const auto reps=plan.representatives(norm,budget);
            std::cout<<reps.size()<<'\n';
            for(const auto& r:reps)std::cout<<r.x<<' '<<r.y<<'\n';
        }catch(const std::length_error&){std::cout<<"BUDGET\n";}
    }
}
