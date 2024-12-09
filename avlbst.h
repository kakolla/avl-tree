#ifndef RBBST_H
#define RBBST_H

#include <iostream>
#include <exception>
#include <cstdlib>
#include <algorithm>
#include "bst.h"

struct KeyError
{
};

/**
 * A special kind of node for an AVL tree, which adds the height as a data member, plus
 * other additional helper functions. You do NOT need to implement any functionality or
 * add additional data members or helper functions.
 */
template <typename Key, typename Value>
class AVLNode : public Node<Key, Value>
{
public:
    // Constructor/destructor.
    AVLNode(const Key &key, const Value &value, AVLNode<Key, Value> *parent);
    virtual ~AVLNode();

    // Getter/setter for the node's height.
    int getHeight() const;
    void setHeight(int height);

    // Getters for parent, left, and right. These need to be redefined since they
    // return pointers to AVLNodes - not plain Nodes. See the Node class in bst.h
    // for more information.
    virtual AVLNode<Key, Value> *getParent() const override;
    virtual AVLNode<Key, Value> *getLeft() const override;
    virtual AVLNode<Key, Value> *getRight() const override;

protected:
    int height_;
};

/*
  -------------------------------------------------
  Begin implementations for the AVLNode class.
  -------------------------------------------------
*/

/**
 * An explicit constructor to initialize the elements by calling the base class constructor.
 */
template <class Key, class Value>
AVLNode<Key, Value>::AVLNode(const Key &key, const Value &value, AVLNode<Key, Value> *parent) : Node<Key, Value>(key, value, parent), height_(1)
{
}

/**
 * A destructor which does nothing.
 */
template <class Key, class Value>
AVLNode<Key, Value>::~AVLNode()
{
}

/**
 * A getter for the height of a AVLNode.
 */
template <class Key, class Value>
int AVLNode<Key, Value>::getHeight() const
{
    return height_;
}

/**
 * A setter for the height of a AVLNode.
 */
template <class Key, class Value>
void AVLNode<Key, Value>::setHeight(int height)
{
    height_ = height;
}

/**
 * An overridden function for getting the parent since a static_cast is necessary to make sure
 * that our node is a AVLNode.
 */
template <class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getParent() const
{
    return static_cast<AVLNode<Key, Value> *>(this->parent_);
}

/**
 * Overridden for the same reasons as above.
 */
template <class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getLeft() const
{
    return static_cast<AVLNode<Key, Value> *>(this->left_);
}

/**
 * Overridden for the same reasons as above.
 */
template <class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getRight() const
{
    return static_cast<AVLNode<Key, Value> *>(this->right_);
}

/*
  -----------------------------------------------
  End implementations for the AVLNode class.
  -----------------------------------------------
*/

template <class Key, class Value>
class AVLTree : public BinarySearchTree<Key, Value>
{
public:
    virtual void insert(const std::pair<const Key, Value> &new_item); // TODO
    virtual void remove(const Key &key);                              // TODO
protected:
    virtual void nodeSwap(AVLNode<Key, Value> *n1, AVLNode<Key, Value> *n2);

    // Add helper functions here

    // add to tree but using AVLNodes instead
    virtual void insertHelper(const std::pair<const Key, Value> &new_item);
    AVLNode<Key, Value> *getY(AVLNode<Key, Value> *z); // returns y

    bool isLeftChild(AVLNode<Key, Value> *n, AVLNode<Key, Value> *p);
    bool isRightChild(AVLNode<Key, Value> *n, AVLNode<Key, Value> *p);

    void rotateLeft(AVLNode<Key, Value> *z, AVLNode<Key, Value> *y);
    void rotateRight(AVLNode<Key, Value> *z, AVLNode<Key, Value> *y);
};

