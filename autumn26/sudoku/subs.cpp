#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>

int twod_to_oned(int row, int col, int rowlen){
    return row*rowlen+col;
}

void get_subsq(int subs, const std::vector<int>& in, std::vector<int>& out){
    int rowlen = std::sqrt(in.size());
    int sublen = std::sqrt(rowlen);
    int col = 0, row = 0;
    for (int i=1; i<subs+1; i++){
        col = col + sublen;
        if (i % sublen == 0){
            col = 0;
            row = row + sublen;
        }
    }
    int storecol = col, storerow = row;
    for(int i=row; i<(storerow+sublen); i++){
        for(int j=col; j<(storecol+sublen); j++){
           out.push_back(in[twod_to_oned(i, j, rowlen)]);
        }
        col = storecol;
    }
}

int main(int argc, char* argv[]){

    if(argc != 2){
        std::cout << "one argument needed" << std::endl;
        return EXIT_FAILURE;
    }

    std::vector<int> s, t;

    std::ifstream infile;
    infile.open(argv[1]);

    if(!infile.is_open()){
        std::cout << "error, can't open input file" << std::endl;
        return EXIT_FAILURE;
    }

    int tmp;

    while(infile >> tmp){
        s.push_back(tmp);
    }
    get_subsq(0, s, t);
    for (int i=0; i<t.size(); i++){
        std::cout << t[i] << " ";
    }
std::cout << std::endl;
    t.clear();


 get_subsq(1, s, t);
    for (int i=0; i<t.size(); i++){
        std::cout << t[i] << " ";
    }
std::cout << std::endl;
    t.clear();


 get_subsq(2, s, t);
    for (int i=0; i<t.size(); i++){
        std::cout << t[i] << " ";
    }
std::cout << std::endl;
    t.clear();


 get_subsq(3, s, t);
    for (int i=0; i<t.size(); i++){
        std::cout << t[i] << " ";
    }
std::cout << std::endl;
}