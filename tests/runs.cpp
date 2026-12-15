#include "../daily/string/Runs.hpp"

#include <cassert>
#include <climits>
#include <random>
#include <string>

using eez::daily::Run;
using eez::daily::SuffixIndex;
using eez::daily::enumerate_runs;
using eez::daily::lyndon_prefix_lengths;

template<class I,std::size_t E> static std::vector<Run> oracle(std::span<I,E> a) {
    std::vector<Run> ans;
    int n=int(a.size());
    for(int l=0;l<n;++l) for(int r=l+2;r<=n;++r) {
        for(int p=1;p<=(r-l)/2;++p) {
            bool valid=true;
            for(int i=l+p;i<r;++i) if(a[i]!=a[i-p]) {valid=false;break;}
            if(!valid) continue;
            if((l==0 || a[l-1]!=a[l-1+p]) && (r==n || a[r]!=a[r-p]))
                ans.push_back({p,l,r});
            break;
        }
    }
    std::sort(ans.begin(),ans.end());
    return ans;
}
template<class I,std::size_t E> static void check_lyndon(std::span<I,E> a,bool desc) {
    auto lengths=lyndon_prefix_lengths(SuffixIndex(a,desc));
    for(int l=0;l<int(a.size());++l) {
        int longest=0;
        for(int r=l+1;r<=int(a.size());++r) {
            bool lyndon=true;
            for(int i=l+1;i<r;++i)
                lyndon &= std::lexicographical_compare(a.begin()+l,a.begin()+r,a.begin()+i,
                    a.begin()+r,[&](auto x,auto y){return desc?x>y:x<y;});
            if(lyndon) longest=r-l;
        }
        assert(lengths[l]==longest);
    }
}
int main() {
    for(int n=0,count=1;n<=9;++n,count*=3) for(int t=0;t<count;++t) {
        std::string text(n,'a');
        int m=t;
        for(char& c:text) { c=char(c+m%3); m/=3; }
        auto a=std::span<const char>(text.data(),text.size());
        assert(enumerate_runs(text)==oracle(a));
        if(n<=7) {
            check_lyndon(a,false);
            check_lyndon(a,true);
        }
    }
    std::mt19937 rng(63921);
    for(int t=0;t<1000;++t) {
        int n=rng()%55;
        const std::vector<long long> alphabet{LLONG_MIN,0,LLONG_MAX,-7,5};
        std::vector<long long> nums(n);
        std::string binary(n,'\0');
        for(int i=0;i<n;++i) {
            nums[i]=alphabet[rng()%alphabet.size()];
            binary[i]=char(rng()%4==0?0:255-(rng()%3));
        }
        auto b=std::span<const char>(binary.data(),binary.size());
        assert(enumerate_runs(std::span<const long long>(nums))==oracle(std::span(nums)));
        assert(enumerate_runs(binary)==oracle(b));
    }
    const bool small[]={false,true,false,true,false,true};
    assert((enumerate_runs(std::span(small))==std::vector<Run>{{2,0,6}}));
    const int n=200000;
    std::string large(n,'a');
    assert((enumerate_runs(large)==std::vector<Run>{{1,0,n}}));
    for(int i=0;i<n;++i) large[i]=i%2?'a':'b';
    assert((enumerate_runs(large)==std::vector<Run>{{2,0,n}}));
}
