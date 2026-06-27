#include <bits/stdc++.h>
using namespace std;

using ll = long long;

class KDTree {
private:
    struct Node {
        vector<ll> point;
        Node* left;
        Node* right;

        Node(const vector<ll>& p)
            : point(p), left(nullptr), right(nullptr) {}
    };

    Node* root;
    int dims;

    ll distanceSquared(const vector<ll>& a,
                       const vector<ll>& b) const {
        ll dist = 0;

        for (int i = 0; i < dims; i++) {
            ll diff = a[i] - b[i];
            dist += diff * diff;
        }

        return dist;
    }


    ///////////////////////////////////////////////////////////
    // BUILD BALANCED TREE : O(n log n)
    ///////////////////////////////////////////////////////////

    Node* build(vector<vector<ll>>& pts,
                int l,
                int r,
                int depth) {
        if (l > r)
            return nullptr;

        int axis = depth % dims;
        int mid = l + (r - l) / 2;

        nth_element(
            pts.begin() + l,
            pts.begin() + mid,
            pts.begin() + r + 1,
            [&](const vector<ll>& a,
                const vector<ll>& b) {
                return a[axis] < b[axis];
            });

        Node* node = new Node(pts[mid]);

        node->left =
            build(pts,
                  l,
                  mid - 1,
                  depth + 1);

        node->right =
            build(pts,
                  mid + 1,
                  r,
                  depth + 1);

        return node;
    }

    ///////////////////////////////////////////////////////////
    // SEARCH
    ///////////////////////////////////////////////////////////

    bool search(Node* node,
                const vector<ll>& point,
                int depth) const {
        if (!node)
            return false;

        if (node->point == point)
            return true;

        int axis = depth % dims;

        if (point[axis] < node->point[axis])
            return search(node->left,
                          point,
                          depth + 1);

        return search(node->right,
                      point,
                      depth + 1);
    }


    ///////////////////////////////////////////////////////////
    // NEAREST NEIGHBOUR
    ///////////////////////////////////////////////////////////

    void nearest(Node* node,
                 const vector<ll>& target,
                 int depth,
                 Node*& best,
                 ll& bestDist) const {
        if (!node)
            return;

        ll currDist =
            distanceSquared(node->point,
                            target);

        if (currDist < bestDist) {
            bestDist = currDist;
            best = node;
        }

        int axis = depth % dims;

        Node* first;
        Node* second;

        if (target[axis] < node->point[axis]) {
            first = node->left;
            second = node->right;
        }
        else {
            first = node->right;
            second = node->left;
        }

        nearest(first,
                target,
                depth + 1,
                best,
                bestDist);

        ll diff =
            target[axis] -
            node->point[axis];

        if (diff * diff < bestDist) {
            nearest(second,
                    target,
                    depth + 1,
                    best,
                    bestDist);
        }
    }

    ///////////////////////////////////////////////////////////
    // K NEAREST NEIGHBOURS
    ///////////////////////////////////////////////////////////

    void kNearest(
        Node* node,
        const vector<ll>& target,
        int depth,
        int k,
        priority_queue<
            pair<ll, vector<ll>>
        >& pq) const {

        if (!node)
            return;

        ll currDist =
            distanceSquared(node->point,
                            target);

        if ((int)pq.size() < k) {
            pq.push(
                {currDist,
                 node->point});
        }
        else if (currDist <
                 pq.top().first) {
            pq.pop();
            pq.push(
                {currDist,
                 node->point});
        }

        int axis = depth % dims;

        Node* first;
        Node* second;

        if (target[axis] < node->point[axis]) {
            first = node->left;
            second = node->right;
        }
        else {
            first = node->right;
            second = node->left;
        }

        kNearest(first,
                 target,
                 depth + 1,
                 k,
                 pq);

        ll diff =
            target[axis] -
            node->point[axis];

        ll worst =
            pq.empty()
                ? LLONG_MAX
                : pq.top().first;

        if ((int)pq.size() < k ||
            diff * diff < worst) {
            kNearest(second,
                     target,
                     depth + 1,
                     k,
                     pq);
        }
    }

    ///////////////////////////////////////////////////////////
    // DELETE TREE
    ///////////////////////////////////////////////////////////

    void destroy(Node* node) {
        if (!node)
            return;

        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    KDTree(vector<vector<ll>> points,
           int dimensions)
        : root(nullptr),
          dims(dimensions) {

        if (!points.empty()) {
            root =
                build(points,
                      0,
                      (int)points.size() - 1,
                      0);
        }
    }

    ~KDTree() {
        destroy(root);
    }

    ///////////////////////////////////////////////////////////
    // PUBLIC APIs
    ///////////////////////////////////////////////////////////

    bool search(
        const vector<ll>& point) const {
        return search(root,
                      point,
                      0);
    }

    vector<ll> nearestNeighbour(
        const vector<ll>& target) const {

        if (!root)
            return {};

        Node* best = nullptr;
        ll bestDist = LLONG_MAX;

        nearest(root,
                target,
                0,
                best,
                bestDist);

        return best->point;
    }

    vector<vector<ll>>
    kNearestNeighbours(
        const vector<ll>& target,
        int k) const {

        priority_queue<
            pair<ll, vector<ll>>
        > pq;

        kNearest(root,
                 target,
                 0,
                 k,
                 pq);

        vector<vector<ll>> ans;

        while (!pq.empty()) {
            ans.push_back(
                pq.top().second);
            pq.pop();
        }

        reverse(ans.begin(),
                ans.end());

        return ans;
    }




};



///////////////////////////////////////////////////////////
// DRIVER
///////////////////////////////////////////////////////////

int main() {
    int d, n, k;
    cin >> d >> n >> k;

    vector<vector<ll>> points(
        n,
        vector<ll>(d));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < d; j++) {
            cin >> points[i][j];
        }
    }

    KDTree tree(points, d);

    vector<ll> query(d);

    for (int i = 0; i < d; i++) {
        cin >> query[i];
    }

    auto nn =
        tree.nearestNeighbour(query);

    cout << "Nearest Point : ";

    for (ll x : nn)
        cout << x << " ";

    cout << "\n";

    auto knn =
        tree.kNearestNeighbours(
            query,
            k);

    cout << "\n"
         << k
         << " Nearest Points\n";

    for (auto& p : knn) {
        for (ll x : p)
            cout << x << " ";
        cout << "\n";
    }

    return 0;
}