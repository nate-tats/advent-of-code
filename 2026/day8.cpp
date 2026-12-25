#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <cmath>

using ll = long long;

// Each char has a source index (where it came from). We recurse until inside the original seed and then return.
// step N starts from index N-1. If pos-idx = k, we should increment by N-1-k.

char get_char(const std::string& seed, ll pos) {
    if (pos < seed.length()) {
        return seed[pos];
    
    } else {
        ll N = 1, idx = seed.length();
        while (idx + N - 1 < pos)       // last char of step N
            idx += N++;

        return get_char(seed, 2 * (N - 1) - (pos - idx));
    }
}


int main() {
    std::ifstream file("input.txt");
    std::string seed, temp;
    ll start, length, offset = 100000000000000;
    
    file >> temp >> seed;
    file >> temp >> temp >> start;
    file >> temp >> temp >> length;

    start--;
    std::string part1, part2;

    for (int i = 0; i < length; i++) {
        part1.push_back(get_char(seed, start + i));
        part2.push_back(get_char(seed, start + i + offset));
    }

    std::cout << "Part 1: " << part1 << std::endl;
    std::cout << "Part 2: " << part2 << std::endl;
}