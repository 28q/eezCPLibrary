#define PROBLEM "https://judge.yosupo.jp/problem/vertex_add_range_contour_sum_on_tree"
#include "../../daily/tree/TreeContourIndex.hpp"

#include <iostream>

struct Fenwick {
    std::vector<long long> a;
    void add(std::size_t i,long long x) {
        for (++i;i<a.size();i+=i&-i) a[i]+=x;
    }
    long long sum(std::size_t r) const {
        long long x=0;
        for (;r;r-=r&-r) x+=a[r];
        return x;
    }
};
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,q;
    if (!(std::cin>>n>>q)) return 0;
    std::vector<long long> val(n);
    for (auto& x:val) std::cin>>x;
    std::vector<std::pair<int,int>> edges(n-1);
    for (auto& [u,v]:edges) std::cin>>u>>v;
    eez::daily::TreeContourIndex contour(n,edges);
    auto slots=contour.slots();
    Fenwick bit{std::vector<long long>(slots.size()+1)};
    for (std::size_t i=1;i<bit.a.size();++i) {
        bit.a[i]+=val[slots[i-1]];
        auto j=i+(i&-i);
        if (j<bit.a.size()) bit.a[j]+=bit.a[i];
    }
    while (q--) {
        int type,v;
        std::cin>>type>>v;
        if (type==0) {
            long long x;
            std::cin>>x;
            contour.for_each_position(v,[&](int i){bit.add(i,x);});
        } else {
            int l,r;
            std::cin>>l>>r;
            long long ans=0;
            contour.for_each_range(v,l,r,[&](int a,int b){ans+=bit.sum(b)-bit.sum(a);});
            std::cout<<ans<<'\n';
        }
    }
}
