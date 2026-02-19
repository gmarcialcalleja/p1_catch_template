#include "GatorAVL.h"
#include <iostream>
#include <stack>
#include <vector>


int GatorAVL::UpdateHeight(std::shared_ptr<Node> root) {
    if(root == nullptr) return 0;
    root->height = 1 + std::max(UpdateHeight(root->left),UpdateHeight(root->right));
    return root->height;
}

bool GatorAVL::Insert(int ufid, const std::string &name) { 
    int temp = numNodes;
    if(root == nullptr) {
        this->root = std::make_shared<Node>(ufid, name);
        numNodes++;
    }
    else this->root = Insert(root, ufid, name);
    return temp < numNodes;
}
std::shared_ptr<Node> GatorAVL::Insert(std::shared_ptr<Node> root, const int ufid, const std::string &name) {
    if (root == nullptr) {
        numNodes++;
        return std::make_shared<Node>(ufid, name);
    }
    if (root->ufid < ufid) root->right = Insert(root->right, ufid, name);
    else if (root->ufid > ufid) root->left = Insert(root->left,ufid, name);

    root->height = UpdateHeight(root);

    //AVL logic bitch asss mf
    auto balance_lambda = [](std::shared_ptr<Node> node) -> int {
        int left_height = node->left ? node->left->height : 0;
        int right_height = node->right ? node->right->height : 0;
        return left_height - right_height;
    };
    int balance_factor = balance_lambda(root);
    int left_child_balance = root->left ? balance_lambda(root->left) : 0;
    int right_child_balance = root->right ? balance_lambda(root->right) : 0; 
    if(balance_factor > 1) { //tree is left heavy
        if (left_child_balance >= 0) root = rotateRight(root);
        else root = rotateLeftRight(root);
    } else if (balance_factor < -1) { // tree is right heavy
        if(right_child_balance <= 0) root = rotateLeft(root);
        else root = rotateRightLeft(root);
    }
    
    root->height = UpdateHeight(root);

    return root;
}


bool GatorAVL::Remove(int ufid) {
    int temp = numNodes;
    root = Remove(root,ufid);
    if(numNodes == 0) root = nullptr;
    return temp > numNodes;
}

bool GatorAVL::RemoveInorder(int N) {// 1 very inefficent implementation that we'll fix later
    if (N >= numNodes) return false;
    int temp = numNodes;
    std::vector<std::shared_ptr<Node>> inorder_vector = TraverseInorder();
    std::shared_ptr<Node> inorder_root = inorder_vector[N];
    root = Remove(root,inorder_root->ufid);
    return temp > numNodes;
}

std::shared_ptr<Node> GatorAVL::Remove(std::shared_ptr<Node> root, int ufid) {
    if(root == nullptr) { 
        return nullptr;
    }
    if (root->ufid > ufid) { // id is to the left
        root->left = Remove(root->left, ufid);
    } else if (root->ufid < ufid) { // id is to the right
        root->right = Remove(root->right, ufid);
    } else {
        //remove the node Logic
       if(root->left == nullptr && root->right == nullptr) { // leaf node
            numNodes--;
            return nullptr;
       } else if (root->left == nullptr && root->right != nullptr) { //1 child right
            numNodes--;
            return root->right;
       } else if (root->left != nullptr && root->right == nullptr) {// 1 child left
            numNodes--;
            return root->left;
       } else { //2 children
            std::shared_ptr<Node> successor = FindInorderSuccessor(root);
            root->ufid = successor->ufid;
            root->name = successor->name;
            root->right = Remove(root->right,successor->ufid);
       }
       
    }
    
    root->height = UpdateHeight(root);
    
    auto balance_lambda = [](std::shared_ptr<Node> node) -> int {
        int left_height = node->left ? node->left->height : 0;
        int right_height = node->right ? node->right->height : 0;
        return left_height - right_height;
    };
    int balance_factor = balance_lambda(root);
    int left_child_balance = root->left ? balance_lambda(root->left) : 0;
    int right_child_balance = root->right ? balance_lambda(root->right) : 0; 
    if(balance_factor > 1) { //tree is left heavy
        if (left_child_balance >= 0) root = rotateRight(root);
        else root = rotateLeftRight(root);
    } else if (balance_factor < -1) { // tree is right heavy
        if(right_child_balance <= 0) root = rotateLeft(root);
        else root = rotateRightLeft(root);
    }



    return root;
}

