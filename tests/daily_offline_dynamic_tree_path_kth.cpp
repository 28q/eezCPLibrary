#include "../daily/tree/OfflineDynamicTreePathKth.hpp"
#include <cassert>
#include <random>
#include <string>

using namespace eez::daily;
int main() {
    using E=std::pair<int,int>;
    std::mt19937 rng(450321);
    for(int trial=0;trial<4100;++trial) {
        int n=1+rng()%48;
        std::vector<E> edges;
        std::vector<std::vector<int>> g(n);
        std::vector<int> values(n);
        for(int v=0;v<n;++v) {
            values[v]=static_cast<int>(rng()%10)-5;
            if(v) {
                int p=trial%4?static_cast<int>(rng()%v):v-1;
                edges.emplace_back(p,v);g[p].push_back(v);g[v].push_back(p);
            }
        }
        const auto original=values;
        std::vector<TreePathKthOperation<int>> ops;
        std::vector<int> expected;
        for(int z=0;z<73;++z) {
            if(rng()%2) {
                int v=rng()%n;
                int w=static_cast<int>(rng()%11)-5;
                if(z%20==0)w=std::numeric_limits<int>::min();
                if(z%20==1)w=std::numeric_limits<int>::max();
                ops.emplace_back(TreePathKthSet<int>{v,w});values[v]=w;
            } else {
                int u=rng()%n,v=rng()%n;
                std::vector<int> parent(n,-1),q{u};
                parent[u]=u;
                for(std::size_t i=0;i<q.size();++i)for(int x:g[q[i]])if(parent[x]<0) {
                    parent[x]=q[i];q.push_back(x);
                }
                std::vector<int> path;
                for(int a=v;;a=parent[a]) {path.push_back(values[a]);if(a==u)break;}
                std::sort(path.begin(),path.end());
                int k=rng()%path.size();
                ops.emplace_back(TreePathKthQuery{u,v,k});
                expected.push_back(path[k]);
            }
        }
        assert(offline_dynamic_tree_path_kth(original,edges,ops)==expected);
    }
    const std::vector<std::string> keys{"A","three","twenty"};
    const std::vector<E> path{ {0,1},{1,2} };
    const std::vector<TreePathKthOperation<std::string>> ss{TreePathKthQuery{0,2,0},
        TreePathKthSet<std::string>{1,"zero"},TreePathKthQuery{0,2,0}};
    assert((offline_dynamic_tree_path_kth(keys,path,ss,std::greater<std::string>{})==
            std::vector<std::string>{"twenty","zero"}));
    constexpr int n=98000;
    std::vector<E> line;
    std::vector<int> a(n);
    std::vector<TreePathKthOperation<int>> ops;
    std::vector<int> expect;
    for(int v=1;v<n;++v) {line.emplace_back(v-1,v);a[v]=v;}
    for(int i=0;i<15000;++i) {
        ops.emplace_back(TreePathKthSet<int>{i,n+i});
        ops.emplace_back(TreePathKthQuery{0,n-1,0});expect.push_back(i+1);
        ops.emplace_back(TreePathKthQuery{n-1,0,n-1});expect.push_back(n+i);
    }
    assert(offline_dynamic_tree_path_kth(a,line,ops)==expect);
}
