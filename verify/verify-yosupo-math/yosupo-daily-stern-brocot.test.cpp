#define PROBLEM "https://judge.yosupo.jp/problem/stern_brocot_tree"
#include "../../daily/math/SternBrocotPath.hpp"
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
using U=std::uint64_t;
int main(){
    using namespace eez::daily;
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    unsigned q;
    if(!(std::cin>>q))return 0;
    const auto read_node=[]{
        U a,b;
        std::cin>>a>>b;
        return stern_brocot_encode(a,b);
    };
    const auto print=[](SternBrocotFraction f){std::cout<<f.numerator<<' '<<f.denominator;};
    while(q--){
        std::string kind;
        std::cin>>kind;
        if(kind=="ENCODE_PATH"){
            auto p=read_node();
            std::cout<<p.size();
            for(const auto& [right,k]:p)std::cout<<' '<<(right?'R':'L')<<' '<<k;
        }else if(kind=="DECODE_PATH"){
            unsigned k;std::cin>>k;
            std::vector<SternBrocotRun> p;
            while(k--){char d;U n;std::cin>>d>>n;p.push_back({d=='R',n});}
            print(stern_brocot_decode(p));
        }else if(kind=="LCA"){
            auto a=read_node(),b=read_node();
            print(stern_brocot_decode(stern_brocot_common_prefix(a,b)));
        }else if(kind=="ANCESTOR"){
            U k;std::cin>>k;
            auto p=stern_brocot_ancestor_path(read_node(),k);
            if(p)print(stern_brocot_decode(*p));else std::cout<<-1;
        }else if(kind=="RANGE"){
            auto [l,r]=stern_brocot_bounds(read_node());
            print(l);std::cout<<' ';print(r);
        }
        std::cout<<'\n';
    }
}
