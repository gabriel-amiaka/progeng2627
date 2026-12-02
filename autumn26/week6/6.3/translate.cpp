#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <cstdlib>
// Code dict file into alternating vectors (vin1 vin2), code listing into one vector (vl), search listing for strings in common with vin1, if true pushback that index from vin2, if false pushback from vl from that index, then print the referenced vector on the outfile
 void translate(const std::vector<std::string>& vin1, const std::vector<std::string>& vin2, const std::vector<std::string>& vin3, std::vector<std::string>& vout){    
    std::string k;
    for (int i = 0; i < vin1.size(); i++){
        for (int j = 0; j < vin2.size(); j++){
            
            if (vin1[i] == vin2[j]){
                k = vin3[j];
                j = vin2.size();
            }
            else{
                k = vin1[i];
            }
        }
        vout.push_back(k);
    }
}


int main(){
    /*std::string inputfilename1, inputfilename2;
    std::cout << "Please input the warehouse data set txt. files" << std::endl;
    std::cin >> inputfilename1 >> inputfilename2;
    std::ifstream infile1, infile2;*/
    std::string inputfilename1, inputfilename2;
    std::cout << "enter the listing and the dictionary txt files" << std::endl;
    std::cin >> inputfilename1 >> inputfilename2;
    std::ifstream infile1, infile2;
    infile1.open(inputfilename1);
    if (!infile1.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }
    std::vector<std::string> v, w, x, y;
    std::string tmp;
     while(infile1 >> tmp){
        v.push_back(tmp);
        infile1.close();
     }
    infile2.open(inputfilename2);
    if (!infile2.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }

        int i = 2;
         while(infile2 >> tmp){
        if (i % 2)
            w.push_back(tmp);
        else {
         x.push_back(tmp);

        }
        i++;
    }
    infile2.close();
for(int i=0; i<v.size(); i++){
    std::cout << v[i] << std::endl;
}
for(int i=0; i<w.size(); i++){
    std::cout << v[i] << std::endl;
}
for(int i=0; i<x.size(); i++){
    std::cout << v[i] << std::endl;
}
    /*
    translate(v, w, x, y);
    std::ofstream outfile1 ("translation.txt");
    for (int i=0; i<y.size(); i++){
    outfile1 << y[i] << std::endl;
    }

    outfile1.close();*/
}
