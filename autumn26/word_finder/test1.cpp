#include <iostream>
#include <vector>
#include <string>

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

    std::cout << grid[0] << std::endl;
    std::cout << grid[0][0] << std::endl;
    std::cout << grid[1][0] << std::endl;

    grid[0].replace(0, 1, "y");
    grid[1][0] = 'k';

    std::cout << grid[0][0] << std::endl;

    std::cout << grid[1][0] << std::endl;


}
