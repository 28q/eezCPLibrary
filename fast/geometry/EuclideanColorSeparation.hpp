#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/EuclideanColorSeparation.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/EuclideanColorSeparation.hpp.html
#include "Delaunay2.hpp"
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::fast {

class EuclideanColorSeparation {
public:
    using Point=Delaunay2::Point;
    using Color=std::int64_t;
    struct Pair {
        std::int64_t squared;
        int first,second;
        auto operator<=>(const Pair&) const=default;
    };

private:
    static constexpr Pair none{std::numeric_limits<std::int64_t>::max(),-1,-1};
    struct Site {
        int rep;
        int duplicate=-1,edge=-1;
    };
    struct Link {
        int edge,next;
    };
    struct Edge {
        int a,b;
        Pair pair;
    };
    struct Multi {
        std::set<std::pair<Color,int>> by_color;
        // Smallest input index of each color at this coincident site.
        std::set<int> reps;

        void insert(int id,Color color) {
            const auto i=by_color.lower_bound({color,-1});
            if(i==by_color.end()||i->first!=color)reps.insert(id);
            else if(id<i->second){reps.erase(i->second);reps.insert(id);}
            by_color.insert({color,id});
        }
        void erase(int id,Color color) {
            const auto i=by_color.find({color,id});
            if(reps.erase(id)){
                const auto j=std::next(i);
                if(j!=by_color.end()&&j->first==color)reps.insert(j->second);
            }
            by_color.erase(i);
        }
    };
    std::vector<Color> colors_;
    std::vector<Site> sites_;
    std::vector<int> location_,start_,members_;
    std::vector<Multi> multi_;
    std::vector<Edge> edges_;
    std::vector<Link> link_;
    std::vector<Pair> segment_;
    std::size_t base_=1;
    // Scratch for cut queries. Fully cleared after each query.
    std::vector<bool> marked_;
    std::vector<int> hits_,lowest_,touched_;

    static Pair answer(std::int64_t d,int a,int b) {
        if(b<a)std::swap(a,b);
        return {d,a,b};
    }
    static std::optional<Pair> present(Pair p) {
        return p==none?std::nullopt:std::optional{p};
    }
    bool pure(int v) const {
        const int d=sites_[v].duplicate;
        return d<0||multi_[d].reps.size()==1;
    }
    Pair zero(int v) const {
        if(pure(v))return none;
        const auto& a=multi_[sites_[v].duplicate].reps;
        return {0,*a.begin(),*std::next(a.begin())};
    }
    Pair positive(Edge e) const {
        if(!pure(e.a)||!pure(e.b)||colors_[sites_[e.a].rep]==colors_[sites_[e.b].rep])
            return none;
        return e.pair;
    }
    void refresh(std::size_t i,Pair x) {
        i+=base_;
        if(segment_[i]==x)return;
        segment_[i]=x;
        while(i/=2){
            const auto v=std::min(segment_[2*i],segment_[2*i+1]);
            if(segment_[i]==v)break;
            segment_[i]=v;
        }
    }
    void check_id(int i) const {
        if(i<0||std::size_t(i)>=location_.size())throw std::out_of_range("Euclidean separation point");
    }

public:
    explicit EuclideanColorSeparation(std::span<const Point> points,std::span<const Color> colors={}) {
        if(!colors.empty()&&colors.size()!=points.size())
            throw std::invalid_argument("Euclidean separation color count");
        if(points.size()>std::size_t(std::numeric_limits<int>::max())/8)
            throw std::length_error("Euclidean separation size");
        const auto mst=Delaunay2::build(std::vector<Point>(points.begin(),points.end()));
        const int n=static_cast<int>(points.size());
        colors_.resize(n);
        if(!colors.empty())std::copy(colors.begin(),colors.end(),colors_.begin());
        location_.resize(n);
        // Representatives are the smallest input IDs of their coordinate groups.
        for(int i=0;i<n;i++)if(mst.representative[i]==i){
            location_[i]=static_cast<int>(sites_.size());
            sites_.push_back({i});
        }
        start_.resize(sites_.size()+1);
        for(int i=0;i<n;i++){
            location_[i]=location_[mst.representative[i]];
            ++start_[location_[i]+1];
        }
        for(std::size_t i=1;i<start_.size();++i)start_[i]+=start_[i-1];
        auto pos=start_;
        members_.resize(n);
        for(int i=0;i<n;i++)members_[pos[location_[i]]++]=i;
        for(std::size_t v=0;v<sites_.size();++v)if(start_[v+1]-start_[v]>1){
            sites_[v].duplicate=static_cast<int>(multi_.size());
            auto& d=multi_.emplace_back();
            for(int a=start_[v];a<start_[v+1];++a){
                const int i=members_[a];
                d.insert(i,colors_[i]);
            }
        }
        for(auto e:mst.mst)if(e.squared){
            const int u=location_[e.u],v=location_[e.v], id=static_cast<int>(edges_.size());
            edges_.push_back({u,v,{e.squared,e.u,e.v}});
            for(int g:{u,v}){
                const int i=static_cast<int>(link_.size());
                link_.push_back({id,sites_[g].edge});
                sites_[g].edge=i;
            }
        }
        base_=std::bit_ceil(std::max<std::size_t>(1,sites_.size()+edges_.size()));
        segment_.assign(2*base_,none);
        for(std::size_t i=0;i<sites_.size();++i)segment_[base_+i]=zero(static_cast<int>(i));
        for(std::size_t i=0;i<edges_.size();++i)segment_[base_+sites_.size()+i]=positive(edges_[i]);
        for(std::size_t i=base_;--i;)segment_[i]=std::min(segment_[2*i],segment_[2*i+1]);
        marked_.resize(n);
        hits_.resize(sites_.size());
        lowest_.resize(sites_.size());
        touched_.reserve(sites_.size());
    }

    void recolor(int i,Color color) {
        check_id(i);
        if(colors_[i]==color)return;
        const int g=location_[i],d=sites_[g].duplicate;
        const bool before=pure(g);
        if(d>=0){
            multi_[d].erase(i,colors_[i]);
            multi_[d].insert(i,color);
        }
        colors_[i]=color;
        refresh(g,zero(g));
        if(before||pure(g))for(int j=sites_[g].edge;j>=0;j=link_[j].next){
            const int k=link_[j].edge;
            refresh(sites_.size()+k,positive(edges_[k]));
        }
    }

    std::optional<Pair> closest_different() const {
        return present(segment_[1]);
    }

    std::optional<Pair> closest_cut(std::span<const int> subset) {
        for(int i:subset)check_id(i);
        for(int i:subset)if(!marked_[i]){
            marked_[i]=true;
            const int g=location_[i];
            if(hits_[g]++==0){touched_.push_back(g);lowest_[g]=i;}
            else lowest_[g]=std::min(lowest_[g],i);
        }
        Pair best=none;
        for(int g:touched_)if(hits_[g]!=start_[g+1]-start_[g]){
            int p=start_[g];
            while(marked_[members_[p]])++p;
            best=std::min(best,answer(0,lowest_[g],members_[p]));
        }
        if(best.squared!=0)for(int g:touched_)
            for(int j=sites_[g].edge;j>=0;j=link_[j].next){
                const auto e=edges_[link_[j].edge];
                const int other=e.a==g?e.b:e.a;
                if(!hits_[other])best=std::min(best,e.pair);
            }
        for(int g:touched_)hits_[g]=0;
        touched_.clear();
        for(int i:subset)marked_[i]=false;
        return present(best);
    }
};

} // namespace eez::fast
