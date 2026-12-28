#include "../daily/algorithm/PermutationClassicConstructs.hpp"
#include "../daily/algorithm/PermutationExplicitSwapSchedules.hpp"
#include "../daily/algorithm/PermutationConstrainedOrderOptimization.hpp"
#include <cstdlib>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::arrangement;
using V=std::vector<int>;using U=std::uint64_t;using I=std::int64_t;
static U checks=0;
#define CHECK(x) do{++checks;if(!(x)){std::cerr<<"failed line "<<__LINE__<<": "<<#x<<'\n';std::abort();}}while(false)
static V id(int n){V p(n);std::iota(p.begin(),p.end(),0);return p;}
template<class T>static U inv(const std::vector<T>&a){U z=0;for(int i=0;i<int(a.size());++i)for(int j=i+1;j<int(a.size());++j)z+=a[i]>a[j];return z;}
static bool gaps(const V&p){for(int i=1;i<int(p.size());++i)if(std::abs(p[i]-p[i-1])==1)return false;return true;}
static bool prime(int x){if(x<2)return false;for(int i=2;i<=x/i;++i)if(x%i==0)return false;return true;}
static std::pair<int,int> monotone(V p){int n=int(p.size());V a(n,1),b(n,1);int l=0,d=0;for(int i=0;i<n;++i){for(int j=0;j<i;++j){if(p[j]<p[i])a[i]=std::max(a[i],a[j]+1);if(p[j]>p[i])b[i]=std::max(b[i],b[j]+1);}l=std::max(l,a[i]);d=std::max(d,b[i]);}return {l,d};}
static V greedy_code(const V&p){int n=int(p.size());V v(n,-1),used(n);for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(!used[j]&&p[j]>p[i]){v[i]=j;used[j]=1;break;}return v;}
static bool first_hit_oracle(const V&q,const V& target,int k){int n=int(q.size());auto p=id(n),rev=p;for(int i=0;i<n;++i)rev[q[i]]=i;if(p==target)return k==0;std::set<V> cur{p};for(int t=1;t<=k;++t){std::set<V> next;for(auto&x:cur)for(auto& op:{q,rev}){auto y=x;for(int i=0;i<n;++i)y[i]=x[op[i]];if(y==target){if(t==k)return true;}else next.insert(y);}cur.swap(next);}return false;}
static bool subseq(const V&a,const V&b){int i=0;for(int x:b)if(i<int(a.size())&&x==a[i])++i;return i==int(a.size());}
static long double reversal_oracle(V p,int steps){if(!steps)return inv(p);long double z=0;int n=int(p.size());for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r){std::reverse(p.begin()+l,p.begin()+r);z+=reversal_oracle(p,steps-1);std::reverse(p.begin()+l,p.begin()+r);}return z/(n*(n+1)/2);}
static bool extrema_edge(const V&p,int i,int j){if(i>j)std::swap(i,j);auto[a,b]=std::minmax_element(p.begin()+i,p.begin()+j+1);return std::min(p[i],p[j])==*a&&std::max(p[i],p[j])==*b;}
static I cyclic_cost(const V&p,const V&q){I z=0;for(int i=0;i<int(q.size());++i)z+=std::abs(q[i]-p[q[(i+1)%q.size()]]);return z;}
static void merge_limited(V& a,int l,int r,int d){if(!d||r-l<=1)return;int m=l+(r-l+1)/2;merge_limited(a,l,m,d-1);merge_limited(a,m,r,d-1);V b;int i=l,j=m;while(i<m&&j<r)b.push_back(a[i]<a[j]?a[i++]:a[j++]);while(i<m)b.push_back(a[i++]);while(j<r)b.push_back(a[j++]);std::copy(b.begin(),b.end(),a.begin()+l);}
int main(){
    std::mt19937 rng(182733);
    for(int tr=0;tr<8000;++tr){int n=rng()%40,k=rng()%60;V a(n);for(int&x:a)x=int(rng()%21)-10;auto b=a;for(int r=0;r<k;++r)for(int i=1;i<n;++i)if(b[i]<b[i-1])std::swap(b[i],b[i-1]);CHECK(array_after_forward_bubble_rounds(a,k)==b);}
    for(int n=0;n<=8;++n)for(int tr=0;tr<200;++tr){V a=id(n),b=a;std::shuffle(a.begin(),a.end(),rng);std::shuffle(b.begin(),b.end(),rng);bool ok=false;V p=id(n);do{bool good=true;for(int i=0;i<n;++i)good&=p[i]!=a[i]&&p[i]!=b[i];if(good){ok=true;break;}}while(std::next_permutation(p.begin(),p.end()));auto r=third_permutation_avoiding_two_labels(a,b);CHECK(bool(r)==ok);if(r){detail::permutation(*r);for(int i=0;i<n;++i)CHECK((*r)[i]!=a[i]&&(*r)[i]!=b[i]);}}
    for(int n=1;n<=1000;++n){auto p=permutation_prime_position_sums(n);for(int i=0;i<n;++i)CHECK(prime(i+1+p[i]));for(int&x:p)--x;detail::permutation(p);}
    for(int n=0;n<=9;++n){V p=id(n);std::optional<V> want;U count=0;do{if(gaps(p)){if(!want)want=p;++count;}}while(std::next_permutation(p.begin(),p.end()));CHECK(lex_min_permutation_without_unit_gaps(n)==want);CHECK(count_permutations_without_unit_neighbor_gaps(n)==count%1000000007);}
    for(int n=10;n<=300;++n){auto p=lex_min_permutation_without_unit_gaps(n);CHECK(bool(p));detail::permutation(*p);CHECK(gaps(*p));}
    for(int n=0;n<=8;++n){auto p=id(n);U rank=0;do{
        CHECK(permutation_lex_rank_uint64(p)==rank);CHECK(permutation_from_lex_rank_uint64(n,rank)==p);++rank;
        V q=id(n);int t=0;do{for(int& x:q)x=p[x];++t;}while(q!=id(n));CHECK(permutation_positive_return_rounds_mod(p)==unsigned(t));
    }while(std::next_permutation(p.begin(),p.end()));CHECK(!permutation_from_lex_rank_uint64(n,rank));}
    {auto p=id(21);std::reverse(p.begin(),p.end());CHECK(!permutation_lex_rank_uint64(p));auto q=permutation_from_lex_rank_uint64(100,std::numeric_limits<U>::max());CHECK(q&&permutation_lex_rank_uint64(*q)==std::numeric_limits<U>::max());}
    for(int n=1;n<=8;++n){std::set<std::pair<int,int>> possible;auto p=id(n);do{possible.insert(monotone(p));}while(std::next_permutation(p.begin(),p.end()));
        for(int l=1;l<=n;++l)for(int d=1;d<=n;++d){auto p=permutation_with_lis_lds_lengths(n,l,d);CHECK(bool(p)==bool(possible.count({l,d})));if(p)CHECK(monotone(*p)==std::pair(l,d));}
        for(int k=1;k<=n;++k){bool ok=false;for(auto [l,d]:possible)ok|=std::max(l,d)==k;auto p=permutation_with_longest_monotone_length(n,k);CHECK(bool(p)==ok);if(p){auto [l,d]=monotone(*p);CHECK(std::max(l,d)==k);}}
    }
    for(int n=0;n<=8;++n){V p=id(n);do{auto r=bounded_reversal_sort_plan(p);CHECK(r.size()<=p.size());auto a=p;for(auto[l,r]:r){CHECK(l>=0&&l<r&&r<=n);std::reverse(a.begin()+l,a.begin()+r);}CHECK(a==id(n));}while(std::next_permutation(p.begin(),p.end()));}
    for(int tr=0;tr<300;++tr){int n=1+rng()%200;auto p=id(n);std::shuffle(p.begin(),p.end(),rng);V a=p;auto r=bounded_reversal_sort_plan(a);for(auto[l,r]:r)std::reverse(a.begin()+l,a.begin()+r);CHECK(a==id(n));}
    for(int tr=0;tr<1200;++tr){int n=1+rng()%100;V p=id(n);std::shuffle(p.begin(),p.end(),rng);auto a=p;std::vector<Swap>s;for(int i=0;i<n;++i)if(a[i]!=i){int j=int(std::find(a.begin(),a.end(),i)-a.begin());s.emplace_back(i,j);std::swap(a[i],a[j]);}
        std::shuffle(s.begin(),s.end(),rng);auto r=order_forest_swaps_to_sort(p,s);CHECK(bool(r));detail::permutation(*r);for(int i:*r)std::swap(p[s[i].first],p[s[i].second]);CHECK(p==id(n));
    }
    for(int n=1;n<=5;++n){auto p=id(n);std::map<V,V> possible;do{possible[greedy_code(p)]=p;}while(std::next_permutation(p.begin(),p.end()));
        V code(n,-1);do{auto r=permutation_from_greedy_unused_larger_code(code);CHECK(bool(r)==bool(possible.count(code)));if(r)CHECK(greedy_code(*r)==code);int i=0;for(;i<n&&code[i]==n-1;++i)code[i]=-1;if(i==n)break;++code[i];}while(true);
    }
    for(int tr=0;tr<1000;++tr){int n=1+rng()%100;auto p=id(n);std::shuffle(p.begin(),p.end(),rng);auto code=greedy_code(p);auto r=permutation_from_greedy_unused_larger_code(code);CHECK(bool(r));detail::permutation(*r);CHECK(greedy_code(*r)==code);}
    for(int tr=0;tr<2000;++tr){int n=1+rng()%8,k=rng()%15;auto q=id(n),p=q;std::shuffle(q.begin(),q.end(),rng);if(rng()%2){for(int t=0;t<int(rng()%15);++t)for(int&x:p)x=q[x];}else std::shuffle(p.begin(),p.end(),rng);CHECK(first_hit_under_permutation_or_inverse(q,p,k)==first_hit_oracle(q,p,k));}
    for(int n=1;n<=100;++n){auto r=all_pair_swaps_return_plan(n);CHECK(bool(r)==(n%4==0||n%4==1));if(r){CHECK(r->size()==std::size_t(n*(n-1)/2));auto p=id(n);std::set<Swap>seen;for(auto [i,j]:*r){CHECK(i<j&&i>=0&&j<n&&seen.emplace(i,j).second);std::swap(p[i],p[j]);}CHECK(p==id(n));}}
    for(int tr=0;tr<1200;++tr){int n=rng()%9;V p=id(n);std::shuffle(p.begin(),p.end(),rng);for(int& x:p)if(rng()%2)x=-1;U count=0;
        auto a=id(n);do{bool ok=true;for(int i=0;i<n;++i)ok&=a[i]!=i&&(p[i]==-1||p[i]==a[i]);count+=ok;}while(std::next_permutation(a.begin(),a.end()));CHECK(count_derangement_completions(p)==count);
    }
    for(int tr=0;tr<500;++tr){int n=rng()%11,k=1+rng()%6;std::vector<V> p(k,id(n));for(auto& q:p)std::shuffle(q.begin(),q.end(),rng);int best=0;
        for(int mask=0;mask<(1<<n);++mask){V q;for(int i=0;i<n;++i)if(mask>>i&1)q.push_back(p[0][i]);bool ok=true;for(auto& a:p)ok&=subseq(q,a);if(ok)best=std::max(best,int(q.size()));}
        auto r=longest_common_subsequence_many_permutations(p);CHECK(int(r.size())==best);for(auto& a:p)CHECK(subseq(r,a));
    }
    for(int n=1;n<=5;++n){V p=id(n);for(int tr=0;tr<100;++tr){std::shuffle(p.begin(),p.end(),rng);int k=rng()%4;CHECK(std::abs(expected_inversions_after_random_interval_reversals(p,k)-reversal_oracle(p,k))<1e-12L);}}
    CHECK(std::abs(expected_inversions_after_random_interval_reversals({2,1,0},1000000000ULL)-1.5L)<1e-12L);
    for(int n=1;n<=8;++n){V p=id(n);do{V d(n,-1),q{0};d[0]=0;for(std::size_t i=0;i<q.size();++i)for(int j=0;j<n;++j)if(d[j]<0&&extrema_edge(p,q[i],j)){d[j]=d[q[i]]+1;q.push_back(j);}
        auto r=endpoint_extrema_jump_path(p);CHECK(r.front()==0&&r.back()==n-1&&int(r.size())==d[n-1]+1);for(std::size_t j=1;j<r.size();++j)CHECK(extrema_edge(p,r[j-1],r[j]));}while(std::next_permutation(p.begin(),p.end()));}
    for(int n=1;n<=1500;++n){auto r=nonzero_neighbor_sum_permutation_array(n);CHECK(bool(r)==(n==2||n==4||n>=6));if(r){V b(n);for(int i=0;i<n;++i){if(i)b[i]+=(*r)[i-1];if(i+1<n)b[i]+=(*r)[i+1];CHECK((*r)[i]!=0);}std::sort(b.begin(),b.end());std::sort(r->begin(),r->end());CHECK(*r==b);}}
    for(int n=1;n<=60;++n)for(int k=0;k<=2*(n/2)*(n-n/2)+1;++k){auto p=permutation_with_exact_manhattan_displacement(n,k);CHECK(bool(p)==(!(k%2)&&k<=2*(n/2)*(n-n/2)));if(p){detail::permutation(*p);int z=0;for(int i=0;i<n;++i)z+=std::abs(i-(*p)[i]);CHECK(z==k);}}
    for(int n=1;n<=7;++n)for(int x=1;x<=n+1;++x)for(int y=1;y<=n+1;++y){V p=id(n);I best=std::numeric_limits<I>::min();do{I w=0;for(int i=1;i<=n;++i)w+=(p[i-1]+1)*((i%x==0)-(i%y==0));best=std::max(best,w);}while(std::next_permutation(p.begin(),p.end()));CHECK(maximum_divisibility_signed_permutation_weight(n,x,y)==best);}
    for(int tr=0;tr<700;++tr){int n=1+rng()%8,k=rng()%n;V p=id(n),q=p;std::shuffle(p.begin(),p.end(),rng);U best=std::numeric_limits<U>::max();do{bool ok=true;for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)ok&=p[q[i]]<=p[q[j]]+k;if(ok)best=std::min(best,inv(q));}while(std::next_permutation(q.begin(),q.end()));
        auto r=minimum_inversions_for_globally_bounded_drops(p,k);CHECK(U(r.swaps)==best);detail::permutation(r.indices);CHECK(inv(r.indices)==best);for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)CHECK(p[r.indices[i]]<=p[r.indices[j]]+k);}
    for(int tr=0;tr<500;++tr){int n=1+rng()%8;V p=id(n),q=p;std::shuffle(p.begin(),p.end(),rng);I best=std::numeric_limits<I>::max();do{best=std::min(best,cyclic_cost(p,q));}while(std::next_permutation(q.begin(),q.end()));auto r=minimum_cyclic_relative_permutation_weight(p);detail::permutation(r.order);CHECK(r.weight==best&&cyclic_cost(p,r.order)==best);}
    constexpr U mod=998244353;auto power=[](U a,U k){U r=1;for(;k;k>>=1,a=a*a%mod)if(k&1)r=r*a%mod;return r;};
    for(int n=1;n<=8;++n)for(int k=0;k<=5;++k){auto p=id(n);U sum=0,count=0;do{V a=p;merge_limited(a,0,n,k);sum=(sum+inv(a))%mod;++count;}while(std::next_permutation(p.begin(),p.end()));CHECK(expected_inversions_after_depth_limited_mergesort(n,k,mod)==sum*power(count,mod-2)%mod);}
    for(int n=1;n<=500;++n){auto r=construct_modular_sum_permutation_triple(n);CHECK(bool(r)==bool(n%2));if(r){V a,b,c;for(auto[x,y,z]:*r){a.push_back(x);b.push_back(y);c.push_back(z);CHECK((x+y)%n==z);}detail::permutation(a);detail::permutation(b);detail::permutation(c);}}
    for(int tr=0;tr<1200;++tr){int n=1+rng()%8;V a(n);for(int&x:a)x=1+rng()%(4*n+5);V p=id(n);int best=n+1;do{int d=0;bool ok=true;for(int i=0;i<n;++i){int x=p[i]+1;if(a[i]!=x){++d;ok&=a[i]>2*x;}}if(ok)best=std::min(best,d);}while(std::next_permutation(p.begin(),p.end()));auto r=minimum_modulo_permutation_replacements(a);CHECK(bool(r)==(best<=n));if(r){CHECK(int(r->operations.size())==best);for(auto[i,m]:r->operations){CHECK(m>0);a[i]%=m;}CHECK(a==r->permutation);for(int&x:a)--x;detail::permutation(a);}}
    std::cout<<"perm2_12 independent assertions: "<<checks<<'\n';
}
