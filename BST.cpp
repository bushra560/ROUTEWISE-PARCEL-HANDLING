#include "BST.h"
#include <iostream>
using namespace std;

BST::BST()
{
    root = NULL;
    count = 0;
}

BST::~BST()
{
    destroy(root);
    root = NULL;
    count = 0;
}

void BST::destroy(Node* node)
{
    if (node == NULL)
    {
        return;
    }

    destroy(node->left);
    destroy(node->right);
    delete node;   // only the node, not the parcel
}

BST::Node* BST::insertHelper(Node* node, Parcel* p, bool& inserted)
{
    if (node == NULL)
    {
        Node* newNode = new Node;
        newNode->data = p;
        newNode->left = NULL;
        newNode->right = NULL;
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

    return node;
}

bool BST::insert(Parcel* p)
{
    bool inserted = false;
    root = insertHelper(root, p, inserted);

    if (inserted)
    {
        count++;
    }
    else
    {
        cout << "Duplicate tracking ID in BST." << endl;
    }

    return inserted;
}

Parcel* BST::searchHelper(Node* node, string id) const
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

Parcel* BST::search(string id) const
{
    return searchHelper(root, id);
}

void BST::inorderHelper(Node* node) const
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

void BST::inorder() const
{
    if (isEmpty())
    {
        cout << "BST is empty." << endl;
        return;
    }

    inorderHelper(root);
}

int BST::heightHelper(Node* node) const
{
    if (node == NULL)
    {
        return 0;
    }

    int leftHeight = heightHelper(node->left);
    int rightHeight = heightHelper(node->right);

    if (leftHeight > rightHeight)
    {
        return leftHeight + 1;
    }

    return rightHeight + 1;
}

int BST::getHeight() const
{
    return heightHelper(root);
}

bool BST::isEmpty() const
{
    return root == NULL;
}

int BST::size() const
{
    return count;
}
