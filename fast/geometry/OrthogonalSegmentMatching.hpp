// https://28q.github.io/eezCPLibrary/fast/geometry/OrthogonalSegmentMatching.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/OrthogonalSegmentMatching.hpp
#pragma once
#include "../../daily/graph/BipartiteMatching.hpp"
#include <algorithm>
#include <bit>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::fast {

// Bipartite graph with one edge for each closed H/V intersection.
struct OrthogonalSegmentMatching {
    using I64=std::int64_t;
    struct Horizontal { I64 l,r,y; };
    struct Vertical { I64 x,b,t; };
    struct Result {
        std::vector<int> horizontal_mate,vertical_mate;
        std::vector<int> horizontal_cover,vertical_cover;
        int size=0;
    };
    struct Options {
        std::uint64_t max_explicit_edges=131'072;
        std::uint64_t max_oracle_cells=12'000'000;
    };

private:
    struct Oracle {
        std::span<const Vertical> vertical;
        std::vector<I64> y;
        std::size_t base=1;
        std::vector<int> start,key,parent,high;

        template<class F> void nodes(I64 bottom,I64 top,F f) const {
            std::size_t l=base+(std::lower_bound(y.begin(),y.end(),bottom)-y.begin());
            std::size_t r=base+(std::upper_bound(y.begin(),y.end(),top)-y.begin());
            for(;l<r;l>>=1,r>>=1){if(l&1)f(l++);if(r&1)f(--r);}
        }
        std::pair<I64,int> order(int j) const {return {vertical[j].x,j};}
        Oracle(std::span<const Horizontal> h,std::span<const Vertical> v,
                     const std::vector<int>& hi,std::vector<int> vi,std::uint64_t& remaining):vertical(v) {
            if(hi.empty() || vi.empty())return;
            y.reserve(hi.size());
            for(int i:hi)y.push_back(h[i].y);
            std::sort(y.begin(),y.end());y.erase(std::unique(y.begin(),y.end()),y.end());
            base=std::bit_ceil(y.size());
            if(base>(start.max_size()-1)/2)
                throw std::length_error("orthogonal matching oracle row index too large");
            std::size_t rows=2*base+1;
            if(rows>remaining)throw std::length_error("orthogonal matching oracle budget exceeded");
            remaining-=rows;
            start.resize(rows);
            std::sort(vi.begin(),vi.end(),[&](int a,int b){return order(a)<order(b);});
            for(int j:vi)nodes(v[j].b,v[j].t,[&](std::size_t i){++start[i+1];});
            std::size_t slots=0;
            constexpr auto max=std::size_t(std::numeric_limits<int>::max());
            for(std::size_t i=1;i<start.size();++i){
                const std::size_t d=std::size_t(start[i]);
                if(d){
                    slots+=d+1;
                    if(slots>=max || slots>remaining)
                        throw std::length_error("orthogonal matching oracle budget exceeded");
                }
                start[i]=int(slots);
            }
            remaining-=slots;
            key.resize(slots,-1);
            parent.resize(slots,-1);high.resize(slots);
            std::iota(high.begin(),high.end(),0);
            auto write=start;
            for(int j:vi)nodes(v[j].b,v[j].t,[&](std::size_t i){key[write[i]++]=j;});
        }
        int root(int i) {
            int j=i;while(parent[j]>=0)j=parent[j];
            while(i!=j){int p=parent[i];parent[i]=j;i=p;}
            return j;
        }
        void discard(int j) {
            const auto& v=vertical[j];
            nodes(v.b,v.t,[&](std::size_t i){
                auto l=key.begin()+start[i],r=key.begin()+start[i+1]-1;
                auto p=std::lower_bound(l,r,j,[&](int a,int b){return order(a)<order(b);});
                int index=int(p-key.begin());
                int a=root(index),b=root(index+1);
                if(a==b)return;
                if(parent[a]>parent[b])std::swap(a,b);
                parent[a]+=parent[b];parent[b]=a;high[a]=std::max(high[a],high[b]);
            });
        }
        int find(const Horizontal& h) {
            auto p=std::lower_bound(y.begin(),y.end(),h.y);
            if(p==y.end() || *p!=h.y)return -1;
            for(std::size_t i=base+std::size_t(p-y.begin());i;i>>=1){
                int a=start[i],b=start[i+1];
                if(a==b)continue;
                auto it=std::lower_bound(key.begin()+a,key.begin()+b-1,h.l,
                       [&](int j,I64 l){return vertical[j].x<l;});
                int k=key[high[root(int(it-key.begin()))]];
                if(k>=0 && vertical[k].x<=h.r)return k;
            }
            return -1;
        }
    };

