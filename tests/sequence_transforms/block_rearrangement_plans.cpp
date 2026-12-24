#include "../../daily/algorithm/BlockRearrangementPlans.hpp"
#include <iostream>
#include <set>
using namespace eez::daily::arrangement;
using V=std::vector<int>;using U=std::uint64_t;
static U checks=0;
#define CHECK(x) do{++checks;if(!(x)){std::cerr<<"line "<<__LINE__<<'\n';std::abort();}}while(false)
V identity(int n){V v(n);std::iota(v.begin(),v.end(),0);return v;}
std::vector<V> words(int n,int d){std::vector<V> a(1);while(n--){std::vector<V> b;for(auto x:a){x.push_back(0);for(int i=0;i<d;++i){x.back()=i;b.push_back(x);}}a.swap(b);}return a;}
std::vector<V> perms(int n){std::vector<V> v;auto x=identity(n);do{v.push_back(x);}while(std::next_permutation(x.begin(),x.end()));return v;}
void block(int n,int base){
 auto all=words(n,base);
 for(auto p:all){
    std::set<V> cut{p},equal{p},sub{p};
    for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)for(int k=j+1;k<=n;++k){auto x=p;std::rotate(x.begin()+i,x.begin()+j,x.begin()+k);cut.insert(x);}
    for(int l=0;l<n;++l)for(int r=l+1;r<n;++r)for(int k=1;k<=std::min(r-l,n-r);++k){
        auto x=p;for(int t=0;t<k;++t)std::swap(x[l+t],x[r+t]);equal.insert(x);}
    for(unsigned mask=0;mask<(1u<<n);++mask){V seq;auto x=p;for(int i=0;i<n;++i)if(mask>>i&1)seq.push_back(i);
        for(std::size_t i=0;i<seq.size();++i){x[seq[i]]=p[seq[seq.size()-1-i]];}sub.insert(x);}
    for(const auto& q:all){
        auto y=one_adjacent_block_interchange(p,q);CHECK((y.status==BlockDecision::yes)==cut.contains(q));
        if(y.status==BlockDecision::yes){auto x=p;std::rotate(x.begin()+y.left,x.begin()+y.mid,x.begin()+y.right);CHECK(x==q);}
        auto e=equal_length_block_exchange(p,q);CHECK(bool(e)==equal.contains(q));
        if(e){auto x=p;for(int t=0;t<e->length;++t)std::swap(x[e->left+t],x[e->right+t]);CHECK(x==q);}
        auto s=one_subsequence_reversal(p,q);CHECK(bool(s)==sub.contains(q));
        if(s){auto x=p;for(std::size_t i=0;i<s->size();++i)x[(*s)[i]]=p[(*s)[s->size()-1-i]];CHECK(x==q);}
    }
 }
}
int cycle_max(const V& v){int mx=0;V seen(v.size());for(int i=0;i<(int)v.size();++i)if(!seen[i]){int k=0;for(int j=i;!seen[j];j=v[j])++k,seen[j]=1;mx=std::max(mx,k);}return mx;}
void cycles(int n){
 auto all=perms(n);using Node=std::pair<int,V>;std::map<V,int> price;
 std::priority_queue<Node,std::vector<Node>,std::greater<Node>> pq;auto id=identity(n);pq.push({0,id});price[id]=0;
 while(!pq.empty()){auto [c,v]=pq.top();pq.pop();if(c!=price.at(v))continue;
    for(int i=0;i<n;++i)for(int j=0;j<i;++j){auto b=v;std::swap(b[i],b[j]);int d=c+i-j;
        if(!price.contains(b)||d<price.at(b)){price[b]=d;pq.emplace(d,b);}}}
 for(int k=1;k<=n+1;++k){
    std::queue<V> q;std::map<V,int> dist;for(auto p:all)if(cycle_max(p)<=k){dist[p]=0;q.push(p);}
    while(!q.empty()){auto p=q.front();q.pop();int d=dist.at(p);for(int i=0;i<n;++i)for(int j=0;j<i;++j){
        auto b=p;std::swap(b[i],b[j]);if(dist.emplace(b,d+1).second)q.push(b);}}
    for(auto p:all){auto w=bound_permutation_cycle_lengths(p,k);CHECK((int)w.size()==dist.at(p));for(auto [i,j]:w)std::swap(p[i],p[j]);CHECK(cycle_max(p)<=k);}
 }
 for(auto p:all){U c=0;auto a=distance_priced_swap_plan(p);CHECK(distance_priced_swap_cost(p)==(U)price.at(p));CHECK(a.size()<=(std::size_t)n);
    for(auto [i,j]:a){c+=std::abs(i-j);std::swap(p[i],p[j]);}CHECK(p==id);
    // Reconstruct the input from the plan and compare the Dijkstra answer.
    for(auto it=a.rbegin();it!=a.rend();++it){std::swap(p[it->first],p[it->second]);}CHECK(c==(U)price.at(p));}
 if(n>0){for(const auto& signs:words(n-1,3)){std::string s;for(int x:signs)s+=std::string("<>?")[x];
    auto p=least_descent_pattern(s);bool found=false;for(auto v:all){bool ok=true;for(int j=0;j<n-1;++j)if((s[j]=='<'&&v[j]>v[j+1])||(s[j]=='>'&&v[j]<v[j+1]))ok=false;
        if(ok){CHECK(v==p);found=true;break;}}CHECK(found);}}
}
void misc(int n){
 auto all=words(n,3);
 for(auto p:all){
    int opt=0;for(int i=0;i<std::max(n,1);++i)for(int j=0;j<=i;++j){auto b=p;if(n)std::swap(b[i],b[j]);int cnt=0,last=-1;for(int x:b){cnt=x==last?cnt+1:1;opt=std::max(opt,cnt);last=x;}}
    CHECK(opt==longest_equal_run_one_swap(p));
    auto sorted=p;std::sort(sorted.begin(),sorted.end());std::map<int,V> valid;
    do{int gap=n+1;V at(3,-n-1);for(int i=0;i<n;++i){gap=std::min(gap,i-at[sorted[i]]);at[sorted[i]]=i;}valid.emplace(gap,sorted);}while(std::next_permutation(sorted.begin(),sorted.end()));
    for(int k=0;k<=n+1;++k){auto z=space_equal_labels(p,k);CHECK(bool(z)==(valid.lower_bound(k)!=valid.end()));
        if(z){V seen(3,-n-2),b=*z;for(int i=0;i<n;++i){CHECK(i-seen[(*z)[i]]>=k);seen[(*z)[i]]=i;}std::sort(b.begin(),b.end());CHECK(b==sorted);}}
    if(n>4)continue;
    for(const auto& q:all){int wins=-1;bool ok=false;do{int score=0;bool no=true;for(int i=0;i<n;++i){score+=sorted[i]>q[i];no&=sorted[i]!=q[i];}wins=std::max(wins,score);ok|=no;}
        while(std::next_permutation(sorted.begin(),sorted.end()));
        auto av=avoid_forbidden_positions(p,q);CHECK(bool(av)==ok);if(av){V ind=*av;std::sort(ind.begin(),ind.end());CHECK(ind==identity(n));
            for(int i=0;i<n;++i)CHECK(p[(*av)[i]]!=q[i]);}
        auto w=advantage_permutation(p,q);int score=0;auto ind=w.source_order;for(int i=0;i<n;++i)score+=p[ind[i]]>q[i];
        std::sort(ind.begin(),ind.end());CHECK(ind==identity(n)&&score==wins&&w.wins==wins);}
 }
}
int main(){
 for(int n=0;n<=7;++n){block(n,2);}for(int n=0;n<=5;++n){block(n,3); }
 for(int n=0;n<=6;++n){cycles(n);}for(int n=0;n<=7;++n){misc(n);}
 CHECK(one_adjacent_block_interchange(V{0,1},V{1,0},0).status==BlockDecision::unknown);
 auto p=identity(200000),q=p;std::rotate(q.begin(),q.begin()+23456,q.end());
 auto cut=one_adjacent_block_interchange(p,q,1);CHECK(cut.status==BlockDecision::yes);
 q=p;std::swap_ranges(q.begin(),q.begin()+40000,q.end()-40000);CHECK(equal_length_block_exchange(p,q)->length==40000);
 CHECK(bound_permutation_cycle_lengths(p,1).empty());
 std::cout<<checks<<" checks passed\n";
}
