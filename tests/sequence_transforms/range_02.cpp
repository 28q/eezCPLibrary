#include "daily/algorithm/BalancedPrefixComplement.hpp"
#include "daily/algorithm/EqualLevelNeighborMerges.hpp"
#include "daily/algorithm/ExactKPositionFlips.hpp"
#include "daily/algorithm/GlobalDoublePointIncrements.hpp"
#include "daily/algorithm/MexPointPermutationRepair.hpp"
#include "daily/algorithm/NeighborGcdConsensus.hpp"
#include "daily/algorithm/RangeMinimumErasure.hpp"
#include "daily/algorithm/ScheduledMinorityRewrites.hpp"
#include "daily/algorithm/SeparatedParallelIncrements.hpp"
#include "daily/algorithm/SignedLeftDonorPlan.hpp"
#include <bit>
#include <cassert>
#include <climits>
#include <cstdint>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <set>
using namespace eez::daily;
using V=std::vector<int>;
using U=std::size_t;
static long long checked;
static int power(int b,int e){int x=1;while(e--)x*=b;return x;}
static V dec(int x,int n,int b=2){V v(n);for(int &a:v){a=x%b;x/=b;}return v;}
static int enc(const V&v,int b){int x=0;for(U i=v.size();i--;)x=x*b+v[i];return x;}
template<class F>static V bfs(int a,int states,F f){
    V dist(states,-1);std::queue<int> q;dist[a]=0;q.push(a);
    while(!q.empty()){auto x=q.front();q.pop();f(x,[&](int y){if(dist[y]<0){dist[y]=dist[x]+1;q.push(y);}});}return dist;
}
static void flips(){
    for(int n=0;n<=9;++n)for(int k=0;k<=n;++k){
        V choices;for(int m=0;m<(1<<n);++m)if(std::popcount(unsigned(m))==k)choices.push_back(m);
        auto d=bfs(0,1<<n,[&](int x,auto go){for(int m:choices)go(x^m);});
        for(int b=0;b<(1<<n);++b){auto ans=exact_k_position_flip_distance(V(n),dec(b,n),U(k));assert((ans?*ans:-1)==d[b]);++checked;}
    }
    for(int n=0;n<=7;++n)for(int a=0;a<(1<<n);++a){
        auto d=bfs(a,1<<n,[&](int x,auto go){for(int t=1;t<=n;++t){
            const int m=(1<<t)-1;if(2*std::popcount(unsigned(x&m))==t)go(x^m);}});
        for(int b=0;b<(1<<n);++b){
            auto s=balanced_prefix_complement(dec(a,n),dec(b,n));assert((s?int(s->size()):-1)==d[b]);
            if(s){int x=a;for(auto t:*s){const int m=(1<<t)-1;assert(U(2*std::popcount(unsigned(x&m)))==t);x^=m;}assert(x==b);}++checked;
        }
    }
}
static void minority(){
    std::mt19937 rng(431);
    for(int it=0;it<6000;++it){
        const int n=1+int(rng()%7),m=int(rng()%8),a=int(rng()%(1<<n));
        std::vector<BinaryRewriteInterval>w;for(int j=0;j<m;++j){
            U l=rng()%n,r=l+1+rng()%(n-l);w.push_back({l,r});
        }
        std::set<int> seen{a};
        for(auto [l,r]:w){
            std::set<int> next;const int mask=((1<<(r-l))-1)<<l;
            for(int x:seen){
                if((x&mask)!=0 && (x&mask)!=mask)continue;
                for(int s=mask;;s=(s-1)&mask){
                    if(U(2*std::popcount(unsigned(s)))<r-l)next.insert(x^s);
                    if(!s)break;
                }
            }
            next.swap(seen);
        }
        for(int b=0;b<(1<<n);++b){
            auto ans=scheduled_minority_rewrites(dec(a,n),dec(b,n),w);assert(bool(ans)==seen.contains(b));
            if(ans){
                int x=b;for(U t=w.size();t--;){
                    auto [l,r]=w[t];const int mask=((1<<(r-l))-1)<<l;int old=ans->at(t)?mask:0;
                    assert(U(2*std::popcount(unsigned((x^old)&mask)))<r-l);x=(x&~mask)|old;
                }assert(x==a);
            }
            ++checked;
        }
    }
}
static void donor(){
    for(int n=0;n<=4;++n){
        int states=power(3,n);for(int a=0;a<states;++a){
            auto src=dec(a,n,3);for(auto& x:src)--x;
            auto d=bfs(a,states,[&](int ix,auto go){
                auto u=dec(ix,n,3);for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){
                    int s=u[i]-1;if(!s || u[j]+s<0 || u[j]+s>2)continue;
                    auto v=u;v[j]+=s;go(enc(v,3));
                }
            });
            for(int b=0;b<states;++b){
                auto dst=dec(b,n,3);for(auto& x:dst)--x;
                auto ans=signed_left_donor_plan(src,dst);assert(bool(ans)==(d[b]>=0));
                if(ans){
                    V u=src;int c=0;for(auto [i,j,s,t]:*ans){assert(i<j && u[i]==s && t>0);u[j]+=s*t;c+=t;}
                    assert(c==d[b] && u==dst);
                }
                ++checked;
            }
        }
    }
}
static void numeric(){
    for(int n=0;n<=4;++n){
        const int states=power(3,n);
        for(int k=1;k<=n+2;++k){
            auto d=bfs(0,states,[&](int x,auto go){
                auto u=dec(x,n,3);for(int m=1;m<(1<<n);++m){
                    auto v=u;int last=-k;bool ok=true;
                    for(int i=0;i<n;++i)if(m>>i&1){if(++v[i]>2 || i-last<k){ok=false;break;}last=i;}
                    if(ok)go(enc(v,3));
                }
            });
            for(int b=0;b<states;++b){
                auto dst=dec(b,n,3);auto ans=separated_parallel_increments(V(n),dst,k);
                assert(ans && ans->rounds==d[b]);V u(n);
                for(int r=0;r<ans->rounds;++r){
                    int last=-k;for(int i=0;i<n;++i){
                        auto [s,len]=ans->per_index[i];
                        if((r+ans->rounds-s)%ans->rounds<len){assert(i-last>=k);++u[i];last=i;}
                    }
                }
                assert(u==dst);++checked;
            }
        }
        for(int a=0;a<states;++a){
            const auto src=dec(a,n,3);
            auto d=bfs(a,states,[&](int x,auto go){
                auto u=dec(x,n,3),v=u;bool ok=true;
                for(auto& t:v){t*=2;if(t>2)ok=false;}if(ok)go(enc(v,3));
                for(int i=0;i<n;++i)if(u[i]<2){v=u;++v[i];go(enc(v,3));}
            });
            for(int b=0;b<states;++b){
                const auto dst=dec(b,n,3);auto ans=global_double_point_increments(src,dst);
                assert((ans?ans->moves:-1)==d[b]);if(ans){
                    V u=src;std::int64_t ops=0;for(U s=0;s<ans->counts.size();++s){
                        if(s){for(auto& t:u)t*=2;++ops;}
                        for(int i=0;i<n;++i){u[i]+=int(ans->counts[s][i]);ops+=ans->counts[s][i];}
                    }assert(u==dst && ops==ans->moves);
                }++checked;
            }
        }
    }
}
static void erase(){
    for(int n=0;n<=5;++n){
        const int states=power(4,n);
        for(int a=0;a<states;++a){
            auto p=dec(a,n,4);
            auto d=bfs(a,states,[&](int x,auto go){auto u=dec(x,n,4);
                for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r){
                    int m=*std::min_element(u.begin()+l,u.begin()+r);auto v=u;
                    for(int i=l;i<r;++i)if(v[i]==m)v[i]=0;
                    go(enc(v,4));
                }
            });
            for(int mask=0;mask<(1<<n);++mask){
                V q=p;for(int i=0;i<n;++i)if(mask>>i&1)q[i]=0;
                auto ans=range_minimum_erasure(p,q);assert((ans?int(ans->size()):-1)==d[enc(q,4)]);
                if(ans){V v=p;for(auto [l,r,m]:*ans){
                    assert(l<r && r<=v.size() && *std::min_element(v.begin()+l,v.begin()+r)==m);
                    for(U i=l;i<r;++i)if(v[i]==m)v[i]=0;
                }assert(v==q);}++checked;
            }
        }
    }
}
static void consensus(){
    for(int n=1;n<=4;++n){
        const int states=power(5,n);
        for(int a=0;a<states;++a){
            V p=dec(a,n,5);for(auto& v:p)++v;
            auto d=bfs(a,states,[&](int x,auto go){auto u=dec(x,n,5);
                for(int i=0;i+1<n;++i)for(int j=i;j<=i+1;++j){
                    auto v=u;v[j]=std::gcd(v[i]+1,v[i+1]+1)-1;go(enc(v,5));
                }
            });
            for(int t=1;t<=5;++t){
                auto ans=neighbor_gcd_consensus(p,t);assert((ans?int(ans->size()):-1)==d[enc(V(n,t-1),5)]);
                if(ans){V v=p;for(auto [i,j]:*ans){assert(i+1==j || j+1==i);v[i]=std::gcd(v[i],v[j]);}assert(v==V(n,t));}++checked;
            }
        }
    }
}
static void merges(){
    for(int n=0;n<=6;++n){
        for(int a=0;a<power(3,n);++a){
            const auto p=dec(a,n,3);std::set<V> seen{p};std::queue<V> w;w.push(p);
            while(!w.empty()){
                auto u=w.front();w.pop();for(U i=0;i+1<u.size();++i){
                    if(u[i]!=u[i+1])continue;
                    V v=u;++v[i];v.erase(v.begin()+int(i+1));if(seen.insert(v).second)w.push(v);
                }
            }
            std::vector<V> targets(seen.begin(),seen.end());
            for(int m=0;m<=std::min(n,3);++m)for(int b=0;b<power(5,m);++b)targets.push_back(dec(b,m,5));
            for(auto& q:targets){
                auto ans=equal_level_neighbor_merges(p,q);assert(bool(ans)==seen.contains(q));
                if(ans){
                    std::map<std::pair<U,U>,int> parts;for(U i=0;i<p.size();++i)parts[{i,i+1}]=p[i];
                    for(auto [l,m,r,h]:*ans){
                        assert((parts.at({l,m})==h-1 && parts.at({m,r})==h-1));
                        parts.erase({l,m});parts.erase({m,r});parts[{l,r}]=h;
                    }
                    V out;for(auto [interval,h]:parts){(void)interval;out.push_back(h);}assert(out==q);
                }
                ++checked;
            }
        }
    }
}
static void mex(){
    for(int n=0;n<=4;++n)for(int a=0;a<power(n+1,n);++a){
        V p=dec(a,n,n+1),q(n);std::iota(q.begin(),q.end(),0);
        do{
            auto ans=mex_point_permutation_repair(p,q);assert(ans && ans->size()<=2*p.size());
            V v=p;for(auto [i,x]:*ans){
                int m=0;while(std::find(v.begin(),v.end(),m)!=v.end())++m;
                assert(m==x && i<v.size());v[i]=m;
            }
            assert(v==q);++checked;
        }while(std::next_permutation(q.begin(),q.end()));
    }
}
int main(){
    // Published LeetCode examples: 2654 and 3542.
    assert(neighbor_gcd_consensus(V{2,6,3,4},1)->size()==4);
    assert(!neighbor_gcd_consensus(V{2,10,6,14},1));
    assert(range_minimum_erasure(V{3,1,2,1},V(4))->size()==3);
    flips();minority();donor();numeric();erase();consensus();merges();mex();
    assert(!balanced_prefix_complement(V{2},V{0}));
    assert(!signed_left_donor_plan(V{2,0},V{1,1}));
    assert(!exact_k_position_flip_distance(V{0},V{0},2));
    assert(!separated_parallel_increments(V{0},V{0},0));
    assert(global_double_point_increments(V{0},V{INT_MAX})->moves==61);
    assert(!range_minimum_erasure(V{4},V{3}));
    assert(!neighbor_gcd_consensus(V{0},1));
    assert(equal_level_neighbor_merges(V{INT_MIN,INT_MIN},V{INT_MIN+1})->size()==1);
    assert(!equal_level_neighbor_merges(V{INT_MAX,INT_MAX},V{INT_MAX}));
    assert(!mex_point_permutation_repair(V{1,0},V{0,0}));
    assert(!scheduled_minority_rewrites(V{0},V{0},std::vector<BinaryRewriteInterval>{{0,2}}));
    bool threw=false;try{(void)equal_level_neighbor_merges(V{1,1},V{2},0);}catch(const std::length_error&){threw=true;}assert(threw);
    std::cout<<checked<<" exact oracle / constructive checks passed\n";
}
