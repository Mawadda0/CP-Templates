#include <Template.h>

struct TreeAncestor
{
    int n, LOG;
    vector<vector<int>> up, mn, mx;
    vector<int> depth;

    void init(int n, ll max_k)
    {
        this->n = n;
        LOG = 1;
        while((1LL << LOG) <= max_k)
        {
            LOG++;
        }
        
        up.assign(n + 1, vector<int>(LOG, 0));
        mn.assign(n + 1, vector<int>(LOG, INF));
        mx.assign(n + 1, vector<int>(LOG, -INF));
        depth.assign(n + 1, 0);
    }

    void build(vector<int> &parent)
    {
        for(int node = 1; node <= n; node++)
        {
            up[node][0] = parent[node];
        }

        for(int j = 1; j < LOG; j++)
        {
            for(int node = 1; node <= n; node++)
            {
                int mid = up[node][j - 1];
                up[node][j] = up[mid][j - 1];
                mn[node][j] = min(mn[node][j - 1], mn[mid][j - 1]);
                mx[node][j] = max(mx[node][j - 1], mx[mid][j - 1]);
            }
        }
    }

    void dfs(int root, const vector<vector<pair<int,int>>> &adj, vector<int> &parent)
    {
        vector<int> st;
        st.push_back(root);

        parent[root] = 0;
        depth[root] = 0;
        mn[root][0] = INF;
        mx[root][0] = -INF;

        while(!st.empty())
        {
            int node = st.back();
            st.pop_back();

            for(auto [child, w] : adj[node])
            {
                if(child == parent[node])
                {
                    continue;
                }

                parent[child] = node;
                depth[child] = depth[node] + 1;
                mn[child][0] = w;
                mx[child][0] = w;
                st.push_back(child);
            }
        }
    }

    TreeAncestor(int n, vector<int> &parent, ll max_k = -1)
    {
        if(max_k == -1) max_k = n;
        init(n, max_k);
        build(parent);
    }

    TreeAncestor(int n, int root, const vector<vector<pair<int, int>>> &adj, ll max_k = -1)
    {
        if(max_k == -1) max_k = n;
        init(n, max_k);
        vector<int> parent(n + 1, 0);
        dfs(root, adj, parent);
        build(parent);
    }

    int getKthAncestor(int node, ll k)
    {
        for(int j = 0; j < LOG; j++)
        {
            if(k & (1LL << j))
            {
                node = up[node][j];
                if(node == 0) return 0;
            }
        }
        return node;
    }

    int getLCA(int a, int b)
    {
        if(depth[a] < depth[b])
        {
            swap(a, b);
        }
        a = getKthAncestor(a, depth[a] - depth[b]);
        if(a == b)
        {
            return a;
        }
        for(int j = LOG - 1; j >= 0; j--)
        {
            if(up[a][j] != up[b][j])
            {
                a = up[a][j];
                b = up[b][j];
            }
        }
        return up[a][0];
    }

    int getMin(int node, int k)
    {
        int ans = INF;
        for(int j = 0; j < LOG; j++)
        {
            if(k & (1LL << j))
            {
                ans = min(ans, mn[node][j]);
                node = up[node][j];
            }
        }
        return ans;
    }

    int getMax(int node, int k)
    {
        int ans = -INF;
        for(int j = 0; j < LOG; j++)
        {
            if(k & (1LL << j))
            {
                ans = max(ans, mx[node][j]);
                node = up[node][j];
            }
        }
        return ans;
    }

    pair<int,int> getMinMax(int u, int v)
    {
        int lca = getLCA(u, v);
        int k1 = depth[u] - depth[lca];
        int k2 = depth[v] - depth[lca];
        int mnAns = min(getMin(u, k1), getMin(v, k2));
        int mxAns = max(getMax(u, k1), getMax(v, k2));
        return {mnAns, mxAns};
    }

    vector<int> getPath(int u, int v)
    {
        int lca = getLCA(u, v);
        vector<int> path, second;

        while(u != lca)
        {
            path.push_back(u);
            u = up[u][0];
        }
        path.push_back(lca);

        while(v != lca)
        {
            second.push_back(v);
            v = up[v][0];
        }
        reverse(all(second));

        for(int node : second)
        {
            path.push_back(node);
        }

        return path;
    }

    int getDistance(int u, int v)
    {
        int lca = getLCA(u, v);

        return depth[u] + depth[v] - 2 * depth[lca];
    }
};
