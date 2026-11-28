#ifndef BST_H
#define BST_H

#include "Parcel.h"
#include <string>
using namespace std;

// Stores Parcel pointers only. Does not delete parcels.
class BST
{
private:
    struct Node
    {
        Parcel* data;
        Node* left;
        Node* right;
    };

    Node* root;
    int count;

    Node* insertHelper(Node* node, Parcel* p, bool& inserted);
    Parcel* searchHelper(Node* node, string id) const;
    void inorderHelper(Node* node) const;
    int heightHelper(Node* node) const;
    void destroy(Node* node);

public:
    BST();
    ~BST();

    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    bool insert(Parcel* p);
    Parcel* search(string id) const;
    void inorder() const;
    int getHeight() const;

    bool isEmpty() const;
    int size() const;
};

#endif
