#include <iostream>
#include <string>
#include <map>

int main() {

    int distance = 0, pos = 0;
    char cycle[] = {'r', 'o', 'y', 'g', 'b', 'v'};

    std::string path;
    std::cout << "Enter path: ";
    std::cin >> path;

    // PART 1

    for (const auto& p : path)        
        do {
            pos = (pos + 1) % 6;
            distance++;
        } while (cycle[pos] != p);

    std::cout << "Distance traveled: " << distance << std::endl;

    // PART 2

    std::map<char, int> freq;
    for (const auto& p : path) freq[p]++;

    int max_distance =  6 * ( freq['r'] + freq['o'] + freq['y'] + 
                        freq['g'] + freq['b'] + freq['v'] ) - 5;

    std::cout << "Max distance: " << max_distance << std::endl;

}