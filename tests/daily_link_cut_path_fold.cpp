#include "../daily/tree/LinkCutPathFold.hpp"
#include <cassert>
#include <random>
#include <string>

using namespace eez::daily;
int main() {
    std::mt19937 rng(427580);
    auto combine=[](const std::string& a,const std::string& b){return a+b;};
    for(int trial=0;trial<3600;++trial) {
        const int n=1+rng()%28;
        std::vector<std::string> labels(n,"a");
        std::vector<std::vector<bool>> g(n,std::vector<bool>(n));
        LinkCutPathFold<std::string,decltype(combine)> live(labels,"",combine);
        for(int i=0;i<100;++i) {
            int u=rng()%n,v=rng()%n;
            std::vector<int> parent(n,-1),q{u};parent[u]=u;
            for(std::size_t j=0;j<q.size();++j)for(int z=0;z<n;++z)if(g[q[j]][z]&&parent[z]<0) {
                parent[z]=q[j];q.push_back(z);
            }
            const bool connected=parent[v]>=0;
            switch(rng()%6) {
            case 0: {
                assert(live.link(u,v)==!connected);
                if(!connected)g[u][v]=g[v][u]=true;
                break;
            }
            case 1: {
                assert(live.cut(u,v)==g[u][v]);
                if(g[u][v])g[u][v]=g[v][u]=false;
                break;
            }
            case 2: {
                labels[u]=std::to_string(rng()%100);
                live.set(u,labels[u]);
                break;
            }
            default: {
                assert(live.connected(u,v)==connected);
                const auto prod=live.fold(u,v);
                const auto len=live.path_size(u,v);
                assert(bool(prod)==connected && bool(len)==connected);
                if(!connected){assert(!live.kth_on_path(u,v,0));break;}
                std::vector<int> path{v};
                while(path.back()!=u)path.push_back(parent[path.back()]);
                std::reverse(path.begin(),path.end());
                std::string answer;
                for(int a:path)answer+=labels[a];
                assert(*prod==answer && *len==static_cast<int>(path.size()));
                const int k=rng()%path.size();
                assert(live.kth_on_path(u,v,k)==path[k]);
                assert(!live.kth_on_path(u,v,-1) && !live.kth_on_path(u,v,*len));
            }
            }
        }
    }
    constexpr int n=180000;
    const std::vector<int> weights(n,1);
    const auto sum=[](int a,int b){return a+b;};
    LinkCutPathFold<int,decltype(sum)> line(weights,0,sum);
    for(int v=1;v<n;++v)assert(line.link(v-1,v));
    for(int t=0;t<1200;++t) {
        const int split=1+t*131;
        assert(line.cut(split-1,split));
        assert(!line.fold(0,n-1));
        assert(line.fold(0,split-1)==split);
        assert(line.link(split,split-1));
        assert(line.fold(n-1,0)==n && line.kth_on_path(n-1,0,split)==n-1-split);
    }
}
