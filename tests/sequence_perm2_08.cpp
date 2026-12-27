#include "../daily/algorithm/PermutationExtendedProcesses.hpp"
#include "../daily/algorithm/PermutationAdditionalReconstructions.hpp"
#include "../daily/algorithm/PermutationConstrainedSortingCosts.hpp"
#include "../daily/algorithm/PermutationAdditionalStatistics.hpp"
#include <iostream>
#include <map>
#include <set>
#include <random>
using namespace eez::daily::arrangement;
using V=std::vector<int>;using U=std::uint64_t;using I=std::int64_t;
static U checks=0;
#define CHECK(...) do{++checks;if(!(__VA_ARGS__)){std::cerr<<"check at "<<__LINE__<<" failed\n";std::abort();}}while(false)
V id(int n){V p(n);std::iota(p.begin(),p.end(),0);return p;}
int roll(std::mt19937&r,int n){return int(r()%unsigned(n));}
V perm(std::mt19937&r,int n){auto p=id(n);std::shuffle(p.begin(),p.end(),r);return p;}
template<class T>U inv(const std::vector<T>& a){U z=0;for(int i=0;i<int(a.size());++i)for(int j=i+1;j<int(a.size());++j)z+=a[i]>a[j];return z;}
int main(){
    std::mt19937 rng(182537);
    for(int t=0;t<1100;++t){
        int n=roll(rng,15),m=roll(rng,10);V p=perm(rng,n),q=perm(rng,m);for(int& x:p)x=2*x+1;
        std::vector<U> a;for(int x:p)for(int y:q)a.push_back(U(x)<<y);CHECK(inversion_count_dyadic_product_permutations(p,q)==inv(a)%998244353);
    }
    for(int n=1;n<=8;++n){V p=id(n);do{V q=p,ans(n,-1);int t=0;
        while(true){V nonfixed;for(int i=0;i<n;++i)if(q[i]!=i)nonfixed.push_back(i);else if(ans[i]<0)ans[i]=t;
            if(nonfixed.empty())break;
            V a=q;for(int i=0;i<int(nonfixed.size());++i)q[nonfixed[(i+1)%nonfixed.size()]]=a[nonfixed[i]];++t;CHECK(t<=n);
        }CHECK(fixation_times_after_unfixed_rotations(p)==ans);
    }while(std::next_permutation(p.begin(),p.end()));}
    for(int t=0;t<500;++t){
        int n=roll(rng,11)+1;V p=perm(rng,n),expected(n+1,n);
        for(int mask=0;mask<(1<<n);++mask){V kept;int gaps=0;bool removed=false;for(int i=0;i<n;++i)if(mask>>i&1){kept.push_back(p[i]);removed=false;}else{gaps+=!removed;removed=true;}
            if(std::is_sorted(kept.begin(),kept.end()))for(int b=gaps;b<=n;++b)expected[b]=std::min(expected[b],n-int(kept.size()));}
        expected.erase(expected.begin());CHECK(minimum_marker_guarded_relocation_counts(p)==expected);
    }
    // Direct BFS with actual marker insertions and item relocations for small N.
    for(int n=1;n<=4;++n)for(int k=1;k<=2;++k){V p=id(n);do{
        // Markers can be placed initially in original gaps. Treat all marker
        // placements as free and allow the BFS to insert additional markers.
        std::map<V,int> d{{p,0}};std::deque<V> q{p};int best=n;
        while(!q.empty()){V a=q.front();q.pop_front();int cost=d[a];if(cost>=best)continue;V no;for(int v:a)if(v>=0)no.push_back(v);if(no==id(n)){best=cost;continue;}
            if(int(a.size())<n+k)for(int j=0;j<=int(a.size());++j){V b=a;b.insert(b.begin()+j,-1);if(!d.contains(b)||d[b]>cost){d[b]=cost;q.push_front(b);}}
            for(int i=0;i<int(a.size());++i)if(a[i]>=0&&((i&&a[i-1]==-1)||(i+1<int(a.size())&&a[i+1]==-1))){V b=a;int x=b[i];b.erase(b.begin()+i);for(int j=0;j<=int(b.size());++j){V c=b;c.insert(c.begin()+j,x);if(!d.contains(c)||d[c]>cost+1){d[c]=cost+1;q.push_back(c);}}}
        }
        CHECK(minimum_marker_guarded_relocation_counts(p)[std::min(k,n)-1]==best);
    }while(std::next_permutation(p.begin(),p.end()));}
    for(int t=0;t<2000;++t){int n=roll(rng,12)+2;V p=perm(rng,n);std::vector<std::uint32_t>w(n);for(auto& x:w)x=roll(rng,15);
        auto cost=[&](int cut,int k){U sum=0;for(int i=0;i<n;++i)if((i<cut)!=(p[i]<k))sum+=w[i];return sum;};U best=std::numeric_limits<U>::max();for(int s=1;s<n;++s)for(int k=0;k<=n;++k)best=std::min(best,cost(s,k));
        auto r=minimum_weighted_permutation_separation(p,w);CHECK(r.cost==best&&cost(r.cut,r.small_labels)==best);
    }
    for(int n=2;n<=8;n+=2)for(bool minimum:{false,true}){V p=id(n);std::map<V,V> least;
        do{V b;for(int i=0;i<n;i+=2)b.push_back(minimum?std::min(p[i],p[i+1]):std::max(p[i],p[i+1]));least.try_emplace(b,p);}while(std::next_permutation(p.begin(),p.end()));
        for(auto&[b,q]:least)CHECK(least_permutation_from_disjoint_pair_extrema(b,minimum)==q);
        for(int t=0;t<500;++t){V b(n/2);for(int& x:b)x=roll(rng,n);auto r=least_permutation_from_disjoint_pair_extrema(b,minimum);CHECK(bool(r)==least.contains(b));if(r)CHECK(*r==least[b]);}
    }
    for(int n=1;n<=1000;++n){auto r=permutation_with_neighbor_gaps_two_to_four(n);CHECK(bool(r)==(n==1||n>=4));if(r){detail::permutation(*r);for(int i=1;i<n;++i){int d=std::abs((*r)[i]-(*r)[i-1]);CHECK(2<=d&&d<=4);}}}
    for(int t=0;t<1500;++t){int n=roll(rng,16);V a(n);for(int&x:a)x=roll(rng,10);
        V expected;for(int i=1;i<n;++i){V p(a.begin(),a.begin()+i),q(a.begin()+i,a.end());std::sort(p.begin(),p.end());std::sort(q.begin(),q.end());if(p==id(i)&&q==id(n-i))expected.push_back(i);}
        CHECK(split_into_two_standard_permutations(a)==expected);
    }
    auto pointer=[](const V& p,int k){int n=int(p.size()),l=0,r=n+1;V b(n);for(int x:p){if(x<=k){b[x-1]=r;l=x;}else{b[x-1]=l;r=x;}}return b;};
    for(int n=0;n<=7;++n){V p=id(n);for(int& x:p)++x;std::set<V> valid;
        do{for(int k=0;k<=n;++k)valid.insert(pointer(p,k));}while(std::next_permutation(p.begin(),p.end()));
        for(auto b:valid){auto r=permutation_from_last_opposite_pointers(b);CHECK(r&&pointer(r->permutation,r->threshold)==b);}
        for(int t=0;t<300;++t){V b(n);for(int& x:b)x=roll(rng,n+2);auto r=permutation_from_last_opposite_pointers(b);CHECK(bool(r)==valid.contains(b));}
    }
    for(int n=1;n<=8;++n){V p=id(n),a;for(int& x:p)++x;do{a.insert(a.end(),p.begin(),p.end());}while(std::next_permutation(p.begin(),p.end()));
        U expected=0;int want=n*(n+1)/2,sum=std::accumulate(a.begin(),a.begin()+n,0);
        for(int i=n;i<int(a.size());++i){expected+=sum==want;sum+=a[i]-a[i-n];}expected+=sum==want;
        for(unsigned mod:{1U,6U,998244353U})CHECK(count_full_sum_windows_in_lex_concatenation(n,mod)==expected%mod);
    }
    for(int t=0;t<2500;++t){int n=roll(rng,14);V a(n);for(int& x:a)x=roll(rng,9)-4;
        auto solve=[&](int p,int s,bool first){V b=a;auto pref=[&](){std::sort(b.begin(),b.begin()+p);};auto suff=[&](){std::sort(b.end()-s,b.end());};if(first){pref();suff();}else{suff();pref();}return std::is_sorted(b.begin(),b.end());};
        U best=U(n)*n;for(int p=0;p<=n;++p)for(int s=0;s<=n;++s)for(bool first:{false,true})if(solve(p,s,first))best=std::min(best,U(p)*p+U(s)*s);
        auto r=minimum_quadratic_prefix_suffix_sort(a);CHECK(r.cost==best&&solve(r.prefix_length,r.suffix_length,r.prefix_first));
    }
    auto inverted=[](V p){int n=int(p.size()),count=0;for(int l=0;l<n;++l)for(int r=l+1;r<n;++r)count+=!std::is_sorted(p.begin()+l,p.begin()+r+1);return count;};
    for(int n=0;n<=8;++n){V p=id(n);std::set<int> possible;do{possible.insert(inverted(p));}while(std::next_permutation(p.begin(),p.end()));
        for(int k=0;k<=n*(n-1)/2;++k){auto r=permutation_with_inverted_subarray_count(n,k);CHECK(bool(r)==possible.contains(k));if(r){detail::permutation(*r);CHECK(inverted(*r)==k);}}
    }
    for(int n=0;n<=8;++n){
        std::set<V> words;auto rec=[&](auto&&self,V a)->void{int l=int(a.size());if(l==n){words.insert(a);return;}for(int len=1;l+len<=n;++len)for(int r=0;r<len;++r){V b=a;for(int i=0;i<len;++i)b.push_back((i+r)%len+1);self(self,b);}};rec(rec,{});
        for(int t=0;t<300;++t){std::vector<Swap> forbidden;if(n)for(int j=0;j<roll(rng,2*n+1);++j)forbidden.emplace_back(roll(rng,n),roll(rng,n)+1);
            U expected=0;for(auto& a:words){bool ok=true;for(auto [i,x]:forbidden)ok&=a[i]!=x;expected+=ok;}CHECK(count_forbidden_cyclic_block_concatenations(n,forbidden)==expected);}
    }
    for(int t=0;t<1400;++t){int n=roll(rng,85);V p=perm(rng,n);U expected=0;for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)expected+=((p[i]+1)*(p[j]+1))%((i+1)*(j+1))==0;CHECK(count_permutation_index_product_divisibility_pairs(p)==expected);}
    for(int n=1;n<=6;++n){V p=id(n);using History=std::vector<Swap>;std::map<History,int> counts;
        do{std::set<History> history;
            auto rec=[&](auto&&self,std::vector<Swap> blocks,History record)->void{
                history.insert(record);for(std::size_t b=0;b<blocks.size();++b){auto [l,r]=blocks[b];for(int cut=l+1;cut<r;++cut){auto next=blocks;next[b]={l,cut};next.insert(next.begin()+std::ptrdiff_t(b)+1,{cut,r});auto x=record;x.emplace_back(*std::max_element(p.begin()+l,p.begin()+cut),*std::max_element(p.begin()+cut,p.begin()+r));self(self,next,x);}}
            };rec(rec,{{0,n}},{});for(auto& h:history)++counts[h];
        }while(std::next_permutation(p.begin(),p.end()));
        for(auto&[h,c]:counts)CHECK(count_permutations_from_split_maxima_history(n,h)==unsigned(c));
        for(int t=0;t<500;++t){History h;for(int j=roll(rng,n);j>0;--j)h.emplace_back(roll(rng,n),roll(rng,n));CHECK(count_permutations_from_split_maxima_history(n,h)==unsigned(counts[h]));}
    }
    for(int t=0;t<1800;++t){int n=roll(rng,9)+1;V p=perm(rng,n);U expected=0;
        for(int l=1;l<=2*n;++l)for(int r=l;r<=2*n;++r){V parent=id(n);auto root=[&](int x){while(parent[x]!=x)x=parent[x];return x;};
            for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(l<=i+j+2&&i+j+2<=r)parent[root(i)]=root(j);
            bool ok=true;for(int i=0;i<n;++i)ok&=root(i)==root(p[i]);expected+=ok;}
        CHECK(count_value_sum_ranges_allowing_sort(p)==expected);
    }
    auto columns=[](V p,V c){int n=int(p.size());std::vector<V> a(n);for(int h=0;h<n;++h)for(int i=0;i<n;++i)if(p[i]>=h)a[h].push_back(c[i]);return a;};
    for(int t=0;t<320;++t){int n=roll(rng,7)+1;V p=perm(rng,n),c(n),by_height(n);for(int& x:c)x=roll(rng,4);for(int i=0;i<n;++i)by_height[p[i]]=c[i];auto expected=columns(p,c);
        U count=0;V q=id(n);do{V color(n);for(int i=0;i<n;++i)color[i]=by_height[q[i]];count+=columns(q,color)==expected;}while(std::next_permutation(q.begin(),q.end()));
        CHECK(count_colored_gravity_preimages(p,c)==count);
    }
    for(int t=0;t<320;++t){int bits=roll(rng,6),n=1<<bits;V a(n);for(int& x:a)x=roll(rng,21)-10;GlobalXorSwapMaxSubarray g(a);std::size_t mask=0;
        auto oracle=[&](int mask){I best=0;for(int l=0;l<n;++l){I sum=0;for(int r=l;r<n;++r){sum+=a[r^mask];best=std::max(best,sum);}}return best;};
        for(int m=0;m<n;++m)CHECK(g.maximum_for_mask(m)==oracle(m));
        for(int q=0;q<20&&bits;++q){int k=roll(rng,bits);mask^=std::size_t(1)<<k;CHECK(g.flip(k)==oracle(int(mask)));}
    }
    for(int t=0;t<350;++t){int n=roll(rng,8);V p(n);for(int& x:p)x=roll(rng,5);auto move=[](V a,int value,bool first){V same,other;for(int x:a)(x==value?same:other).push_back(x);if(first){same.insert(same.end(),other.begin(),other.end());return same;}other.insert(other.end(),same.begin(),same.end());return other;};
        V sorted=p;std::sort(sorted.begin(),sorted.end());std::map<V,int> d{{p,0}};std::vector<V> q{p};
        for(std::size_t h=0;h<q.size()&&!d.contains(sorted);++h){auto a=q[h];for(int x:a)for(bool first:{false,true}){auto b=move(a,x,first);if(d.try_emplace(b,d[a]+1).second)q.push_back(b);}}
        auto r=minimum_whole_label_end_sort_plan(p);CHECK(r.size()==unsigned(d[sorted]));for(auto [x,f]:r)p=move(p,x,f);CHECK(p==sorted);
    }
    for(int n=0;n<=9;++n)for(unsigned mask=0;mask<(1U<<n);++mask){
        V a(n);for(int i=0;i<n;++i)a[i]=mask>>i&1U;
        for(int k=0;k<=n;++k){std::set<V> seen{a};for(int l=0;l<n;++l){int ones=0;for(int r=l+1;r<=n;++r){ones+=a[r-1];if(ones==k){V b=a;std::sort(b.begin()+l,b.begin()+r);do{seen.insert(b);}while(std::next_permutation(b.begin()+l,b.begin()+r));}}}CHECK(count_binary_shuffle_exactly_k_ones(a,k)==seen.size());}
    }
    for(int t=0;t<1000;++t){int n=roll(rng,30),q=roll(rng,80);V a(n);for(int& x:a)x=roll(rng,2);std::string sweeps(q,'0');for(char& c:sweeps)c=char('0'+roll(rng,2));auto r=binary_inversions_after_bubble_sweeps(a,sweeps);CHECK(r[0]==inv(a));
        for(int i=0;i<q;++i){if(sweeps[i]=='1'){for(int j=1;j<n;++j)if(a[j-1]>a[j])std::swap(a[j-1],a[j]);}else{for(int j=n-1;j>=1;--j)if(a[j-1]>a[j])std::swap(a[j-1],a[j]);}CHECK(r[i+1]==inv(a));}}
    for(int n=0;n<=8;++n){
        std::map<V,bool> won;
        auto win=[&](auto&&self,V a)->bool{auto it=won.find(a);if(it!=won.end())return it->second;
            for(int mask=1;mask<(1<<n);++mask){V vals,pos;for(int i=0;i<n;++i)if(mask>>i&1){pos.push_back(i);vals.push_back(a[i]);}
                if(!std::is_sorted(vals.rbegin(),vals.rend())||std::is_sorted(vals.begin(),vals.end()))continue;
                std::reverse(vals.begin(),vals.end());auto q=a;for(int j=0;j<int(pos.size());++j)q[pos[j]]=vals[j];if(!self(self,q))return won[a]=true;}
            return won[a]=false;};
        for(int mask=0;mask<(1<<n);++mask){V a(n);for(int i=0;i<n;++i)a[i]=mask>>i&1;auto r=binary_descending_subsequence_sort_game(a);CHECK(bool(r)==win(win,a));if(r){V b;for(int i:*r)b.push_back(a[i]);CHECK(std::is_sorted(b.rbegin(),b.rend()));std::reverse(b.begin(),b.end());for(int j=0;j<int(r->size());++j)a[(*r)[j]]=b[j];CHECK(!win(win,a));}}
    }
    for(int t=0;t<900;++t){int n=roll(rng,13);V a(n);for(int& x:a)x=roll(rng,8);U count=0;
        for(int mask=0;mask<(1<<n);++mask){V p;for(int i=0;i<n;++i)if(mask>>i&1)p.push_back(a[i]);bool good=true;for(int i=0;i<int(p.size());++i)for(int j=i+1;j<int(p.size());++j)for(int k=j+1;k<int(p.size());++k)if(p[i]>p[j]&&p[j]>p[k])good=false;count+=good;}
        CHECK(count_two_monotone_rail_subsequences(a)==count);
    }
    for(int n=0;n<=8;++n)for(int k=1;k<=4;++k){
        V a(n),dp(n+1);U expected=0;while(true){std::fill(dp.begin(),dp.end(),0);for(int i=1;i<=n;++i){dp[i]=dp[i-1];if(i>=k){V b(a.begin()+i-k,a.begin()+i);std::sort(b.begin(),b.end());if(b==id(k))dp[i]=std::max(dp[i],dp[i-k]+1);}}expected+=dp.back();int i=0;for(;i<n&&a[i]==k-1;++i)a[i]=0;if(i==n)break;++a[i];}
        CHECK(sum_disjoint_permutation_window_packing(n,k)==expected%998244353);
    }
    for(int n=0;n<=7;++n){V p=id(n);std::vector<U> vals;do{vals.push_back(inv(p));}while(std::next_permutation(p.begin(),p.end()));U expected=0;
        for(int i=0;i<int(vals.size());++i)for(int j=i+1;j<int(vals.size());++j)expected+=vals[i]>vals[j];
        for(unsigned mod:{1U,6U,101U,998244353U})CHECK(count_abnormal_permutation_pairs(n,mod)==expected%mod);
    }
    for(int n=0;n<=8;++n){V p=id(n);U count=0;do{for(int l=0;l<n;++l)for(int r=l;r<n;++r){auto [a,b]=std::minmax_element(p.begin()+l,p.begin()+r+1);count+=*b-*a==r-l;}}while(std::next_permutation(p.begin(),p.end()));
        for(unsigned mod:{1U,6U,998244353U})CHECK(sum_framed_segments_over_permutations(n,mod)==count%mod);
    }
    std::cout<<"perm2_08 independent assertions: "<<checks<<"\n";
}
