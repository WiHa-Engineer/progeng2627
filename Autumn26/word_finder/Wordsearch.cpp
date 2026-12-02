#include <iostream>
#include <vector>
#include <string>

// the function checks for word
// using one starting point and one direction 
// given from the parameters
bool check_match(
    const std::vector<std::string>& grid, 
    const std::string& word,
    int start_row, int start_col,
    int d_row, int d_col
    // d for direction
) 
{
    int num_rows = grid.size();
    int num_cols = grid[0].size();

    for(int i = 0; i < word.size(); i++){
        int row = start_row + i * d_row;
        int col = start_col + i * d_col;

        //check if the position has exceeded the dimensions of the grid
        if(row < 0 || row >= num_rows){
            return false;
        }
        if(col < 0 || col >= num_cols){
            return false;
        }

        if(grid[row][col] != word[i]){
            return false;
        }
    }
    // if every letter is found, it never returns false and reaches here
    return true;
}


// this function locates the words from the vector of words
// also it indicates the direction of the found word
bool position_finder(
    const std::vector<std::string>& grid, 
    const std::string& word,
    int& found_row,
    int& found_col,
    int& found_d_row,
    int& found_d_col
)
{
    for(int i = 0; i < grid.size(); i++){
        for (int j = 0; j < grid[0].size(); j++){
            if(check_match(grid, word, i, j, 0, 1) == true){
                found_row = i;
                found_col = j;
                found_d_row = 0;
                found_d_col = 1;
                return true;
            }

            if(check_match(grid, word, i, j, 1, 0) == true){
                found_row = i;
                found_col = j;
                found_d_row = 1;
                found_d_col = 0;
                return true;
            }
        }
    }
    return false;
}


// the function solution_grid has the same shape as grid
// but every character which isn't part of a word being searched for
// is replaced with '#'
std::vector<std::string> hashtag_grid(
    const std::vector<std::string>& grid
)
{
    std::vector<std::string> blank_grid;

    for(int i = 0; i < grid.size(); i++){
        std::string blank_row(grid[i].size(), '#');
        blank_grid.push_back(blank_row);
    }
    return blank_grid;
}


// must use this for cohort cohesion
void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
)
{
    solution = hashtag_grid(grid);
    not_found.clear();

    for(int i = 0; i < words.size(); i++){
        const std::string& word = words[i];
        int row, col, d_row, d_col;

        if(position_finder(grid, word, row, col, d_row, d_col)){
            for(int j = 0; j < word.size(); j++){
                int r = row + j * d_row;
                int c = col + j * d_col;
                solution[r][c] = word[j];
            }
        }
        else{
            not_found.push_back(word);
        }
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