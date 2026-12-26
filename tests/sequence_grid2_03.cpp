#include "../daily/algorithm/FerrersMarkedCanvas.hpp"
#include "../daily/algorithm/SparseWallCommandWalk.hpp"
#include "../daily/algorithm/OneDarkRectangleCompletion.hpp"
#include "../daily/algorithm/ToroidalTurningAnt.hpp"
#include "../daily/algorithm/TorusRayMaximumWord.hpp"
#include "../daily/algorithm/DiamondWallErasure.hpp"
#include "../daily/algorithm/CutPointPortions.hpp"
#include "../daily/algorithm/SlimeFrontierGrowth.hpp"
#include "../daily/algorithm/AlternatingAxisMaze.hpp"
#include "../daily/algorithm/TwoDiamondFacilities.hpp"
#include <cstdlib>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int checks=0;void ck(bool ok){++checks;if(!ok)std::abort();}
void test(){
    std::mt19937 rng(386273);auto ri=[&](int n){return static_cast<int>(rng()%n);};
    for(int rep=0;rep<1500;++rep){
        int h=1+ri(3),w=1+ri(3),n=h*w;
        Bits partial(h,std::string(w,'.')),land=partial,bt=partial;std::vector<Cell> dark,white,blocks;
        int first=ri(n),last=ri(n);Cell s{first/w,first%w},t{last/w,last%w};
        for(int k=0;k<n;++k){
            Cell p{k/w,k%w};char ch="?.#"[ri(3)];partial[p.r][p.c]=ch;
            if(ch=='#')dark.push_back(p);
            if(ch=='.')white.push_back(p);
            bt[p.r][p.c]=char('0'+ri(2));
            if(k!=first&&k!=last&&!ri(3)){land[p.r][p.c]='#';blocks.push_back(p);}
        }
        int must=(1<<n)-1;bool can=false;
        for(int mask=0;mask<(1<<n);++mask){
            bool ok=true;for(int k=0;k<n;++k){
                int r=k/w,c=k%w;bool b=(mask>>k)&1;
                if(b&&((r>0&&!((mask>>(k-w))&1))||(c>0&&!((mask>>(k-1))&1))))ok=false;
                if((b&&partial[r][c]=='.')||(!b&&partial[r][c]=='#'))ok=false;
            }if(ok){can=true;must&=mask;}
        }
        auto bands=ferrers_marked_canvas(h,w,dark,white);ck(bool(bands)==can);
        if(bands){int mask=0,last_r=-1,prev=w+1;
            for(auto [r,width]:*bands){ck(r>last_r&&r<h&&width>0&&width<=w&&width<prev);
                for(int a=last_r+1;a<=r;++a)for(int b=0;b<width;++b)mask|=1<<(a*w+b);
                last_r=r;prev=width;
            }ck(mask==must);}
        int minarea=100;for(int r=0;r<h;++r)for(int c=0;c<w;++c)for(int a=r;a<h;++a)for(int b=c;b<w;++b){
            bool ok=true;for(int k=0;k<n;++k){int x=k/w,y=k%w;
                bool inside=r<=x&&x<=a&&c<=y&&y<=b;
                if((inside&&partial[x][y]=='.')||(!inside&&partial[x][y]=='#'))ok=false;}
            if(ok)minarea=std::min(minarea,(a-r+1)*(b-c+1));
        }
        auto rect=one_dark_rectangle_completion(partial);ck((rect?(rect->bottom-rect->top)*(rect->right-rect->left):100)==minarea);
        if(rect)for(int k=0;k<n;++k){int x=k/w,y=k%w;bool inside=rect->top<=x&&x<rect->bottom&&rect->left<=y&&y<rect->right;
            ck(inside?partial[x][y]!='.':partial[x][y]!='#');}
        std::vector<WallWalkCommand> cmds;std::vector<Cell> expected;Cell p=s;
        for(int q=0;q<18;++q){char d="DLRU"[ri(4)];int len=ri(20);
            for(int z=0;z<len;++z){int r=p.r+(d=='D')-(d=='U'),c=p.c+(d=='R')-(d=='L');
                if(r<0||r>=h||c<0||c>=w||land[r][c]=='#')break;
                p={r,c};}
            cmds.push_back({d,len});expected.push_back(p);}
        ck(sparse_wall_command_walk(h,w,blocks,s,cmds)==expected);
        int dir=ri(4),moves=ri(45);auto ant=toroidal_turning_ant(bt,s,dir,moves);
        int dx=detail::dr[dir],dy=detail::dc[dir];p=s;
        for(int i=0;i<moves;++i){auto& ch=bt[p.r][p.c];int x=dx,y=dy;
            if(ch=='0'){dx=y;dy=-x;ch='1';}else{dx=-y;dy=x;ch='0';}
            p={(p.r+dx+h)%h,(p.c+dy+w)%w};}
        ck(p==ant.position&&bt==ant.board&&detail::dr[ant.direction]==dx&&detail::dc[ant.direction]==dy);
        std::vector<DiamondBrush> brush;for(int j=0;j<3;++j)brush.push_back({{ri(h),ri(w)},ri(3)});
        auto cleared=land;for(int i=0;i<h;++i)for(int j=0;j<w;++j)for(auto [q,d]:brush)if(std::abs(i-q.r)+std::abs(j-q.c)<=d)cleared[i][j]='.';
        ck(diamond_wall_erasure(land,brush)==cleared);
        std::vector<int> rows,cols;for(int i=2;i<=h*2;i+=2)if(ri(2))rows.push_back(i);
        for(int i=2;i<=w*2;i+=2)if(ri(2))cols.push_back(i);
        std::vector<Cell> points;for(int j=0;j<8;++j)points.push_back({1+2*ri(h+1),1+2*ri(w+1)});
        auto bounds=cut_point_portions(2*h+2,2*w+2,rows,cols,points);int lo=8,hi=0;
        rows.push_back(2*h+2);cols.push_back(2*w+2);int top=0;
        for(int b:rows){int left=0;for(int right:cols){int cnt=0;for(auto pt:points)cnt+=top<pt.r&&pt.r<b&&left<pt.c&&pt.c<right;
            lo=std::min(lo,cnt);hi=std::max(hi,cnt);left=right;}top=b;}
        ck(bounds.first==static_cast<std::size_t>(lo)&&bounds.second==static_cast<std::size_t>(hi));
        std::vector<std::vector<std::uint64_t>> val(h,std::vector<std::uint64_t>(w));for(auto& row:val)for(auto& z:row)z=1+ri(14);
        int factor=1+ri(4),best=0;
        std::vector<char> reach(1<<n);reach[1<<first]=1;
        for(int mask=0;mask<(1<<n);++mask)if(reach[mask]){int sum=0;for(int j=0;j<n;++j)if((mask>>j)&1)sum+=static_cast<int>(val[j/w][j%w]);
            best=std::max(best,sum);for(int k=0;k<n;++k)if(!((mask>>k)&1)&&val[k/w][k%w]*factor<static_cast<std::uint64_t>(sum))
                for(int j=0;j<n;++j)if(((mask>>j)&1)&&std::abs(j/w-k/w)+std::abs(j%w-k%w)==1)reach[mask|(1<<k)]=1;}
        auto growth=slime_frontier_growth(val,s,factor);ck(growth.volume==static_cast<std::uint64_t>(best));
        std::uint64_t volume=val[s.r][s.c];std::set<int> acquired{first};
        for(auto q:growth.order){bool adj=false;for(int u:acquired)adj|=std::abs(u/w-q.r)+std::abs(u%w-q.c)==1;
            ck(adj&&!acquired.count(q.r*w+q.c)&&val[q.r][q.c]*factor<volume);volume+=val[q.r][q.c];acquired.insert(q.r*w+q.c);}
        ck(volume==growth.volume);
        auto alt=alternating_axis_maze(land,s,t);int shortest=100;
        for(int axis=0;axis<2;++axis){
            std::vector<int> positions{first};
            for(int step=0;step<=2*n;++step){
                if(std::find(positions.begin(),positions.end(),last)!=positions.end())shortest=std::min(shortest,step);
                std::set<int> next;for(int u:positions)for(int v=0;v<n;++v){int x=std::abs(u/w-v/w),y=std::abs(u%w-v%w);
                    if(land[v/w][v%w]=='.'&&x+y==1&&x==((step+axis)&1))next.insert(v);}
                positions.assign(next.begin(),next.end());}}
        ck((alt?static_cast<int>(alt->size())-1:100)==shortest);
        if(alt){ck(alt->front()==s&&alt->back()==t);int previous=-1;
            for(std::size_t j=1;j<alt->size();++j){auto u=(*alt)[j-1],v=(*alt)[j];int dr=std::abs(u.r-v.r);
                ck(dr+std::abs(u.c-v.c)==1&&land[v.r][v.c]=='.'&&dr!=previous);previous=dr;}}
        int radius=ri(4),humid=-1;auto covered=[&](Cell p1,Cell p2){int acc=0;for(int k=0;k<n;++k){int i=k/w,j=k%w;
            if(land[i][j]=='.'&&std::min(std::abs(i-p1.r)+std::abs(j-p1.c),std::abs(i-p2.r)+std::abs(j-p2.c))<=radius)++acc;}return acc;};
        for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(land[i/w][i%w]=='.'&&land[j/w][j%w]=='.')humid=std::max(humid,covered({i/w,i%w},{j/w,j%w}));
        auto fac=two_diamond_facilities(land,radius);ck((fac?fac->covered:-1)==humid);
        if(fac)ck(fac->first!=fac->second&&land[fac->first.r][fac->first.c]=='.'&&land[fac->second.r][fac->second.c]=='.'&&covered(fac->first,fac->second)==humid);
        int len=1+ri(5);Bits digits(len,std::string(len,'0'));for(auto& row:digits)for(auto& x:row)x=char('0'+ri(10));int top_num=-1;
        auto eval=[&](int r,int c,int a,int b){int number=0;for(int i=0;i<len;++i)number=number*10+digits[(r+a*i+len*len)%len][(c+b*i+len*len)%len]-'0';return number;};
        for(int i=0;i<len;++i)for(int j=0;j<len;++j)for(int v=-1;v<=1;++v)for(int z=-1;z<=1;++z)if(v||z)top_num=std::max(top_num,eval(i,j,v,z));
        auto ray=torus_ray_maximum_word(digits);ck(std::stoi(ray.digits)==top_num&&eval(ray.start.r,ray.start.c,ray.step.r,ray.step.c)==top_num);
    }
    std::cout<<checks<<" oracle/witness checks passed\n";
}
}
int main(){test();}
