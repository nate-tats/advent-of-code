#include <iostream>
#include <vector>
#include <string>

int main() {

    // square coords: x1, x2, y1, y2
    // use a vector of vectors s.t. entry x in vector y means tree at (x,y)

    std::vector<std::vector<int>> trees;
    int ans1 = 0, ans2 = 0;

    std::cout << "Enter map (d for done):" << std::endl;
    std::string row;
    int y = 0;
    
    while (1) {
        std::cin >> row;                        // NB: std::cin leaves the newline in the buffer! 
        if (row[0] == 'd') break;

        trees.push_back({});

        for (int x = 0; x < row.length(); x++) {
            if (row[x] == '#')
                trees[y].push_back(x);          // insert tree at (x,y)
        }

        y++;

        /* DEBUG
        std::cout << "Trees at: ";
        for (auto x : trees[y-1]) std::cout << x << " ";
        std::cout << std::endl;
        */

    }

    // PART 1
    // loop through y1 vector and get all possible pairs (x1,x2)
    // if pair exists in vector with index y2 = y1 + x2 - x1, increment ans

    for (int y1 = 0; y1 < trees.size(); y1++) {

        for (auto x1 : trees[y1]) {
            for (auto x2 : trees[y1]) {
                int y2 = y1 + x2 - x1;
                if (y2 >= trees.size() || x2 <= x1) continue;   // eliminate bad/duplicate cases
                // std::cout << "y1 y2 x1 x2: " << y1 << " " << y2 << " " << x1 << " " << x2 << std::endl;
            
                // is (x1, x2) also in row y2?
                auto i1 = std::find(trees[y2].begin(), trees[y2].end(), x1);
                auto i2 = std::find(trees[y2].begin(), trees[y2].end(), x2);

                ans1 += (i1 != trees[y2].end() && i2 != trees[y2].end());

                // std::cout << "Tree: " << (i1 != trees[y2].end() && i2 != trees[y2].end()) << std::endl;
            }
        }

    }

    std::cout << "Grid-aligned squares: " << ans1 << std::endl;


    // PART 2
    // iterate through each distinct pair of points {(x1, y1), (x2, y2)}
    // such that -45 < theta <= 45 (or else we double count).
    // check if a square is formed below.

    for (int y1 = 0; y1 < trees.size(); y1++) {
        for (auto x1 : trees[y1]) {
            for (int y2 = y1; y2 < trees.size(); y2++) {
                for (auto x2 : trees[y2]) {
                    //std::cout << "y1 x1 y2 x2: " << y1 << " " << x1 << " " << y2 << " " << x2 << std::endl;

                    int dx = x2 - x1;
                    int dy = y2 - y1;

                    if (dy / (float)dx < -1  || dy / (float)dx >= 1) continue;
                    if (dy == 0 && x1 >= x2) continue;

                    if (x1 > x2) dx *= -1, dy *= -1;            // flip if first tree is right of second tree
                    
                    int x3 = x1 - dy;
                    int y3 = y1 + dx;
                    int x4 = x2 - dy;
                    int y4 = y2 + dx;

                    if (y3 < 0 || y3 >= trees.size()) continue;
                    if (y4 < 0 || y4 >= trees.size()) continue;

                    auto i1 = std::find(trees[y3].begin(), trees[y3].end(), x3);
                    auto i2 = std::find(trees[y4].begin(), trees[y4].end(), x4);

                    ans2 += (i1 != trees[y3].end() && i2 != trees[y4].end());

                    /* DEBUG
                    if (i1 != trees[y3].end() && i2 != trees[y4].end()) {
                        std::cout << "Square" << std::endl;
                    }*/
                    
                }
            }
        }
    }

    std::cout << "Rotated squares: " << ans2 << std::endl;
}