/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    int findlh(TreeNode* node){
        int ht = 0;       
        while(node){
            ht++;
            node = node->left;
        }
        return ht;
    }

    int findrh(TreeNode* node){
        int ht = 0;
        while(node){
            ht++;
            node = node->right;
        }
        return ht;
    }


    int countNodes(TreeNode* root) {
        if(root == NULL)  return 0;

        int leftht = findlh(root);
        int rightht = findrh(root);

        if(leftht == rightht)  return pow(2,leftht) - 1;

        return 1 + countNodes(root->left) + countNodes(root->right);
    }
};

