#include <iostream>
#include <vector>
#include <string>


void rewrite_row(const int& wordindex, const int& row, const std::string& word, std::vector<std::string>& grid){
    int i;
    for (i=0; i<wordindex; i++){
        std::cout << "replacing " << grid[row][i] << " with #" << std::endl;
        grid[row][i] = '#';
    }   
    if (i < grid[0].size()){
    for (int i=wordindex, j = 0; j<word.size(); i++, j++){
        std::cout << "replacing " << grid[row][i] << " with " << word[j] << std::endl;
        grid[row][i] = word[j];
    }
    }
    for (int i=(wordindex + word.size()); i<grid[0].size(); i++){
        std::cout << "replacing " << grid[row][i] << " with #" << std::endl;
        grid[row][i] = '#';
    }
}


int main(){
    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };
    int row=0, wordindex=2;
    std::string word = "apple";


    rewrite_row(wordindex, row, word, grid);
    std::cout << grid [0] << std::endl;
    row=1, wordindex=7;
    rewrite_row(wordindex, row, word, grid);
    std::cout << grid [1] << std::endl;



}