#include <Template.h>

// max_k is for maximum kth 
struct TreeAncestor
{
    int n, LOG;
    vector<vector<int>> up;
    vector<int> depth;
    vector<int> par;

    void init(int n)
    {
        this->n = n;
        LOG = 1;
        while((1LL << LOG) <= n)
        {
            LOG++;
        }
        up.assign(n + 1, vector<int>(LOG, 0));
        depth.assign(n + 1, 0);
        par.assign(n + 1, 0);
    }

    
    void build(vector<int> &parent)
    {
        vector<vector<int>> children(n + 1);
        for(int node = 2; node <= n; node++)
        {
            children[parent[node]].push_back(node);
        }
        vector<int> order = {1};
        up[1][0] = 0;
        depth[1] = 0;
        par[1] = 1;

        for(int i = 0; i < sz(order); i++)
        {
            int node = order[i];

            for(int child : children[node])
            {
                up[child][0] = node;
                depth[child] = depth[node] + 1;
                order.push_back(child);
            }
        }

        for(int j = 1; j < LOG; j++)
        {
            for(int node = 1; node <= n; node++)
            {
                up[node][j] = up[up[node][j - 1]][j - 1];
            }
        }
    }


    void dfs(int node, int p, int d, const vector<vector<int>> &adj, vector<int> &parent)
    {
        parent[node] = p;
        depth[node] = d;
        par[node] = p;
        for(int child : adj[node])
        {
            if(child != p)
            {
                dfs(child, node, d + 1, adj, parent);
            }
        }
    }

    TreeAncestor(int n, vector<int> &parent)
    {
        init(n);
        build(parent);
    }

    TreeAncestor(int n, int root, const vector<vector<int>> &adj)
    {
        init(n);
        vector<int> parent(n + 1, 0);
        dfs(root, 0, 0, adj, parent);
        build(parent);
    }

    int getKthAncestor(int node, int k)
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

    vector<int> getPaths(int u, int v)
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

    int getPath(int u, int v)
    {
        return getDistance(u, v) + 1;
    }
};
