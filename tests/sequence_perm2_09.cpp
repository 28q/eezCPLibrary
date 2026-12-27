#include "../daily/algorithm/PermutationOrderExpectation.hpp"
#include "../daily/algorithm/PermutationTwoTrackProcesses.hpp"
#include "../daily/algorithm/PermutationImplicitOrderQueries.hpp"
#include "../daily/algorithm/PermutationValueSortingObjectives.hpp"
#include <cstdlib>
#include <iostream>
#include <map>
#include <random>
#include <set>
#include <tuple>
using namespace eez::daily::arrangement;
using V=std::vector<int>;using U=std::uint64_t;using I=std::int64_t;
static U checks=0;
#define CHECK(x) do{++checks;if(!(x)){std::cerr<<"failed line "<<__LINE__<<": "<<#x<<'\n';std::abort();}}while(false)
static V id(int n){V a(n);std::iota(a.begin(),a.end(),0);return a;}
static I inv(const V&a){I v=0;for(int i=0;i<int(a.size());++i)for(int j=i+1;j<int(a.size());++j)v+=a[i]>a[j];return v;}
static bool strict64(const std::vector<I>& a){for(int i=1;i<int(a.size());++i)if(a[i]<=a[i-1])return false;return true;}
static bool blocks(const V& a){std::set<int> seen;int old=-1;for(int x:a)if(x!=old){if(!seen.insert(x).second)return false;old=x;}return true;}
static int tail_oracle(V a){std::map<V,int>dist{{a,0}};std::queue<V>q;q.push(a);while(!q.empty()){V x=q.front();q.pop();int d=dist[x];if(blocks(x))return d;for(int i=0;i<int(x.size());++i){V y=x;std::rotate(y.begin()+i,y.begin()+i+1,y.end());if(dist.emplace(y,d+1).second)q.push(y);}}std::abort();}
static void fix(V& a,int i){auto it=std::find(a.begin(),a.end(),i);std::iter_swap(a.begin()+i,it);}
static I weighted(const V&p,const V&a){int n=int(p.size());I ret=0;for(int i=0;i<n;++i){I v=0;for(int j=i+1;j<n;++j){v+=a[j-1];if(p[i]>p[j])ret+=v;}}return ret;}
static bool difference_oracle(V a){
    std::queue<V>q;q.push(a);std::set<V>seen{a};int n=int(a.size());
    while(!q.empty()){auto b=q.front();q.pop();if(std::is_sorted(b.begin(),b.end()))return true;
        for(int x=0;x<n;++x)for(int y=x+1;y<n;++y)for(int z=y+1;z<n;++z){auto c=b;c[x]=b[y]-b[z];if(seen.insert(c).second)q.push(c);}
    }return false;
}
static int mult_oracle(const V&a,int limit){
    std::vector<I> x(a.begin(),a.end());if(strict64(x))return 0;int n=int(a.size());
    std::set<std::vector<I>> seen{x},cur{x};
    for(int d=1;d<=limit;++d){std::set<std::vector<I>> next;
        for(auto& b:cur)for(int l=0;l<n;++l)for(int r=l;r<n;++r)for(int f:{-4,-3,-2,-1,0,2,3,4}){
            auto c=b;for(int i=l;i<=r;++i)c[i]*=f;if(strict64(c))return d;
            if(seen.insert(c).second)next.insert(c);
        }
        cur=std::move(next);
    }return limit+1;
}
static U binary_oracle(const V&a,U c){
    using State=std::pair<U,V>;std::priority_queue<State,std::vector<State>,std::greater<State>>q;std::map<V,U>d{{a,0}};q.emplace(0,a);
    while(!q.empty()){auto [w,x]=q.top();q.pop();if(d[x]!=w)continue;if(std::is_sorted(x.begin(),x.end()))return w;
        auto relax=[&](V y,U cost){auto it=d.find(y);if(it==d.end()||cost<it->second){d[y]=cost;q.emplace(cost,y);}};
        for(int i=0;i<int(x.size());++i){V y=x;y.erase(y.begin()+i);relax(std::move(y),w+c+1);
            if(i+1<int(x.size())){y=x;std::swap(y[i],y[i+1]);relax(std::move(y),w+c);}
        }
    }std::abort();
}
static int reflection_oracle(const V&a){
    std::set<V> seen{a};std::queue<V>q;q.push(a);int ans=1000,n=int(a.size());
    while(!q.empty()){auto x=q.front();q.pop();if(x[0]>0&&std::is_sorted(x.begin(),x.end()))ans=std::min(ans,x.back());
        for(int i=0;i<n;++i)for(int side=0;side<2;++side){auto y=x;for(int j=0;j<n;++j)if((side&&j>i)||(!side&&j<i))y[j]=2*x[i]-x[j];
            if(*std::min_element(y.begin(),y.end())>=-30&&*std::max_element(y.begin(),y.end())<=30&&seen.insert(y).second)q.push(y);}
    }return ans;
}
static bool dec_game(V a,std::map<V,bool>& memo){if(!a[0])return false;auto it=memo.find(a);if(it!=memo.end())return it->second;bool win=false;V b=a;--b[0];for(int i=1;i<int(a.size());++i){std::swap(b[0],b[i]);win|=!dec_game(b,memo);std::swap(b[0],b[i]);}return memo[a]=win;}
int main(){
    std::mt19937 rng(73121);
    for(int n=1;n<=7;++n){
        std::vector<std::vector<U>> expect(n,std::vector<U>(n));auto p=id(n);do{
            I best=100000;for(int mask=0;mask<(1<<n);++mask){V a(n);for(int i=0;i<n;++i)a[i]=(p[i]+1)*(mask>>i&1?-1:1);best=std::min(best,inv(a));}
            for(int k=0;k<n;++k)expect[k][p[k]]+=best;
        }while(std::next_permutation(p.begin(),p.end()));
        for(int k=0;k<n;++k){auto got=sum_min_signed_inversions_by_fixed_label(n,k);for(int x=0;x<n;++x)CHECK(got[x]==expect[k][x]%998244353);}
    }
    for(int n=0;n<=7;++n){V a(n,1);do{
        int best=0;for(int k=1;k<=3;++k){V pos;for(int i=0;i<n;++i)if(a[i]<=k)pos.push_back(i);if(int(pos.size())!=2*k)continue;
            for(int mask=0;mask<(1<<(2*k));++mask){V x,y;for(int j=0;j<2*k;++j)(mask>>j&1?x:y).push_back(a[pos[j]]);
                auto sorted=x;std::sort(sorted.begin(),sorted.end());auto p=id(k);for(int&v:p)++v;if(x==y&&sorted==p)best=k;
            }
        }
        auto r=longest_initial_label_double_permutation(a);CHECK(r.length==best);V x,y;for(int i=0;i<n;++i){if(r.color[i]==1)x.push_back(a[i]);if(r.color[i]==2)y.push_back(a[i]);if(!r.color[i])CHECK(a[i]>best);}
        CHECK(x==y);std::sort(x.begin(),x.end());V wanted=id(best);for(int&v:wanted)++v;CHECK(x==wanted);
        if(n<=6)CHECK(min_single_tail_moves_to_color_blocks(a)==tail_oracle(a));
        int i=0;for(;i<n&&a[i]==3;++i)a[i]=1;if(i==n)break;++a[i];
    }while(true);}
    for(int n=0;n<=8;++n){auto p=id(n);do{
        V mis(n),normal(n),wanted;for(int i=0;i<n;++i){bool any=false;for(int j=0;j<i;++j)if(p[j]<p[i]){any=true;mis[i]|=!mis[j];}if(!any)mis[i]=1;if(!mis[i])wanted.push_back(i);}
        CHECK(lucky_misere_left_smaller_positions(p)==wanted);
        std::function<bool(int)> game=[&](int i){for(int j=0;j<n;++j)if(p[j]>p[i]&&std::abs(i-j)%(p[i]+1)==0&&!game(j))return true;return false;};
        auto r=permutation_value_multiple_jump_wins(p);for(int i=0;i<n;++i)CHECK(bool(r[i])==game(i));
    }while(std::next_permutation(p.begin(),p.end()));}
    for(int n=0;n<=9;++n)for(int tr=0;tr<400;++tr){V a=id(n),b=a;std::shuffle(a.begin(),a.end(),rng);std::shuffle(b.begin(),b.end(),rng);
        int best=n;for(int mask=0;mask<(1<<n);++mask){if(std::popcount(unsigned(mask))>=best)continue;V x=a,y=b;for(int i=0;i<n;++i)if(mask>>i&1){fix(x,i);fix(y,i);}
            if(x==id(n)&&y==id(n))best=std::popcount(unsigned(mask));
        }
        auto r=minimum_synchronous_two_permutation_fixes(a,b);CHECK(int(r.size())==best);for(int i:r){fix(a,i);fix(b,i);}CHECK(a==id(n)&&b==id(n));
    }
    for(int n=1;n<=6;++n)for(int s=0;s<=n;++s){auto a=id(n);std::shuffle(a.begin(),a.end(),rng);std::set<V> cur{a};
        for(int i=0;i<n;++i){std::set<V>next;for(auto& b:cur)for(int x=i;x<std::min(n,i+s+1);++x)for(int y=x;y<std::min(n,i+s+1);++y){V c=b;std::iter_swap(std::find(c.begin(),c.end(),x),std::find(c.begin(),c.end(),y));next.insert(c);}cur.swap(next);}
        for(int t=0;t<500;++t){V b=id(n);std::shuffle(b.begin(),b.end(),rng);for(int& x:b)if(rng()%2)x=-1;unsigned want=0;for(auto& v:cur){bool ok=true;for(int i=0;i<n;++i)ok&=(b[i]==-1||v[i]==b[i]);want+=ok;}CHECK(count_expiring_label_swap_targets(a,b,s)==want);}
    }
    for(int k=1;k<=7;++k)for(int n=k;n<2*k;++n){V a=id(k);for(int i=k-2;i>=2*k-n-1;--i)a.push_back(i);auto p=id(k);V best;
        do{V b=a;for(int&x:b)x=p[x];if(inv(b)<=inv(a))best=std::max(best,p);}while(std::next_permutation(p.begin(),p.end()));
        CHECK(lex_max_mountain_relabel(n,k)==best);
    }
    for(int n=1;n<=8;++n){LexPermutationAdvanceRangeSum q(n);auto p=id(n);U rank=0;do{
        CHECK(q.rank()==rank);for(int i=0;i<n;++i)CHECK(q.at(i)==p[i]);int l=rng()%n,r=l+1+rng()%(n-l);CHECK(q.sum(l,r)==std::accumulate(p.begin()+l,p.begin()+r,I(0)));++rank;
        if(!std::next_permutation(p.begin(),p.end()))break;
        q.advance(1);
    }while(true);}
    {LexPermutationAdvanceRangeSum q(100000000);q.advance(std::numeric_limits<U>::max());CHECK(q.at(99999978)==99999978);CHECK(q.sum(0,100000000)==4999999950000000LL);}
    for(int b=0;b<=8;++b){int n=1<<b;V a(n);for(int& x:a)x=int(rng()%100)-50;XorIndexRangeSum q(a);
        for(int tr=0;tr<4000;++tr){int type=rng()%4,i=rng()%n;if(type==0){int x=int(rng()%20000)-10000;a[i]=x;q.set(i,x);}
            if(type==1){int k=rng()%(b+1);q.reverse_blocks(k);int m=1<<k;for(int j=0;j<n;j+=m)std::reverse(a.begin()+j,a.begin()+j+m);}
            if(type==2&&b){int k=rng()%b;q.swap_halves(k);for(int j=0;j<n;++j)if(!(j&(1<<k)))std::swap(a[j],a[j^(1<<k)]);}
            int r=i+1+rng()%(n-i);CHECK(q.sum(i,r)==std::accumulate(a.begin()+i,a.begin()+r,I(0)));
        }
    }
    for(int n=1;n<=7;++n)for(int tr=0;tr<50;++tr){V a(n);for(int&x:a)x=int(rng()%11)-5;I best=std::numeric_limits<I>::min();auto p=id(n);do{best=std::max(best,weighted(p,a));}while(std::next_permutation(p.begin(),p.end()));
        p=maximum_prefix_difference_weighted_inversion_permutation(a);detail::permutation(p);CHECK(weighted(p,a)==best);
    }
    for(int n=1;n<=8;++n){std::map<std::pair<V,V>,int> count;auto p=id(n);do{V x,y;int high=-1;for(int i=0;i<n;++i)if(p[i]>high){high=p[i];x.push_back(i);}high=-1;for(int i=n-1;i>=0;--i)if(p[i]>high){high=p[i];y.push_back(i);}std::reverse(y.begin(),y.end());++count[{x,y}];}while(std::next_permutation(p.begin(),p.end()));
        for(int a=0;a<(1<<n);++a)for(int b=0;b<(1<<n);++b){V x,y;for(int i=0;i<n;++i){if(a>>i&1)x.push_back(i);if(b>>i&1)y.push_back(i);}CHECK(count_permutations_with_record_position_lists(n,x,y)==unsigned(count[{x,y}]));}
    }
    for(int n=2;n<=200;++n)for(int k=2;k<=n;k+=2){auto p=even_window_balanced_permutation(n,k);detail::permutation(p);I s=std::accumulate(p.begin(),p.begin()+k,I(0)),lo=s,hi=s;
        for(int i=k;i<n;++i){s+=p[i]-p[i-k];lo=std::min(lo,s);hi=std::max(hi,s);}CHECK(hi-lo<=1);}
    // Independent exact shortest path range-sort fees for every N<=6 permutation;
    // the sum includes every subarray, normalized to its relative ranks.
    for(int n=1;n<=7;++n){std::map<V,I> single;auto p=id(n);do{
        std::map<V,I>d{{p,0}};using State=std::pair<I,V>;std::priority_queue<State,std::vector<State>,std::greater<State>>q;q.emplace(0,p);
        while(!q.empty()){auto [w,x]=q.top();q.pop();if(d[x]!=w)continue;if(std::is_sorted(x.begin(),x.end())){single[p]=w;break;}
            for(int l=0;l<n;++l)for(int r=l+1;r<n;++r){auto y=x;std::sort(y.begin()+l,y.begin()+r+1);if(y==x)continue;I cost=w+r-l;auto it=d.find(y);if(it==d.end()||cost<it->second){d[y]=cost;q.emplace(cost,y);}}
        }
        if(n==7)break;
    }while(std::next_permutation(p.begin(),p.end()));
        if(n==7)break;
        for(auto&[v,w]:single){(void)w;I expected=0;for(int l=0;l<n;++l)for(int r=l;r<n;++r){V x(v.begin()+l,v.begin()+r+1);auto sorted=x;std::sort(sorted.begin(),sorted.end());for(int&z:x)z=int(std::lower_bound(sorted.begin(),sorted.end(),z)-sorted.begin());
                // every mismatch boundary in normalized subarray via exact brute assignments of cuts
                int m=int(x.size()),best=m;for(int mask=0;mask<(1<<(m-1));++mask){V y=x;int start=0;for(int j=0;j<m;++j)if(j==m-1||(mask>>j&1)){std::sort(y.begin()+start,y.begin()+j+1);start=j+1;}if(std::is_sorted(y.begin(),y.end()))best=std::min(best,m-1-int(std::popcount(unsigned(mask))));}if(l==0&&r==n-1)CHECK(best==w);expected+=best;
            }CHECK(sum_all_subarray_span_sort_costs(v)==U(expected));}
    }
    for(int n=1;n<=4;++n){V a(n,1);do{CHECK(minimum_positive_reflection_sort_tail(a)==reflection_oracle(a));int i=0;for(;i<n&&a[i]==4;++i)a[i]=1;if(i==n)break;++a[i];}while(true);}
    constexpr U mod=1000000007;
    auto power=[&](U a,U k){U r=1;for(;k;k>>=1,a=a*a%mod)if(k&1)r=r*a%mod;return r;};
    for(int tr=0;tr<500;++tr){int n=rng()%8;I initial=int(rng()%101)-50;std::vector<std::pair<char,I>> a(n);std::vector<U> inverse(n);
        for(int i=0;i<n;++i){auto& [op,y]=a[i];op="+-x/"[rng()%4];y=1+rng()%25;inverse[i]=power(U(y),mod-2);}
        auto p=id(n);U sum=0,count=0;do{U x=(initial+I(mod))%mod;for(int i:p){auto[op,v]=a[i];if(op=='+')x=(x+v)%mod;if(op=='-')x=(x+mod-v)%mod;if(op=='x')x=x*v%mod;if(op=='/')x=x*inverse[i]%mod;}sum=(sum+x)%mod;++count;}while(std::next_permutation(p.begin(),p.end()));
        CHECK(expected_uniform_affine_operation_order(initial,a)==sum*power(count,mod-2)%mod);
    }
    for(int n=0;n<=60;++n)for(int tr=0;tr<100;++tr){V a(n);for(int& x:a)x=int(rng()%100)-50;auto b=arrange_nondecreasing_neighbor_gaps(a);int gap=0;for(int i=1;i<n;++i){int d=std::abs(b[i]-b[i-1]);CHECK(d>=gap);gap=d;}std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());CHECK(a==b);}
    for(int n=1;n<=600;++n){auto p=id(n);for(int&x:p)++x;std::sort(p.begin(),p.end(),[](int x,int y){return std::pair(std::countr_zero(unsigned(x)),x)<std::pair(std::countr_zero(unsigned(y)),y);});for(int i=0;i<n;++i)CHECK(kth_label_by_two_adic_order(n,i+1)==U(p[i]));}
    CHECK(kth_label_by_two_adic_order(std::numeric_limits<U>::max(),std::numeric_limits<U>::max())==U(1)<<63);
    for(int tr=0;tr<800;++tr){int n=1+rng()%8,k=rng()%12;V p=id(n),a(n);std::shuffle(p.begin(),p.end(),rng);for(int& x:a)x=int(rng()%21)-10;
        std::vector<I> dp(n),next(n);for(int t=0;t<k;++t){for(int i=0;i<n;++i)next[i]=a[i]+std::max(dp[i],dp[p[i]]);dp.swap(next);}
        for(int i=0;i<n;++i){auto z=maximum_stay_or_cycle_reward(p,a,i,k);CHECK(z.score==dp[i]);I score=0;int v=i;for(int t=0;t<k;++t){score+=a[v];if(t<z.advance_steps)v=p[v];}CHECK(score==z.score);}
    }
    for(int n=1;n<=9;++n){auto p=id(n);I best=0;do{I sum=0,m=0;for(int i=0;i<n;++i){I v=(i+1)*(p[i]+1);sum+=v;m=std::max(m,v);}best=std::max(best,sum-m);}while(std::next_permutation(p.begin(),p.end()));auto z=maximize_dot_product_minus_maximum_term(n);CHECK(z.score==best);detail::permutation(z.permutation);}
    for(int tr=0;tr<4000;++tr){int n=1+rng()%8;std::vector<std::vector<std::pair<int,int>>> e(n);
        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(rng()%2)e[i].emplace_back(j,rng()%2);
        for(auto& l:e)std::shuffle(l.begin(),l.end(),rng);
        std::function<V(int)> dfs=[&](int i){V z;for(auto[v,w]:e[i]){z.push_back(w);auto y=dfs(v);z.insert(z.end(),y.begin(),y.end());}return z;};
        for(unsigned m:{1U,6U,998244353U}){auto out=unfolded_dag_binary_inversions(e,m);for(int i=0;i<n;++i){auto a=dfs(i);CHECK(out[i].inversions==U(inv(a))%m);CHECK(out[i].ones==U(std::count(a.begin(),a.end(),1))%m);}}
    }
    for(int n=0;n<=4;++n){V a(n,-2);do{auto r=rightward_difference_sort_plan(a);CHECK(bool(r)==difference_oracle(a));if(r){std::vector<I>x(a.begin(),a.end());for(auto[i,j,k]:*r){CHECK(i<j&&j<k);x[i]=x[j]-x[k];}CHECK(std::is_sorted(x.begin(),x.end()));}
        int i=0;for(;i<n&&a[i]==2;++i)a[i]=-2;if(i==n)break;++a[i];}while(true);}
    for(int n=1;n<=4;++n){V a(n,1);do{int got=min_segment_integer_multiplications_to_strict_order(a);CHECK(mult_oracle(a,got)==got);int i=0;for(;i<n&&a[i]==3;++i)a[i]=1;if(i==n)break;++a[i];}while(true);}
    for(int n=0;n<=8;++n)for(int mask=0;mask<(1<<n);++mask){V a(n);for(int i=0;i<n;++i)a[i]=mask>>i&1;for(U c:{2U,3U,10U})CHECK(minimum_binary_sort_swap_or_delete_cost(a,c)==binary_oracle(a,c));}
    std::map<V,bool> memo;for(int n=2;n<=5;++n){V a(n,0);do{CHECK(first_decrement_and_swap_wins(a)==dec_game(a,memo));int i=0;for(;i<n&&a[i]==4;++i)a[i]=0;if(i==n)break;++a[i];}while(true);}
    std::cout<<"perm2_09 independent assertions: "<<checks<<'\n';
}
