// https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineRectangleOrderStatistics.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OfflineRectangleOrderStatistics.hpp
#pragma once
#include <algorithm>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Treat each point as multiplicity copies of its score. For each half-open
// rectangle, select the kth copy and independently sum its k smallest copies.
struct OfflineRectangleOrderStatistics {
    using I64=std::int64_t;
    using Wide=__int128_t;
    struct Point { I64 x,y,score,multiplicity=1; };
    struct Query { I64 l,r,b,t,k; };
    struct Result { I64 kth; Wide sum; bool operator==(const Result&) const = default; };

private:
    struct Count { I64 mass=0; Wide sum=0; };
    struct Fenwick {
        std::vector<I64> mass;
        std::vector<Wide> sum;
        std::vector<int> touched;
        explicit Fenwick(int n):mass(std::size_t(n)+1),sum(mass.size()){}
        template<bool weighted> void insert(int i,I64 m,Wide s){
            for(std::size_t j=std::size_t(i)+1;j<mass.size();j+=j&-j){
                if(mass[j]==0)touched.push_back(static_cast<int>(j));
                mass[j]+=m;
                if constexpr(weighted)sum[j]+=s;
            }
        }
        template<bool weighted> Count range(int l,int r) const {
            Count v;
            // Common Fenwick suffixes cancel before being read.
            while(l!=r){
                if(l<r){v.mass+=mass[r];if constexpr(weighted)v.sum+=sum[r];r&=r-1;}
                else {v.mass-=mass[l];if constexpr(weighted)v.sum-=sum[l];l&=l-1;}
            }
            return v;
        }
        void clear(){
            for(int i:touched){mass[i]=0;sum[i]=0;}
            touched.clear();
        }
    };
    struct State { int yl=0,yr=0; I64 k=0,seen=0; Wide result=0,small=0; bool left=false; };
    struct Event { int cut,id; bool upper; };
    struct PackedPoint { I64 score,mass; int x_index,y,rank; };

