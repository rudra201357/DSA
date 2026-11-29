
class UnionFind {
private:
    vector<int> parent;
    vector<int> rank;

public:
    UnionFind(int n) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        rank.assign(n, 0);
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
            if (rank[rootX] < rank[rootY]) {
                parent[rootX] = rootY;
            } else if (rank[rootX] > rank[rootY]) {
                parent[rootY] = rootX;
            } else {
                parent[rootY] = rootX;
                rank[rootX]++;
            }
        }
    }
};
class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
       
        UnionFind uf(n);
        vector<bool> ans;
        ans.reserve(requests.size());

        for (const auto& req : requests) {
            int rootU = uf.find(req[0]);
            int rootV = uf.find(req[1]);
            bool isValid = true;

            if (rootU != rootV) {
                for (const auto& res : restrictions) {
                    int rootX = uf.find(res[0]);
                    int rootY = uf.find(res[1]);

                    // Check if merging rootU and rootV connects restricted components
                    if ((rootU == rootX && rootV == rootY) || (rootU == rootY && rootV == rootX)) {
                        isValid = false;
                        break;
                    }
                }
            }

            if (isValid) {
                uf.unite(rootU, rootV);
            }
            ans.push_back(isValid);
        }

        return ans;
    }
};