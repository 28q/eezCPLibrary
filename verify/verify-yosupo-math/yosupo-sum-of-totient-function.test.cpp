#define PROBLEM "https://judge.yosupo.jp/problem/sum_of_totient_function"
#include "../../daily/math/SummatoryDeconvolution.hpp"

#include <algorithm>
#include <iostream>
#include <numeric>

constexpr unsigned mod=998244353;
struct Mint {
    unsigned x;
    explicit Mint(std::uint64_t v=0) : x(v%mod) {}
    friend Mint operator-(Mint a,Mint b) { return Mint(a.x+mod-b.x); }
    friend Mint operator*(Mint a,Mint b) { return Mint(std::uint64_t(a.x)*b.x); }
};

int main() {
    using U=std::uint64_t;
    U n;
    if (!(std::cin>>n)) return 0;
    const unsigned b=unsigned(std::min<U>(n,3000000));
    std::vector<unsigned> phi(b+1);
    std::iota(phi.begin(),phi.end(),0);
    for(unsigned p=2;p<=b;++p) if(phi[p]==p)
        for(unsigned i=p;i<=b;i+=p) phi[i]-=phi[i]/p;
    std::vector<Mint> prefix;
    prefix.reserve(b+1);
    unsigned acc=0;
    for (unsigned x:phi) {
        acc=(acc+x)%mod;
        prefix.emplace_back(acc);
    }
    auto G=[](U x){return Mint(x);};
    auto H=[](U x){return x%2 ? Mint(x)*Mint(x/2+1) : Mint(x/2)*Mint(x+1);};
    std::cout<<eez::daily::summatory_deconvolution(n,std::span<const Mint>(prefix),G,H).x<<'\n';
}
