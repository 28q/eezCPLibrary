#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/SubarrayLinearSupport.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/SubarrayLinearSupport.hpp.html
#include "../../daily/geometry/IntegerGeometry.hpp"
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

class SubarrayLinearSupport {
public:
    using Point=eez::daily::IntPoint;
    using Wide=__int128_t;
    enum class Catalogs { cascaded,binary_search };
    static constexpr std::int64_t coordinate_limit=(std::int64_t(1)<<30)-1;
    struct Witness {
        Wide value;
        std::size_t index;
        Point point;
        bool operator==(const Witness&) const=default;
    };
    struct Width {
        Witness low,high;
        Wide value() const { return high.value-low.value; }
    };

private:
    using I=std::int64_t;
    using Id=std::uint32_t;
    static constexpr Id none=std::numeric_limits<Id>::max();
    using U=__uint128_t;
    static constexpr std::size_t leaf_size=8;
    struct Direction { std::int32_t x,y; std::uint64_t code; };
    struct QueryDirection { Wide x,y; std::uint64_t code; };
    static constexpr Direction east{1,0,0};
    // Quadrant and a monotone fixed-point ratio; ties use exact arithmetic.
    static std::uint64_t code(Wide x,Wide y) {
        if(!x&&!y)return 0;
        U u=0,v=0;
        std::uint64_t sector=0;
        if(x>0&&y>=0){u=x;v=y;}
        else if(y>0&&x<=0){u=y;v=-x;sector=1;}
        else if(x<0&&y<=0){u=-x;v=-y;sector=2;}
        else{u=-y;v=x;sector=3;}
        return (sector<<62)+static_cast<std::uint64_t>((v<<62)/(u+v));
    }
    static Direction key(I x,I y) {
        return {static_cast<std::int32_t>(x),static_cast<std::int32_t>(y),code(x,y)};
    }
    static QueryDirection query(Wide x,Wide y) {return {x,y,code(x,y)};}
    struct Entry {
        Direction key;
        Id open,tie;
        Id left=0,right=0;
    };
    std::vector<Point> p_;
    std::vector<std::vector<Entry>> lists_;
    Catalogs policy_;
    std::size_t direct_threshold_;

    template<class A,class B>
    static bool less_angle(A a,B b) {
        if(a.code!=b.code)return a.code<b.code;
        return Wide(a.x)*b.y>Wide(a.y)*b.x;
    }
    template<class A,class B>
    static bool same_angle(A a,B b) {
        return a.code==b.code&&Wide(a.x)*b.y==Wide(a.y)*b.x;
    }

