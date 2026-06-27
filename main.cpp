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