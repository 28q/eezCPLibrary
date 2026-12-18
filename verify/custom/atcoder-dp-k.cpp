// Local sample verifier for https://atcoder.jp/contests/dp/tasks/dp_k
#include "../../daily/dp/SubtractionGameGrundy.hpp"
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n,k;
    if(!(std::cin>>n>>k)) return 0;
    std::vector<std::uint64_t> moves(n);
    for(auto& m:moves) std::cin>>m;
    const eez::daily::SubtractionGameGrundy game(std::move(moves),k+1);
    std::cout<<(game.grundy(k)?"First":"Second")<<'\n';
}
