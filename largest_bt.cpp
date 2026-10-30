#include<iostream> 
#include<vector>
#include<climits>
using namespace std;
class TreeNode{
public:
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}

};
class BinaryTree{
public:
    TreeNode* root;
    BinaryTree() : root(nullptr) {}
    void insert(TreeNode*& node, int val) {
        if (node == nullptr) {
            node = new TreeNode(val);
            return;
        }
        if (val < node->val) {
            insert(node->left, val);
        } else {
            insert(node->right, val);
        }
    }
    class BSTInfo {
    public: 
        int size;
        int min_val;
        int max_val;
        bool is_bst;
        BSTInfo(int s, int minv, int maxv, bool bst) : size(s), min_val(minv), max_val(maxv), is_bst(bst) {}
    };
    BSTInfo find_largest_bst_util(TreeNode* node) {
        if (node == nullptr) {
            return BSTInfo(0, INT_MAX, INT_MIN, true);
        }
        BSTInfo left_info = find_largest_bst_util(node->left);
        BSTInfo right_info = find_largest_bst_util(node->right);
        if (left_info.is_bst && right_info.is_bst && node->val > left_info.max_val && node->val < right_info.min_val) {
            int size = left_info.size + right_info.size + 1;
            int min_val = min(left_info.min_val, node->val);
            int max_val = max(right_info.max_val, node->val);
            return BSTInfo(size, min_val, max_val, true);
        } else {
            int size = max(left_info.size, right_info.size);
            return BSTInfo(size, INT_MAX, INT_MIN, false);
        }
    }
    int find_largest_bst(TreeNode* node)
    {
        if (node == nullptr) {
            return 0;
        }
        BSTInfo info = find_largest_bst_util(node);
        return info.size;
    } 
};
int main() {
    BinaryTree tree;
    vector<int> values = {10, 5, 1, 8, 15, 7, 12};
    for (int val : values) {
        tree.insert(tree.root, val);
    }
    int largest_bst_size = tree.find_largest_bst(tree.root);
    cout << "Size of the largest BST in the binary tree: " << largest_bst_size << endl;
    return 0;
}