#include "../../daily/geometry/ConvexSurdLatticeIndex.hpp"
#include <boost/multiprecision/cpp_int.hpp>
#include <iostream>

using I=boost::multiprecision::cpp_int;
using Index=eez::daily::ConvexSurdLatticeIndex<I>;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    I d;
    int n,q;
    std::int64_t l,r;
    while (std::cin>>d>>n>>l>>r>>q) {
        if (n<0 || q<0) return 1;
        std::vector<Index::Vertex> v(n);
        for (auto& [x,y]:v)
            if (!(std::cin>>x.a>>x.b>>x.c>>y.a>>y.b>>y.c)) return 1;
        Index index(d,v,l,r);
        const auto& t=index.totals();
        std::cout<<t.count<<' '<<t.xsum<<' '<<t.ysum<<'\n';
        for (int i=0;i<q;++i) {
            int op;
            if (!(std::cin>>op)) return 1;
            if (op==0) {
                std::int64_t x;
                I y;
                if (!(std::cin>>x>>y)) return 1;
                std::cout<<index.rank_less(x,y)<<'\n';
            } else if (op==1) {
                I k;
                if (!(std::cin>>k)) return 1;
                const auto p=index.kth(k);
                std::cout<<p.x<<' '<<p.y<<'\n';
            } else return 1;
        }
    }
}
