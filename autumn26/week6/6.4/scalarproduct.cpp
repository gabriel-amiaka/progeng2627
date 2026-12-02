#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <cstdlib>
#include <iomanip>
#include <sstream>

std::vector<double> read_vector_from_file(std::string input_file){

    std::ifstream infile;
    infile.open(input_file);
    if(!infile.is_open()){
        std::cout << "error opening file " << input_file << std::endl;
        std::exit(EXIT_FAILURE);
    }

    double term;
    std::vector<double> out;

    while(infile >> term){
        out.push_back(term);
    }

    return out;
}
    double dot_product(std::vector<double> vin1, std::vector<double> vin2){
        double tmp, out=0;
        for(int i=0; i<vin1.size(); i++){
    tmp = vin1[i]*vin2[i];
    out = tmp + out;
    }
    return out;
}

int main(int argc, char* argv[]){

    if(argc != 3){
        std::cout << "two arguments needed" << std::endl;
        return EXIT_FAILURE;
    }

    std::vector<double> m1 = read_vector_from_file(argv[1]);
    std::vector<double> m2 = read_vector_from_file(argv[2]);
    double m3 = dot_product(m1, m2);

    std::cout << "the dot product = " << m3 << std::endl;
}
