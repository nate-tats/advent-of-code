#include <iostream>
#include <string>
#include <map>

int main() {

    int pos = 0;
    int distance = 0;
    char cycle[] = {'r', 'o', 'y', 'g', 'b', 'v'};

    std::string path;
    std::cout << "Enter path: ";
    std::cin >> path;

    // PART 1

    int num_waypoints = path.length();

    for (const auto& p : path) {
        
        do {
            pos = (pos + 1) % 6;
            distance++;
        } while (cycle[pos] != p);

    }

    std::cout << "Distance traveled: " << distance << std::endl;

    // PART 2

    std::map<char, int> freq;

    for (const auto& p : path)
        freq[p]++;

    int max_distance = 6 * ( freq['r'] + freq['o'] + freq['y'] + 
                    freq['g'] + freq['b'] + freq['v'] ) - 5;

    std::cout << "Max distance: " << max_distance << std::endl;

}