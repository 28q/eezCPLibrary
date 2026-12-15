#include <algorithm>
#include <iostream>
#include <string>
#include "../../daily/graph/MinimumCutLattice.hpp"

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    using L=eez::daily::MinimumCutLattice;
    int n,m,s,t,q;
    if(!(std::cin>>n>>m>>s>>t>>q) || m<0 || q<0) return 1;
    std::vector<L::Edge> es(m);
    for(auto& e:es) if(!(std::cin>>e.u>>e.v>>e.capacity>>e.flow)) return 1;
    const L lattice(n,s,t,es);
    std::string value;
    auto v=lattice.value();
    do {value+=char('0'+v%10);v/=10;}while(v);
    std::reverse(value.begin(),value.end());
    std::cout<<value<<'\n';
    for(int e=0;e<m;++e) {
        const auto c=lattice.crossing(e);
        std::cout<<(!c?'?':*c==L::Crossing::never?'N':*c==L::Crossing::always?'Y':'M');
    }
    std::cout<<'\n';
    for(int k=0;k<q;++k){
        int a,b;
        if(!(std::cin>>a>>b) || a<0 || b<0) return 1;
        std::vector<int> in(a),out(b);
        for(int& x:in)std::cin>>x;
        for(int& x:out)std::cin>>x;
        const auto answer=lattice.pinned_extremes(in,out);
        if(!answer){std::cout<<"NONE\n";continue;}
        for(auto x:answer->minimum)std::cout<<int(x);
        std::cout<<' ';
        for(auto x:answer->maximum)std::cout<<int(x);
        std::cout<<'\n';
    }
}
