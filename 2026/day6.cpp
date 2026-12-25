#include <iostream>
#include <fstream>
#include <sstream>
#include <queue>
#include <functional>
#include <limits>
#include <utility>
#include <string>
#include <unordered_map>
#include <cmath>

struct Edge {
    int to;
    int weight;
};

class Graph {
public:
    explicit Graph(int n = 0, bool directed = false)
        : adj(n), directed(directed) {}

    void addNode() {
        adj.push_back({});
    }

    void addEdge(int u, int v, int weight = 1) {
        adj.at(u).push_back({v, weight});
        if (!directed) adj.at(v).push_back({u, weight});
    }

    std::vector<int> bfs(int start) const {
        std::vector<int> order;
        std::vector<bool> visited(adj.size(), false);
        std::queue<int> q;

        visited.at(start) = true;
        q.push(start);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);

            for (const Edge& e : adj[u]) {
                if (!visited[e.to]) {
                    visited[e.to] = true;
                    q.push(e.to);
                }
            }
        }
        return order;
    }

    int shortestDistance(int start, int goal) const {
        const int INF = std::numeric_limits<int>::max();
        std::vector<int> dist(adj.size(), INF);
        using Item = std::pair<int, int>;  // {distance, node}
        std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pq;

        dist.at(start) = 0;
        pq.push({0, start});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (u == goal) return d;
            if (d > dist[u]) continue;  // outdated entry

            for (const Edge& e : adj[u]) {
                int newDist = d + e.weight;
                if (newDist < dist[e.to]) {
                    dist[e.to] = newDist;
                    pq.push({newDist, e.to});
                }
            }
        }
        return -1;
    }

    std::vector<int> neighbors (int start) const {
        std::vector<int> ans;
        for (auto& it : adj[start]) {
            ans.push_back(it.to);
        }
        return ans;
    }

private:
    std::vector<std::vector<Edge>> adj;
    bool directed;
};

int main() {

    // graph indexes are 0 to N-1, we map light ids <-> graph indexes
    Graph g;
    std::unordered_map<int,int> toIdx;
    std::vector<int> toID;
    int idx = 0;

    std::ifstream file("input.txt");
    std::string line;
    char sep;

    while(std::getline(file, line)) {
        std::istringstream iss(line);
        int u;      // for every node u
        iss >> u;
        if (!toIdx.count(u)) {
            toIdx[u] = idx++;   
            toID.push_back(u);
            g.addNode();
        }
        iss >> sep;

        int v;      // add all edges u - v
        while (iss >> v) {
            if (!toIdx.count(v)) {
                toIdx[v] = idx++;
                toID.push_back(v);
                g.addNode();
            }
            g.addEdge(toIdx[u], toIdx[v]);
            iss >> sep; 
        } 

    }
    
    int sideLength = std::sqrt(toID.size());
    std::vector<std::vector<int>> grid(sideLength, std::vector<int>(sideLength, 0));

    // build out first column and row
    for (int node : g.bfs(0)) {
        if (g.neighbors(node).size() == 2) {
            grid[0][0] = node;
            break;
        }
    }
    
    // I switched x-y so each vector would be a row. this was a bad idea.
    for (int y = 0; y < sideLength-1; y++) {
        for (int node : g.neighbors(grid[y][0])) {
            int valid = 1;
            if (g.neighbors(node).size() == 2) {                // corner - check origin
                valid = (node != grid[0][0]);
            } else if (g.neighbors(node).size() == 3) {         // edge - check old
                if (y > 0) valid = (node != grid[y-1][0]);
            } else valid = 0;

            if (valid) grid[y+1][0] = node;
        }
    }
    
    for (int x = 0; x < sideLength-1; x++) {
        for (int node : g.neighbors(grid[0][x])) {
            int valid = 1;    
            if (g.neighbors(node).size() == 2) {                // corner
                valid = (node != grid[0][0]);
            } else if (g.neighbors(node).size() == 3) {         // new edge
                if (x == 0) valid = (node != grid[1][0]);       // first column -> check (0, 1)                    
                else valid = (node != grid[0][x-1]);            // not first column -> check left
            } else valid = 0;
            
            if (valid) grid[0][x+1] = node;
        }
    }

    // build out rest of grid
    for (int y = 1; y < sideLength; y++)          
        for (int x = 1; x < sideLength; x++)
            for ( int node1 : g.neighbors(grid[y][x-1]) )           // connect (x-1, y) and (x, y-1)
                for ( int node2 : g.neighbors(grid[y-1][x]) )       // but not (x-1, y-1)!
                    if (node1 == node2 && node1 != grid[y-1][x-1])
                        grid[y][x] = node1;


    // DEBUG
    /* for (int y = 0; y < sideLength; y++) { 
        for (int x = 0; x < sideLength; x++)
            std::cout << toID[grid[y][x]] << " ";
        std::cout << std::endl;
    } */

    // PART 1

    int mid = (sideLength-1) / 2;
    int ans = grid[mid][mid];
    std::cout << "Node in the middle: " << toID[ans] << std::endl;

    // PART 2
    // Decompose the problem into two dimensions. +x, +y each actually correspond to one of +x, -x, +y, -y.
    // Consider a one-dimensional sweep. In true +x, we will hit in order 2, 1, 3. In true +y, we will hit 1, 3, 2.
    
    enum Axis {pos_x, neg_x, pos_y, neg_y};                         // which direction does +x, +y "truly" point?
    std::vector<std::pair<Axis, std::vector<int>>> true_axes(4);
    true_axes[0] = {pos_x, {2,1,3}};
    true_axes[1] = {neg_x, {3,1,2}};
    true_axes[2] = {pos_y, {1,3,2}};
    true_axes[3] = {neg_y, {2,3,1}};    

    std::vector<int> order;
    Axis positive_x, positive_y;
    int x1, y1, x2, y2; // coords of lights 1 and 2026

    for (int x = 0; x < sideLength; x++) {
        for (int y = 0; y < sideLength; y++) {
            int ID = toID[grid[y][x]];
            if (1 <= ID && ID <= 3)
                order.push_back(ID);
            
            if (ID == 1)
                x1 = x, y1 = y;
            else if (ID == 2026)
                x2 = x, y2 = y;
        }
    }

    for (auto it : true_axes)
        if (order == it.second)
            positive_x = it.first;

    order.clear();

    for (auto& v : grid) {
        for (int idx : v) {
            int ID = toID[idx];
            if (1 <= ID && ID <= 3)
                order.push_back(ID);
        }
    }

    for (auto it : true_axes) {
        if (order == it.second)
            positive_y = it.first;
    }

    // calculate true coords of 2026
    int ans_x = 47, ans_y = 30;     // initialize with true coords of light 1
    int dx = x2 - x1;
    int dy = y2 - y1;

    // std::cout << positive_x << " " << positive_y << std::endl;
    // std::cout << "dx, dy: " << dx << ", " << dy << std::endl;

    switch (positive_x) {
        case pos_x:
            ans_x += dx;
            break;
        case neg_x:
            ans_x -= dx;
            break;
        case pos_y:
            ans_y += dx;
            break;
        case neg_y:
            ans_y -= dx;
            break;
    }

    switch (positive_y) {
        case pos_x:
            ans_x += dy;
            break;
        case neg_x:
            ans_x -= dy;
            break;
        case pos_y:
            ans_y += dy;
            break;
        case neg_y:
            ans_y -= dy;
            break;
    }    

    std::cout << "Coordinates of light 2026: " << ans_x << "," << ans_y << std::endl;

}