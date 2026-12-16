#include <iostream>
#include "../../daily/tree/TreePathCoverageIndex.hpp"
int main(){
    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
    using I=eez::daily::TreePathCoverageIndex;
    int n,q,edge;
    if(!(std::cin>>n>>q>>edge)||n<0||q<0)return 1;
    std::vector<int> parent(n);
    std::vector<std::int64_t> label(n);
    for(int& x:parent)if(!(std::cin>>x))return 1;
    for(auto& x:label)if(!(std::cin>>x))return 1;
    const I index(parent,label,edge?I::Mode::edge:I::Mode::vertex);
    while(q--){
        int k,j;std::uint64_t th;
        if(!(std::cin>>k>>th>>j)||k<0)return 1;
        std::vector<I::Path> paths(k);
        for(auto& p:paths)if(!(std::cin>>p.u>>p.v>>p.multiplicity))return 1;
        const auto r=index.prepare(paths,th);
        if(auto x=r.kth(j))std::cout<<*x<<'\n';
        else std::cout<<"NONE\n";
    }
}
