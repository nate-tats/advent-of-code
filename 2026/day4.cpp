#include <iostream>
#include <fstream>
#include <string>

//  ALGORITHM
//  for n = 1 to bar.length
//      for i = 0 to n-1
//          check if all indices j \cong i mod n have at most one unique color
//      if all checks pass, return n

int valid_seq_length (int n, std::string& bar) {
    for (int i = 0; i < n; i++) {
        char c = -1;
        
        for (int j = i; j < bar.size(); j += n) {    
            if (bar[j] == '?' || bar[j] == c)
                continue;
            else if (c == -1)
                c = bar[j];
            else
                return 0;
        }
    }

    return 1;
}

int main() {

    int ans1 = 0, ans2 = 0;
    
    std::ifstream file("input.txt");
    std::string long_bar, bar;
    
    while (file >> bar) {
        long_bar.append(bar);
        
        for (int n = 1; n <= bar.length(); n++) {
            if (valid_seq_length(n, bar)) {
                ans1 += n;
                break;
            }
        }
    }
    
    for (int n = 1; n <= long_bar.length(); n++) {
        if (valid_seq_length(n, long_bar)) {
            ans2 = n;
            break;
        }
    }

    std::cout << "Part 1: " << ans1 << std::endl;
    std::cout << "Part 2: " << ans2 << std::endl;

}