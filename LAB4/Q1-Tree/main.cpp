#include <iostream>
#include <queue>

using namespace std;

class TreeNode
{
public:
    int data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int data)
    {
        this->data = data;
        this->left = NULL;
        this->right = NULL;
    }
};

int maxDepthDFS(TreeNode* root)
{
    if (root == NULL)
        return 0;

    int leftDepth = maxDepthDFS(root->left);
    int rightDepth = maxDepthDFS(root->right);

    if (leftDepth > rightDepth)
        return leftDepth + 1;
    else
        return rightDepth + 1;
}

int maxDepthBFS(TreeNode* root)
{
    if (root == NULL)
        return 0;

    queue<TreeNode*> q;
    q.push(root);
    int depth = 0;

    while (!q.empty())
    {
        int levelSize = q.size();

        for (int i = 0; i < levelSize; i++)
        {
            TreeNode* current = q.front();
            q.pop();

            if (current->left != NULL)
                q.push(current->left);
            if (current->right != NULL)
                q.push(current->right);
        }

        depth++;
    }

    return depth;
}

void deleteTree(TreeNode* root)
{
    if (root == NULL)
        return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

void testTree(const char* name, TreeNode* root)
{
    cout << name << " -> DFS: " << maxDepthDFS(root)
         << ", BFS: " << maxDepthBFS(root) << endl;
}

int main()
{
    TreeNode* empty = NULL;
    testTree("Empty tree        ", empty);

    TreeNode* single = new TreeNode(1);
    testTree("Single node       ", single);
    deleteTree(single);

    TreeNode* t1 = new TreeNode(3);
    t1->left = new TreeNode(9);
    t1->right = new TreeNode(20);
    t1->right->left = new TreeNode(15);
    t1->right->right = new TreeNode(7);
    testTree("Tree 3,9,20,15,7  ", t1);
    deleteTree(t1);

    TreeNode* t2 = new TreeNode(1);
    t2->left = new TreeNode(2);
    t2->left->left = new TreeNode(3);
    t2->left->left->left = new TreeNode(4);
    t2->left->left->left->left = new TreeNode(5);
    testTree("Left skewed (5)   ", t2);
    deleteTree(t2);

    TreeNode* t3 = new TreeNode(1);
    t3->left = new TreeNode(2);
    t3->right = new TreeNode(3);
    t3->left->left = new TreeNode(4);
    t3->left->right = new TreeNode(5);
    t3->right->left = new TreeNode(6);
    t3->right->right = new TreeNode(7);
    testTree("Perfect tree (7)  ", t3);
    deleteTree(t3);

    TreeNode* t4 = new TreeNode(1);
    t4->left = new TreeNode(2);
    t4->right = new TreeNode(3);
    t4->left->right = new TreeNode(4);
    t4->left->right->left = new TreeNode(5);
    testTree("Unbalanced tree   ", t4);
    deleteTree(t4);

    return 0;
}
