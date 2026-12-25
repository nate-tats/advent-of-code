#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <utility>
#include <cstdlib>
#include <numeric>

using ll = long long;

// The puzzle input contains unsolvable locations, so to eliminate them we turn to linear algebra.
// Build map for location string -> column index, then systems for x and y coords.

struct RREF {
    std::vector<int> pivotCols, freeCols;
    bool consistent = true;
};

// Row-reduce [A | b] using integer arithmetic
RREF rref(std::vector<std::vector<ll>>& A, std::vector<ll>& b) {
    int rows = A.size(), cols = A[0].size();
    RREF res;
    int r = 0;

    for (int c = 0; c < cols; ++c) {            // for each pivot col
        if (r == rows) { res.freeCols.push_back(c); continue; }

        int pivot = -1;
        for (int i = r; i < rows; ++i)          // find pivot row r and move into place
            if (A[i][c] != 0) { pivot = i; break; }

        if (pivot == -1) { res.freeCols.push_back(c); continue; }

        std::swap(A[r], A[pivot]);
        std::swap(b[r], b[pivot]);

        for (int i = 0; i < rows; ++i) {        // zero out col
            if (i == r || A[i][c] == 0) continue;
            ll mi = A[r][c], mr = A[i][c]; 
            ll g = 0;

            for (int k = 0; k < cols; ++k) {    // by reducing row i with row r
                A[i][k] = mi * A[i][k] - mr * A[r][k];  
                g = std::gcd(g, std::llabs(A[i][k]));
            }

            b[i] = mi * b[i] - mr * b[r];
            g = std::gcd(g, std::llabs(b[i]));

            if (g > 1) {                        // keep the numbers small
                for (ll& v : A[i]) v /= g;
                b[i] /= g;
            }
        }
        res.pivotCols.push_back(c);             // NB: we wait to divide out pivot in the actual solve so everything stays as integers
        ++r;
    }

    for (int i = r; i < rows; ++i)              // check if 0 = b
        if (b[i] != 0) res.consistent = false;

    return res;
}

std::vector<double> solve(const std::vector<std::vector<ll>>& A, const std::vector<ll>& b, const RREF& res) {

    std::vector<double> x(A[0].size(), 0);                  // assume all free variables are 0    
    for (size_t r = 0; r < res.pivotCols.size(); ++r) {     // for each row
        int pc = res.pivotCols[r];                          // find pivot
        double v = b[r];
        for (int f : res.freeCols) v -= A[r][f] * x[f];     // b[r] = A[r][pc] * x[pc] + A_f . x_f (free cols)
        x[pc] = v / (double)A[r][pc];                       // fractional values for x are ok, everything else is integers
    }

    return x;
}

std::pair<ll, ll> get_coords(std::string instruction) {
    int i = 0;                                          // find comma
    while (instruction[++i] != ',') {
        if (i == instruction.length() - 1)              // no coords
            return {0, 0};
    }

    int j = i, k = i;                                   // find spaces or end of string
    while (instruction[--i] != ' ') {}
    while (++k != instruction.length())
        if (instruction[k] == ' ') break;

    ll x = std::stoll(instruction.substr(i+1, j-i-1));  // coord before
    ll y = std::stoll(instruction.substr(j+1,k-j-1));   // coord after
    // std::cout << "Coords: " << x << "," << y << std::endl;

    return {x, y};
}


int main() {
    
    // process instructions
    std::vector<std::string> list;
    std::unordered_map<std::string, int> col_idx;
    std::string line, word;
    int idx = 0;

    std::ifstream file("input.txt");
    while (std::getline(file, line)) {
        list.push_back(line);
        std::istringstream iss(line);
        while (iss >> word) {
            if (word[0] >= 'A' && word[0] <= 'Z' && col_idx.count(word) == 0) 
                col_idx[word] = idx++;  // new location, update map
        }
    }
    
    // build systems. A1, A2 is m x n, where m is number of instructions and n is number of locations
    std::vector<std::vector<ll>> A1;
    std::vector<ll> b1, b2;

    for (const auto& instruction : list) {
        std::vector<std::string> loc;   // locations   
        std::vector<ll> row(col_idx.size(), 0);

        std::istringstream iss(instruction);
        while (iss >> word) {
            if (word[0] >= 'A' && word[0] <= 'Z')
                loc.push_back(word);
        }

        auto [x, y] = get_coords(instruction);
        if (loc.size() == 1) {              // loc[0] at x,y
                row[col_idx[loc[0]]] = 1;
        } else if (loc.size() == 2) {       // loc[0] is x,y from loc[1]
                row[col_idx[loc[0]]] = 1;
                row[col_idx[loc[1]]] = -1;
        } else if (loc.size() == 3) {       // loc[0] is between loc[1], loc[2]
                row[col_idx[loc[0]]] = 2;
                row[col_idx[loc[1]]] = -1;
                row[col_idx[loc[2]]] = -1;
        }

        A1.push_back(row);
        b1.push_back(x);
        b2.push_back(y);
    }

    // solve systems
    std::vector<std::vector<ll>> A2 = A1;        
    RREF r1 = rref(A1, b1);
    RREF r2 = rref(A2, b2);

    std::vector<double> x1 = solve(A1, b1, r1);
    std::vector<double> x2 = solve(A2, b2, r2);

    std::vector<std::string> locs = {"SHOVEL", "X"};
    for (auto loc : locs) {
        if (col_idx.count(loc) == 1) {
            std::pair<double, double> ans = {x1[col_idx[loc]], x2[col_idx[loc]]};
            std::cout << loc << " coordinates: " << ans.first << "," << ans.second << std::endl;
        }
    }

    /* DEBUG
    for (auto [loc, id] : col_idx) {
        std::pair<double,double> ans = {x1[col_idx[loc]], x2[col_idx[loc]]};
        std::cout << loc << " coordinates: " << ans.first << "," << ans.second << std::endl;
    } */
}