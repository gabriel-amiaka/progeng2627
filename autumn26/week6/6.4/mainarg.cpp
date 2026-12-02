#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <cstdlib>
//Write a program which accepts one command line argument representing a text file (or a .cpp file, which is a form of text file) and prints its content on the screen.
int main (int argc, char* argv[]){
std::ifstream infile;
infile.open(argv[1]);
if (!infile.is_open()){
    std::cout << "Please enter a valid filename" << std::endl;
    return EXIT_FAILURE;
}

std::vector<std::string> v;
std::string tmp;
while(infile >> tmp){
    v.push_back(tmp);
}
infile.close();
for(int i=0;i<v.size();i++){
    std::cout << v[i] << std::endl;
}

}