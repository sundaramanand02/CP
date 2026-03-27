#include <iostream>
#include <vector>

using namespace std;

struct Node {
    long long sum = 0;
    long long lazy=0;
    int lc = -1; // Index of Left Child
    int rc = -1; // Index of Right Child
};

class DynamicSegTree {
    vector<Node> tree;

    int createNode() {
        tree.push_back(Node());
        return tree.size() - 1;
    }

    void push_down(int node, long long tl, long long tr){
        if(tree[node].lazy){
            tree[node].sum+=(tr-tl+1)*tree[node].lazy;
            if(tl!=tr){
                if(tree[node].lc==-1) tree[node].lc=createNode();
                if(tree[node].rc==-1) tree[node].rc=createNode();
                int left = tree[node].lc, right =tree[node].rc;
                tree[left].lazy+=tree[node].lazy;
                tree[right].lazy+=tree[node].lazy;
            }
            tree[node].lazy=0;
        }
    }

public:
    int root;
    long long MAX_RANGE;

    DynamicSegTree(long long max_range) {
        MAX_RANGE = max_range;
        root = createNode(); 
    }

    // Point Update: Add 'val' to index 'pos'
    void update(int node, long long tl, long long tr, long long pos, long long val) {
        push_down(node, tl, tr);
        if (tl == tr) {
            tree[node].sum += val;
            return;
        }
        
        long long tm = tl + (tr - tl) / 2; 

        if (pos <= tm) {
            // If the left child doesn't exist yet, create it!
            if (tree[node].lc == -1) tree[node].lc = createNode();
            update(tree[node].lc, tl, tm, pos, val);
        } else {
            // If the right child doesn't exist yet, create it!
            if (tree[node].rc == -1) tree[node].rc = createNode();
            update(tree[node].rc, tm + 1, tr, pos, val);
        }

        // Recalculate sum from children
        long long left_sum = (tree[node].lc != -1) ? tree[tree[node].lc].sum : 0;
        long long right_sum = (tree[node].rc != -1) ? tree[tree[node].rc].sum : 0;
        
        tree[node].sum = left_sum + right_sum;
    }

    //Range update
    void range_update(int node, long long tl, long long tr, long long l,long long r, long long val) {
        push_down(node, tl, tr);
        if(l > tr || r < tl) return;
        if (tl == tr) {
            tree[node].sum += val;
            return;
        }
        if(tree[node].lc==-1) tree[node].lc = createNode();
        if(tree[node].rc==-1) tree[node].rc = createNode();
        if(l<=tl && r>=tr){
            tree[node].sum+=(tr-tl+1)*val;
            tree[tree[node].lc].lazy += val;
            tree[tree[node].rc].lazy += val;
            return ;
        }
        long long mid=tl+(tr-tl)/2;
        long long left=tree[node].lc, right = tree[node].rc;
        range_update(left, tl, mid, l, r, val);
        range_update(right, mid+1, tr, l, r ,val);
        tree[node].sum=tree[left].sum+tree[right].sum;
    }

    // Range Sum Query: Get sum in range [l, r]
    long long query(int node, long long tl, long long tr, long long l, long long r) {
        if (node == -1) return 0; 
        
        if (l > tr || r < tl) return 0;

        push_down(node, tl, tr);

        if (l <= tl && tr <= r) return tree[node].sum;

        long long tm = tl + (tr - tl) / 2;
        long long left_query = query(tree[node].lc, tl, tm, l, r);
        long long right_query = query(tree[node].rc, tm + 1, tr, l, r);

        return left_query + right_query;
    }
};

int main() {
    // We can handle an array of size 1 Billion!
    long long N = 1000000000; 
    DynamicSegTree st(N);

    // Add 5 to index 100
    st.update(st.root, 0, N, 100, 5);
    
    // Add 10 to index 500,000,000
    st.update(st.root, 0, N, 500000000, 10);

    // Query sum between 50 and 150 (Should be 5)
    cout << "Sum [50, 150]: " << st.query(st.root, 0, N, 50, 150) << "\n";

    // Query sum between 0 and 1 Billion (Should be 15)
    cout << "Sum [0, 10^9]: " << st.query(st.root, 0, N, 0, N) << "\n";

    return 0;
}