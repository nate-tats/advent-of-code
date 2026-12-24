#include <iostream>
#include <set>
#include <vector>
#include <tuple>

// Define a struct Microwave -> a vector of digits, and operation methods
// Parse the buttons such that we can pass to Time
// Launch recursive search across all permutations
// store intermediates as a vector of digits, and push results to set as ints
// PART 1: set depth to 3.
// PART 2: set depth to -1. terminate after repeating a time, implement four digit restriction.

struct Microwave {
    int time = 0;
    std::vector<std::vector<int>> button_data;

    void add_button(std::string s) {
        if (s[0] == '*')
            button_data.push_back({'m', s[1]-'0', 0});        // multiply
        else if (s[0] == '/')
            button_data.push_back({'d', s[1]-'0', 0});        // divide
        else if (s[1] == '-')
            button_data.push_back({'r', s[0]-'0', s[3]-'0'}); // replace
        else if (s[0] >= '0' && s[0] <= '9')
            button_data.push_back({'a', s[0]-'0', 0});        // append; needs to be after replace
        else if (s[0] == 'o')
            button_data.push_back({'o', 0, 0});               // octal
        else if (s[0] == 'b')
            button_data.push_back({'b', 0, 0});               // backspace    
    }

    void press_button (int idx, int depth) {
        int new_time = 0, radix = 1, temp_time = time; 

        switch (button_data[idx][0]) {
            case 'a':
                new_time = time * 10;
                new_time += button_data[idx][1];
                break;
            
            case 'm':
                new_time = time * button_data[idx][1];
                break;

            case 'd':
                new_time = time / button_data[idx][1];
                break;

            case 'r': 
                if (time == 0 && button_data[idx][1] == 0) {    // account for case where "0" is displayed
                    new_time = button_data[idx][2]; 

                } else {                
                    while (temp_time > 0){
                        if (temp_time % 10 == button_data[idx][1])
                            new_time += button_data[idx][2] * radix;
                        else
                            new_time += (temp_time % 10) * radix;

                        radix *= 10;
                        temp_time /= 10;
                    }
                }
                break;

            case 'o':
                while (temp_time > 0) {
                    new_time += (temp_time % 8) * radix;     // extract each octal digit
                    radix *= 10;
                    temp_time /= 8;
                }
                break;
            
            case 'b':
                new_time = time / 10;
                break;
        }

        if (depth > 0 || new_time < 10000)      // ignore too high new_time for part 2
            time = new_time;
    }

};

void search(Microwave m, int depth, int idx, std::set<int>& times) {
    m.press_button(idx, depth);
    
    if (depth < 0 && times.count(m.time))
        return;
    else
        times.insert(m.time);                               // add new time

    if (depth == 1)
        return;

    for (int idx = 0; idx < m.button_data.size(); idx++)    // recurse
        search(m, depth-1, idx, times);
}

int main() {

    Microwave m;
    std::set<int> times;
    int ans = 0;

    std::cout << "Enter buttons (with d[ immediately after last button): ";

    while (1) {
        std::string s;
        std::getline(std::cin, s, '[');
        if (s[0] == 'd')
            break;
        else {
            std::getline(std::cin, s, ']');
            m.add_button(s);
        }
    }

    // PART 1

    for (int idx = 0; idx < m.button_data.size(); idx++)   // index of button_data
        search(m, 3, idx, times);

    for (int t : times) {
        ans += t;
        // std::cout << t << " ";
    }

    std::cout << "Part 1: " << ans << std::endl;

    // PART 2

    m.time = ans = 0;
    times.clear();

    for (int idx = 0; idx < m.button_data.size(); idx++)   // index of button_data
        search(m, -1, idx, times);

    for (int t : times) {
        ans += t;
    }

    std::cout << "Part 2: " << ans << std::endl;

}