    Wide dot(Id i,QueryDirection d) const {
        return d.x*p_[i].x+d.y*p_[i].y;
    }
    bool xy_less(Id a,Id b) const {
        if(p_[a].x!=p_[b].x)return p_[a].x<p_[b].x;
        if(p_[a].y!=p_[b].y)return p_[a].y<p_[b].y;
        return a<b;
    }
    bool clockwise(Id a,Id b,Id c) const {
        const Point u=p_[a],v=p_[b],w=p_[c];
        return (Wide(v.x)-u.x)*(Wide(w.y)-u.y)<(Wide(v.y)-u.y)*(Wide(w.x)-u.x);
    }
    std::vector<Entry> local(std::span<const Id> sorted) const {
        if(sorted.size()==1)return {{east,sorted[0],sorted[0]}};
        std::vector<Id> hull;
        for(Id v:sorted){
            while(hull.size()>1&&clockwise(hull[hull.size()-2],hull.back(),v))hull.pop_back();
            hull.push_back(v);
        }
        const std::size_t bottom=hull.size();
        for(std::size_t i=sorted.size()-1;i--;){
            Id v=sorted[i];
            while(hull.size()>bottom&&clockwise(hull[hull.size()-2],hull.back(),v))hull.pop_back();
            hull.push_back(v);
        }
        struct Edge {Direction normal;Id from,to;};
        std::vector<Edge> normals;
        normals.reserve(hull.size()-1);
        for(std::size_t i=1;i<hull.size();++i){
            Id a=hull[i-1],b=hull[i];
            normals.push_back({key(p_[b].y-p_[a].y,p_[a].x-p_[b].x),a,b});
        }
        auto head=std::min_element(normals.begin(),normals.end(),[](const auto& a,const auto& b){
            return less_angle(a.normal,b.normal);
        });
        if(head==normals.begin() && same_angle(head->normal,normals.back().normal)) {
            head=normals.end()-1;
            while(head!=normals.begin()&&same_angle((head-1)->normal,head->normal))--head;
        }
        std::rotate(normals.begin(),head,normals.end());
        std::vector<Entry> out;
        for(std::size_t i=0;i<normals.size();){
            auto z=normals[i++];
            Id open=z.to,tie=std::min(z.from,z.to);
            while(i<normals.size()&&same_angle(z.normal,normals[i].normal)){
                open=normals[i++].to;
                tie=std::min(tie,open);
            }
            out.push_back({z.normal,open,tie});
        }
        if(less_angle(east,out.front().key)) {
            Id open=out.back().open;
            out.insert(out.begin(),{east,open,open});
        }
        return out;
    }
    void cascade(std::size_t v,std::size_t l,std::size_t r,std::vector<Entry> own) {
        const auto& A=lists_[l];
        const auto& B=lists_[r];
        auto& dest=lists_[v];
        dest.reserve(own.size()+(A.size()+1)/2+(B.size()+1)/2);
        std::size_t i=0,a=0,b=0,lp=0,rp=0,k=0;
        while(i<own.size()||a<A.size()||b<B.size()){
            Direction key=i<own.size()?own[i].key:a<A.size()?A[a].key:B[b].key;
            if(a<A.size()&&less_angle(A[a].key,key))key=A[a].key;
            if(b<B.size()&&less_angle(B[b].key,key))key=B[b].key;
            if(i<own.size()&&same_angle(own[i].key,key))k=i++;
            if(a<A.size()&&same_angle(A[a].key,key))a+=2;
            if(b<B.size()&&same_angle(B[b].key,key))b+=2;
            while(lp+1<A.size()&&!less_angle(key,A[lp+1].key))++lp;
            while(rp+1<B.size()&&!less_angle(key,B[rp+1].key))++rp;
            dest.push_back({key,own[k].open,same_angle(key,own[k].key)?own[k].tie:own[k].open,
                            static_cast<Id>(lp),static_cast<Id>(rp)});
        }
    }
    std::vector<Id> build(std::size_t v,std::size_t l,std::size_t r) {
        const auto m=l+(r-l)/2;
        std::vector<Id> ids;
        if(r-l<=leaf_size){
            ids.reserve(r-l);
            for(std::size_t i=l;i<r;++i)ids.push_back(static_cast<Id>(i));
            std::sort(ids.begin(),ids.end(),[&](Id a,Id b){return xy_less(a,b);});
        }else{
            auto L=build(2*v,l,m),R=build(2*v+1,m,r);
            ids.reserve(L.size()+R.size());
            std::merge(L.begin(),L.end(),R.begin(),R.end(),std::back_inserter(ids),
                       [&](Id a,Id b){return xy_less(a,b);});
        }
        ids.erase(std::unique(ids.begin(),ids.end(),[&](Id a,Id b){return p_[a]==p_[b];}),ids.end());
        auto own=local(ids);
        if(r-l>leaf_size&&policy_==Catalogs::cascaded)cascade(v,2*v,2*v+1,std::move(own));
        else lists_[v]=std::move(own);
        return ids;
    }
    static Id predecessor(const std::vector<Entry>& a,QueryDirection d) {
        return static_cast<Id>(std::upper_bound(a.begin(),a.end(),d,
            [](auto x,const auto& y){return less_angle(x,y.key);})-a.begin()-1);
    }
    // Every second child key is in the parent, leaving at most one correction.
    static Id child(const std::vector<Entry>& a,QueryDirection d,Id base) {
        if(std::size_t(base)+1<a.size()&&!less_angle(d,a[base+1].key))++base;
        return base;
    }
    struct Best { Id id=none; Wide value=0; };
    void update(Best& b,Id id,QueryDirection d) const {
        const Wide w=dot(id,d);
        if(b.id==none||w>b.value||(w==b.value&&id<b.id)) b={id,w};
    }
    void search(std::size_t v,std::size_t l,std::size_t r,std::size_t ql,std::size_t qr,
                QueryDirection d,Id rank,Best& best) const {
        const auto& a=lists_[v];
        if(ql<=l&&r<=qr) {
            const auto& e=a[policy_==Catalogs::cascaded?rank:predecessor(a,d)];
            update(best,e.tie!=e.open&&same_angle(d,e.key)?e.tie:e.open,d);
            return;
        }
        if(r-l<=leaf_size){
            for(std::size_t i=std::max(l,ql);i<std::min(r,qr);++i)update(best,static_cast<Id>(i),d);
            return;
        }
        const auto m=l+(r-l)/2,L=2*v,R=L+1;
        if(ql<m)search(L,l,m,ql,qr,d,
                      policy_==Catalogs::cascaded?child(lists_[L],d,a[rank].left):0,best);
        if(m<qr)search(R,m,r,ql,qr,d,
                      policy_==Catalogs::cascaded?child(lists_[R],d,a[rank].right):0,best);
    }
    Witness solve(std::size_t l,std::size_t r,QueryDirection d) const {
        if(d.x==0&&d.y==0)return {0,l,p_[l]};
        Best best;
        if(r-l<=direct_threshold_){
            for(std::size_t i=l;i<r;++i)update(best,static_cast<Id>(i),d);
        } else {
            const Id root=policy_==Catalogs::cascaded?predecessor(lists_[1],d):0;
            search(1,0,p_.size(),l,r,d,root,best);
        }
        return {best.value,best.id,p_[best.id]};
    }
    void check_range(std::size_t l,std::size_t r) const {
        if(l>r||r>p_.size())throw std::out_of_range("invalid subarray linear support range");
    }
public:
    explicit SubarrayLinearSupport(std::span<const Point> p,Catalogs policy=Catalogs::cascaded,
                                   std::size_t direct_threshold=12)
        :policy_(policy),direct_threshold_(direct_threshold) {
        if(policy!=Catalogs::cascaded&&policy!=Catalogs::binary_search)
            throw std::invalid_argument("invalid subarray linear support catalog policy");
        if(p.size()>none/4||p.size()>std::size_t(std::numeric_limits<std::ptrdiff_t>::max())/4)
            throw std::length_error("subarray linear support size");
        for(const auto v:p)
            if(v.x< -coordinate_limit||v.x>coordinate_limit||v.y< -coordinate_limit||v.y>coordinate_limit)
                throw std::invalid_argument("subarray linear support coordinate");
        p_.assign(p.begin(),p.end());
        if(!p_.empty()){
            lists_.resize(2*std::bit_ceil((p_.size()+leaf_size-1)/leaf_size));
            build(1,0,p_.size());
        }
    }
    std::optional<Witness> maximum(std::size_t l,std::size_t r,Point direction) const {
        check_range(l,r);
        if(l==r)return std::nullopt;
        return solve(l,r,query(direction.x,direction.y));
    }
    std::optional<Witness> minimum(std::size_t l,std::size_t r,Point direction) const {
        check_range(l,r);
        if(l==r)return std::nullopt;
        auto a=solve(l,r,query(-Wide(direction.x),-Wide(direction.y)));
        a.value=-a.value;
        return a;
    }
    std::optional<Width> width(std::size_t l,std::size_t r,Point direction) const {
        check_range(l,r);
        if(l==r)return std::nullopt;
        auto high=solve(l,r,query(direction.x,direction.y));
        auto low=solve(l,r,query(-Wide(direction.x),-Wide(direction.y)));
        low.value=-low.value;
        return Width{low,high};
    }
};

} // namespace eez::fast
