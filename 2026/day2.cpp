#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>

int main() {

    int distance = 0, pos = 0;
    char cycle[] = {'r', 'o', 'y', 'g', 'b', 'v'};

    std::ifstream file("input.txt");
    std::string path;
    file >> path;

    // PART 1

    for (const auto& p : path)        
        do {
            pos = (pos + 1) % 6;
            distance++;
        } while (cycle[pos] != p);

    std::cout << "Distance traveled: " << distance << std::endl;

    // PART 2

    std::unordered_map<char, int> freq;
    for (const auto& p : path) freq[p]++;

    int max_distance =  6 * ( freq['r'] + freq['o'] + freq['y'] + 
                        freq['g'] + freq['b'] + freq['v'] ) - 5;

    std::cout << "Max distance: " << max_distance << std::endl;

}