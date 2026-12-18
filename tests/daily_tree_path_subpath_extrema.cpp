#include "../daily/tree/TreePathSubpathExtrema.hpp"
#include <algorithm>
#include <cassert>
#include <random>

using namespace eez::daily;
int main() {
    using E=std::pair<int,int>;
    using I=long long;
    std::mt19937 rng(824053);
    for(int trial=0;trial<3600;++trial) {
        int n=1+rng()%41;
        std::vector<I> values(n);
        std::vector<E> edges;
        std::vector<std::vector<int>> graph(n);
        for(int v=0;v<n;++v) {
            values[v]=static_cast<int>(rng()%17)-8;
            if(v){int p=trial%5?static_cast<int>(rng()%v):v-1;
                edges.emplace_back(v,p);graph[v].push_back(p);graph[p].push_back(v);}
        }
        TreePathSubpathExtrema tree(values,edges,rng()%n);
        for(int q=0;q<97;++q) {
            int u=rng()%n,v=rng()%n;
            std::vector<int> todo{u},prev(n,-1),path{v};
            prev[u]=u;
            for(std::size_t i=0;i<todo.size();++i)for(int w:graph[todo[i]])if(prev[w]<0) {
                prev[w]=todo[i];todo.push_back(w);
            }
            while(path.back()!=u)path.push_back(prev[path.back()]);
            std::reverse(path.begin(),path.end());
            switch(rng()%4) {
            case 0: {
                const I w=static_cast<int>(rng()%11)-5;
                tree.assign(u,v,w);
                for(int a:path)values[a]=w;
                break;
            }
            case 1:
                tree.negate(u,v);
                for(int a:path)values[a]=-values[a];
                break;
            default: {
                I lo=999999,hi=-999999,total=0;
                for(std::size_t i=0;i<path.size();++i) {
                    total+=values[path[i]];
                    I sum=0;
                    for(std::size_t j=i;j<path.size();++j) {
                        sum+=values[path[j]];lo=std::min(lo,sum);hi=std::max(hi,sum);
                    }
                }
                const auto a=tree.query(u,v);
                assert(a.total==total&&a.minimum.sum==lo&&a.maximum.sum==hi);
                for(auto p:{a.minimum,a.maximum}) {
                    auto l=std::find(path.begin(),path.end(),p.first);
                    auto r=std::find(l,path.end(),p.last);
                    assert(l!=path.end()&&r!=path.end());
                    I sum=0;
                    for(;l!=r+1;++l)sum+=values[*l];
                    assert(sum==p.sum);
                }
            }
            }
        }
    }
    constexpr int n=150000;
    std::vector<E> edges;
    for(int v=1;v<n;++v)edges.emplace_back(v-1,v);
    TreePathSubpathExtrema x(std::vector<I>(n,0),edges,n/2);
    x.assign(0,n-1,x.value_bound());
    auto a=x.query(n-1,0);
    assert(a.maximum.sum==x.value_bound()*n&&a.maximum.first==n-1&&a.maximum.last==0);
    x.negate(0,n-1);
    a=x.query(n-1,0);
    assert(a.minimum.sum==-x.value_bound()*n&&a.minimum.first==n-1&&a.minimum.last==0);
    try{ x.assign(0,0,x.value_bound()+1);assert(false); }catch(const std::overflow_error&){}
    assert(x.query(0,0).maximum.sum==-x.value_bound());
}