    static std::optional<Result> select(std::vector<std::pair<I64,I64>>& hits,I64 k,I64 total) {
        if(total<k)return std::nullopt;
        if(hits.size()<=32){
            std::sort(hits.begin(),hits.end());
            Wide out=0;
            for(auto [v,m]:hits){
                if(k<=m)return Result{v,out+Wide(k)*v};
                k-=m;out+=Wide(m)*v;
            }
            return std::nullopt;
        }
        auto l=hits.begin(),r=hits.end();
        Wide out=0;
        while(l<r){
            auto m=l+(r-l)/2;
            std::nth_element(l,m,r,[](auto x,auto y){return x.first<y.first;});
            const I64 v=m->first;
            auto b=std::partition(l,r,[&](auto x){return x.first<v;});
            auto e=std::partition(b,r,[&](auto x){return x.first==v;});
            I64 lower=0,same=0;Wide sum=0;
            for(auto p=l;p<b;++p){lower+=p->second;sum+=Wide(p->first)*p->second;}
            if(k<=lower){r=b;continue;}
            for(auto p=b;p<e;++p)same+=p->second;
            out+=sum;k-=lower;
            if(k<=same)return Result{v,out+Wide(k)*v};
            out+=Wide(same)*v;k-=same;l=e;
        }
        return std::nullopt;
    }

public:
    static std::vector<std::optional<Result>> solve(std::span<const Point> points,
                                                   std::span<const Query> queries) {
        constexpr auto max=std::size_t(std::numeric_limits<int>::max());
        if(points.size()>=max || queries.size()>=max/2)
            throw std::length_error("rectangle order-statistics index count too large");
        std::vector<Point> sorted;
        sorted.reserve(points.size());
        I64 total=0;
        for(const auto& p:points){
            if(p.multiplicity<0)throw std::invalid_argument("negative point multiplicity");
            if(p.multiplicity>std::numeric_limits<I64>::max()-total)
                throw std::overflow_error("total point multiplicity exceeds int64");
            total+=p.multiplicity;
            if(p.multiplicity)sorted.push_back(p);
        }
        std::vector<std::optional<Result>> out(queries.size());
        if(!total || queries.empty())return out;

        std::sort(sorted.begin(),sorted.end(),[](const Point& a,const Point& b){return a.x<b.x;});
        auto cut=[&](I64 x){return int(std::lower_bound(sorted.begin(),sorted.end(),x,
                         [](const Point& p,I64 v){return p.x<v;})-sorted.begin());};
        std::vector<State> state(queries.size());
        std::vector<Event> events;
        std::vector<std::pair<I64,I64>> hits;
        for(int i=0;i<int(queries.size());++i){
            const auto& q=queries[i];
            if(q.k<=0 || q.k>total || q.l>=q.r || q.b>=q.t)continue;
            int l=cut(q.l),r=cut(q.r);
            if(l==r)continue;
            if(r-l<=512 || queries.size()<=24){
                hits.clear();I64 mass=0;
                for(int j=l;j<r;++j){
                    const Point& p=sorted[j];
                    if(q.b<=p.y && p.y<q.t){
                        mass+=p.multiplicity;hits.emplace_back(p.score,p.multiplicity);
                    }
                }
                out[i]=select(hits,q.k,mass);
                continue;
            }
            events.push_back({l,i,false});events.push_back({r,i,true});
        }
        if(events.empty())return out;
        std::vector<I64> ys;ys.reserve(sorted.size());
        {
            std::vector<int> by_y(sorted.size());std::iota(by_y.begin(),by_y.end(),0);
            std::sort(by_y.begin(),by_y.end(),[&](int i,int j){return sorted[i].y<sorted[j].y;});
            for(int i:by_y)if(ys.empty() || ys.back()!=sorted[i].y)ys.push_back(sorted[i].y);
            auto y_cut=[&](I64 y){return int(std::lower_bound(by_y.begin(),by_y.end(),y,
                              [&](int i,I64 v){return sorted[i].y<v;})-by_y.begin());};
            for(auto e:events)if(e.upper){
                const Query& q=queries[e.id];
                int l=y_cut(q.b),r=y_cut(q.t);
                if(r-l<=512){
                    hits.clear();I64 mass=0;
                    for(int i=l;i<r;++i){
                        const Point& p=sorted[by_y[i]];
                        if(q.l<=p.x && p.x<q.r){
                            mass+=p.multiplicity;hits.emplace_back(p.score,p.multiplicity);
                        }
                    }
                    out[e.id]=select(hits,q.k,mass);
                }else state[e.id]={int(std::lower_bound(ys.begin(),ys.end(),q.b)-ys.begin()),
                                   int(std::lower_bound(ys.begin(),ys.end(),q.t)-ys.begin()),q.k};
            }
        }
        events.erase(std::remove_if(events.begin(),events.end(),[&](Event e){
            return state[e.id].k==0;
        }),events.end());
        if(events.empty())return out;
        std::sort(events.begin(),events.end(),[](Event a,Event b){return a.cut<b.cut;});
        std::vector<I64> values;values.reserve(sorted.size());
        for(const auto& p:sorted)values.push_back(p.score);
        std::sort(values.begin(),values.end());
        values.erase(std::unique(values.begin(),values.end()),values.end());
        auto rank=[](const std::vector<I64>& v,I64 x){
            return int(std::lower_bound(v.begin(),v.end(),x)-v.begin());
        };
        std::vector<PackedPoint> p;
        p.reserve(sorted.size());
        std::vector<int> score_prefix(values.size()+1);
        for(int i=0;i<int(sorted.size());++i){
            const auto& z=sorted[i];const int c=rank(values,z.score);
            p.push_back({z.score,z.multiplicity,i,rank(ys,z.y),c});++score_prefix[c+1];
        }
        for(std::size_t i=1;i<score_prefix.size();++i)score_prefix[i]+=score_prefix[i-1];
        std::vector<PackedPoint> scratch(p.size());
        std::vector<Event> other(events.size());
        Fenwick bit(int(ys.size()));

        auto recurse=[&](auto&& self,auto& points_here,auto& points_next,auto& ev,auto& ev_next,
                        int l,int r,int a,int b,int val_l,int val_r)->void{
            if(a==b)return;
            const int mid=val_l+(val_r-val_l)/2;
            const bool leaf=val_r-val_l==1;
            const auto sweep=[&]<bool weighted>(){
                int z=l;
                for(int i=a;i<b;++i){
                    const Event e=ev[i];
                    while(z<r && points_here[z].x_index<e.cut){
                        const PackedPoint x=points_here[z++];
                        if(!weighted || x.rank<mid)
                            bit.insert<weighted>(x.y,x.mass,weighted?Wide(x.score)*x.mass:0);
                    }
                    State& q=state[e.id];
                    const Count v=bit.range<weighted>(q.yl,q.yr);
                    if(e.upper){q.seen+=v.mass;if constexpr(weighted)q.small+=v.sum;}
                    else{q.seen-=v.mass;if constexpr(weighted)q.small-=v.sum;}
                }
                bit.clear();
            };
            if(leaf)sweep.template operator()<false>();else sweep.template operator()<true>();
            int left_events=a;
            for(int i=a;i<b;++i)if(ev[i].upper){
                const int id=ev[i].id;State& q=state[id];
                if(leaf){
                    if(q.seen>=q.k)out[id]=Result{values[val_l],q.result+Wide(q.k)*values[val_l]};
                }else{
                    q.left=q.seen>=q.k;
                    if(q.left)left_events+=2;
                    else{q.k-=q.seen;q.result+=q.small;}
                }
                q.seen=0;q.small=0;
            }
            if(leaf)return;
            const int pm=l+(score_prefix[mid]-score_prefix[val_l]);
            int pl=l,pr=pm;
            for(int i=l;i<r;++i){
                const PackedPoint x=points_here[i];
                points_next[x.rank<mid?pl++:pr++]=x;
            }
            pl=a;pr=left_events;
            for(int i=a;i<b;++i){
                Event e=ev[i];ev_next[state[e.id].left?pl++:pr++]=e;
            }
            self(self,points_next,points_here,ev_next,ev,l,pm,a,left_events,val_l,mid);
            self(self,points_next,points_here,ev_next,ev,pm,r,left_events,b,mid,val_r);
        };
        recurse(recurse,p,scratch,events,other,0,int(p.size()),0,int(events.size()),0,int(values.size()));
        return out;
    }
};
} // namespace eez::fast
