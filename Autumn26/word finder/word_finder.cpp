#include <iostream>
#include <vector>
#include <string>



void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
) { 
    std::vector<std::string> grid_transpose;   
    std::vector<std::pair<std::string, bool>> solution_pool;
    std::vector<std::pair<int, int>> coordinates;
    std::size_t row_len = grid[0].size();
    int col_len = size(grid);
    std::vector<std::vector<char>> solutionArray(
        col_len, std::vector<char>(row_len, '#')
    );

    for(const std::string& myWord : words) {
        solution_pool.push_back({myWord, true});
    }
    // std::string total_grid_row = "";
    // std::string total_grid_col = "";
    // for(const std::string& it : grid) {
    //     total_grid_row.append(it);
    // }
    // std::cout << total_grid_row << std::endl;
  
    for(int i = 0; i < row_len; i++) {
        std::string temp = "";
        for(int j = 0; j < col_len; j++) {
            temp.push_back(grid[j][i]); 
        }
        grid_transpose.push_back(temp);
    }
    // for(std::string it : grid_transpose) {std::cout << it << std::endl;}
    //std::cout << total_grid_col << std::endl;

    for(int i = 0; i < solution_pool.size(); i++) {
        if (solution_pool[i].first.size() > row_len && solution_pool[i].first.size() > col_len) {
            solution_pool[i].second = false;
        }
    }

    for(int i = 0; i < size(solution_pool); i++) {
        bool foundFlag = false;
        // if(!solution_pool[i].second) {
        //     continue;
        // }
        for (int j = 0; j < col_len; j++) {
            // if (foundFlag) break;
            if (grid[j].find(solution_pool[i].first) != std::string::npos) {
                foundFlag = true;
                int loc = grid[j].find(solution_pool[i].first);
                for(int k = loc; k < loc + solution_pool[i].first.size(); k++) {
                    std::pair<int, int> char_coordinate = {j, k};
                    coordinates.push_back(char_coordinate);
                }
            } 
        }
        if(!foundFlag) {
            for (int j = 0; j < row_len; j++) {
                // if (foundFlag) break;
                if (grid_transpose[j].find(solution_pool[i].first) != std::string::npos) {
                    foundFlag = true;
                    int loc = grid_transpose[j].find(solution_pool[i].first);
                    for(int k = loc; k < loc + solution_pool[i].first.size(); k++) {
                        std::pair<int, int> char_coordinate = {k, j};
                        coordinates.push_back(char_coordinate);
                    }
                }    
            }
        }
        solution_pool[i].second = foundFlag;          
    }

    for(int i = 0; i < size(coordinates); i++) {
        int x = coordinates[i].first;
        int y = coordinates[i].second;
        if (solutionArray[x][y] == '#') {
            solutionArray[x][y] = grid[x][y];
        }
    }

    for(int i = 0; i < col_len; i++) {
        std::string temp = "";
        for(int j = 0; j < row_len; j++) {
            temp.push_back(solutionArray[i][j]);
        }
        solution.push_back(temp);
    }
    //turn the grid stack each column after one another instead of just rows.

    for (int i = 0; i < size(solution_pool); i++) {
        if (!solution_pool[i].second) {
            not_found.push_back(solution_pool[i].first);
        }
    }
}

int main() {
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