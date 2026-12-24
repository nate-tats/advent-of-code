#include <iostream>
#include <fstream>
#include <unordered_map>

int main(){

    std::unordered_map<int, int> freq;    // frequency of all ids
    std::fstream file("input.txt");
    int x;

    while(file >> x)
        freq[x]++;
    
    // PART 1

    int modes[] = {-1, -1, -1};

    for (auto [id, count] : freq) {     // get modes via linear search

        if (freq[id] > freq[modes[0]]) {
            modes[2] = modes[1];
            modes[1] = modes[0];
            modes[0] = id;
        
        } else if (freq[id] > freq[modes[1]]) {
            modes[2] = modes[1];
            modes[1] = id;
        
        } else if (freq[id] > freq[modes[2]])
            modes[2] = id;
    }

    freq.erase(-1);     // checking creates an entry!
    std::cout << "Product of the three modes: " << modes[0] * modes[1] * modes[2] << std::endl;

    // PART 2
    
    int antimodes[] = {modes[0], modes[0], modes[0]};

    for (auto [id, count] : freq) {     // get antimodes via linear search

        if (freq[id] < freq[antimodes[0]]) {
            antimodes[2] = antimodes[1];
            antimodes[1] = antimodes[0];
            antimodes[0] = id;
        
        } else if (freq[id] < freq[antimodes[1]]) {
            antimodes[2] = antimodes[1];
            antimodes[1] = id;
        
        } else if (freq[id] < freq[antimodes[2]])
            antimodes[2] = id;
    }

    std::cout << "Product of the three antimodes: " << antimodes[0] * antimodes[1] * antimodes[2] << std::endl;

    /* DEBUG
    std::cout << modes[0] << " " << modes[1] << " " << modes[2] << std::endl;
    std::cout << antimodes[0] << " " << antimodes[1] << " " << antimodes[2] << std::endl;
    
    for (auto [id, count] : freq) {  
        std::cout << "Key-value pair: " << id << ", " << count << std::endl;
    }
    */

    return 0;
}