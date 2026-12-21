#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineDeletableLineMinimum.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineDeletableLineMinimum.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Square-root blocks of lines by reusable ID, with online x queries.
// Comparisons are exact for int64_t coefficients and abscissas.
class OnlineDeletableLineMinimum {
public:
    using I=std::size_t;
    using Int=std::int64_t;
    struct Line { Int slope,intercept; bool operator==(const Line&) const=default; };
    struct Hit { I id; Line line; std::optional<Int> value; };
private:
    using U=std::uint64_t;
    static constexpr Int lo=std::numeric_limits<Int>::min(),hi=std::numeric_limits<Int>::max();
    static constexpr U sign=U{1}<<63;
    static constexpr I none=std::numeric_limits<I>::max();
    struct Break { Int start; I id; };
    struct Block { std::vector<I> sorted; std::vector<Break> hull; };
    I width_,size_=0;
    std::vector<std::optional<Line>> lines_;
    std::vector<Block> blocks_;

    static I width(I n,I b) {
        return b?b:std::max<I>(1,static_cast<I>(std::sqrt(static_cast<long double>(n))));
    }
    bool less(I i,I j) const {
        const auto a=*lines_[i],b=*lines_[j];
        if(a.slope!=b.slope) return a.slope>b.slope;
        if(a.intercept!=b.intercept) return a.intercept<b.intercept;
        return i<j;
    }
    // First signed x at which the lower-slope line j wins over i.
    std::optional<Int> first_win(I i,I j) const {
        const auto a=*lines_[i],b=*lines_[j];
        const U denominator=U(a.slope)-U(b.slope);
        const bool strict=i<j; // i wins equality, so j needs x > ratio
        if (b.intercept>=a.intercept) {
            const U m=U(b.intercept)-U(a.intercept),q=m/denominator;
            const U extra=strict || m%denominator!=0;
            if(q>U(hi)-extra) return std::nullopt;
            return static_cast<Int>(q+extra);
        }
        const U m=U(a.intercept)-U(b.intercept);
        U q=m/denominator;
        if(strict && m%denominator==0) --q;
        return q>=sign?lo:-static_cast<Int>(q);
    }
    I better(I i,I j,Int x) const {
        if(i==none) return j;
        if(j==none) return i;
        const auto a=*lines_[i],b=*lines_[j];
        if(a.slope==b.slope) return less(i,j)?i:j;
        if(a.slope<b.slope) std::swap(i,j);
        const auto start=first_win(i,j);
        return start && *start<=x?j:i;
    }
    static U magnitude(Int x) { return x<0?0-U(x):U(x); }
    static std::optional<Int> compute(Line a,Int x) {
        const U s=magnitude(a.slope),z=magnitude(x),b=magnitude(a.intercept);
        if(s && z>std::numeric_limits<U>::max()/s) return std::nullopt;
        const U p=s*z;
        bool negative=(a.slope<0)!=(x<0);
        U m;
        if(negative==(a.intercept<0)) {
            const U lim=negative?sign:U(hi);
            if(p>lim || b>lim-p) return std::nullopt;
            m=p+b;
        } else if(p>=b) m=p-b;
        else { m=b-p; negative=!negative; }
        if(!negative) return m>U(hi)?std::nullopt:std::optional<Int>(static_cast<Int>(m));
        if(m>sign) return std::nullopt;
        return m==sign?lo:-static_cast<Int>(m);
    }
    void rebuild(Block& block) const {
        auto& hull=block.hull;
        hull.clear();
        I previous=none;
        for(auto i:block.sorted) {
            if(previous!=none && lines_[previous]->slope==lines_[i]->slope) continue;
            previous=i;
            std::optional<Int> start=lo;
            while(!hull.empty()) {
                start=first_win(hull.back().id,i);
                if(!start || hull.back().start<*start) break;
                hull.pop_back();
                if(hull.empty()) start=lo;
            }
            if(start) hull.push_back({*start,i});
        }
    }
    void replace(I i,std::optional<Line> line) {
        auto& old=lines_.at(i);
        if(old==line) return;
        auto& block=blocks_[i/width_];
        auto cmp=[&](I a,I b){return less(a,b);};
        if(old) {
            block.sorted.erase(std::lower_bound(block.sorted.begin(),block.sorted.end(),i,cmp));
            --size_;
        }
        old=line;
        if(old) {
            block.sorted.insert(std::lower_bound(block.sorted.begin(),block.sorted.end(),i,cmp),i);
            ++size_;
        }
        rebuild(block);
    }
public:
    explicit OnlineDeletableLineMinimum(I ids,I block=0)
        :width_(width(ids,block)),lines_(ids),blocks_(ids/width_+(ids%width_!=0)) {
        for(I k=0;k<blocks_.size();++k) {
            const auto n=std::min(width_,ids-k*width_);
            blocks_[k].sorted.reserve(n);
            blocks_[k].hull.reserve(n);
        }
    }
    explicit OnlineDeletableLineMinimum(std::span<const std::optional<Line>> initial,I block=0)
        :OnlineDeletableLineMinimum(initial.size(),block) {
        std::copy(initial.begin(),initial.end(),lines_.begin());
        for(I i=0;i<initial.size();++i) if(initial[i]) {
            ++size_;
            blocks_[i/width_].sorted.push_back(i);
        }
        for(auto& b:blocks_) {
            std::sort(b.sorted.begin(),b.sorted.end(),[&](I i,I j){return less(i,j);});
            rebuild(b);
        }
    }
    I capacity() const { return lines_.size(); }
    I size() const { return size_; }
    std::optional<Line> get(I i) const { return lines_.at(i); }
    void set(I i,Line line) { replace(i,line); }
    bool erase(I i) {
        if(!lines_.at(i)) return false;
        replace(i,std::nullopt);
        return true;
    }
    std::optional<Hit> minimum(I l,I r,Int x) const {
        if(l>r || r>capacity()) throw std::out_of_range("deletable line interval");
        I best=none;
        auto i=l;
        auto one=[&](I j) { if(lines_[j]) best=better(best,j,x); };
        while(i<r && i%width_) one(i++);
        while(r-i>=width_) {
            const auto& h=blocks_[i/width_].hull;
            const auto p=std::upper_bound(h.begin(),h.end(),x,[](Int x,const Break& b){return x<b.start;});
            if(p!=h.begin()) best=better(best,std::prev(p)->id,x);
            i+=width_;
        }
        while(i<r) one(i++);
        if(best==none) return std::nullopt;
        const auto line=*lines_[best];
        return Hit{best,line,compute(line,x)};
    }
    std::optional<Hit> minimum(Int x) const { return minimum(0,capacity(),x); }
};

} // namespace eez::daily
