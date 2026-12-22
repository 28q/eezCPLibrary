// https://28q.github.io/eezCPLibrary/fast/dp/DisjointSubarrayCardinalityProfile.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/fast/dp/DisjointSubarrayCardinalityProfile.hpp
#pragma once
#include <algorithm>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Maximum sum of k nonempty disjoint subarrays, for every k. Adjacent
// subarrays are allowed; there are no extra length or spacing constraints.
class DisjointSubarrayCardinalityProfile {
public:
    using I64=std::int64_t;
    using Wide=__int128_t;
    struct Segment { int l,r; };
    struct FeeResult { Wide score; int segments; };

private:
    struct Node {
        Wide value;
        Segment span;
        int before=-1,after=-1,prev_positive=-1,next_positive=-1;
        bool live=true;
    };
    struct Change { int version,next; };
    struct Event { int node; Change change; };
    int n_=0,peak_=0,nonnegative_=0;
    bool keep_=true;
    std::vector<Wide> scores_;
    std::vector<int> head_,offset_,negative_rank_;
    std::vector<Change> history_;
    std::vector<Segment> node_span_,positive_runs_,zero_runs_;

    void validate_exact(int k) const {
        if(k<0 || k>n_)throw std::out_of_range("disjoint subarray count out of range");
    }
    int bounded(int cap) const {
        if(cap<0)throw std::invalid_argument("negative interval cap");
        return std::min(cap,n_);
    }

public:
    explicit DisjointSubarrayCardinalityProfile(std::span<const I64> a,bool keep_plans=true)
        : keep_(keep_plans) {
        if(a.size()>=std::size_t(std::numeric_limits<int>::max()/2))
            throw std::length_error("disjoint subarray profile input too large");
        n_=int(a.size());scores_.resize(std::size_t(n_)+1);
        std::vector<Node> t;
        std::vector<int> negative;
        Wide best=0;
        // Sign runs ignore zeros; internal zeros are included in the represented span.
        for(int i=0;i<n_;++i){
            I64 x=a[i];
            if(x==0)continue;
            if(x>0)best+=x;else negative.push_back(i);
            if(t.empty() && x<0)continue;
            if(!t.empty() && (t.back().value>0)==(x>0)){
                t.back().value+=x;t.back().span.r=i+1;
            }else t.push_back({Wide(x),{i,i+1}});
        }
        if(!t.empty() && t.back().value<0)t.pop_back();
        peak_=int((t.size()+1)/2);
        nonnegative_=n_-int(negative.size());
        for(int k=peak_;k<=nonnegative_;++k)scores_[k]=best;
        std::sort(negative.begin(),negative.end(),[&](int i,int j){
            return a[i]!=a[j]?a[i]>a[j]:i<j;
        });
        for(int j=0;j<int(negative.size());++j)
            scores_[nonnegative_+j+1]=scores_[nonnegative_+j]+a[negative[j]];
        if(keep_){
            negative_rank_=std::move(negative);
            for(int i=0;i<n_;){
                if(a[i]<0){++i;continue;}
                int l=i;bool positive=false;
                while(i<n_ && a[i]>=0){positive|=a[i]>0;++i;}
                (positive?positive_runs_:zero_runs_).push_back({l,i});
            }
            head_.resize(std::size_t(peak_)+1,-1);
        }
        if(peak_<=1){
            if(keep_ && peak_==1){
                head_[1]=0;node_span_.push_back(t[0].span);
                history_.push_back({0,-1});offset_={0,1};
            }
            return;
        }

        using Item=std::pair<Wide,int>;
        auto magnitude=[](Wide x){return x<0?-x:x;};
        int initial=int(t.size()),root=0,version=0,remain=peak_;
        t.reserve(std::size_t(initial)+peak_-1);
        std::vector<Item> base;base.reserve(initial);
        std::vector<Event> events;
        if(keep_)events.reserve(std::size_t(peak_)*3);
        for(int i=0;i<initial;++i){
            t[i].before=i-1;t[i].after=i+1<initial?i+1:-1;
            base.emplace_back(magnitude(t[i].value),i);
            if(keep_ && (i%2==0)){
                t[i].prev_positive=i-2;t[i].next_positive=i+2<initial?i+2:-1;
                events.push_back({i,{0,t[i].next_positive}});
            }
        }
        if(keep_)head_[peak_]=root;
        std::priority_queue<Item,std::vector<Item>,std::greater<Item>> heap(std::greater<Item>{},std::move(base));
        auto link=[&](int from,int to){
            if(from<0)root=to;
            else {t[from].next_positive=to;events.push_back({from,{version,to}});}
            if(to>=0)t[to].prev_positive=from;
        };
        while(remain){
            auto [cost,p]=heap.top();heap.pop();
            if(!t[p].live)continue;
            const int l=t[p].before,r=t[p].after;
            const int outer_l=l<0?-1:t[l].before,outer_r=r<0?-1:t[r].after;
            ++version;t[p].live=false;
            if(l>=0)t[l].live=false;
            if(r>=0)t[r].live=false;
            if(l>=0 && r>=0){
                const Wide v=t[l].value+t[p].value+t[r].value;
                const int q=int(t.size());t.push_back({v,{t[l].span.l,t[r].span.r},outer_l,outer_r});
                if(outer_l>=0)t[outer_l].after=q;
                if(outer_r>=0)t[outer_r].before=q;
                heap.emplace(magnitude(v),q);
                if(keep_ && t[p].value<0){
                    const int prev=t[l].prev_positive,next=t[r].next_positive;
                    link(prev,q);link(q,next);
                }
            }else{
                if(outer_l>=0)t[outer_l].after=-1;
                if(outer_r>=0)t[outer_r].before=-1;
            }
            if(keep_ && t[p].value>0)link(t[p].prev_positive,t[p].next_positive);
            best-=cost;scores_[--remain]=best;
            if(keep_)head_[remain]=root;
        }
        if(keep_){
            // Flat per-node histories, sorted by version in insertion order.
            node_span_.reserve(t.size());
            for(const auto& b:t)node_span_.push_back(b.span);
            offset_.resize(t.size()+1);
            for(const auto& e:events)++offset_[e.node+1];
            for(std::size_t i=1;i<offset_.size();++i)offset_[i]+=offset_[i-1];
            auto tail=offset_;
            history_.resize(events.size());
            for(const auto& e:events)history_[tail[e.node]++]=e.change;
        }
    }

