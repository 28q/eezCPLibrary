#define PROBLEM "https://judge.yosupo.jp/problem/min_cost_b_flow"
#include "../../fast/optimization/DifferenceProgram.hpp"
#include <iostream>
using namespace eez::fast::difference_program;
void put(Wide x){if(x<0){std::cout<<'-';x=-x;}char b[48];int k=0;do{b[k++]=char('0'+x%10);x/=10;}while(x);while(k)std::cout<<b[--k];std::cout<<'\n';}
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);int n,m;if(!(std::cin>>n>>m))return 0;
 std::vector<long long> b(n),l(m);for(auto& x:b)std::cin>>x;
 std::vector<Constraint> e;Wide fixed=0;
 for(int i=0;i<m;++i){int u,v;long long h,c;std::cin>>u>>v>>l[i]>>h>>c;b[u]-=l[i];b[v]+=l[i];e.push_back({u,v,c,h-l[i]});fixed+=Wide(l[i])*c;}
 auto a=solve(b,e);if(a.status!=Status::optimal){std::cout<<"infeasible\n";return 0;}
 put(fixed-a.objective);for(auto x:a.x)put(x);for(int i=0;i<m;++i)put(Wide(l[i])+a.dual[i]);
}
