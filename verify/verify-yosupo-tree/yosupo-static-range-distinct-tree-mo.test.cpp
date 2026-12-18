#define PROBLEM "https://judge.yosupo.jp/problem/static_range_count_distinct"
#include "../../daily/tree/OfflineTreePathMo.hpp"
#include <algorithm>
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,q; if (!(std::cin>>n>>q)) return 0;
    std::vector<int> a(n);
    for (int& v:a) std::cin>>v;
    auto keys=a;
    std::sort(keys.begin(),keys.end()); keys.erase(std::unique(keys.begin(),keys.end()),keys.end());
    for (int& v:a) v=static_cast<int>(std::lower_bound(keys.begin(),keys.end(),v)-keys.begin());
    std::vector<std::pair<int,int>> edges,qs;
    std::vector<int> query_ids;
    for (int v=1;v<n;++v) edges.emplace_back(v-1,v);
    for (int i=0;i<q;++i) {
        int l,r; std::cin>>l>>r;
        if (l<r) {qs.emplace_back(l,r-1);query_ids.push_back(i);}
    }
    std::vector<int> freq(keys.size()),ans(q);
    int distinct=0;
    eez::daily::run_offline_tree_path_mo(n,edges,qs,[&](int v){distinct+=++freq[a[v]]==1;},
        [&](int v){distinct-=--freq[a[v]]==0;},
        [&](std::size_t i,bool){ans[query_ids[i]]=distinct;});
    for (int d:ans) std::cout<<d<<'\n';
}
