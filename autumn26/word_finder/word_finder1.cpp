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
        std::cout << "replacing " << grid[row][i] << " with" << word[j] << std::endl;
        grid[row][i] = word[j];
    }
    for (int i=(wordindex + word.size()); i<grid[0].size(); i++){
        std::cout << "replacing " << grid[row][i] << " with #" << std::endl;
        grid[row][i] = 'q#';
    }
}
}

void rewrite_col(const int& wordindex, const int& col, const std::string& word, std::vector<std::string>& grid){
    for (int i=0; i<wordindex; i++){
        std::cout << "replacing " << grid[i][col] << " with #" << std::endl;
        grid[i][col] = '#';
    }   
    for (int i=wordindex, j = 0; j<word.size(); i++, j++){
        std::cout << "replacing " << grid[i][col] << " with" << word[j] << std::endl;
        grid[i][col] = word[j];
    }
    for (int i=(wordindex + word.size()); i<grid[0].size(); i++){
        std::cout << "replacing " << grid[i][col] << " with #" << std::endl;
        grid[i][col] = '#';
    }
}
/*void rewrite_row(const int& wordindex, const int& row, const std::string& word, std::vector<std::string>& grid){
    for (int i=0; i<wordindex; i++){
        grid[row][i] = '#';
    }
    int j = 0;
    for (int i=wordindex; i<word.size(); i++){
        grid[row][i] = word[j];
    }
}
void rewrite_col(const int& wordindex, const int& col, const std::string& word, std::vector<std::string>& grid){
    for (int i=0; i<wordindex; i++){
        grid[i][col] = '#';
    }
    int j = 0;
    for (int i=wordindex; i<word.size(); i++){
        grid[i][col] = word[j];
    }
}
*/

int search_vector(const std::string& s,const std::vector<std::string>& vin){
    for (int i=0; i<vin.size(); i++){
        if (vin[i] == s){
            return i;
        }
    }
    return -1;
}

std::vector<std::string> intersection(const std::vector<std::string>& missing1, const std::vector<std::string>& missing2){
    std::vector<std::string> out;
    for (int i=0; i<missing1.size(); i++){
        int index = search_vector(missing1[i], missing2);
        if (index != -1){
            out.push_back(missing1[i]);
        }
    }
    return out;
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

void search_col(const int& col, std::vector<std::string>& grid, const std::string& word){
    std::vector<std::string> store=grid;
    int wordindex;
    for (int i = 0; i<grid[0].size(); i++){
        if (word[0] == grid[i][col] && (i + word.size())<grid[0].size()){
            wordindex = i;
            int j = 0, k=wordindex;
            for (j, k; grid[k][col] == word[j] && j < word.size(); k++, j++){
                std::cout << j << std::endl;
            }
            std::cout << "j size - " << j << std::endl;
            std::cout << "word size - " << word.size() << std::endl;
            if (j == word.size()){
                std::cout << "if state enter" << wordindex << col << word << std::endl;
                rewrite_col(wordindex, col, word, grid);
            }
        }
    }
    std::cout << "grid[0]" << grid[0] << std::endl;
    if (store == grid){
    wordindex = grid[0].size();
    rewrite_col(wordindex, col, word, grid);
    }
}

/*void intersection_vector(const std::vector<std::string>& vin1, const std::vector<std::string>& vin2, std::vector<std::string>& vout){
    for (int i=0; i<vin2.size(); i++){
        int index = search_vector(vin2[i], vin1);
        if (index != -1){
            vout.push_back(vin2[i]);
        }
    }
}
 */
/*std::vector<std::string> search_row(const int& row, std::vector<std::string>& grid, const std::string& word){
    std::vector<std::string> out=grid;
    int wordindex;
    for (int i = 0; i<grid[0].size(); i++){
        if (word[0] == grid[row][i], (i + word.size())<grid[0].size()){
            int j = 0;
            wordindex = i;
            for (int i; i<(wordindex+word.size()); i++){
                if (grid[row][i] != word[j]){
                    out = grid;
                    return out;
                    j++;
                }
            }
        }
    }
    rewrite_row(wordindex, row, word, grid);
    return grid;
}

std::vector<std::string> search_col(const int& col, std::vector<std::string>& grid, const std::string& word){
    std::vector<std::string> out=grid;    
    int wordindex;
    for (int i = 0; i<grid[0].size(); i++){
        if (word[0] == grid[i][col], (i + word.size())<grid[0].size()){
            int j = 0;
            wordindex = i;
            for (int i; i<(wordindex+word.size()); i++){
                if (grid[i][col] != word[j]){
                    out = grid;
                    return out;
                    j++;
                }
            }
        }
    }
    rewrite_col(wordindex, col, word, grid);
    return grid;
}
*/
std::vector<std::string> iterate_rows(const std::vector<std::string>& grid, const std::vector<std::string>& words, std::vector<std::string>& missing){
    std::vector<std::string> storegrid = grid; 
    std::vector<std::string> newgrid = grid;
    bool word_found;
    for (int i=0; i<newgrid.size(); i++){
        for (int j=0; j<words.size(); j++){
            search_row(i, newgrid, words[j], word_found);
            if (word_found == true){
                j = words[j].size();
            }
            else {
                missing.push_back(words[j]);
            }
           
        }
        }
    
    return newgrid;
}
std::vector<std::string> iterate_cols(const std::vector<std::string>& grid, const std::vector<std::string>& words, std::vector<std::string>& missing){
    std::vector<std::string> storegrid = grid; 
    std::vector<std::string> newgrid = grid;
    for (int i=0; i<newgrid.size(); i++){
        for (int j=0; j<words.size(); j++){
            search_col(i, newgrid, words[j]);
            if (storegrid == newgrid){
                missing.push_back(words[j]);
            }
            storegrid = newgrid;

        }
    }
    return newgrid;
}

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    std::vector<std::string> missing1, missing2;
    solution = iterate_rows(grid, words, missing1);
    solution = iterate_cols(solution, words, missing2);
    not_found = intersection (missing1, missing2);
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

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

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