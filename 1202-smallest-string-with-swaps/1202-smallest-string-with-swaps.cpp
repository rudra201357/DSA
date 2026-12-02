class DSU {
public:
    vector<int> parent;
    
    DSU(int n) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
    }
    
    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); // Path compression
        }
        return parent[x];
    }
    
    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX != rootY) {
            parent[rootX] = rootY;
        }
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();
        DSU dsu(n);
        
        // 1. Group connected indices
        for (const auto& pair : pairs) {
            dsu.unite(pair[0], pair[1]);
        }
        
        // 2. Map each root parent to its list of indices
        unordered_map<int, vector<int>> components;
        for (int i = 0; i < n; ++i) {
            components[dsu.find(i)].push_back(i);
        }
        
        // 3. Sort characters within each connected component
        for (auto& [root, indices] : components) {
            string chars = "";
            for (int idx : indices) {
                chars += s[idx];
            }
            
            sort(chars.begin(), chars.end());
            // Note: 'indices' is already sorted because we iterated i from 0 to n-1
            
            for (int i = 0; i < indices.size(); ++i) {
                s[indices[i]] = chars[i];
            }
        }
        
        return s;
    }
};