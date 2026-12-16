#define PROBLEM "https://judge.yosupo.jp/problem/number_of_subsequences"
#include "../../fast/string/WordSubsequences.hpp"
#include <iostream>
#include <optional>
#include <vector>
struct M{static constexpr unsigned p=998244353;unsigned zero()const{return 0;}unsigned one()const{return 1;}unsigned add(unsigned a,unsigned b)const{return a+b>=p?a+b-p:a+b;}unsigned mul(unsigned a,unsigned b)const{return uint64_t(a)*b%p;}};
int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int n;std::cin>>n;std::vector<int>a(n);for(int&x:a)std::cin>>x;using W=eez::fast::WordSubsequences<M>;W w(a,std::vector<std::optional<unsigned>>{1},[](int,int){return W::Step{0,1};});std::cout<<w.all(0,0).total<<'\n';}