std::shared_ptr<Node> GatorAVL::FindInorderSuccessor(std::shared_ptr<Node> root) {
    std::shared_ptr<Node> iter = root;
    iter = iter->right;
    while(iter->left != nullptr) {
        iter = iter->left;
    }
    return iter;
}

std::shared_ptr<Node> GatorAVL::SearchID(std::shared_ptr<Node> root, const int ufid) {
    if (root == nullptr) {
        return nullptr;
    } else if (root->ufid == ufid) return root;
    if (root->ufid < ufid) return SearchID(root->right,ufid);
    else return SearchID(root->left,ufid);
    return nullptr;
}

std::vector<int> GatorAVL::SearchName(const std::string &name) {
    std::vector<int> ids;
    SearchName(ids, root, name);
    return ids;
}


void GatorAVL::SearchName(std::vector<int>& vector, std::shared_ptr<Node> root, const std::string &name) {
    if(root == nullptr) return;
    if(root->name == name) vector.push_back(root->ufid);
    SearchName(vector, root->left, name);
    SearchName(vector, root->right, name);
}

std::vector<std::shared_ptr<Node>> GatorAVL::TraversePreorder() {
    std::vector<std::shared_ptr<Node>> vector;
    TraversePreorder(vector, root);
    return vector;
}
void GatorAVL::TraversePreorder(std::vector<std::shared_ptr<Node>>& vector,std::shared_ptr<Node> root ) {
    if(root != nullptr){
        vector.push_back(root);
        TraversePreorder(vector, root->left);
        TraversePreorder(vector, root->right);
    }   
}


std::vector<std::shared_ptr<Node>> GatorAVL::TraverseInorder() {
    std::vector<std::shared_ptr<Node>> vector;
    TraverseInorder(vector, root);
    return vector;
}
void GatorAVL::TraverseInorder(std::vector<std::shared_ptr<Node>>& vector,std::shared_ptr<Node> root ) {
    if(root != nullptr){
        TraverseInorder(vector, root->left);
        vector.push_back(root);
        TraverseInorder(vector, root->right);
    }
}

std::vector<std::shared_ptr<Node>> GatorAVL::TraversePostorder() {
    std::vector<std::shared_ptr<Node>> vector;
    TraversePostorder(vector, root);
    return vector;
}
void GatorAVL::TraversePostorder(std::vector<std::shared_ptr<Node>>& vector,std::shared_ptr<Node> root ) {
    if(root != nullptr){
        TraversePostorder(vector, root->left);
        TraversePostorder(vector, root->right);
        vector.push_back(root);
    }
}

std::shared_ptr<Node> GatorAVL::rotateLeft(std::shared_ptr<Node> node)
{
    // if(node == nullptr) return nullptr;
    std::shared_ptr<Node> grandchild = node->right->left;
    std::shared_ptr<Node> newParent = node->right;
    newParent->left = node;
    node->right = grandchild;
    node->height = UpdateHeight(node);
    newParent->height = UpdateHeight(newParent);

    return newParent;
}

std::shared_ptr<Node> GatorAVL::rotateRight(std::shared_ptr<Node> node) {
    // if(node == nullptr) return nullptr;
    std::shared_ptr<Node> grandchild = node->left->right;
    std::shared_ptr<Node> newParent = node->left;
    newParent->right = node;
    node->left = grandchild;
    node->height = UpdateHeight(node);
    newParent->height = UpdateHeight(newParent);
    return newParent;
    /*
        1
       / \  
      2   b
     / \
    3   a
    */
}

std::shared_ptr<Node> GatorAVL::rotateRightLeft(std::shared_ptr<Node> node) {
    // if(node == nullptr) return nullptr;
    node->right = rotateRight(node->right);
    return rotateLeft(node);
}



std::shared_ptr<Node> GatorAVL::rotateLeftRight(std::shared_ptr<Node> node) {
    // if(node == nullptr) return nullptr;
    node->left = rotateLeft(node->left);
    return rotateRight(node);
}