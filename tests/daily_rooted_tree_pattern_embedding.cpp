#include "../daily/tree/RootedTreePatternEmbedding.hpp"
#include <algorithm>
#include <cassert>
#include <numeric>
#include <optional>
#include <random>
#include <stdexcept>
#include <vector>
using namespace eez::daily;

int main() {
    std::mt19937 gen(992713);
    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};
    auto forest=[&](int n,bool one_root) {
        std::vector<int> order(n),parent(n,-1);
        std::iota(order.begin(),order.end(),0);
        std::shuffle(order.begin(),order.end(),gen);
        for(int i=1;i<n;++i) if(one_root || r(4))
            parent[order[i]]=order[r(i)];
        return std::pair{parent,order};
    };
    for(int it=0;it<3900;++it) {
        const int hn=r(10),pn=r(7);
        auto [hp,ho]=forest(hn,false);
        auto [pp,po]=forest(pn,true);
        std::vector<std::vector<bool>> match(pn,std::vector<bool>(hn));
        for(auto& row:match) for(int v=0;v<hn;++v) row[v]=it%3?r(4)!=0:true;
        const auto compatible=[&](int u,int v){return match[u][v];};
        std::optional<int> anchor=hn && r(2)?std::optional<int>{r(hn)}:std::nullopt;
        std::vector<int> image(pn,-1);
        std::vector<bool> used(hn);
        // Enumerate all compatible injections respecting the parent constraint directly.
        auto brute=[&](auto self,int k)->bool {
            if(k==pn) return true;
            const int u=po[k],parent=pp[u];
            for(int v=0;v<hn;++v) if(!used[v] && compatible(u,v) &&
                (parent>=0?hp[v]==image[parent]:!anchor || *anchor==v)) {
                image[u]=v;used[v]=true;
                if(self(self,k+1)) return true;
                used[v]=false;
            }
            return false;
        };
        const bool expected=brute(brute,0);
        const auto got=embed_rooted_tree_pattern(pp,hp,anchor,compatible);
        assert(bool(got)==expected);
        if(got) {
            assert(got->size()==pp.size());
            std::vector<bool> seen(hn);
            for(int p=0;p<pn;++p) {
                const int h=got->at(p);
                assert(!seen.at(h) && compatible(p,h));seen[h]=true;
                if(pp[p]>=0) assert(hp[h]==got->at(pp[p]));
                else if(anchor) assert(h==*anchor);
            }
        }
    }
    const std::vector<int> single{-1},cycle{1,0},multi{-1,-1},invalid{2};
    try { (void)embed_rooted_tree_pattern(single,cycle);assert(false); }
    catch(const std::invalid_argument&) {}
    try { (void)embed_rooted_tree_pattern(multi,single);assert(false); }
    catch(const std::invalid_argument&) {}
    try { (void)embed_rooted_tree_pattern(single,invalid);assert(false); }
    catch(const std::out_of_range&) {}
    try { (void)embed_rooted_tree_pattern(single,single,1);assert(false); }
    catch(const std::out_of_range&) {}
    // The first pattern child can use either host child, but the second requires one.
    const std::vector<int> star{-1,0,0};
    const auto inject=embed_rooted_tree_pattern(star,star,0,[](int p,int h){return p!=2 || h==1;});
    assert(inject && (*inject)[1]==2 && (*inject)[2]==1);

    std::vector<int> chain(150000);
    std::iota(chain.begin(),chain.end(),-1);
    const std::vector<int> path{-1,0,1,2};
    assert(embed_rooted_tree_pattern(path,chain,149996)==std::vector<int>({149996,149997,149998,149999}));
    assert(!embed_rooted_tree_pattern(path,chain,149997));
}
