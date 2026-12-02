#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>

std::vector<double> line_to_vector(std::string s){

    std::stringstream ss;
    std::string tmp;
    std::vector<double> out;

    // we can use a stringstream as if it were a stream object 
    // such as std::cout or something of type
    // std::ifstream or std::ofstream

    ss << s;
    while(ss >> tmp){
        // std::stod converts from string to double
        out.push_back(std::stod(tmp));
    }
    return out;
}

std::vector<std::vector<double>> read_matrix_from_file(std::string input_file){

    std::ifstream infile;
    infile.open(input_file);
    if(!infile.is_open()){
        std::cout << "error opening file " << input_file << std::endl;
        std::exit(EXIT_FAILURE);
    }

    std::string line;
    std::vector<std::vector<double>> out;

    // std::getline reads a whole line as a string
    // by default the separator is the newline
    // rather than any whitespace
    while(std::getline(infile, line)){
        out.push_back(line_to_vector(line));
    }

    return out;
}

std::vector<double> extract(std::vector<std::vector<double>> min, int col){
    std::vector<double> row, out;
    int tmp = col - 1;
    for (int i=0; i<min.size(); i++){
        row = min[i];
        out.push_back(row[tmp]);
}
return out;
}

int main(int argc, char* argv[]){
    if (argc != 3){
        std::cout << "One matrix txt. file needed, one column number needed" << std::endl;
        return EXIT_FAILURE;
    }
std::vector<std::vector<double>> m1 = read_matrix_from_file(argv[1]);
std::vector<double> colv = extract(m1, std::stoi(argv[2]));
std::cout << "this is the extracted column " << argv[2] << std::endl;
for (int i = 0; i<colv.size(); i++){
    std::cout << colv[i] << std::endl;
}
}
