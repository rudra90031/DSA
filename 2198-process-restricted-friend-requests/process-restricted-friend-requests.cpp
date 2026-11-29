class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        // n people
        // restrictions means [x, y] cannot be friends, directly or indirectly (transitively)
        //
        // requests is [x, y]
        //   successful if x--y is allowed (not restricted), and happens
        //   otherwise unsuccessful

        // process requests in order

        // if u--v already friends transitively: success
        //
        // otherwise if any restriction prevents merging u and v's groups then fail
        // otherwise link them

        // finding restrictions:
        //    let ru, rv be the roots
        //    for all restrictions with an endpoint in u: see if there's an endpoint in v
        //       or vice-versa (pick smallest one)
        //
        // to find restrictions: merge that by rank as well

        // to avoid double-processing restrictions:
        //    can sort restrictions so u < v and ui,vi are sorted lex.
        // associate each restriction with the lower endpoint
        
        for (auto& r : restrictions) if (r[0] > r[1]) swap(r[0], r[1]);
        // ranges::sort(restrictions);
        // const int R = unique(begin(restrictions), end(restrictions)) - begin(restrictions);
        const int R = restrictions.size();

        vector<vector<int>> ridxs(n);
        for (int r = 0; r < R; ++r) ridxs[restrictions[r][0]].push_back(r);

        vector<int> parent(n, -1); // positive: parent. negative: is root, and size
        
        auto find = [&](this auto&& find, int u) -> int {
            if (parent[u] < 0) return u;
            return parent[u] = find(parent[u]);
        };

        auto try_merge = [&](int u, int v) -> bool {
            u = find(u);
            v = find(v);
            if (u == v) return true;

            for (const auto& r : ridxs[u]) {
                if (find(restrictions[r][0]) == v || find(restrictions[r][1]) == v) return false;
            }
            for (const auto& r : ridxs[v]) {
                if (find(restrictions[r][0]) == u || find(restrictions[r][1]) == u) return false;
            }

            if (parent[v] < parent[u]) swap(u, v);
            if (ridxs[v].size() > ridxs[u].size()) swap(ridxs[u], ridxs[v]); // union by rank for efficiency
            parent[u] += parent[v]; // merge sizes
            parent[v] = u;
            ridxs[u].insert(end(ridxs[u]), begin(ridxs[v]), end(ridxs[v])); // merge restriction indices
            return true;
        };

        vector<bool> results; results.reserve(requests.size());
        for (const auto& req : requests) {
            const int u = req[0], v = req[1];
            results.push_back(try_merge(u, v));
        }
        return results;
    }
};