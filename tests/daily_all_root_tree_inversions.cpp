#include "../daily/tree/AllRootTreeInversions.hpp"
#include <cassert>
#include <random>
#include <sstream>
#include <string>

using namespace eez::daily;
static void sample(const char* input,const std::vector<long long>& expected) {
    std::istringstream in(input);
    int n;in>>n;
    std::vector<int> keys(n);
    std::iota(keys.begin(),keys.end(),1);
    std::vector<std::pair<int,int>> e;
    for(int i=1;i<n;++i){int u,v;in>>u>>v;e.emplace_back(u-1,v-1);}
    assert(all_root_tree_inversions(keys,e)==expected);
}
int main() {
    using E=std::pair<int,int>;
    std::mt19937 rng(438437);
    assert(all_root_tree_inversions(std::vector<int>{},{}).empty());
    for(int trial=0;trial<5100;++trial) {
        const int n=1+rng()%41;
        std::vector<int> keys(n);
        std::vector<E> edges;
        std::vector<std::vector<int>> g(n);
        for(int v=0;v<n;++v) {
            keys[v]=static_cast<int>(rng()%11)-5;
            if(v) {
                const int p=trial%7?v==1?0:static_cast<int>(rng()%v):v-1;
                edges.emplace_back(v,p);g[v].push_back(p);g[p].push_back(v);
            }
        }
        std::shuffle(edges.begin(),edges.end(),rng);
        const auto compare=[&](int a,int b){return trial%2?a<b:a>b;};
        std::vector<long long> strict(n),weak(n);
        for(int r=0;r<n;++r) {
            std::vector<int> todo{r},parent(n,-1);
            parent[r]=r;
            for(std::size_t i=0;i<todo.size();++i)for(int v:g[todo[i]])if(parent[v]<0){
                parent[v]=todo[i];todo.push_back(v);
            }
            for(int v=0;v<n;++v)if(v!=r)for(int p=parent[v];;p=parent[p]) {
                strict[r]+=compare(keys[v],keys[p]);
                weak[r]+=!compare(keys[p],keys[v]);
                if(p==r)break;
            }
        }
        assert(all_root_tree_inversions(keys,edges,false,compare)==strict);
        assert(all_root_tree_inversions(keys,edges,true,compare)==weak);
    }
    sample("7 1 2 2 3 2 4 4 5 4 6 6 7",{0,1,3,4,8,9,15});
    sample("15 14 9 9 1 1 6 6 12 12 2 2 15 15 4 4 11 11 13 13 3 3 8 8 10 10 7 7 5",
           {36,29,32,29,48,37,45,37,44,42,33,36,35,57,35});
    sample("24 7 18 4 2 5 8 5 15 6 5 13 8 4 6 7 11 23 16 6 18 24 16 14 21 20 15 16 18 3 16 11 10 9 11 15 14 12 19 5 1 9 17 5 22 11 19",
           {20,20,41,20,21,20,28,28,43,44,36,63,40,46,34,40,59,28,53,53,66,42,62,63});
    constexpr int n=200000;
    std::vector<E> path;
    std::vector<int> keys(n);
    for(int i=0;i<n;++i){keys[i]=i;if(i)path.emplace_back(i-1,i);}
    const auto ans=all_root_tree_inversions(keys,path);
    for(int i=0;i<n;++i)assert(ans[i]==1LL*i*(i+1)/2);
}
