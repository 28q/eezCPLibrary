#define PROBLEM "https://judge.yosupo.jp/problem/number_of_increasing_sequences_between_two_sequences"
#include "../../fast/dp/BandTransfer.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>
int main(){std::cin.tie(nullptr)->sync_with_stdio(false);int n,m;if(!(std::cin>>n>>m))return 0;std::vector<int> a(n),b(n);for(int& i:a)std::cin>>i;for(int& i:b)std::cin>>i;
 namespace ntt=eez::daily::ntt998;
 auto x=eez::fast::band::count<ntt::mint>(m,std::move(a),std::move(b),[](const auto& x,const auto& y){return ntt::convolution(x,y);});
 std::cout<<x.val()<<'\n';
}
