#include "daily/algorithm/DoubleJumpBinaryTraffic.hpp"
#include "daily/algorithm/GrowingComponentFloodPaint.hpp"
#include "daily/algorithm/IndivisibleWindowPrefix.hpp"
#include "daily/algorithm/IntervalTicketAllocation.hpp"
#include "daily/algorithm/MinimumSubsetWindowCoupons.hpp"
#include "daily/algorithm/OrderedKaryPileMerges.hpp"
#include "daily/algorithm/OrderedMidpointRefinement.hpp"
#include "daily/algorithm/PrefixMinSuffixMaxCollapse.hpp"
#include "daily/algorithm/ProperPalettePathDistance.hpp"
#include "daily/algorithm/SingleStrokePalette.hpp"
#include <cassert>
#include <climits>
#include <iostream>
#include <map>
#include <queue>
#include <random>
#include <set>
using V=std::vector<int>;using U=std::size_t;using namespace eez::daily;
static int power(int b,int n){int s=1;while(n--)s*=b;return s;}
static V dec(int x,int n,int b){V a(n);for(auto &v:a){v=x%b;x/=b;}return a;}
static int enc(const V&v,int b){int x=0;for(U i=v.size();i--;)x=x*b+v[i];return x;}
static long long checks;
template<class F>static V bfs(int a,int states,F edges){
    V d(states,-1);std::queue<int> q;d[a]=0;q.push(a);
    while(!q.empty()){auto x=q.front();q.pop();edges(x,[&](int y){if(d[y]<0){d[y]=d[x]+1;q.push(y);}});}return d;
}
static void coupons(){
    std::mt19937 rng(314);
    for(int it=0;it<4000;++it){
        int n=int(rng()%6),m=int(rng()%7);V p(n),q(n);for(auto &v:q)v=int(rng()%3);
        std::vector<SubsetWindowCoupon> windows;std::vector<IntervalTicketStock> stocks;
        std::vector<IndivisibleWindowGrant> grants;
        for(int j=0;j<m;++j){U l=rng()%(n+1),r=rng()%(n+1);if(r<l)std::swap(l,r);
            windows.push_back({l,r});stocks.push_back({l,r,int(rng()%3)});grants.push_back({l,r,int(rng()%4)});
        }
        int best=INT_MAX;
        for(int mask=0;mask<(1<<m);++mask){
            V cap(n);int num=0;for(int j=0;j<m;++j)if(mask>>j&1){
                auto [l,r]=windows[j];++num;for(U i=l;i<r;++i)++cap[i];
            }
            if(std::equal(q.begin(),q.end(),cap.begin(),[](int a,int b){return a<=b;}))best=std::min(best,num);
        }
        auto sel=minimum_subset_window_coupons(p,q,windows);assert((sel?int(sel->size()):INT_MAX)==best);
        if(sel){
            V cover(n),used(m);for(auto j:*sel){assert(j<U(m) && !used[j]++);auto [l,r]=windows[j];for(U i=l;i<r;++i)++cover[i];}
            for(int i=0;i<n;++i)assert(cover[i]>=q[i]);
        }
        std::set<V> seen{p};for(auto [l,r,c]:stocks)for(int h=0;h<c;++h){
            auto next=seen;for(auto v:seen)for(U i=l;i<r;++i)if(v[i]<q[i]){++v[i];next.insert(v);--v[i];}
            seen.swap(next);
        }
        auto tick=interval_ticket_allocation(p,q,stocks);assert(bool(tick)==seen.contains(q));
        if(tick){
            V v=p,used(m);for(auto [j,i,t]:*tick){auto [l,r,c]=stocks.at(j);(void)c;assert(l<=i && i<r && t>0);v[i]+=int(t);used[j]+=int(t);}
            for(int j=0;j<m;++j){assert(used[j]<=stocks[j].stock);}assert(v==q);
        }
        int prefix=-1;std::vector<std::set<int>> reach(n,std::set<int>{0});
        for(int t=0;t<=m;++t){
            bool ok=true;for(int j=0;j<n;++j)if(!reach[j].contains(q[j]))ok=false;
            if(ok){prefix=t;break;}if(t==m)break;
            auto [l,r,val]=grants[t];for(U i=l;i<r;++i){
                auto next=reach[i];for(auto x:reach[i])next.insert(x+val);reach[i].swap(next);
            }
        }
        auto pref=indivisible_window_prefix(p,q,grants);assert((pref?int(*pref):-1)==prefix);checks+=3;
    }
    // Cross both 64-bit boundaries and ensure a grant is never used twice.
    std::vector<IndivisibleWindowGrant> g{{0,1,63},{0,1,1},{0,1,65}};
    assert(indivisible_window_prefix(V{0},V{129},g)==3);
    assert(!indivisible_window_prefix(V{0},V{126},g));
}
static void moving(){
    for(int n=0;n<=9;++n)for(int a=0;a<(1<<n);++a){
        auto d=bfs(a,1<<n,[&](int x,auto go){for(int i=0;i+2<n;++i)if(((x>>i)&7)==3)go(x^(5<<i));});
        for(int b=0;b<(1<<n);++b){auto p=dec(a,n,2),q=dec(b,n,2);
            auto ans=double_jump_binary_traffic(p,q);assert(bool(ans)==(d[b]>=0));
            if(ans){
                int c=0;for(auto [rank,k]:*ans){
                    U m=0,i=0;while(i<p.size()){if(!p[i] && m++==rank)break;++i;}
                    for(U t=0;t<k;++t){assert(i>=2 && !p[i] && p[i-1] && p[i-2]);p[i]=1;p[i-2]=0;i-=2;++c;}
                }
                assert(p==q && c==d[b]);
            }++checks;
        }
    }
    const int len=9;
    auto coords=[](int m){V v;for(int i=0;i<len;++i)if(m>>i&1)v.push_back(i-4);return v;};
    for(int a=0;a<(1<<len);++a){
        auto d=bfs(a,1<<len,[&](int x,auto go){int last=-1;for(int i=0;i<len;++i)if(x>>i&1){
            if(last>=0 && (i+last)%2==0){go(x|(1<<((i+last)/2)));}last=i;
        }});
        auto p=coords(a);
        for(int b=0;b<(1<<len);++b){auto q=coords(b);auto ans=ordered_midpoint_refinement(p,q);assert((ans?int(ans->size()):-1)==d[b]);
            if(ans){std::set<int> live(p.begin(),p.end());for(auto [l,r,x]:*ans){
                auto f=live.find(l);assert(f!=live.end() && std::next(f)!=live.end() && *std::next(f)==r);
                assert(2*x==l+r && live.insert(x).second);
            }assert(V(live.begin(),live.end())==q);}++checks;
        }
    }
}
static void paints(){
    for(int n=0;n<=5;++n){
        const int states=power(4,n);V seen(states);std::function<void(V,int)> paint=[&](V a,int used){
            seen[enc(a,4)]=1;
            for(int c=1;c<4;++c)if(!(used>>c&1)){
                for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r){auto v=a;std::fill(v.begin()+l,v.begin()+r,c);paint(v,used|(1<<c));}
            }
        };
        paint(V(n),0);
        for(int b=0;b<states;++b){V q=dec(b,n,4);auto ans=single_stroke_palette(q);assert(bool(ans)==bool(seen[b]));
            if(ans){V v(n),used(4);for(auto [l,r,c]:*ans){assert(!used[c]++);std::fill(v.begin()+l,v.begin()+r,c);}assert(v==q);}++checks;
        }
        if(!n)continue;
        const int total=power(3,n);
        for(int a=0;a<total;++a){
            auto p=dec(a,n,3);V best(3,INT_MAX);
            auto fillrun=[](V &v,int seed,int color){
                int l=seed,r=seed;while(l && v[l-1]==v[seed])--l;while(r+1<int(v.size()) && v[r+1]==v[seed])++r;
                std::fill(v.begin()+l,v.begin()+r+1,color);
            };
            for(int seed=0;seed<n;++seed){
                auto d=bfs(a,total,[&](int x,auto go){auto u=dec(x,n,3);for(int c=0;c<3;++c){auto v=u;fillrun(v,seed,c);go(enc(v,3));}});
                for(int c=0;c<3;++c)best[c]=std::min(best[c],d[enc(V(n,c),3)]);
            }
            for(int c=0;c<3;++c){auto x=growing_component_flood_paint(p,c);assert(int(x.colors.size())==best[c]);
                auto v=p;for(int col:x.colors)fillrun(v,int(x.seed),col);assert(v==V(n,c));++checks;}
        }
    }
}
static void extremes_and_merges(){
    for(int n=0;n<=6;++n)for(int a=0;a<power(3,n);++a){
        auto p=dec(a,n,3);std::map<V,int> dist;std::queue<V> seen;dist[p]=0;seen.push(p);
        while(!seen.empty()){
            auto u=seen.front();seen.pop();for(U k=2;k<=u.size();++k)for(bool pref:{false,true}){
                auto v=u;auto l=pref?v.begin():v.end()-int(k);
                auto score=pref?*std::min_element(l,l+k):*std::max_element(l,l+k);
                auto it=v.erase(l,l+k);v.insert(it,score);if(!dist.contains(v)){dist[v]=dist[u]+1;seen.push(v);}
            }
        }
        for(int t=0;t<3;++t){auto q=V{t};auto s=prefix_min_suffix_max_collapse(p,t);assert((s?int(s->size()):-1)==(dist.contains(q)?dist[q]:-1));
            if(s){auto v=p;for(auto [pref,k]:*s){assert(k>1 && k<=v.size());auto l=pref?v.begin():v.end()-int(k);
                const int c=pref?*std::min_element(l,l+k):*std::max_element(l,l+k);
                auto it=v.erase(l,l+k);v.insert(it,c);
            }assert(v==q);}++checks;
        }
        for(auto &v:p)++v;
        for(int k=2;k<=4;++k){
            std::map<V,int> opt;std::vector<std::set<V>> by_len(n+1);opt[p]=0;by_len[n].insert(p);
            for(int len=n;len>=k;--len)for(const auto& u:by_len[len]){
                for(int i=0;i+k<=len;++i){
                    auto v=u;int sum=std::accumulate(v.begin()+i,v.begin()+i+k,0);v.erase(v.begin()+i+1,v.begin()+i+k);v[i]=sum;
                    auto c=opt.at(u)+sum;if(!opt.contains(v) || c<opt[v]){opt[v]=c;by_len[v.size()].insert(v);}
                }
            }
            std::vector<V> goals;for(const auto& [v,c]:opt){(void)c;goals.push_back(v);}goals.push_back({2});goals.push_back({3,1});
            for(auto& q:goals){auto s=ordered_kary_pile_merges(p,q,U(k));assert((s?s->cost:-1)==(opt.contains(q)?opt[q]:-1));
                if(s){
                    std::map<U,std::pair<U,int>> live;for(U i=0;i<p.size();++i)live[i]={i+1,p[i]};int cost=0;
                    for(auto [l,r]:s->merges){U end=l;int sum=0;for(int j=0;j<k;++j){
                        auto next=live.at(end);live.erase(end);end=next.first;sum+=next.second;
                    }assert(end==r);cost+=sum;live[l]={end,sum};}
                    V v;for(auto [l,cell]:live){(void)l;v.push_back(cell.second);}assert(q==v && cost==s->cost);
                }++checks;
            }
        }
    }
}
static void path(){
    for(int n=0;n<=4;++n)for(int m=2;m<=5;++m){
        const auto s=power(m,n);auto valid=[](const V&a){return std::adjacent_find(a.begin(),a.end())==a.end();};
        for(int a=0;a<s;++a){auto p=dec(a,n,m);if(!valid(p))continue;
            auto d=bfs(a,s,[&](int x,auto go){auto u=dec(x,n,m);for(int i=0;i<n;++i)for(int j:{1,m-1}){
                auto v=u;v[i]=(v[i]+j)%m;if(valid(v))go(enc(v,m));
            }});
            for(int b=0;b<s;++b){auto q=dec(b,n,m);if(!valid(q))continue;auto res=proper_palette_path_distance(p,q,m);
                assert((res?*res:-1)==d[b]);++checks;}
        }
    }
}
int main(){
    coupons();moving();paints();extremes_and_merges();path();
    assert(!proper_palette_path_distance(V{0,0},V{1,2},3));
    assert(!single_stroke_palette(V{1,0,1}));
    assert(!ordered_midpoint_refinement(V{1,1},V{1,1}));
    assert(!indivisible_window_prefix(V{2},V{1},{}));
    assert(!ordered_kary_pile_merges(V{3},V{3},1));
    assert(!interval_ticket_allocation(V{0},V{1},std::vector<IntervalTicketStock>{{0,1,-1}}));
    std::cout<<checks<<" independent reference or witness checks passed\n";
}
