#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/MaxSubarrayTree.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/MaxSubarrayTree.hpp.html
#include "LazySegmentTree.hpp"
#include <cstddef>
#include <cstdint>
#include <optional>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

class MaxSubarrayTree {
    using S=std::size_t;
    using I=std::int64_t;

public:
    struct Interval {I sum;S left,right;};

private:
    struct Extrema {Interval pref,suf,sub;};
    struct Data {S size=0;I sum=0;Extrema max{},min{};};
    static Interval shifted(Interval x,S p){x.left+=p;x.right+=p;return x;}
    static Interval choose(Interval a,Interval b,bool max) {
        if(a.sum!=b.sum)return (max ? a.sum>b.sum : a.sum<b.sum)?a:b;
        return std::tie(a.left,a.right)<std::tie(b.left,b.right)?a:b;
    }
    static Extrema combine(const Data& a,const Data& b,Extrema x,Extrema y,bool max){
        return {choose(x.pref,{a.sum+y.pref.sum,0,a.size+y.pref.right},max),
                choose(shifted(y.suf,a.size),{x.suf.sum+b.sum,x.suf.left,a.size+b.size},max),
                choose(choose(x.sub,shifted(y.sub,a.size),max),
                       {x.suf.sum+y.pref.sum,x.suf.left,a.size+y.pref.right},max)};
    }
    struct Op {
        Data operator()(Data a,Data b) const{
            if(!a.size)return b;
            if(!b.size)return a;
            return {a.size+b.size,a.sum+b.sum,combine(a,b,a.max,b.max,true),combine(a,b,a.min,b.min,false)};
        }
    };
    struct Map {
        static Extrema negative(Extrema z){z.pref.sum=-z.pref.sum;z.suf.sum=-z.suf.sum;z.sub.sum=-z.sub.sum;return z;}
        Data operator()(bool f,Data a) const{
            if(!a.size||!f)return a;
            return {a.size,-a.sum,negative(a.min),negative(a.max)};
        }
    };
    struct Compose {bool operator()(bool newer,bool older) const{return newer!=older;}};
    using Tree=LazySegmentTree<Data,bool,Op,Map,Compose>;
    Tree tree_;
    static Data make(I x){
        const Interval v{x,0,1};const Extrema e{v,v,v};
        return {1,x,e,e};
    }
    static std::vector<Data> initial(const std::vector<I>& a){
        std::vector<Data> out;out.reserve(a.size());
        for(I x:a)out.push_back(make(x));
        return out;
    }

public:
    struct Result {I total;Interval maximum,minimum;};
    explicit MaxSubarrayTree(const std::vector<I>& a):tree_(initial(a),Data{},Op{},Map{},Compose{}){}
    S size() const{return tree_.size();}
    void set(S i,I x){tree_.set(i,make(x));}
    void negate(S l,S r){tree_.apply(l,r,true);}
    std::optional<Result> fold(S l,S r){
        auto d=tree_.fold(l,r);
        if(!d.size)return std::nullopt;
        return Result{d.sum,shifted(d.max.sub,l),shifted(d.min.sub,l)};
    }
};

} // namespace eez::daily
