#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OfflineDynamicRangeKth.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineDynamicRangeKth.hpp.html
#include "FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

namespace eez::daily {

struct RangeKthQuery {std::size_t l,r,k;};
template<class T> struct RangeKthSet {std::size_t position;T key;};
template<class T> using RangeKthOperation=std::variant<RangeKthSet<T>,RangeKthQuery>;

template<class T,class Less=std::less<T>>
std::vector<T> offline_dynamic_range_kth(const std::vector<T>& initial,
        std::span<const RangeKthOperation<std::type_identity_t<T>>> operations, Less less={}) {
    using S=std::size_t;
    using I=std::int64_t;
    struct Event {S left,right,k,id;int delta;}; // delta != 0: position, key, _, _
    if(initial.size()>static_cast<S>(std::numeric_limits<I>::max()))
        throw std::length_error("offline_dynamic_range_kth size");
    std::vector<T> keys=initial;
    for(const auto& q:operations)if(auto p=std::get_if<RangeKthSet<T>>(&q))keys.push_back(p->key);
    std::sort(keys.begin(),keys.end(),less);
    keys.erase(std::unique(keys.begin(),keys.end(),[&](const T& a,const T& b){
        return !less(a,b)&&!less(b,a);
    }),keys.end());
    auto rank=[&](const T& key){return static_cast<S>(std::lower_bound(keys.begin(),keys.end(),key,less)-keys.begin());};
    std::vector<S> current(initial.size()),answers;
    std::vector<Event> events;
    for(S i=0;i<initial.size();++i){current[i]=rank(initial[i]);events.push_back({i,current[i],0,0,1});}
    for(const auto& q:operations){
        if(auto p=std::get_if<RangeKthSet<T>>(&q)){
            if(p->position>=initial.size())throw std::out_of_range("offline_dynamic_range_kth point");
            S v=rank(p->key),old=current[p->position];
            if(old!=v){
                events.push_back({p->position,old,0,0,-1});
                events.push_back({p->position,v,0,0,1});
                current[p->position]=v;
            }
        }else{
            const auto [l,r,k]=std::get<RangeKthQuery>(q);
            if(l>=r||r>initial.size()||k>=r-l)throw std::out_of_range("offline_dynamic_range_kth query");
            events.push_back({l,r,k,answers.size(),0});answers.push_back(0);
        }
    }
    if(answers.empty())return {};
    FenwickTree<I> bit(initial.size());
    auto go=[&](auto&& self,S l,S r,std::vector<Event> a,S query_count)->void{
        if(!query_count)return;
        if(r-l==1){
            for(auto e:a)if(!e.delta)answers[e.id]=l;
            return;
        }
        S m=l+(r-l)/2, count_left=0;
        std::vector<Event> low,high;
        for(auto e:a){
            if(e.delta){
                if(e.right<m){bit.add(e.left,e.delta);low.push_back(e);}
                else high.push_back(e);
            }else{
                S count=static_cast<S>(bit.sum(e.left,e.right));
                if(e.k<count){low.push_back(e);++count_left;}
                else{e.k-=count;high.push_back(e);}
            }
        }
        for(auto e:low)if(e.delta)bit.add(e.left,-e.delta);
        std::vector<Event>().swap(a);
        self(self,l,m,std::move(low),count_left);
        self(self,m,r,std::move(high),query_count-count_left);
    };
    go(go,0,keys.size(),std::move(events),answers.size());
    std::vector<T> result;result.reserve(answers.size());
    for(auto i:answers)result.push_back(keys[i]);
    return result;
}

} // namespace eez::daily
