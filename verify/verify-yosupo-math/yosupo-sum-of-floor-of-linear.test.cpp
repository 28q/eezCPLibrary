#define PROBLEM "https://judge.yosupo.jp/problem/sum_of_floor_of_linear"
#include "../../daily/math/FloorWordFold.hpp"

#include <algorithm>
#include <iostream>
#include <string>

using U=__uint128_t;
struct Area { U dx,dy,area; };
static Area join(Area a,Area b) {
    return {a.dx+b.dx,a.dy+b.dy,a.area+b.area+a.dy*b.dx};
}
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    if (!(std::cin>>q)) return 0;
    const Area x{1,0,0},y{0,1,0},id{0,0,0};
    while(q--) {
        std::uint64_t n,m,a,b;
        std::cin>>n>>m>>a>>b;
        U value=eez::daily::floor_word_fold(n,m,a,b,x,y,id,join).area;
        std::string out;
        do { out.push_back(char('0'+value%10)); value/=10; } while(value);
        std::reverse(out.begin(),out.end());
        std::cout<<out<<'\n';
    }
}
