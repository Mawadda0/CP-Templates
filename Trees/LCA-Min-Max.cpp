#include <Template.h>


struct TreeAncestor {
    int n, LOG;
    vector<vector<int>> up;
    vector<vector<ll>> mn, mx;
    vector<int> depth;

    const ll INF = (ll)4e18;

    void init(int n, ll max_k = -1) {
        this->n = n;

        if (max_k == -1) max_k = n;

        LOG = 1;
        while ((1LL << LOG) <= max_k) LOG++;

        up.assign(n + 1, vector<int>(LOG, 0));
        mn.assign(n + 1, vector<ll>(LOG, INF));
        mx.assign(n + 1, vector<ll>(LOG, -INF));
        depth.assign(n + 1, 0);
    }

    // Parent array constructor helper.
    // Computes depth and immediate parent without assuming
    // that parent[node] < node.
    void build(const vector<int>& parent) {
        vector<vector<int>> children(n + 1);

        for (int node = 2; node <= n; node++) {
            children[parent[node]].push_back(node);
        }

        vector<int> order;
        order.push_back(1);

        depth[1] = 0;
        up[1][0] = 0;

        for (int i = 0; i < (int)order.size(); i++) {
            int u = order[i];

            for (int v : children[u]) {
                depth[v] = depth[u] + 1;
                up[v][0] = u;
                order.push_back(v);
            }
        }

        // Build higher ancestors.
        for (int j = 1; j < LOG; j++) {
            for (int node = 1; node <= n; node++) {
                int mid = up[node][j - 1];
                up[node][j] = up[mid][j - 1];
            }
        }
    }

    // Iterative DFS for weighted adjacency list.
    void dfs(
        int root,
        const vector<vector<pair<int, ll>>>& adj,
        vector<int>& parent
    ) {
        vector<int> st = {root};

        parent[root] = 0;
        depth[root] = 0;

        mn[root][0] = INF;
        mx[root][0] = -INF;

        while (!st.empty()) {
            int u = st.back();
            st.pop_back();

            for (auto [v, w] : adj[u]) {
                if (v == parent[u]) continue;

                parent[v] = u;
                depth[v] = depth[u] + 1;

                up[v][0] = u;
                mn[v][0] = w;
                mx[v][0] = w;

                st.push_back(v);
            }
        }
    }

    // Build higher ancestors and min/max tables.
    void buildHigher() {
        for (int j = 1; j < LOG; j++) {
            for (int node = 1; node <= n; node++) {
                int mid = up[node][j - 1];

                up[node][j] = up[mid][j - 1];

                mn[node][j] = min(
                    mn[node][j - 1],
                    mn[mid][j - 1]
                );

                mx[node][j] = max(
                    mx[node][j - 1],
                    mx[mid][j - 1]
                );
            }
        }
    }

    // Parent array constructor.
    TreeAncestor(
        int n,
        const vector<int>& parent,
        ll max_k = -1
    ) {
        init(n, max_k);
        build(parent);
    }

    // Weighted adjacency list constructor.
    TreeAncestor(
        int n,
        int root,
        const vector<vector<pair<int, ll>>>& adj,
        ll max_k = -1
    ) {
        init(n, max_k);

        vector<int> parent(n + 1, -1);

        dfs(root, adj, parent);
        buildHigher();
    }

    int getKthAncestor(int node, ll k) {
        for (int j = 0; j < LOG; j++) {
            if (k & (1LL << j)) {
                node = up[node][j];

                if (node == 0) return 0;
            }
        }

        if (k >= (1LL << LOG)) return 0;

        return node;
    }

    int getLCA(int u, int v) {
        if (depth[u] < depth[v]) swap(u, v);

        u = getKthAncestor(u, depth[u] - depth[v]);

        if (u == v) return u;

        for (int j = LOG - 1; j >= 0; j--) {
            if (up[u][j] != up[v][j]) {
                u = up[u][j];
                v = up[v][j];
            }
        }

        return up[u][0];
    }

    ll getMinUp(int node, ll k) {
        ll ans = INF;

        for (int j = 0; j < LOG; j++) {
            if (k & (1LL << j)) {
                ans = min(ans, mn[node][j]);
                node = up[node][j];

                if (node == 0) break;
            }
        }

        return ans;
    }

    ll getMaxUp(int node, ll k) {
        ll ans = -INF;

        for (int j = 0; j < LOG; j++) {
            if (k & (1LL << j)) {
                ans = max(ans, mx[node][j]);
                node = up[node][j];

                if (node == 0) break;
            }
        }

        return ans;
    }

    ll getMin(int u, int v) {
        int lca = getLCA(u, v);

        ll left = getMinUp(u, depth[u] - depth[lca]);
        ll right = getMinUp(v, depth[v] - depth[lca]);

        return min(left, right);
    }

    ll getMax(int u, int v) {
        int lca = getLCA(u, v);

        ll left = getMaxUp(u, depth[u] - depth[lca]);
        ll right = getMaxUp(v, depth[v] - depth[lca]);

        return max(left, right);
    }

    pair<ll, ll> getMinMax(int u, int v) {
        int lca = getLCA(u, v);

        ll mnAns = min(
            getMinUp(u, depth[u] - depth[lca]),
            getMinUp(v, depth[v] - depth[lca])
        );

        ll mxAns = max(
            getMaxUp(u, depth[u] - depth[lca]),
            getMaxUp(v, depth[v] - depth[lca])
        );

        return {mnAns, mxAns};
    }

    int getDistance(int u, int v) {
        int lca = getLCA(u, v);

        return depth[u] + depth[v] - 2 * depth[lca];
    }

    int getPath(int u, int v) {
        return getDistance(u, v) + 1;
    }
};
