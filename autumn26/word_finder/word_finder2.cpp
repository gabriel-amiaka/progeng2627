#include <iostream>
#include <vector>
#include <string>

std::vector<std::string> rewrite_grid()

std::vector<std::string> rewrite_row(const int& wordindex, const int& row, const std::string& word, std::vector<std::string>& grid){
    int i;
    for (i = 0; i < wordindex; i++){
        grid[row][i] = '#';
    }
    if (i < grid[0].size()){
        int j=0;

        while (j < word.size()){
            grid[row][i] = word[j];
            j++, i++;
        }

        while (i < grid[0].size()){
            grid[row][i] = '#';
            i++;
        }
        /*for (j, i; j < word.size(); j++, i++){
            grid[row][i] = word[j];
        }
   
        for (i; i<grid[0].size(); i++){
            grid[row][i] = '#';
        }*/
    }
    return grid;
}

std::vector<std::string> rewrite_col(const int& wordindex, const int& col, const std::string& word, std::vector<std::string>& grid){
int i;
    for (i = 0; i < wordindex; i++){
        grid[i][col] = '#';
    }
    if (i < grid.size()){
        for (int j = 0; j < word.size(); j++){
            grid[i][col] = word[j];
        }
        i = i+word.size();
        for (i; i<grid[0].size(); i++){
            grid[i][col] = '#';
        }
    }
    return grid;
}

bool check_row_word(const int& row, std::vector<std::string>& grid, const std::string& word, const int& wordindex){
    for (int i = wordindex, k=0; i<(word.size()+wordindex); i++, k++){
        if (grid[row][i] != word[k]){
            return false;
        }
    }
    return true;
}



std::vector<std::string> search_row(const int& row, std::vector<std::string>& grid, const std::string& word, bool word_found){
    
    for (int i = 0; i<grid[0].size(); i++){
        if (grid[row][i] == word[0] && word.size()<=(grid[0].size()-i)){
            if (check_row_word(row, grid, word, i)){
                word_found = true;
                return rewrite_row(i, row, word, grid);
            }
        }
    }
    word_found = false;
    return rewrite_row(grid[0].size(), row, word, grid);
}

std::vector<std::string> iterate_rows(const std::vector<std::string>& grid, const std::vector<std::string>& words, std::vector<std::string>& missing){
    std::vector<std::string> grid = newgrid;
    bool word_found;
    for (int i = 0; i<grid.size(); i++){
        for (int j = 0; j<words.size(); j++)
        newgrid = search_row(i, grid, words[j], word_found)
        if (word_found == true){
            return newgrid;
        }
    }
}
int main(){
    std::string word = "fear";
    std::vector<std::string> grid {"erpearygj", "egjtuoasx"};
    std::vector<std::string> newgrid = search_row(0, grid, word);
    for (int i=0; i<grid.size(); i++){
        std::cout << newgrid[i];
    }
std::cout << std::endl;
}
/*
std::vector<string> search_row(const int& row, std::vector<std::string>& grid, const std::string& word){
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
        return grid;
    }
}
*/