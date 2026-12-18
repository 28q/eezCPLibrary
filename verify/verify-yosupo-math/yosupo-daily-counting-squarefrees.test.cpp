#define PROBLEM "https://judge.yosupo.jp/problem/counting_squarefrees"
#include "../../daily/math/SquarefreeCount.hpp"
#include <cstdint>
#include <iostream>
int main(){
    std::uint64_t n;
    if(std::cin>>n)std::cout<<eez::daily::squarefree_count(n)<<'\n';
}