template <class Key, class Value>
void AVLTree<Key, Value>::insert(const std::pair<const Key, Value> &new_item)
{
    // TODO
    // first add like a BST
    // go up tree, updating heights
    // go up the tree checking if unbalanced
    // if unbalanced, rotate on that node

    // First add like a BST but use AVL node
    this->insertHelper(new_item);

    // grab the item we just added
    AVLNode<Key, Value> *inserted_node = static_cast<AVLNode<Key, Value> *>(BinarySearchTree<Key, Value>::internalFind(new_item.first)); // cast to AVLNode*
    inserted_node->setHeight(0);

    // go up the tree, updating heights
    AVLNode<Key, Value> *curr = inserted_node->getParent();
    while (curr != NULL)
    {
        // ccalculate the heights of left & right children
        int leftHeight = (curr->getLeft() != NULL) ? curr->getLeft()->getHeight() : -1;
        int rightHeight = (curr->getRight() != NULL) ? curr->getRight()->getHeight() : -1;

        // calculate the new height for the current node
        int newHeight = 1 + std::max(leftHeight, rightHeight);

        // if the height hasn't changed, we're done
        if (curr->getHeight() == newHeight) {
            break;
        }

        // Update height 
        curr->setHeight(newHeight);

        // move up to the parent
        curr = curr->getParent();
    }

    // now go up the tree again checking if balanced
    curr = inserted_node->getParent();


    bool isbalanced = this->isBalancedHelper(curr).second; // get if balanced
    while (isbalanced && (curr != NULL))
    {
        curr = curr->getParent();
        isbalanced = this->isBalancedHelper(curr).second;
    }

    if (!isbalanced)
    {
        // first get z,y,x values
        AVLNode<Key, Value> *z = curr;
        AVLNode<Key, Value> *y = this->getY(z);
        AVLNode<Key, Value> *x = this->getY(y);

        // std::cout << "z: " << z->getKey() << std::endl;
        // std::cout << "y: " << y->getKey() << std::endl;
        // std::cout << "x: " << x->getKey() << std::endl;

        // figure out which rotation
        if (this->isLeftChild(y, z) && this->isLeftChild(x, y))
        {
            // std::cout << "have to right rotate on z" << std::endl;
            this->rotateRight(z, y);
        }
        else if (this->isRightChild(y, z) && this->isRightChild(x, y))
        {
            // std::cout << "have to left rotate on z" << std::endl;
            this->rotateLeft(z, y);
        }
        else if (this->isRightChild(y, z) && this->isLeftChild(x, y))
        {
            // std::cout << "DOUBLE ROTATE: right rotate on y, left rot on z" << std::endl;
            this->rotateRight(y, x);
            // Left rotation on z
            this->rotateLeft(z, x);
        }
        else if (this->isLeftChild(y, z) && this->isRightChild(x, y))
        {
            // std::cout << "DOUBLE ROTATE: left rotate on y, right rot on z" << std::endl;
            this->rotateLeft(y, x);
            // Right rotation on z
            this->rotateRight(z, x);
        }
    }
}

template <typename Key, typename Value>
void AVLTree<Key, Value>::rotateRight(AVLNode<Key, Value> *z, AVLNode<Key, Value> *y)
{
    // update parent of z to point to y
    AVLNode<Key, Value> *parent = z->getParent();
    if (parent != NULL)
    {
        if (isLeftChild(z, parent))
        {
            parent->setLeft(y);
        }
        else
        {
            parent->setRight(y);
        }
    }
    else
    {
        // If z is the root, update the root pointer
        this->root_ = y;
    }
    y->setParent(parent);

    // update z's left child to y's right child
    AVLNode<Key, Value> *yRight = y->getRight();
    z->setLeft(yRight);
    if (yRight != NULL)
    {
        yRight->setParent(z);
    }

    // update y's right child to z
    y->setRight(z);
    z->setParent(y);

    // update heights for z and y
    int leftHeight = z->getLeft() ? z->getLeft()->getHeight() : 0;
    int rightHeight = z->getRight() ? z->getRight()->getHeight() : 0;
    int zHeight;
    if (std::max(leftHeight, rightHeight) == 0)
    {
        zHeight = 0;
    }
    else
    {
        zHeight = 1 + std::max(leftHeight, rightHeight);
    }
    z->setHeight(zHeight);

    leftHeight = y->getLeft() ? y->getLeft()->getHeight() : 0;
    rightHeight = y->getRight() ? y->getRight()->getHeight() : 0;
    int yHeight;
    if (std::max(leftHeight, rightHeight) == 0)
    {
        yHeight = 0;
    }
    else
    {
        yHeight = 1 + std::max(leftHeight, rightHeight);
    }
    y->setHeight(yHeight);
}

