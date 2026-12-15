#define PROBLEM "https://judge.yosupo.jp/problem/sparse_matrix_det"
#include "../../fast/linear-algebra/BlackBoxDeterminant.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>
#include <random>
int main(){std::cin.tie(nullptr)->sync_with_stdio(false);int n,m;if(!(std::cin>>n>>m))return 0;using F=eez::daily::ntt998::mint;namespace bb=eez::fast::black_box;
 struct E{int i,j;F a;};std::vector<E> e(m);for(auto& [i,j,c]:e){int k;std::cin>>i>>j>>k;c=k;}
 auto apply=[&](const std::vector<F>& v){std::vector<F> r(n);for(auto [i,j,c]:e)r[i]+=c*v[j];return r;};
 std::mt19937 rng(816372);auto draw=[&]{return F(rng()%998244353);};
 auto c=bb::analyze<F>(n,apply,draw,8);
 if(c.status==bb::Status::unknown){std::cerr<<"no certificate\n";return 2;}
 std::cout<<c.determinant.val()<<'\n';
}
