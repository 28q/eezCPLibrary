// No inverse or raw-representation API: arithmetic in Z/10403Z.
#include "../daily/fps/DifferenceProduct.hpp"
#include "../daily/fps/PolynomialPointTree.hpp"
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <random>
#include <span>
#include <vector>

namespace {
constexpr auto q=10403u; // 101 * 103
struct Ring {
    Ring()=default;
    explicit Ring(std::uint32_t x):value(x%q){}
    std::uint32_t value=0;
    bool operator==(const Ring&) const=default;
    friend Ring operator+(Ring a,Ring b){return Ring(a.value+b.value);}
    friend Ring operator-(Ring a,Ring b){return Ring(a.value+q-b.value);}
    friend Ring operator*(Ring a,Ring b){return Ring(a.value*b.value);}
};
int calls=0,cases=0;
auto conv(std::span<const Ring> a,std::span<const Ring> b){
    ++calls;
    std::vector<Ring> ans(a.size()+b.size()-1);
    for(std::size_t i=0;i<a.size();++i)
        for(std::size_t j=0;j<b.size();++j)
            ans[i+j]=ans[i+j]+a[i]*b[j];
    return ans;
}
void check(std::vector<std::uint32_t> a){
    std::uint64_t expected=1;
    for(std::size_t i=0;i<a.size();++i)
        for(std::size_t j=i+1;j<a.size();++j)
            expected=expected*((a[i]+q-a[j])%q)%q;
    std::vector<Ring> v;
    for(auto x:a)v.emplace_back(x);
    using namespace eez::daily;
    const auto z=Ring(0), one=Ring(1);
    // Both entry points; std::vector and span overload paths.
    const auto ans=difference_product(v,z,one,conv).value;
    auto tree=PolynomialPointTree<Ring,decltype(&conv)>(v,z,one,conv);
    if(ans!=expected||tree.difference_product().value!=expected||
       difference_product(std::span<const Ring>(v),z,one,conv).value!=expected) {
        std::cerr<<"case "<<cases<<" length "<<v.size()<<" expected "<<expected<<" but got "<<ans<<"\n";
        std::exit(1);
    }
    const auto before=tree.product();
    const auto expected_roots=tree.evaluate(before);
    if(tree.difference_product().value!=expected||tree.product()!=before||
       std::any_of(expected_roots.begin(),expected_roots.end(),[z](auto x){return x!=z;}))
        std::exit(2);
    ++cases;
}
}
int main(){
    check({});check({1});check({0,1});check({0,101});check({0,101,103});check({4,4});
    std::mt19937 rng(9503);
    for(std::size_t n : {31,32,33,63,64,65,66,69,81,91,97,99,101}){
        std::vector<std::uint32_t> v(n);
        for(std::size_t i=0;i<n;++i)v[i]=static_cast<std::uint32_t>(i);
        check(v);
        if(n>70) {
            v[70]=102; // zero divisor enters only in cross pairs at root
            check(v);
        }
        for(int i=0;i<12;++i){
            std::shuffle(v.begin(),v.end(),rng);
            check(v);
        }
    }
    if(!calls)return 3;
    std::cout<<"PASS "<<cases<<" ring oracle cases, "<<calls<<" custom convolution calls\n";
}