template <typename Key, typename Value>
void AVLTree<Key, Value>::rotateLeft(AVLNode<Key, Value> *z, AVLNode<Key, Value> *y)
{
    // update parent of z to point to y
    AVLNode<Key, Value> *parent = z->getParent();
    if (parent != NULL)
    {
        if (isLeftChild(z, parent))
        {
            parent->setLeft(y);
        }
        else
        {
            parent->setRight(y);
        }
    }
    else
    {
        // If z is the root, update the root pointer
        this->root_ = y;
    }
    y->setParent(parent);

    // update z's right child to y's left child
    AVLNode<Key, Value> *yLeft = y->getLeft();
    z->setRight(yLeft);
    if (yLeft != NULL)
    {
        yLeft->setParent(z);
    }

    // update y's left child to z
    y->setLeft(z);
    z->setParent(y);

    // update heights for z and y
    int leftHeight = z->getLeft() ? z->getLeft()->getHeight() : 0;
    int rightHeight = z->getRight() ? z->getRight()->getHeight() : 0;
    int zHeight;
    if (std::max(leftHeight, rightHeight) == 0)
    {
        zHeight = 0;
    }
    else
    {
        zHeight = 1 + std::max(leftHeight, rightHeight);
    }
    z->setHeight(zHeight);

    leftHeight = y->getLeft() ? y->getLeft()->getHeight() : 0;
    rightHeight = y->getRight() ? y->getRight()->getHeight() : 0;
    int yHeight;
    if (std::max(leftHeight, rightHeight) == 0)
    {
        // if the node has no children, make it just 0
        yHeight = 0;
    }
    else
    {
        // if node has children, get height and add 1
        yHeight = 1 + std::max(leftHeight, rightHeight);
    }

    y->setHeight(yHeight);
}

template <class Key, class Value>
AVLNode<Key, Value> *AVLTree<Key, Value>::getY(AVLNode<Key, Value> *z)
{
    // TODO-
    // get children
    AVLNode<Key, Value> *left = z->getLeft();
    AVLNode<Key, Value> *right = z->getRight();
    
    
    AVLNode<Key, Value> *y;
    if (left == NULL && right != NULL)
    {
        // if there is only a right child
        y = right;
    }
    else if (left != NULL && right == NULL)
    {
        // if there is only a left child
        y = left;
    }
    else
    {
        // parent has 2 children
        // return whichever has greater height
        if (this->isBalancedHelper(left).first > this->isBalancedHelper(right).first)
        {
            y = left;
        }
        else if (this->isBalancedHelper(right).first > this->isBalancedHelper(left).first)
        {
            y = right;
        }

    }
    return y;
}



template <class Key, class Value>
bool AVLTree<Key, Value>::isLeftChild(AVLNode<Key, Value> *n, AVLNode<Key, Value> *p)
{
    return (p->getLeft() == n);
}

template <class Key, class Value>
bool AVLTree<Key, Value>::isRightChild(AVLNode<Key, Value> *n, AVLNode<Key, Value> *p)
{
    return (p->getRight() == n);
}

template <class Key, class Value>
void AVLTree<Key, Value>::insertHelper(const std::pair<const Key, Value> &new_item)
{
    if (this->empty())
    {
        this->root_ = new AVLNode<Key, Value>(new_item.first, new_item.second, NULL);
        return;
    }

    AVLNode<Key, Value> *curr = static_cast<AVLNode<Key, Value> *>(this->root_);

    while (true) // while there are children to traverse through
    {

        if (new_item.first < curr->getKey())
        {
            // less - left
            if (curr->getLeft() == NULL)
            {
                curr->setLeft(new AVLNode<Key, Value>(new_item.first, new_item.second, curr));
                return;
            }
            else
            {
                curr = curr->getLeft();
            }
        }
        else if (new_item.first > curr->getKey())
        {
            // greater - right
            if (curr->getRight() == NULL)
            {
                curr->setRight(new AVLNode<Key, Value>(new_item.first, new_item.second, curr));
                return;
            }
            else
            {
                curr = curr->getRight();
            }
        }
        else if (new_item.first == curr->getKey())
        {
            // update
            curr->setValue(new_item.second); // update if equal
            return;
        }
    }
}

