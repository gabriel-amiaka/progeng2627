#include<iostream>
#include<string>
#include<vector>
#include<cstdlib>
#include<fstream>

int search_vector(const std::string& s,const std::vector<std::string>& vin){
    for (int i=0; i<vin.size(); i++){
        if (vin[i] == s){
            return i;
        }
    }
    return -1;
}

void intersection_vector(const std::vector<std::string>& vin1, const std::vector<std::string>& vin2, std::vector<std::string>& vout){
    for (int i=0; i<vin2.size(); i++){
        int index = search_vector(vin2[i], vin1);
        if (index != -1){
            vout.push_back(vin2[i]);
        }
    }
}

void union_vector(const std::vector<std::string>& vin1, const std::vector<std::string>& vin2, std::vector<std::string>& vout){
    vout = vin1;
    for (int i=0; i<vin2.size(); i++){
        
        int index = search_vector(vin2[i], vout);
        if (index == -1){
            vout.push_back(vin2[i]);
        }
}
}

int main() {
    std::string inputfilename1, inputfilename2;
    std::cout << "Please input the warehouse data set txt. files" << std::endl;
    std::cin >> inputfilename1 >> inputfilename2;
    std::ifstream infile1, infile2;
    infile1.open(inputfilename1);
    if (!infile1.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }
    infile2.open(inputfilename2);
    if (!infile2.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }
    std::string tmp;
    std::vector<std::string> v, w, x, y;
    while(infile1 >> tmp){
        v.push_back(tmp);
    }
    infile1.close();
    while(infile2 >> tmp){
        w.push_back(tmp);
    }
    infile2.close();
    
    union_vector(v, w, x);
    intersection_vector(v, w, y);
    
    std::ofstream outfile1 ("union.txt");
    std::ofstream outfile2 ("intersection.txt");
    
    for (int i=0; i<x.size(); i++){
    outfile1 << x[i] << std::endl;
    }
    for (int i=0; i<y.size(); i++){
    outfile2 << y[i] << std::endl;//CHECK
    }
    outfile1.close();
    outfile2.close();
}