#define PROBLEM "https://judge.yosupo.jp/problem/chordal_graph_recognition"
#include "../../fast/graph/Chordal.hpp"
#include <iostream>
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);int n,m;if(!(std::cin>>n>>m))return 0;
 std::vector<std::pair<int,int>> es(m);for(auto& [u,v]:es)std::cin>>u>>v;
 eez::fast::Chordal f(n,es);std::cout<<(f.chordal()?"YES\n":"NO\n");if(!f.chordal())std::cout<<f.hole().size()<<'\n';
 const auto& v=f.chordal()?f.order():f.hole();for(size_t i=0;i<v.size();++i){if(i)std::cout<<' ';std::cout<<v[i];}std::cout<<'\n';
}
