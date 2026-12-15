#define PROBLEM "https://judge.yosupo.jp/problem/sum_of_multiplicative_function"
#include <cstdint>
#include <iostream>
#include "../../daily/math/MultiplicativeFloorTable.hpp"
#include "../../daily/math/PrimeFloorTable.hpp"

using U=std::uint64_t;
struct Mint {
    static constexpr U mod=469762049;
    U x;
    Mint(U y=0):x(y%mod) {}
    friend Mint operator+(Mint a,Mint b) { return a.x+b.x; }
    friend Mint operator-(Mint a,Mint b) { return a.x+mod-b.x; }
    friend Mint operator*(Mint a,Mint b) { return a.x*b.x; }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    if (!(std::cin>>t)) return 0;
    while (t--) {
        U n,a,b;
        std::cin>>n>>a>>b;
        using namespace eez::daily;
        const PrimeFloorTable<Mint> counts(n,Mint(0),[](U){return Mint(1);},
                                            [](U x){return Mint(x-1);});
        const PrimeFloorTable<Mint> sums(n,Mint(0),[](U p){return Mint(p);},
            [](U x){return (x%2 ? Mint(x)*Mint((x+1)/2) : Mint(x/2)*Mint(x+1))-1;});
        const MultiplicativeFloorTable<Mint> table(n,Mint(0),Mint(1),
            [&](U p,U e,U){return Mint(a)*e+Mint(b)*p;},
            [&](U x){return Mint(a)*counts.at(x)+Mint(b)*sums.at(x);});
        std::cout<<table.at(n).x<<'\n';
    }
}