    static std::optional<Result> sparse(std::span<const Horizontal> h,std::span<const Vertical> v,
                                        std::uint64_t limit) {
        if(!limit)return std::nullopt;
        limit=std::min(limit,std::uint64_t(std::numeric_limits<int>::max())-1);
        using Event=std::tuple<I64,int,int>;
        std::vector<Event> events;events.reserve(2*h.size()+v.size());
        for(int i=0;i<int(h.size());++i){
            events.emplace_back(h[i].l,0,i);events.emplace_back(h[i].r,2,i);
        }
        for(int j=0;j<int(v.size());++j)events.emplace_back(v[j].x,1,j);
        std::sort(events.begin(),events.end());
        std::set<std::pair<I64,int>> active;
        std::vector<std::pair<int,int>> edges;
        for(auto [x,kind,i]:events){
            if(kind==0)active.emplace(h[i].y,i);
            else if(kind==2)active.erase({h[i].y,i});
            else for(auto it=active.lower_bound({v[i].b,-1});it!=active.end() && it->first<=v[i].t;++it){
                if(edges.size()>=limit)return std::nullopt;
                edges.emplace_back(it->second,i);
            }
        }
        auto got=eez::daily::bipartite_matching(int(h.size()),int(v.size()),edges);
        for(auto& x:got.left_edge)if(x>=0)x=edges[x].second;
        for(auto& x:got.right_edge)if(x>=0)x=edges[x].first;
        return Result{std::move(got.left_edge),std::move(got.right_edge),
            std::move(got.left_cover),std::move(got.right_cover),int(got.edge_ids.size())};
    }

    static Result implicit(std::span<const Horizontal> h,std::span<const Vertical> v,std::uint64_t budget) {
        const int l=int(h.size()),r=int(v.size());
        Result out{std::vector<int>(l,-1),std::vector<int>(r,-1),{},{},0};
        if(!l || !r)return out;
        std::vector<int> du(l),dv(r),stack,path,queue,all_h(l),all_v(r);
        std::iota(all_h.begin(),all_h.end(),0);std::iota(all_v.begin(),all_v.end(),0);
        for(;;){
            std::fill(du.begin(),du.end(),-1);std::fill(dv.begin(),dv.end(),-1);queue.clear();
            for(int u=0;u<l;++u)if(out.horizontal_mate[u]<0){du[u]=0;queue.push_back(u);}
            int sink=-1;
            if(!queue.empty()){
                std::uint64_t remain=budget;
                Oracle search(h,v,all_h,all_v,remain);
                for(std::size_t i=0;i<queue.size();++i){
                    int u=queue[i],d=du[u];
                    if(sink>=0 && d>sink)break;
                    for(int j=search.find(h[u]);j>=0;j=search.find(h[u])){
                        search.discard(j);dv[j]=d;
                        int next=out.vertical_mate[j];
                        if(next<0)sink=d;
                        else if(du[next]<0){du[next]=d+1;queue.push_back(next);}
                    }
                }
            }
            if(sink<0){
                for(int i=0;i<l;++i)if(du[i]<0)out.horizontal_cover.push_back(i);
                for(int i=0;i<r;++i)if(dv[i]>=0)out.vertical_cover.push_back(i);
                return out;
            }
            std::vector<std::vector<int>> layer_h(sink+1),layer_v(sink+1);
            const auto old_right=out.vertical_mate;
            for(int i=0;i<l;++i)if(du[i]>=0 && du[i]<=sink)layer_h[du[i]].push_back(i);
            for(int j=0;j<r;++j)if(dv[j]>=0 && dv[j]<=sink){
                int u=old_right[j],d=dv[j];
                if((u<0 && d==sink) || (u>=0 && d<sink && du[u]==d+1))layer_v[d].push_back(j);
            }
            std::vector<Oracle> layer;layer.reserve(std::size_t(sink)+1);
            std::uint64_t remain=budget;
            for(int d=0;d<=sink;++d)layer.emplace_back(h,v,layer_h[d],std::move(layer_v[d]),remain);
            for(int start:layer_h[0])if(out.horizontal_mate[start]<0){
                stack.assign(1,start);path.clear();
                while(!stack.empty()){
                    int u=stack.back(),d=du[u];Oracle& search=layer[d];
                    int j=search.find(h[u]);
                    if(j<0){
                        stack.pop_back();
                        if(!path.empty())path.pop_back();
                        continue;
                    }
                    search.discard(j);path.push_back(j);
                    int next=old_right[j];
                    if(next<0){
                        for(std::size_t i=0;i<path.size();++i){
                            out.horizontal_mate[stack[i]]=path[i];
                            out.vertical_mate[path[i]]=stack[i];
                        }
                        ++out.size;break;
                    }
                    stack.push_back(next);
                }
            }
        }
    }

public:
    static Result solve(std::span<const Horizontal> h,std::span<const Vertical> v,Options opt){
        constexpr auto max=std::size_t(std::numeric_limits<int>::max());
        if(h.size()>=max || v.size()>=max || h.size()+v.size()>=max)
            throw std::length_error("too many orthogonal matching segments");
        for(auto x:h)if(x.l>x.r)throw std::invalid_argument("reversed horizontal segment");
        for(auto y:v)if(y.b>y.t)throw std::invalid_argument("reversed vertical segment");
        if(h.empty() || v.empty())return implicit(h,v,opt.max_oracle_cells);
        if(auto z=sparse(h,v,opt.max_explicit_edges))return std::move(*z);
        return implicit(h,v,opt.max_oracle_cells);
    }
    static Result solve(std::span<const Horizontal> h,std::span<const Vertical> v){
        return solve(h,v,Options{});
    }
};
} // namespace eez::fast
