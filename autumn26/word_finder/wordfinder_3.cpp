#include <iostream>
#include <vector>
#include<string>

void rewrite_row(const int& wordindex, const int& row, const std::string& word, std::vector<std::string>& newgrid){
    for (int j = 0, i = wordindex; i<(wordindex+word.size()); i++, j++){
        newgrid[row][i] = word[j];
    }
}

void rewrite_col(const int& wordindex, const int& col, const std::string& word, std::vector<std::string>& newgrid){
    for (int j = 0, i = wordindex; i<(wordindex+word.size()); i++, j++){
        newgrid[i][col] = word[j];
    }
}

std::vector<std::string> hashtag_grid(const std::vector<std::string>& grid){
    std::string hash_row;
    for (int i=0; i<grid[0].size(); i++){
        hash_row.push_back('#');
    }
    std::vector<std::string> out;
    for (int i=0; i<grid.size(); i++){
        out.push_back(hash_row);
    }
    return out;
}
bool check_row_word(const int& row, const std::vector<std::string>& grid, const std::string& word, const int& wordindex){
    for (int i = wordindex, k=0; i<(word.size()+wordindex); i++, k++){
        if (grid[row][i] != word[k]){
            return false;
        }
    }
    return true;
}

bool check_col_word(const int& col, const std::vector<std::string>& grid, const std::string& word, const int& wordindex){
    for (int i = wordindex, k=0; i<(word.size()+wordindex); i++, k++){
        if (grid[i][col] != word[k]){
            return false;
        }
    }
    return true;
}


void search_row(const int& row, const std::vector<std::string>& grid, const std::string& word, std::vector<int>& word_row, std::vector<std::string>& row_words, std::vector<int>& row_index){

    for (int i = 0; i<grid[0].size(); i++){
        if (grid[row][i] == word[0] && word.size()<=(grid[0].size()-i)){
            if (check_row_word(row, grid, word, i)){
                word_row.push_back(row);
                row_words.push_back(word);
                row_index.push_back(i);
            }
        }
    }
}

void search_col(const int& col, const std::vector<std::string>& grid, const std::string& word, std::vector<int>& word_col, std::vector<std::string>& col_words, std::vector<int>& col_index){
    for (int i = 0; i<grid.size(); i++){
        if (grid[i][col] == word[0] && word.size()<=(grid.size()-i)){
            if (check_col_word(col, grid, word, i)){
                word_col.push_back(col);
                col_words.push_back(word);
                col_index.push_back(i);
            }
        }
    }
}

void iterate_row_write (std::vector<std::string>& newgrid, std::vector<int>& word_row, const std::vector<std::string>& row_words, const std::vector<int>& row_index){
    for (int i=0; i<row_words.size(); i++){
     rewrite_row(row_index[i], word_row[i], row_words[i], newgrid);
    }
}

void iterate_col_write (std::vector<std::string>& newgrid, std::vector<int>& word_col, const std::vector<std::string>& col_words, const std::vector<int>& col_index){
    for (int i=0; i<col_words.size(); i++){
     rewrite_col(col_index[i], word_col[i], col_words[i], newgrid);
    }
}
int search_vector(const std::string& s,const std::vector<std::string>& vin){
    for (int i=0; i<vin.size(); i++){
        if (vin[i] == s){
            return i;
        }
    }
    return -1;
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

std::vector<std::string> missing_words(const std::vector<std::string>& row_words, const std::vector<std::string>& col_words, const std::vector<std::string>& wordlist){
    std::vector<std::string> included;
    included.clear();
    union_vector(row_words, col_words, included);
    std::vector<std::string> out;
    for (int i = 0; i<wordlist.size(); i++){
        if (search_vector(wordlist[i], included) == -1){
            out.push_back(wordlist[i]);
        }
    }
    return out;
}

void iterate_rowsearch(const std::vector<std::string>& grid, const std::vector<std::string>& words, std::vector<int>& word_row, std::vector<std::string>& row_words, std::vector<int>& row_index){
    // for every row
    for (int i = 0; i<grid.size(); i++){
        //for every word
        for(int j = 0; j<words.size(); j++){
        search_row(i, grid, words[j], word_row, row_words, row_index);
        }
    }
}

void iterate_colsearch( 
    const std::vector<std::string>& grid,
    const std::vector<std::string>& words, 
    std::vector<int>& word_col,
    std::vector<std::string>& col_words,
    std::vector<int>& col_index)
    {
    //for every col
    for(int i = 0; i<grid[0].size(); i++){
        //for every word
        for(int j = 0; j<words.size(); j++){
        search_col(i, grid, words[j], word_col, col_words, col_index);
        }
    }
}

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    std::vector<std::string> newgrid = grid, row_words, col_words;
    std::vector<int> word_row, row_index, word_col, col_index;
    newgrid = hashtag_grid(newgrid);

    iterate_rowsearch(grid, words, word_row, row_words, row_index);
    iterate_colsearch(grid, words, word_col, col_words, col_index);
    iterate_row_write(newgrid, word_row, row_words, row_index);
    iterate_col_write(newgrid, word_col, col_words, col_index);
    solution = newgrid;
    not_found = missing_words(row_words, col_words, words);
}
int main(){

        std::vector<std::string> grid = {
        "zapplexyzwxbotyz"
    };

    std::vector<std::string> words = {"bot", "apple"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found, expected_not_found;
    expected_not_found.clear();
    not_found.clear();
    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#####bot##"
    };

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}