#define PROBLEM "https://judge.yosupo.jp/problem/inverse_matrix_mod_2"
#define INVERSE
#include "../../fast/linear-algebra/BinarySystem.hpp"
#include <iostream>
#include <string>
using R=std::vector<std::uint64_t>;
R read(int n){R r((n+63)/64);std::string s;if(n)std::cin>>s;for(int i=0;i<n;++i)if(s[i]=='1')r[i/64]|=std::uint64_t(1)<<(i%64);return r;}
void print(const R& r,int n){for(int i=0;i<n;++i)std::cout<<char('0'+((r[i/64]>>(i%64))&1));std::cout<<'\n';}
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);int n,m;if(!(std::cin>>n))return 0;
#ifdef INVERSE
 m=n;
#else
 std::cin>>m;
#endif
 std::vector<R> a(n);for(auto& r:a)r=read(m);eez::fast::BinarySystem f(m,a);
#ifdef INVERSE
 auto b=f.inverse();if(!b){std::cout<<-1<<'\n';return 0;}for(auto& r:*b)print(r,n);
#else
 auto z=f.solve(read(n));if(!z.feasible){std::cout<<-1<<'\n';return 0;}
 auto b=f.kernel();std::cout<<b.size()<<'\n';print(z.solution,m);for(auto& r:b)print(r,m);
#endif
}
