#include <iostream>
#include <vector>

void rewrite_row(const int& wordindex, const int& row, const std::string& word, std::vector<std::string>& grid){
    for (int i=0; i<wordindex; i++){
        std::cout << "replacing " << grid[row][i] << " with #" << std::endl;
        grid[row][i] = '#';
    }   
    for (int i=wordindex, j = 0; j<word.size(); i++, j++){
        std::cout << "replacing " << grid[row][i] << " with" << word[j] << std::endl;
        grid[row][i] = word[j];
    }
    for (int i=(wordindex + word.size()); i<grid[0].size(); i++){
        std::cout << "replacing " << grid[row][i] << " with #" << std::endl;
        grid[row][i] = '#';
    }
}
void search_row(const int& row, std::vector<std::string>& grid, const std::string& word, bool word_found){
    std::vector<std::string> store=grid;
    int wordindex;
    for (int i = 0; i<grid[0].size(); i++){
        if (word[0] == grid[row][i] && (i + word.size())<grid[0].size()){
            wordindex = i;
            int j = 0, k=wordindex;
            for (j, k; grid[row][k] == word[j] && j < word.size(); k++, j++){
                std::cout << j << std::endl;
            }
            std::cout << "j size - " << j << std::endl;
            std::cout << "word size - " << word.size() << std::endl;
            if (j == word.size()){
                word_found = true;
                std::cout << "if state enter" << wordindex << row << word << std::endl;
                rewrite_row(wordindex, row, word, grid);
            }
        }
    }
    std::cout << "grid[0]" << grid[0] << std::endl;
    if (store == grid){
        word_found = false;
        wordindex = grid[0].size();
        rewrite_row(wordindex, row, word, grid);
    }
}
int main(){
    bool word_found;
    int row=0;
    std::string word = "pear";
    std::vector<std::string> grid {"erpearygj", "egjtuoasx"};
    search_row(row, grid, word, word_found);
    for (int i=0; i<grid.size(); i++){
        std::cout << grid[i];
    }
std::cout << std::endl;
}