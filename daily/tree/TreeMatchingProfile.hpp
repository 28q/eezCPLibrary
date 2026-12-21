#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeMatchingProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreeMatchingProfile.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct TreeMatchingEdge {int u,v;std::int64_t weight;};
enum class TreeMatchingObjective { maximum, minimum };

namespace tree_matching_profile_detail {
using W=__int128_t;
using S=std::size_t;
using Poly=std::vector<W>;
struct Rake { Poly free,blocked; };
using Chain=std::array<Poly,4>;

inline Poly convolve(const Poly& a,const Poly& b){
    Poly r;
    r.reserve(a.size()+b.size()-1);
    r.push_back(a[0]+b[0]);
    S i=1,j=1;
    while(i<a.size()||j<b.size()){
        if(j==b.size()||(i<a.size()&&a[i]-a[i-1]>=b[j]-b[j-1])){
            r.push_back(r.back()+a[i]-a[i-1]);++i;
        }else{r.push_back(r.back()+b[j]-b[j-1]);++j;}
    }
    return r;
}
inline Poly best(Poly a,const Poly& b){
    for(S j=0;j<std::min(a.size(),b.size());++j)a[j]=std::max(a[j],b[j]);
    if(a.size()<b.size())a.insert(a.end(),b.begin()+a.size(),b.end());
    return a;
}
inline Poly add_edge(Poly free,const Poly& blocked,W w){
    for(S j=0;j<blocked.size();++j){
        const W x=blocked[j]+w;
        if(j+1==free.size())free.push_back(x);
        else free[j+1]=std::max(free[j+1],x);
    }
    return free;
}
inline Rake rake(const Rake& a,const Rake& b){
    return {best(convolve(a.free,b.blocked),convolve(a.blocked,b.free)),
            convolve(a.blocked,b.blocked)};
}
inline Chain compress(const Chain& a,const Chain& b){
    Chain c;
    for(unsigned mask=0;mask<4;++mask){
        const unsigned l=mask&1,r=mask&2;
        c[mask]=best(convolve(a[l|2],b[r]),convolve(a[l],b[r|1]));
    }
    return c;
}

template<class Make,class Join>
auto weighted_merge(const std::vector<S>& prefix,Make make,Join join){
    const auto f=[&](auto&& self,S l,S r)->decltype(make(l)){
        if(r-l==1)return make(l);
        const S half=prefix[l]+(prefix[r]-prefix[l]-1)/2;
        const S pivot=std::upper_bound(prefix.begin()+l,prefix.begin()+r+1,half)-prefix.begin()-1;
        auto middle=make(pivot);
        if(l<pivot)middle=join(self(self,l,pivot),middle);
        if(pivot+1<r)middle=join(middle,self(self,pivot+1,r));
        return middle;
    };
    return f(f,0,prefix.size()-1);
}

class Solver {
    std::vector<std::vector<int>> children_;
    std::vector<int> heavy_;
    std::vector<S> size_;
    std::vector<W> incoming_;
    std::vector<int> roots_;

    Rake solve_chain(int root)const{
        std::vector<int> vertices;
        std::vector<S> prefix{0};
        for(int v=root;v>=0;v=heavy_[v]){
            vertices.push_back(v);
            prefix.push_back(prefix.back()+size_[v]-(heavy_[v]>=0?size_[heavy_[v]]:0));
        }
        const auto make=[&](S i){
            const int v=vertices[i],h=heavy_[v];
            std::vector<int> branches;
            std::vector<S> weights{0};
            for(int x:children_[v])if(x!=h){
                branches.push_back(x);weights.push_back(weights.back()+size_[x]);
            }
            Rake at{{0},{0}};
            if(!branches.empty())at=weighted_merge(weights,[&](S j){
                const int x=branches[j];
                auto out=solve_chain(x);
                auto free=add_edge(out.free,out.blocked,incoming_[x]);
                return Rake{std::move(free),std::move(out.free)};
            },rake);
            if(h<0)return Chain{at.free,at.blocked,at.free,at.blocked};
            auto free=add_edge(at.free,at.blocked,incoming_[h]);
            return Chain{std::move(free),at.blocked,std::move(at.free),std::move(at.blocked)};
        };
        auto ans=weighted_merge(prefix,make,compress);
        return {std::move(ans[0]),std::move(ans[1])};
    }
public:
    Solver(int n,std::span<const TreeMatchingEdge> edges,TreeMatchingObjective mode)
        :children_(n),heavy_(n,-1),size_(n,1),incoming_(n){
        std::vector<std::vector<std::pair<int,S>>> g(n);
        for(S i=0;i<edges.size();++i){
            const auto [u,v,w]=edges[i];
            if(u<0||v<0||u>=n||v>=n)throw std::out_of_range("tree matching endpoint");
            if(u==v)throw std::invalid_argument("tree matching loop");
            g[u].emplace_back(v,i);g[v].emplace_back(u,i);
        }
        std::vector<int> parent(n,-1),order;
        std::vector<S> previous(n,edges.size());
        order.reserve(n);
        for(int r=0;r<n;++r)if(parent[r]<0){
            roots_.push_back(r);parent[r]=r;
            auto j=order.size();order.push_back(r);
            for(;j<order.size();++j){
                const int u=order[j];
                for(auto [v,e]:g[u])if(e!=previous[u]){
                    if(parent[v]>=0)throw std::invalid_argument("tree matching graph has cycle");
                    parent[v]=u;previous[v]=e;
                    const W w=edges[e].weight;
                    incoming_[v]=mode==TreeMatchingObjective::minimum?-w:w;
                    children_[u].push_back(v);order.push_back(v);
                }
            }
        }
        for(auto j=order.rbegin();j!=order.rend();++j){
            const int u=*j,p=parent[u];
            if(p==u)continue;
            size_[p]+=size_[u];
            if(heavy_[p]<0 || size_[heavy_[p]]<size_[u])heavy_[p]=u;
        }
    }

    Poly solve()const{
        if(roots_.empty())return {0};
        std::vector<S> prefix{0};
        for(int r:roots_)prefix.push_back(prefix.back()+size_[r]);
        return weighted_merge(prefix,[&](S i){return solve_chain(roots_[i]).free;},convolve);
    }
};
} // namespace tree_matching_profile_detail

inline std::vector<__int128_t> tree_matching_profile(int n,std::span<const TreeMatchingEdge> edges,
        TreeMatchingObjective mode=TreeMatchingObjective::maximum){
    if(n<0)throw std::invalid_argument("negative tree matching size");
    auto result=tree_matching_profile_detail::Solver(n,edges,mode).solve();
    if(mode==TreeMatchingObjective::minimum)for(auto& x:result)x=-x;
    return result;
}
} // namespace eez::daily
