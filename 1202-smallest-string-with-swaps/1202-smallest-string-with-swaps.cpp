
class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int x, int y) {
        int px = find(x);
        int py = find(y);

        if (px == py) return;

        // Union by size
        if (sz[px] < sz[py]) {
            swap(px, py);
        }

        parent[py] = px;
        sz[px] += sz[py];
    }

    string smallestStringWithSwaps(string s,
                                   vector<vector<int>>& pairs) {

        int n = s.size();

        // Initialize DSU
        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Connect indices
        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        // Store characters of each component
        unordered_map<int, vector<char>> mp;

        for (int i = 0; i < n; i++) {
            mp[find(i)].push_back(s[i]);
        }

        // Sort characters in each component
        for (auto &it : mp) {
            sort(it.second.begin(), it.second.end(),
                 greater<char>());
        }

        // Construct lexicographically smallest string
        for (int i = 0; i < n; i++) {
            int root = find(i);

            s[i] = mp[root].back();
            mp[root].pop_back();
        }

        return s;
    }
};