template <class Key, class Value>
void AVLTree<Key, Value>::remove(const Key &key)
{
    // TODO
    // remove like a BST
    // starting from removed node, move up to the root, recalc heights if necessary
    // if z is unbalanced, rotate subtree at that node
    // keep going up to fix all global imbalances

    AVLNode<Key, Value> *node_to_remove = static_cast<AVLNode<Key, Value> *>(BinarySearchTree<Key, Value>::internalFind(key));
    if (node_to_remove == NULL) {std::cout << "didnt find" << std::endl; return;} // if couldn't find node
    AVLNode<Key, Value> *parent = node_to_remove->getParent();


    // figure out which node to start balancing from
    if (node_to_remove->getLeft() != NULL && node_to_remove->getRight() != NULL)
    {
        // node we're removing has two child, which requires promoting predecessor


        // so get predecessor, we will start checking balances from here
        AVLNode<Key, Value>* prs = static_cast<AVLNode<Key, Value>*>(BinarySearchTree<Key, Value>::predecessor(node_to_remove)); 
        parent = prs->getParent(); // we're going to start from the predecessor's parent


        // if predecessor is right beside removed node, use removed node's parent
        // if (prs->getParent() == node_to_remove) parent = node_to_remove->getParent();
        if (prs->getParent() == node_to_remove) parent = prs;

        // but if removed node has no parent (aka the root), we should start balancing from predecessor
        if (parent == NULL) parent = prs;

    }

    BinarySearchTree<Key, Value>::remove(key);


    // go up the tree, updating heights
    AVLNode<Key, Value>* curr = parent;
    bool isbalanced;
    while (curr != NULL)
    {
         // Calculate height of left and right children
        int leftHeight = (curr->getLeft() != NULL) ? curr->getLeft()->getHeight() : -1;
        int rightHeight = (curr->getRight() != NULL) ? curr->getRight()->getHeight() : -1;
        isbalanced = std::abs(leftHeight - rightHeight) <= 1;

        // ccalculate the new height for the current node
        int newHeight = this->isBalancedHelper(curr).first;


        // update the height of the current node
        curr->setHeight(newHeight);

        // move up to the parent
        curr = curr->getParent();
    }

    // now go up tree checking if not balanced
    curr = parent;
    isbalanced = this->isBalancedHelper(curr).second;

    while (curr != NULL)
    {
        if (!isbalanced)
        {
            // first get z,y,x values
            AVLNode<Key, Value> *z = curr;
            AVLNode<Key, Value> *y = this->getY(z);

            // check for ties when selecting x
            AVLNode<Key, Value> *x;
            int leftHeight = this->isBalancedHelper(y->getLeft()).first;
            int rightHeight = this->isBalancedHelper(y->getRight()).first;
            if (leftHeight == rightHeight)
            {
                // select the choice that gets a single rotation
                if (isLeftChild(y,z)) x = y->getLeft();
                if (isRightChild(y, z)) x = y->getRight();
            }
            else
            {
                x = this->getY(y);

            }

            // std::cout << "z: " << z->getKey() << std::endl;
            // std::cout << "y: " << y->getKey() << std::endl;
            // std::cout << "x: " << x->getKey() << std::endl;

            // figure out which rotation

            if (this->isLeftChild(y, z) && this->isLeftChild(x, y))
            {
                // std::cout << "have to right rotate on z" << std::endl;
                this->rotateRight(z, y);
            }
            else if (this->isRightChild(y, z) && this->isRightChild(x, y))
            {
                // std::cout << "have to left rotate on z" << std::endl;
                this->rotateLeft(z, y);
            }
            else if (this->isRightChild(y, z) && this->isLeftChild(x, y))
            {
                // std::cout << "DOUBLE ROTATE: right rotate on y, left rot on z" << std::endl;
                this->rotateRight(y, x);
                // Left rotation on z
                this->rotateLeft(z, x);
            }
            else if (this->isLeftChild(y, z) && this->isRightChild(x, y))
            {
                // std::cout << "DOUBLE ROTATE: left rotate on y, right rot on z" << std::endl;
                this->rotateLeft(y, x);
                // Right rotation on z
                this->rotateRight(z, x);
            }
        }

        curr = curr->getParent();
        isbalanced = this->isBalancedHelper(curr).second;
    }
}

template <class Key, class Value>
void AVLTree<Key, Value>::nodeSwap(AVLNode<Key, Value> *n1, AVLNode<Key, Value> *n2)
{
    BinarySearchTree<Key, Value>::nodeSwap(n1, n2);
    int tempH = n1->getHeight();
    n1->setHeight(n2->getHeight());
    n2->setHeight(tempH);
}

#endif
