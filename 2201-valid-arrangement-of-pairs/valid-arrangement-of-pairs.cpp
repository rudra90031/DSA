struct edge { int v, nxt; };

constexpr int N=1e5+1;
edge E[N];
int eidx=1; // 0 is the null sentinel
int vid=0;
unordered_map<int, int> mp;// vertex ->  its vid
int id2v[N];// vid -> vertex
int adj[N]; // heads of array-based linked lists
int deg[N]; // net outdegree

inline void addEdge(int u, int v) {
    int& head=adj[u];
    E[eidx]={v, head};
    head=eidx++;
    deg[u]++;
    deg[v]--;
}

int stk[N];
int rpath[N], pz;

// Hierholzer's algorithm
class Solution {
public:
    inline int getId(int u) {
        if (auto it=mp.find(u); it!=mp.end()) return it->second;
        int x=vid++;
        mp[u]=x;
        id2v[x]=u;
        adj[x]=0;
        deg[x]=0;
        return x;
    }

    inline void build_graph(vector<vector<int>>& pairs) {
        for (auto& edge : pairs) {
            addEdge(getId(edge[0]), getId(edge[1]));
        }
    }

    inline void euler(int i) {
        int top=0;
        stk[top]=i;
        while (top!=-1) {
            i=stk[top];
            int& head=adj[i];
            if (head==0) {
                rpath[pz++]=id2v[i];
                top--;
            } 
            else {
                int j=E[head].v;
                head=E[head].nxt;
                stk[++top]=j;
            }
        }
    }

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        const int e=pairs.size();
        pz=vid=0;
        eidx=1;
        mp.clear();
        mp.reserve(e+1);

        build_graph(pairs);

        int i0=0;
        for (int v=0; v<vid; v++) {
            if (deg[v]==1) {
                i0=v;
                break;
            }
        }

        euler(i0);

        vector<vector<int>> ans;
        ans.reserve(e);
        for (int i=pz-2; i>= 0; i--) 
            ans.push_back({rpath[i+1], rpath[i]});
    
        return ans;
    }
};

auto init = []() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    return 'c';
}();