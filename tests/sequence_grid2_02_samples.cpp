#include "../daily/algorithm/ColumnAddRowResetQueries.hpp"
#include "../daily/algorithm/FallingHorizontalBars.hpp"
#include <iostream>
using namespace eez::daily::board;
int main(int argc,char** argv){
    if(argc!=2)return 1;
    int h,w,n;std::cin>>h>>w>>n;
    if(std::string(argv[1])=="abc253_f"){
        std::vector<MatrixEdit> a;
        while(n--){int op,i,j,v;std::cin>>op;if(op==1){std::cin>>i>>j>>v;a.push_back(MatrixEdit::add(i-1,j,v));}
            else if(op==2){std::cin>>i>>v;a.push_back(MatrixEdit::reset(i-1,v));}
            else {std::cin>>i>>j;a.push_back(MatrixEdit::get(i-1,j-1));}}
        for(auto x:column_add_row_reset_queries(h,w,a))std::cout<<x<<'\n';
    }else if(std::string(argv[1])=="abc382_f"){
        std::vector<HorizontalBar> a;
        while(n--){int r,c,len;std::cin>>r>>c>>len;a.push_back({r-1,c-1,c-1+len});}
        for(auto x:falling_horizontal_bars(h,w,a))std::cout<<x+1<<'\n';
    }else return 1;
}
