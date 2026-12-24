#include <iostream>
#include <bits/stdc++.h>
#include <cstdlib>
using namespace std;

typedef struct Node
{
    struct Node*left;
    int value;
    struct Node*right;
} Node;


// void levelorder()
// {

// }

void inorder_iterative(Node *root)
{
    stack<Node*> s;
    Node*curr = root;
    while(1)
    {
        while(curr!=nullptr)
        {
            s.push(curr);
            curr = curr->left;
        }
        if(s.empty()) return;
        Node*temp = s.top();
        cout<<temp->value<<" ";
        curr = temp->right;
        s.pop();
    }
}

/*
    Preorder: once. You print the node and pop it immediately. You never come back to it, so there is nothing to remember.

    Postorder: possibly twice. A node with a right child reaches the top at two different moments, and each needs a different action (thats why we store last printed)
*/

void preorder_iterative(Node *root)
{
    stack<Node*> s;
    s.push(root);
    while(1)
    {
        if(s.empty()) return;

        Node *temp = s.top();
        s.pop();  
        cout<<temp->value<<" ";

        if(temp->right) s.push(temp->right); //for stack operation LIFO -> in order to print left first comapred to right, right is pushed and then followed by left
        if(temp->left) s.push(temp->left);
    }
}

void postorder_iterative(Node *root)
{
    stack<Node*> s;
    // s.push(root);
    Node* curr = root;
    Node* last_printed = nullptr;
    while(1)
    {
        while(curr!=NULL)
        {
            s.push(curr);
            curr = curr->left;
        }

        if(s.empty()) return;

        Node *top = s.top();
        if(top->right!=NULL && top->right!=last_printed)
        {
            curr = top->right;
        }
        else
        {
            cout<<top->value<<" ";
            last_printed = top;
            s.pop();
        }
    }
}

void postorder_recursive(Node *node)
{
    if(node==nullptr)
    {
        return;
    }
    postorder_recursive(node->left);
    postorder_recursive(node->right);
    cout<<node->value<<" ";
}

void inorder_recursive(Node *node)
{
    if(node==nullptr)
    {
        return;
    }
    inorder_recursive(node->left);
    cout<<node->value<<" ";
    inorder_recursive(node->right);
}

void preorder_recursive(Node *node)
{
    if(node==nullptr)
    {
        return;
    }
    cout<<node->value<<" ";
    preorder_recursive(node->left);
    preorder_recursive(node->right);
}

Node* create_node(int value)
{
    Node *node = (Node*)malloc(sizeof(Node)); //heap mem allocation - destroyed with free()
    if (node == nullptr) return nullptr;  // allocation failed
    node->left = nullptr;
    node->right = nullptr;
    node->value  = value;
    return node;
}

/*
 * Dummy tree:
 *
 *             10            level 0 (root)
 *           /    \
 *         20      30        level 1
 *        /  \       \
 *      40    50      60     level 2 (leaves)
 *
 * Note: 30 has no left child (nullptr)
 * Nodes: 6 | Levels: 3 | Leaves: 40, 50, 60
 */

Node* create_dummy_tree()
{
    Node *root = create_node(10);
    if(root!=nullptr)
    {
        root->left = create_node(20);
        root->right = create_node(30);
    }
    Node* root_left = root->left;
    Node* root_right = root->right;
    if(root_left!=nullptr)
    {
        root_left->left = create_node(40);
        root_left->right = create_node(50);
    }

    if(root_right!=nullptr)
    {
        root_right->right = create_node(60);
    }

    return root;
}

int main()
{
    Node *root;
    root = create_dummy_tree();

    cout<<"Pre order iterative : ";
    preorder_iterative(root);
    cout<<endl;

    cout<<"Pre order recursive : ";
    preorder_recursive(root);
    cout<<endl;

    cout<<"Post order iterative : ";
    postorder_iterative(root);
    cout<<endl;

    cout<<"Post order recursive : ";
    postorder_recursive(root);
    cout<<endl;

    cout<<"In order iterative : ";
    inorder_iterative(root);
    cout<<endl;

    cout<<"In order recursive : ";
    inorder_recursive(root);
    cout<<endl;

    return 0;
}