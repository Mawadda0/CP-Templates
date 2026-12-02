#include <Template.h>


class TreeAncestor
{
private:
    int n, LOG;
    vector<vector<int>> up;

    void build(const vector<int> &parent)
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
            }
        }
    }

    void dfs(int node, int p, const vector<vector<int>> &adj, vector<int> &parent)
    {
        parent[node] = p;
        for(int child : adj[node])
        {
            if(child == p) continue;
            dfs(child, node, adj, parent);
        }
    }

public:
    // Constructor using parent array
    TreeAncestor(int n, const vector<int> &parent)
    {
        this->n = n;
        LOG = 1;
        while((1LL << LOG) <= n) LOG++;

        up.assign(n + 1, vector<int>(LOG, 0));
        build(parent);
    }

    // Constructor using adjacency list
    TreeAncestor(int n, int root, const vector<vector<int>> &adj)
    {
        this->n = n;
        LOG = 1;
        while((1LL << LOG) <= n) LOG++;

        up.assign(n + 1, vector<int>(LOG, 0));
        vector<int> parent(n + 1, 0);
        dfs(root, 0, adj, parent);
        build(parent);
    }

    int getKthAncestor(int node, int k)
    {
        for(int j = 0; j < LOG; j++)
        {
            if(k & (1LL << j))
            {
                node = up[node][j];
                if(node == 0)
                    return 0;
            }
        }

        return node;
    }
};
