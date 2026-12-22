#include "../fast/data-structure/SubarrayCoverageSpectrum.hpp"
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string_view>
using S=eez::fast::SubarrayCoverageSpectrum;
using I=S::I64;
using V=std::vector<I>;
// Same all-bin output. Independent reference repeats a two-pointer sweep for
// each viable MEX threshold, with O(N) all-occurrences shortcut (permutations).
static V reference(const V& a) {
    int n=int(a.size()); V hist(std::size_t(n)+1);
    hist[0]=I(n)*(n+1)/2;
    if(std::find(a.begin(),a.end(),0)==a.end())return hist;
    std::vector<int> freq(n),unique(n);
    for(int i=0;i<n;++i)if(a[i]>=0 && a[i]<n){++freq[a[i]];unique[a[i]]=i;}
    int m=0;
    while(m<n && freq[m])++m;
    bool permutation=std::all_of(freq.begin(),freq.begin()+m,[](int f){return f==1;});
    I prev=hist[0];int first=n,last=-1;
    std::vector<int> seen(permutation?0:m);
    for(int k=1;k<=m;++k){
        I cur=0;
        if(permutation){
            int p=unique[k-1];first=std::min(first,p);last=std::max(last,p);
            cur=I(first+1)*(n-last);
        } else {
            std::fill_n(seen.begin(),k,0);
            int missing=k,r=0;
            for(int l=0;l<n;++l){
                while(r<n && missing){
                    I x=a[r++];if(0<=x && x<k && !seen[x]++)--missing;
                }
                if(missing)break;
                cur+=n-r+1;
                I x=a[l];if(0<=x && x<k && !--seen[x])++missing;
            }
        }
        hist[k-1]=prev-cur;prev=cur;
    }
    hist[m]=prev;
    return hist;
}
static void bench(std::string_view name,const V& a){
    std::vector<double> elapsed[2];
    auto one=[&](bool fast) {
        auto t=std::chrono::steady_clock::now();
        auto r=fast?S::mex_histogram(a):reference(a);
        elapsed[fast].push_back(std::chrono::duration<double,std::milli>(
            std::chrono::steady_clock::now()-t).count());
        return r;
    };
    for(int i=0;i<5;++i){auto x=one(i%2==0);auto y=one(i%2!=0);if(x!=y)std::abort();}
    std::sort(elapsed[0].begin(),elapsed[0].end());std::sort(elapsed[1].begin(),elapsed[1].end());
    std::cout<<name<<" N="<<a.size()<<" sliding="<<elapsed[0][2]<<" ms spectrum="<<elapsed[1][2]
             <<" ms ratio="<<elapsed[0][2]/elapsed[1][2]<<std::endl;
}
int main(){
    std::mt19937 gen(2026122212);
    V a(36000);
    for(int i=0;i<int(a.size());++i)a[i]=i/3;
    std::shuffle(a.begin(),a.end(),gen);bench("three-copies-shuffled",a);
    for(int i=0;i<int(a.size());++i)a[i]=i%64;
    std::shuffle(a.begin(),a.end(),gen);bench("64-labels",a);
    a.resize(200000);
    std::iota(a.begin(),a.end(),0);
    std::shuffle(a.begin(),a.end(),gen);bench("permutation",a);
    for(auto& v:a)v=1+gen()%40;
    bench("mex-zero",a);
    for(auto& v:a)v=gen()%2?0:13;
    bench("mex-one",a);
}
