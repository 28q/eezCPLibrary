#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/IntervalGraphDistanceIndex.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/IntervalGraphDistanceIndex.hpp.html
#include "../../daily/graph/IntervalGraphColoring.hpp"
#include <algorithm>
#include <limits>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Exact hop distances in the (implicit, undirected) intersection graph.
// Uses inclusion-maximal intervals and an ordered forest of farthest jumps.
class IntervalGraphDistanceIndex {
    using Interval=eez::daily::ColorInterval;
    using Overlap=eez::daily::IntervalOverlap;
    struct NeighborRange { int lo=-1, hi=-1; };
    struct Label { int id=0, jump=0, root=0, depth=0, tin=0; };
    std::vector<Interval> s_;
    std::vector<NeighborRange> range_;
    std::vector<Label> h_;
    bool closed_;

    bool meets(std::int64_t l,std::int64_t r) const noexcept { return closed_?l<=r:l<r; }
    void check(int i) const {
        if (i<0 || static_cast<std::size_t>(i)>=s_.size()) throw std::out_of_range("interval graph vertex");
    }
    // Precondition: i is to the left of j, and these nonempty intervals are disjoint.
    int via_maximal(int i,int j) const {
        int a=range_[i].hi,b=range_[j].lo;
        if(h_[a].root!=h_[b].root) return -1;
        return a>=b?2:2+(h_[a].depth-h_[b].depth)+(h_[a].tin<h_[b].tin);
    }
public:
    explicit IntervalGraphDistanceIndex(std::span<const Interval> s,Overlap mode=Overlap::HalfOpen)
        :closed_(mode==Overlap::Closed) {
        if(s.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("too many intervals");
        const int n=static_cast<int>(s.size());
        s_.assign(s.begin(),s.end()); range_.resize(n);
        std::vector<int> order;
        for(int i=0;i<n;++i) {
            if(s[i].right<s[i].left) throw std::invalid_argument("reversed interval");
            if(meets(s[i].left,s[i].right)) order.push_back(i);
        }
        std::sort(order.begin(),order.end(),[&](int i,int j){
            if(s[i].left!=s[j].left) return s[i].left<s[j].left;
            if(s[i].right!=s[j].right) return s[i].right>s[j].right;
            return i<j;
        });
        std::vector<std::int64_t> left,right;
        for(int i:order) if(right.empty() || right.back()<s[i].right) {
            h_.push_back(Label{i});left.push_back(s[i].left);right.push_back(s[i].right);
        }
        const int m=static_cast<int>(h_.size());
        int lo=0;
        for(int i:order) {
            while(!meets(s[i].left,right[lo])) ++lo;
            auto end=closed_?std::upper_bound(left.begin(),left.end(),s[i].right)
                            :std::lower_bound(left.begin(),left.end(),s[i].right);
            range_[i]={lo,static_cast<int>(end-left.begin())-1};
        }
        // Head insertion with increasing child ID gives descending child lists;
        // pushing those lists onto a LIFO stack visits children in ascending order.
        std::vector<int> head(m,-1),next(m,-1),stack;
        for(int i=0;i<m;++i) {
            int p=h_[i].jump=range_[h_[i].id].hi;
            if(p!=i) { next[i]=head[p]; head[p]=i; }
        }
        int timer=0;
        for(int i=0;i<m;++i) if(h_[i].jump==i) {
            h_[i].root=i; stack.push_back(i);
            while(!stack.empty()) {
                int u=stack.back();stack.pop_back();h_[u].tin=timer++;
                for(int v=head[u];v!=-1;v=next[v]) {
                    h_[v].root=i;h_[v].depth=h_[u].depth+1;stack.push_back(v);
                }
            }
        }
    }
    // 0 for the same vertex, -1 for vertices in different components.
    int distance(int i,int j) const {
        check(i);check(j);
        if(i==j) return 0;
        if(range_[i].hi<0 || range_[j].hi<0) return -1;
        if(s_[i].left>s_[j].left) std::swap(i,j);
        return meets(s_[j].left,s_[i].right)?1:via_maximal(i,j);
    }
    // Original input indices, in traversal order. Empty iff unreachable.
    std::vector<int> shortest_path(int i,int j) const {
        const int d=distance(i,j);
        if(d<0) return {};
        if(d==0) return {i};
        if(d==1) return {i,j};
        const bool rev=s_[i].left>s_[j].left;
        if(rev) std::swap(i,j);
        int a=range_[i].hi,b=range_[j].lo;
        std::vector<int> result;result.reserve(static_cast<std::size_t>(d)+1);
        result.push_back(i);
        while(a<b) { result.push_back(h_[a].id);a=h_[a].jump; }
        result.push_back(h_[b].id);result.push_back(j);
        if(rev) std::reverse(result.begin(),result.end());
        return result;
    }
};

} // namespace eez::fast
