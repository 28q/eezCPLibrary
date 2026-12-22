#include "../fast/graph/CographCotree.hpp"
#include <algorithm>
#include <bit>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <string_view>
#include <utility>
#include <vector>
using C=eez::fast::CographCotree;
using Edge=std::pair<int,int>;
using G=std::vector<std::vector<int>>;
using Clock=std::chrono::steady_clock;
struct Result {int root=-1;std::vector<C::Node> nodes;};

// Independent decomposition into (co-)connected components. The sparse
// complement traversal accounts for failed tests via original edges.
static Result decompose(int n,const std::vector<Edge>& es,bool matrix) {
    G g;
    std::vector<std::vector<bool>> dense;
    if(matrix) {
        dense.assign(n,std::vector<bool>(n));for(auto [u,v]:es) dense[u][v]=dense[v][u]=true;
    } else {
        g.resize(n);for(auto [u,v]:es) {g[u].push_back(v);g[v].push_back(u);}
    }
    std::vector<int> member(n,-1),seen(n,-1),neighbor(n,-1),prev(n),next(n);
    int epoch=0,tag=0;
    const auto split=[&](const std::vector<int>& set,bool inv) {
        G parts;++epoch;
        if(matrix) {
            auto pool=set;
            while(!pool.empty()) {
                auto& part=parts.emplace_back(1,pool.back());pool.pop_back();
                for(std::size_t i=0;i<part.size();++i) for(std::size_t j=0;j<pool.size();) {
                    if(dense[part[i]][pool[j]]==inv) {++j;continue;}
                    part.push_back(pool[j]);pool[j]=pool.back();pool.pop_back();
                }
            }
            return parts;
        }
        for(int v:set) member[v]=epoch;
        if(inv) {
            for(std::size_t i=0;i<set.size();++i) {
                prev[set[i]]=i?set[i-1]:-1;next[set[i]]=i+1<set.size()?set[i+1]:-1;
            }
            int head=set.front();
            const auto unlink=[&](int v) {
                if(prev[v]<0)head=next[v];else next[prev[v]]=next[v];
                if(next[v]>=0)prev[next[v]]=prev[v];
            };
            while(head>=0) {
                auto& part=parts.emplace_back(1,head);unlink(head);
                for(std::size_t i=0;i<part.size();++i) {
                    ++tag;
                    for(int v:g[part[i]]) if(member[v]==epoch) neighbor[v]=tag;
                    for(int v=head;v>=0;) {
                        const int after=next[v];
                        if(neighbor[v]!=tag) {part.push_back(v);unlink(v);}
                        v=after;
                    }
                }
            }
        } else for(int v:set) if(seen[v]!=epoch) {
            auto& part=parts.emplace_back(1,v);seen[v]=epoch;
            for(std::size_t i=0;i<part.size();++i) for(int w:g[part[i]])
                if(member[w]==epoch && seen[w]!=epoch) {part.push_back(w);seen[w]=epoch;}
        }
        return parts;
    };
    Result r{-1,std::vector<C::Node>(n)};
    r.nodes.reserve(static_cast<std::size_t>(2*n-1));
    const auto visit=[&](auto&& self,const std::vector<int>& set)->int {
        if(set.size()==1) return set[0];
        auto p=split(set,false);const bool join=p.size()==1;
        if(join) p=split(set,true);
        if(p.size()==1) return -1;
        int x=-1;
        for(const auto& part:p) {
            int y=self(self,part);
            if(y<0) return -1;
            if(x<0) x=y;
            else {r.nodes.push_back({x,y,join});x=static_cast<int>(r.nodes.size())-1;}
        }
        return x;
    };
    std::vector<int> all(n);std::iota(all.begin(),all.end(),0);
    r.root=visit(visit,all);return r;
}
static std::uint64_t edge_count(int n,std::span<const C::Node> nodes) {
    std::vector<std::uint64_t> size(nodes.size(),1);std::uint64_t ans=0;
    for(std::size_t u=n;u<nodes.size();++u) {
        auto [a,b,join]=nodes[u];size[u]=size[a]+size[b];
        if(join) ans+=size[a]*size[b];
    }
    return ans;
}
int main() {
    using Job=std::pair<int,std::string_view>;
    std::mt19937 rng(1024572);
    for(auto [n,kind]:std::initializer_list<Job>{{16,"threshold"},{800,"threshold"},{800,"balanced"},
               {10000,"matching"},{800,"clique"},{16000,"random"}}) {
        std::vector<int> order(n);std::iota(order.begin(),order.end(),0);std::shuffle(order.begin(),order.end(),rng);
        std::vector<Edge> es;
        const auto ins=[&](int u,int v) {if(u==v)return;if(u>v)std::swap(u,v);es.emplace_back(u,v);};
        if(kind=="matching") for(int j=1;j<n;j+=2) ins(order[j-1],order[j]);
        else if(kind=="random") for(int j=0;j<n;++j) for(int k=0;k<6;++k) ins(order[j],order[rng()%n]);
        else for(int j=0;j<n;++j) for(int k=0;k<j;++k) {
            const bool edge=kind=="clique" || (kind=="threshold"?j&1:std::bit_width(static_cast<unsigned>(j^k))&1);
            if(edge) ins(order[j],order[k]);
        }
        std::sort(es.begin(),es.end());es.erase(std::unique(es.begin(),es.end()),es.end());std::shuffle(es.begin(),es.end(),rng);
        std::vector<double> times[3];
        for(int rep=0;rep<5;++rep) for(int j=0;j<3;++j) {
            const int ty=(rep+j)%3;
            if(ty==2 && n>800) continue;
            const auto start=Clock::now();
            auto check=[&](bool ok,std::span<const C::Node> tree) {
                const auto stop=Clock::now();
                if(ok!=(kind!="random") ||
                   (ok && (tree.size()!=static_cast<std::size_t>(2*n-1) || edge_count(n,tree)!=es.size()))) std::abort();
                times[ty].push_back(std::chrono::duration<double,std::milli>(stop-start).count());
            };
            if(ty==0) {
                auto r=eez::fast::cograph_cotree(n,es);
                check(bool(r),r?r->nodes():std::span<const C::Node>{});
            } else {
                auto r=decompose(n,es,ty==2);
                check(r.root>=0,r.nodes);
            }
        }
        std::cout<<kind<<" n="<<n<<" m="<<es.size()<<" cotree/sparse/matrix (ms):";
        for(auto& v:times) {std::sort(v.begin(),v.end());std::cout<<' '<<(v.empty()?-1:v[2]);}
        std::cout<<std::endl;
    }
}
