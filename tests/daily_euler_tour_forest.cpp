#include "../daily/tree/EulerTourForest.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
int main() {
    using I=long long;
    std::mt19937 rng(124756);
    for(int trial=0;trial<3000;++trial) {
        const int n=1+rng()%30;
        std::vector<I> values(n);
        std::vector<std::vector<bool>> g(n,std::vector<bool>(n));
        for(auto& x:values)x=static_cast<int>(rng()%100)-50;
        EulerTourForest<I> f(values,trial);
        auto component=[&](int u,int blocked) {
            std::vector<int> todo{u};
            std::vector<bool> seen(n);seen[u]=true;
            for(std::size_t i=0;i<todo.size();++i)for(int v=0;v<n;++v) {
                int x=todo[i];
                if(x==u&&v==blocked)continue;
                if(g[x][v]&&!seen[v]){seen[v]=true;todo.push_back(v);}
            }
            return todo;
        };
        auto sum=[&](const std::vector<int>& a) {
            I x=0;
            for(int v:a)x+=values[v];
            return x;
        };
        for(int q=0;q<133;++q) {
            const int u=rng()%n,v=rng()%n;
            const I delta=static_cast<int>(rng()%30)-15;
            const auto before=component(u,-1);
            const auto connected=std::find(before.begin(),before.end(),v)!=before.end();
            assert(f.connected(u,v)==connected);
            switch(rng()%8) {
            case 0:
                assert(f.link(u,v)==!connected);
                if(!connected)g[u][v]=g[v][u]=true;
                break;
            case 1:
                assert(f.cut(u,v)==g[u][v]);
                if(g[u][v])g[u][v]=g[v][u]=false;
                break;
            case 2:
                f.add_component(u,delta);
                for(int x:before)values[x]+=delta;
                break;
            case 3:
                assert(f.add_subtree(u,v,delta)==g[u][v]);
                if(g[u][v])for(int x:component(u,v))values[x]+=delta;
                break;
            case 4:
                f.set(v,delta);values[v]=delta;break;
            default:
                const auto query=f.subtree(u,v);
                assert(bool(query)==g[u][v]);
                if (query) {
                    const auto side=component(u,v);
                    assert(query->sum==sum(side) && query->size==static_cast<int>(side.size()));
                }
            }
            const auto check=component(u,-1);
            const auto got=f.component(u);
            assert(got.sum==sum(check) && got.size==static_cast<int>(check.size()));
        }
    }
    constexpr int n=155000;
    EulerTourForest<I> line(std::vector<I>(n,1),259);
    for(int v=1;v<n;++v)assert(line.link(v-1,v));
    for(int t=0;t<1300;++t) {
        const int mid=n/2;
        assert(line.add_subtree(mid,mid-1,1));
        assert(line.subtree(mid,mid-1)->sum==1LL*(n-mid)*(t+2));
        assert(line.cut(mid-1,mid));
        assert(!line.connected(0,n-1));
        assert(line.component(0).sum==mid && line.component(n-1).sum==1LL*(n-mid)*(t+2));
        assert(line.link(mid,mid-1));
    }
}
