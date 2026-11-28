#include "AVL.h"
#include <iostream>
using namespace std;

AVL::AVL()
{
    root = NULL;
    count = 0;
}

AVL::~AVL()
{
    destroy(root);
    root = NULL;
    count = 0;
}

void AVL::destroy(Node* node)
{
    if (node == NULL)
    {
        return;
    }

    destroy(node->left);
    destroy(node->right);
    delete node;   // only the node, not the parcel
}

int AVL::height(Node* node) const
{
    if (node == NULL)
    {
        return 0;
    }

    return node->height;
}

int AVL::balanceFactor(Node* node) const
{
    if (node == NULL)
    {
        return 0;
    }

    return height(node->left) - height(node->right);
}

void AVL::updateHeight(Node* node)
{
    int leftHeight = height(node->left);
    int rightHeight = height(node->right);

    if (leftHeight > rightHeight)
    {
        node->height = leftHeight + 1;
    }
    else
    {
        node->height = rightHeight + 1;
    }
}

AVL::Node* AVL::rotateRight(Node* y)
{
    Node* x = y->left;
    Node* middle = x->right;

    x->right = y;
    y->left = middle;

    updateHeight(y);
    updateHeight(x);

    cout << "Right rotation performed." << endl;
    return x;
}

AVL::Node* AVL::rotateLeft(Node* x)
{
    Node* y = x->right;
    Node* middle = y->left;

    y->left = x;
    x->right = middle;

    updateHeight(x);
    updateHeight(y);

    cout << "Left rotation performed." << endl;
    return y;
}

AVL::Node* AVL::insertHelper(Node* node, Parcel* p, bool& inserted)
{
    if (node == NULL)
    {
        Node* newNode = new Node;
        newNode->data = p;
        newNode->left = NULL;
        newNode->right = NULL;
        newNode->height = 1;
        inserted = true;
        return newNode;
    }

    if (p->trackingID < node->data->trackingID)
    {
        node->left = insertHelper(node->left, p, inserted);
    }
    else if (p->trackingID > node->data->trackingID)
    {
        node->right = insertHelper(node->right, p, inserted);
    }
    else
    {
        return node;   // duplicate
    }

    updateHeight(node);

    int balance = balanceFactor(node);

    // Left Left
    if (balance > 1 && p->trackingID < node->left->data->trackingID)
    {
        return rotateRight(node);
    }

    // Right Right
    if (balance < -1 && p->trackingID > node->right->data->trackingID)
    {
        return rotateLeft(node);
    }

    // Left Right
    if (balance > 1 && p->trackingID > node->left->data->trackingID)
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    // Right Left
    if (balance < -1 && p->trackingID < node->right->data->trackingID)
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

bool AVL::insert(Parcel* p)
{
    bool inserted = false;
    root = insertHelper(root, p, inserted);

    if (inserted)
    {
        count++;
    }
    else
    {
        cout << "Duplicate tracking ID in AVL." << endl;
    }

    return inserted;
}

Parcel* AVL::searchHelper(Node* node, string id) const
{
    if (node == NULL)
    {
        return NULL;
    }

    if (id == node->data->trackingID)
    {
        return node->data;
    }

    if (id < node->data->trackingID)
    {
        return searchHelper(node->left, id);
    }

    return searchHelper(node->right, id);
}

Parcel* AVL::search(string id) const
{
    return searchHelper(root, id);
}

void AVL::inorderHelper(Node* node) const
{
    if (node == NULL)
    {
        return;
    }

    inorderHelper(node->left);
    cout << "Parcel: " << node->data->trackingID
        << " | Status: " << node->data->status << endl;
    inorderHelper(node->right);
}

void AVL::inorder() const
{
    if (isEmpty())
    {
        cout << "AVL is empty." << endl;
        return;
    }

    inorderHelper(root);
}

int AVL::getHeight() const
{
    return height(root);
}

bool AVL::isEmpty() const
{
    return root == NULL;
}

int AVL::size() const
{
    return count;
}