    int size() const {return n_;}
    int peak_cardinality() const {return peak_;}
    std::span<const Wide> exact_scores() const & {return scores_;}
    std::span<const Wide> exact_scores() const && =delete;
    Wide exact_score(int k) const {validate_exact(k);return scores_[k];}
    Wide at_most(int cap) const {return scores_[std::min(bounded(cap),peak_)];}
    FeeResult with_fee(I64 fee,int cap=std::numeric_limits<int>::max()) const {
        int l=0,r=bounded(cap);
        while(l<r){
            int m=l+(r-l+1)/2;
            if(scores_[m]-scores_[m-1]>fee)l=m;
            else r=m-1;
        }
        return {scores_[l]-Wide(fee)*l,l};
    }
    std::vector<Segment> plan_exact(int k) const {
        validate_exact(k);
        if(!k)return {};
        if(!keep_)throw std::logic_error("disjoint subarray plans were not retained");
        std::vector<Segment> out;out.reserve(k);
        if(k<=peak_){
            int version=peak_-k;
            for(int p=head_[k];p>=0;){
                out.push_back(node_span_[p]);
                auto first=history_.begin()+offset_[p],last=history_.begin()+offset_[p+1];
                p=(std::upper_bound(first,last,version,
                     [](int v,const Change& c){return v<c.version;})-1)->next;
            }
        }else if(k<=nonnegative_){
            // Cover all positive positions, include zero-only runs as needed,
            // then split nonnegative runs into adjacent subarrays.
            int z=std::min(k-peak_,int(zero_runs_.size()));
            int split=k-peak_-z,i=0,j=0;
            while(i<peak_ || j<z){
                Segment p;
                if(j>=z || (i<peak_ && positive_runs_[i].l<zero_runs_[j].l))p=positive_runs_[i++];
                else p=zero_runs_[j++];
                while(split && p.r-p.l>1){out.push_back({p.l,p.l+1});++p.l;--split;}
                out.push_back(p);
            }
        }else{
            for(auto p:positive_runs_)for(int i=p.l;i<p.r;++i)out.push_back({i,i+1});
            for(auto p:zero_runs_)for(int i=p.l;i<p.r;++i)out.push_back({i,i+1});
            for(int j=0;j<k-nonnegative_;++j){int i=negative_rank_[j];out.push_back({i,i+1});}
            std::sort(out.begin(),out.end(),[](auto a,auto b){return a.l<b.l;});
        }
        return out;
    }
};
} // namespace eez::fast
