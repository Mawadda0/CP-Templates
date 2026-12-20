#include <Template.h>


struct TreeAncestor
{
    int n, LOG;

    vector<vector<int>> up, mn, mx;
    vector<vector<int>> sum, gcdVal, lcmVal;
    vector<vector<int>> bitOr, bitXor, bitAnd, mul;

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

        sum.assign(n + 1, vector<int>(LOG, 0));
        gcdVal.assign(n + 1, vector<int>(LOG, 0));
        lcmVal.assign(n + 1, vector<int>(LOG, 1));

        bitOr.assign(n + 1, vector<int>(LOG, 0));
        bitXor.assign(n + 1, vector<int>(LOG, 0));
        bitAnd.assign(n + 1, vector<int>(LOG, -1));

        mul.assign(n + 1, vector<int>(LOG, 1));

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

                sum[node][j] = sum[node][j - 1] + sum[mid][j - 1];

                gcdVal[node][j] = gcd(gcdVal[node][j - 1], gcdVal[mid][j - 1]);

                lcmVal[node][j] = lcm(lcmVal[node][j - 1], lcmVal[mid][j - 1]);

                bitOr[node][j] = bitOr[node][j - 1] | bitOr[mid][j - 1];

                bitXor[node][j] = bitXor[node][j - 1] ^ bitXor[mid][j - 1];

                bitAnd[node][j] = bitAnd[node][j - 1] & bitAnd[mid][j - 1];

                mul[node][j] = mul[node][j - 1] * mul[mid][j - 1];
            }
        }
    }

    void dfs(int root, const vector<vector<pair<int,int>>> &adj, vector<int> &parent)
    {
        vector<int> st;
        st.push_back(root);

        parent[root] = 0;
        depth[root] = 0;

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

                sum[child][0] = w;
                gcdVal[child][0] = w;
                lcmVal[child][0] = w;

                bitOr[child][0] = w;
                bitXor[child][0] = w;
                bitAnd[child][0] = w;

                mul[child][0] = w;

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

    TreeAncestor(int n, int root,
                 const vector<vector<pair<int,int>>> &adj,
                 ll max_k = -1)
    {
        if(max_k == -1) max_k = n;

        init(n, max_k);

        vector<int> parent(n + 1, 0);

        dfs(root, adj, parent);
        build(parent);
    }

    // K-th Ancestor

    int getKthAncestor(int node, ll k)
    {
        for(int j = 0; j < LOG; j++)
        {
            if(k & 1LL)
            {
                node = up[node][j];

                if(node == 0) return 0;
            }

            k >>= 1;
        }

        if(k > 0) return 0;

        return node;
    }

    // LCA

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

    // Minimum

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

    // Maximum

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

    // Sum

    int getSumUp(int node, int k)
    {
        int ans = 0;

        for(int j = 0; j < LOG; j++)
        {
            if(k & (1LL << j))
            {
                ans += sum[node][j];
                node = up[node][j];
            }
        }

        return ans;
    }

    // GCD

    int getGCDUp(int node, int k)
    {
        int ans = 0;

        for(int j = 0; j < LOG; j++)
        {
            if(k & (1LL << j))
            {
                ans = gcd(ans, gcdVal[node][j]);
                node = up[node][j];
            }
        }

        return ans;
    }

    // LCM

    int getLCMUp(int node, int k)
    {
        int ans = 1;

        for(int j = 0; j < LOG; j++)
        {
            if(k & (1LL << j))
            {
                ans = lcm(ans, lcmVal[node][j]);
                node = up[node][j];
            }
        }

        return ans;
    }

    // Bitwise OR

    int getORUp(int node, int k)
    {
        int ans = 0;

        for(int j = 0; j < LOG; j++)
        {
            if(k & (1LL << j))
            {
                ans |= bitOr[node][j];
                node = up[node][j];
            }
        }

        return ans;
    }

    // Bitwise XOR

    int getXORUp(int node, int k)
    {
        int ans = 0;

        for(int j = 0; j < LOG; j++)
        {
            if(k & (1LL << j))
            {
                ans ^= bitXor[node][j];
                node = up[node][j];
            }
        }

        return ans;
    }

    // Bitwise AND

    int getANDUp(int node, int k)
    {
        int ans = -1;

        for(int j = 0; j < LOG; j++)
        {
            if(k & (1LL << j))
            {
                ans &= bitAnd[node][j];
                node = up[node][j];
            }
        }

        return ans;
    }

    // Multiplication

    int getMulUp(int node, int k)
    {
        int ans = 1;

        for(int j = 0; j < LOG; j++)
        {
            if(k & (1LL << j))
            {
                ans *= mul[node][j];
                node = up[node][j];
            }
        }

        return ans;
    }

    // Path Queries

    pair<int,int> getMinMax(int u, int v)
    {
        int lca = getLCA(u, v);

        int k1 = depth[u] - depth[lca];
        int k2 = depth[v] - depth[lca];

        int mnAns = min(getMin(u, k1), getMin(v, k2));
        int mxAns = max(getMax(u, k1), getMax(v, k2));

        return {mnAns, mxAns};
    }

    int getPathSum(int u, int v)
    {
        int lca = getLCA(u, v);

        return getSumUp(u, depth[u] - depth[lca])
             + getSumUp(v, depth[v] - depth[lca]);
    }

    int getPathGCD(int u, int v)
    {
        int lca = getLCA(u, v);

        return gcd(
            getGCDUp(u, depth[u] - depth[lca]),
            getGCDUp(v, depth[v] - depth[lca])
        );
    }

    int getPathLCM(int u, int v)
    {
        int lca = getLCA(u, v);

        return lcm(
            getLCMUp(u, depth[u] - depth[lca]),
            getLCMUp(v, depth[v] - depth[lca])
        );
    }

    int getPathOR(int u, int v)
    {
        int lca = getLCA(u, v);

        return getORUp(u, depth[u] - depth[lca])
             | getORUp(v, depth[v] - depth[lca]);
    }

    int getPathXOR(int u, int v)
    {
        int lca = getLCA(u, v);

        return getXORUp(u, depth[u] - depth[lca])
             ^ getXORUp(v, depth[v] - depth[lca]);
    }

    int getPathAND(int u, int v)
    {
        int lca = getLCA(u, v);

        return getANDUp(u, depth[u] - depth[lca])
             & getANDUp(v, depth[v] - depth[lca]);
    }

    int getPathMul(int u, int v)
    {
        int lca = getLCA(u, v);

        return getMulUp(u, depth[u] - depth[lca])
             * getMulUp(v, depth[v] - depth[lca]);
    }

    // Get Path Nodes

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

        reverse(second.begin(), second.end());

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
