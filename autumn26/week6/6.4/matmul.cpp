#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <cstdlib>
#include <iomanip>
#include <sstream>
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

std::vector<std::vector<double>> row_to_col(std::vector<std::vector<double>> min){
    std::vector<double> tmp;
    std::vector<std::vector<double>> out;
    //cylce through rows
    for (int row=0; row<min.size(); row++){
        //cycle through columns
        for(int col=0; col<min[0].size(); col++){
            // map swap the row and column index and copy into new matrix
            tmp.push_back(min[col][row]);
        }
        out.push_back(tmp);
        tmp.clear();
    }
    return out;
}

double dot_product(std::vector<double> vin1, std::vector<double> vin2){
        double sum=0;
        for(int i=0; i<vin1.size(); i++){
        sum = sum + (vin1[i]*vin2[i]);
        }
    return sum;
}


std::vector<std::vector<double>> iterate_dot_product(const std::vector<std::vector<double>>& m1,
    const std::vector<std::vector<double>>& m2comp){
    std::vector<std::vector<double>> out;
    std::vector<double> tmp;
    //iterate dot product of each row of the vectors
    //for each value of the vector we need to take the row of the first matrix and dot it with the row of the 2nd complement matrix
        for (int row1 = 0; row1<m1.size(); row1++){
            for(int row2 = 0; row2<m2comp.size(); row2++){
                //using tmp ot store each row of the output matrix
                tmp.push_back(dot_product(m1[row1], m2comp[row2]));
            }
            out.push_back(tmp);
            tmp.clear();
        }
    return out;
    }

int main(int argc, char* argv[]){

    if(argc != 3){
        std::cout << "two arguments needed" << std::endl;
        return EXIT_FAILURE;
    }
    std::vector<std::vector<double>> m1 = read_matrix_from_file(argv[1]);
    std::vector<std::vector<double>> m2 = read_matrix_from_file(argv[2]);
    std::vector<std::vector<double>> m2comp = row_to_col(m2);
    std::vector<std::vector<double>> m3 = iterate_dot_product(m1, m2comp);

    std::cout << "the comp matrix = " << std::endl;
for (int i = 0; i<m2comp.size(); i++){
        for (int j = 0; j<m2comp[0].size(); j++){
            std::cout << m2comp[i][j] << " ";
        }
        std:: cout << std::endl;
        // I have to go back and reprogram a bunch of this
        // make sure you revise the argument thing before exam
    }

    std::cout << "the dot product = " << std::endl;
    for (int i = 0; i<m3.size(); i++){
        for (int j = 0; j<m3[0].size(); j++){
            std::cout << m3[i][j] << " ";
        }
        std:: cout << std::endl;
        // I have to go back and reprogram a bunch of this
        // make sure you revise the argument thing before exam
    }
}
