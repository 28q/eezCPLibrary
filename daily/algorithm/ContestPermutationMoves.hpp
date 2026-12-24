// https://28q.github.io/eezCPLibrary/daily/algorithm/ContestPermutationMoves.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContestPermutationMoves.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <set>
#include <unordered_map>

namespace eez::daily::arrangement {
struct StrideParitySort{int costly_adjacent=0;std::vector<Swap> swaps;};
// Minimize the number of length-1 swaps; length-2 swaps are free in the objective.
inline StrideParitySort parity_rail_sort(std::vector<int> p){
    detail::permutation(p);const int n=static_cast<int>(p.size());StrideParitySort ans;
    auto apply=[&](int i,int j){std::swap(p[i],p[j]);ans.swaps.emplace_back(i,j);};
    for(int side=0;side<2;++side){int slot=side;
        for(int i=side;i<n;i+=2)if((p[i]&1)!=side){for(int j=i;j>slot;j-=2)apply(j-2,j);slot+=2;}}
    for(int i=0;i+1<n;i+=2)if(p[i]%2){apply(i,i+1);++ans.costly_adjacent;}
    std::vector<int> pos(n);for(int i=0;i<n;++i)pos[p[i]]=i;
    for(int i=0;i<n;++i){for(int j=pos[i];j>i;j-=2){pos[p[j-2]]=j;apply(j-2,j);}}
    return ans;
}

// Step 0 is allowed the caller's chosen parity for the left endpoint, then parity alternates.
inline std::optional<std::vector<int>> alternating_parity_swap_sort(std::vector<int> p,int first=0){
    detail::permutation(p);if(first!=0&&first!=1)throw std::invalid_argument("parity");
    const int n=static_cast<int>(p.size());std::vector<int> ans;
    auto phase=[&](){return (first+int(ans.size()%2))%2;};
    auto take=[&](int j){std::swap(p[j],p[j+1]);ans.push_back(j);};
    for(int k=n;k>4;--k){int j=int(std::find(p.begin(),p.begin()+k,k-1)-p.begin());if(j==k-1)continue;
        if((j&1)!=phase()){
            int e=phase();while(e==j||e+1==j)e+=2;take(e);
        }
        while(j+1<k){take(j);++j;}}
    using S=std::pair<std::vector<int>,int>;
    p.resize(std::min(n,4));S start{p,phase()};std::queue<S> q;q.push(start);
    std::map<S,std::pair<S,int>> from;from.emplace(start,std::pair{start,-1});
    while(!q.empty()){S s=q.front();q.pop();if(std::is_sorted(s.first.begin(),s.first.end())){
        std::vector<int> last;while(from.at(s).second>=0){auto [prev,j]=from.at(s);last.push_back(j);s=prev;}
        ans.insert(ans.end(),last.rbegin(),last.rend());return ans;}
        for(int j=s.second;j+1<(int)s.first.size();j+=2){S v=s;v.second^=1;std::swap(v.first[j],v.first[j+1]);
            if(from.emplace(v,std::pair{s,j}).second)q.push(v);}}
    return {};
}
struct PairInsertion{int from,to_after_removal;};
inline std::optional<std::vector<PairInsertion>> sort_by_pair_reinsertion(std::vector<int> p){
    detail::permutation(p);int n=static_cast<int>(p.size());std::vector<PairInsertion> ans;
    auto move=[&](int x,int to){if(x==to)return;int a=p[x],b=p[x+1];p.erase(p.begin()+x,p.begin()+x+2);
        p.insert(p.begin()+to,{a,b});ans.push_back({x,to});};
    for(int i=0;i+2<n;++i){int j=int(std::find(p.begin()+i,p.end(),i)-p.begin());if(j==i)continue;
        if(j==n-1){move(n-3,n-2);j=n-3;}
        move(j,i);}
    if(!std::is_sorted(p.begin(),p.end()))return {};
    return ans;
}
enum class HoleState{yes,no,unknown};
struct PairHoleMoves{HoleState state;std::vector<int> from;};
inline PairHoleMoves move_pair_into_double_hole(const std::vector<int>& p,const std::vector<int>& q,
                                                 int start_hole=-1,int end_hole=-1,std::size_t max_states=300000){
    if(p.size()!=q.size())return {HoleState::no,{}};
    const int n=detail::size(p.size());if(start_hole==-1)start_hole=n;if(end_hole==-1)end_hole=n;
    if(start_hole<0||end_hole<0||start_hole>n||end_hole>n)throw std::invalid_argument("hole position");
    int a=0,b=0;for(int i=0;i<n;++i){if((p[i]!=0&&p[i]!=1)||(q[i]!=0&&q[i]!=1))throw std::invalid_argument("binary stones");a+=p[i];b+=q[i];}
    if(a!=b)return {HoleState::no,{}};
    if(p==q&&start_hole==end_hole)return {HoleState::yes,{}};
    if(n>20||!max_states)return {HoleState::unknown,{}};
    auto pack=[&](const std::vector<int>& v,int hole){std::uint32_t mask=0;
        for(int i=0;i<n;++i)if(v[i])mask|=1u<<(i+(i>=hole?2:0));
        return (mask<<5)|static_cast<std::uint32_t>(hole);};
    auto start=pack(p,start_hole),goal=pack(q,end_hole);std::unordered_map<std::uint32_t,std::uint32_t> parent;
    std::queue<std::uint32_t> queue;queue.push(start);parent.emplace(start,start);
    while(!queue.empty()){auto cur=queue.front();queue.pop();auto mask=cur>>5;int hole=cur&31u;
        for(int j=0;j<=n;++j)if(j+1<hole||j>hole+1){auto two=(mask>>j)&3u,updated=(mask&~(3u<<j))|(two<<hole),key=(updated<<5)|static_cast<std::uint32_t>(j);
            if(parent.contains(key))continue;
            if(parent.size()>=max_states)return {HoleState::unknown,{}};
            parent.emplace(key,cur);if(key==goal){std::vector<int> out;
                for(auto s=key;s!=start;s=parent.at(s))out.push_back(s&31u);
                std::reverse(out.begin(),out.end());return {HoleState::yes,std::move(out)};}queue.push(key);}}
    return {HoleState::no,{}};
}
struct SelfOffsetRun{int position,count;};
inline std::vector<SelfOffsetRun> sort_by_self_offset(std::vector<int> p){
    detail::permutation(p);const int n=static_cast<int>(p.size());if(n>250)throw std::length_error("cubic plan: N<=250");
    std::vector<SelfOffsetRun> out;if(n<2)return out;int s=int(std::find(p.begin(),p.end(),1)-p.begin());
    auto shift=[&](int k){out.push_back({s,k});for(int t=0;t<k;++t){auto dest=(s+p[s])%n;std::swap(p[s],p[dest]);}s=(s+1)%n;};
    for(int k=1;k+1<n;++k)while(p[(s+k)%n]!=k+1)shift(k);
    while(s!=1)shift(n-1);
    return out;
}
inline std::optional<std::uint64_t> complete_bipartite_swap_distance(const std::vector<int>& p,const std::vector<int>& side){
    detail::permutation(p);if(p.size()!=side.size())throw std::invalid_argument("partition length");
    int n=static_cast<int>(p.size()),total=0;for(int c:side){if(c!=0&&c!=1)throw std::invalid_argument("partition colors");total+=c;}
    if(total==0||total==n){if(std::is_sorted(p.begin(),p.end()))return 0;return {};}
    int cycles=0;int pure[2]={};std::vector<unsigned char> seen(n);
    for(int i=0;i<n;++i)if(!seen[i]){int k=0,mask=0;for(int v=i;!seen[v];v=p[v]){seen[v]=1;mask|=1<<side[v];++k;}
        ++cycles;if(k>1&&mask!=3)++pure[mask==2];}
    return static_cast<std::uint64_t>(n-cycles)+2ull*std::max(pure[0],pure[1]);
}
struct OrderedPrefixGather{std::uint64_t cost;int target_left;};
inline std::vector<OrderedPrefixGather> gather_ordered_value_prefixes(const std::vector<int>& p){
    detail::permutation(p);const int n=static_cast<int>(p.size());std::vector<int> at(n),count(n+1);std::vector<std::int64_t> sum(n+1);
    for(int i=0;i<n;++i)at[p[i]]=i;
    auto pref=[&](int r){int a=0;std::int64_t b=0;for(int j=r;j>0;j-=j&-j){a+=count[j];b+=sum[j];}return std::pair{a,b};};
    int top=1;while(top<=n/2)top*=2;std::int64_t inv=0,all=0;std::vector<OrderedPrefixGather> ans;
    for(int x=0;x<n;++x){int pos=at[x],k=x+1;inv+=x-pref(pos).first;all+=pos;
        for(int j=pos+1;j<=n;j+=j&-j){++count[j];sum[j]+=pos;}
        int h=k/2,median=0,rem=h;
        for(int d=top;d;d/=2)if(median+d<=n&&count[median+d]<=rem){rem-=count[median+d];median+=d;}
        std::int64_t start=median-h,before=pref(median).second,after=all-before-median,r=k-1-h;
        auto cost=inv+h*start+std::int64_t(h)*(h-1)/2-before+after-r*start
                 -(std::int64_t(k)*(k-1)/2-std::int64_t(h)*(h+1)/2);
        ans.push_back({static_cast<std::uint64_t>(cost),static_cast<int>(start)});}
    return ans;
}
template<class T> std::optional<std::uint64_t> adjacent_cost_to_beat_lexicographically(const std::vector<T>& p,const std::vector<T>& q){
    const int n=detail::size(p.size()),m=detail::size(q.size());std::vector<T> v=p;v.insert(v.end(),q.begin(),q.end());std::sort(v.begin(),v.end());
    auto eq=[](const T& a,const T& b){return !(a<b)&&!(b<a);};v.erase(std::unique(v.begin(),v.end(),eq),v.end());
    const int d=static_cast<int>(v.size());int z=1;while(z<d)z*=2;std::vector<int> rmq(2*z,n),bit(n+1);std::vector<std::vector<int>> pos(d);
    auto rank=[&](const T& a){return int(std::lower_bound(v.begin(),v.end(),a)-v.begin());};
    for(int i=n;i-->0;)pos[rank(p[i])].push_back(i);
    for(int i=0;i<d;++i)if(!pos[i].empty())rmq[z+i]=pos[i].back();
    for(int i=z-1;i>0;--i)rmq[i]=std::min(rmq[2*i],rmq[2*i+1]);
    for(int i=1;i<=n;++i)bit[i]=i&-i;
    auto before=[&](int i){int r=0;for(;i;i-=i&-i)r+=bit[i];return r;};
    auto less_pos=[&](int r){int best=n;for(int l=z,h=z+r;l<h;l/=2,h/=2){if(l%2)best=std::min(best,rmq[l++]);if(h%2)best=std::min(best,rmq[--h]);}return best;};
    std::optional<std::uint64_t> best;std::uint64_t paid=0;int i=0;
    for(;i<std::min(n,m);++i){int x=rank(q[i]),j=less_pos(x);if(j<n){auto cost=paid+before(j);if(!best||cost<*best)best=cost;}
        if(pos[x].empty())break;
        j=pos[x].back();pos[x].pop_back();paid+=before(j);for(int u=j+1;u<=n;u+=u&-u)--bit[u];
        rmq[z+x]=pos[x].empty()?n:pos[x].back();for(int u=(z+x)/2;u>0;u/=2)rmq[u]=std::min(rmq[2*u],rmq[2*u+1]);}
    if(i==n&&n<m&&(!best||paid<*best))best=paid;
    return best;
}
// Only labels differing by one may swap, and their current indices must differ by at least K.
inline std::vector<int> least_consecutive_value_wide_swaps(const std::vector<int>& p,int gap){
    detail::permutation(p);if(gap<0)throw std::invalid_argument("negative gap");
    int n=static_cast<int>(p.size());if(!n)return {};
    int width=std::clamp(gap,1,n),blocks=(n+width-1)/width,sz=1;while(sz<n)sz*=2;
    std::vector<int> range(2*sz,-1),at(n),active(blocks,-1),out(n);for(int i=0;i<n;++i){range[sz+i]=p[i];at[p[i]]=i;}
    for(int i=sz-1;i>0;--i)range[i]=std::max(range[2*i],range[2*i+1]);
    auto max=[&](int a,int b){int value=-1;for(int l=a+sz,r=b+sz;l<r;l/=2,r/=2){if(l%2)value=std::max(value,range[l++]);if(r%2)value=std::max(value,range[--r]);}return value;};
    std::set<int> sinks;
    auto refresh=[&](int b){if(active[b]>=0)sinks.erase(active[b]);active[b]=-1;int v=max(b*width,std::min(n,(b+1)*width));if(v<0)return;
        int i=at[v];if(v==max(std::max(0,i-width+1),std::min(n,i+width))){sinks.insert(i);active[b]=i;}};
    for(int b=0;b<blocks;++b)refresh(b);
    for(int v=n;v-->0;){int i=*sinks.rbegin(),block=i/width;out[i]=v;range[sz+i]=-1;
        for(int j=(sz+i)/2;j>0;j/=2)range[j]=std::max(range[2*j],range[2*j+1]);
        for(int b=std::max(0,block-1);b<std::min(blocks,block+2);++b)refresh(b);}
    return out;
}
struct OccurrenceAnchor{int count,rank,position;}; // rank 1-based, position 0-based
inline std::optional<std::vector<int>> arrange_anchored_occurrences(const std::vector<OccurrenceAnchor>& anchors){
    const int d=detail::size(anchors.size());int n=0;for(auto a:anchors){
        if(a.rank<1||a.count<a.rank)throw std::invalid_argument("invalid occurrence rank");
        if(a.count>100000000-n)throw std::length_error("total occurrences");
        n+=a.count;}
    std::vector<int> order(d),out(n,-1);std::iota(order.begin(),order.end(),0);
    for(int i=0;i<d;++i){int t=anchors[i].position;if(t<0||t>=n)throw std::invalid_argument("anchor out of range");
        if(out[t]>=0)return {};
        out[t]=i;}
    std::sort(order.begin(),order.end(),[&](int i,int j){return anchors[i].position<anchors[j].position;});
    int l=0;for(int i:order)for(int k=1;k<anchors[i].rank;++k){while(l<n&&out[l]>=0)++l;if(l>=anchors[i].position)return {};out[l++]=i;}
    int r=n-1;for(auto it=order.rbegin();it!=order.rend();++it){int i=*it;for(int k=anchors[i].rank;k<anchors[i].count;++k){
        while(r>=0&&out[r]>=0)--r;
        if(r<=anchors[i].position)return {};
        out[r--]=i;}}
    return out;
}
} // namespace eez::daily::arrangement
