#ifndef AVL_H
#define AVL_H

#include "Parcel.h"
#include <string>
using namespace std;

// Stores Parcel pointers only. Does not delete parcels.
class AVL
{
private:
    struct Node
    {
        Parcel* data;
        Node* left;
        Node* right;
        int height;
    };

    Node* root;
    int count;

    int height(Node* node) const;
    int balanceFactor(Node* node) const;
    void updateHeight(Node* node);
    Node* rotateRight(Node* y);
    Node* rotateLeft(Node* x);
    Node* insertHelper(Node* node, Parcel* p, bool& inserted);
    Parcel* searchHelper(Node* node, string id) const;
    void inorderHelper(Node* node) const;
    void destroy(Node* node);

public:
    AVL();
    ~AVL();

    AVL(const AVL&) = delete;
    AVL& operator=(const AVL&) = delete;

    bool insert(Parcel* p);
    Parcel* search(string id) const;
    void inorder() const;
    int getHeight() const;

    bool isEmpty() const;
    int size() const;
};

#endif
