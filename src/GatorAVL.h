#ifndef PQ4_GatorAVL_H
#define PQ4_GatorAVL_H

#include <string>
#include <utility>
#include <vector>
#include <optional>
#include <string_view>
#include <memory>


struct Node {
    int ufid;
    std::string name;
    int height;
    std::shared_ptr<Node> left;
    std::shared_ptr<Node> right;

    Node(int ufid, std::string name) : ufid(ufid), name(std::move(name)), height(1), left(nullptr), right(nullptr) {
    };
};


class GatorAVL {
private:
    std::shared_ptr<Node> root;
    int numNodes;
public:
    // constructor and destructor
    GatorAVL() = default;

    ~GatorAVL() = default;
    std::shared_ptr<Node>& getRoot() { return root; }
    void UpdateRoot(std::shared_ptr<Node> newRoot) { root = newRoot; }
    int Height() {return root ? root->height : 0;}
    int UpdateHeight(std::shared_ptr<Node> root);
    bool Insert(int ufid, const std::string &name);
    std::shared_ptr<Node> Insert(std::shared_ptr<Node> root, int ufid, const std::string &name);

    
    
    //Search functions
    std::shared_ptr<Node> SearchID(std::shared_ptr<Node> root, int ufid);
    std::shared_ptr<Node> SearchID( int ufid) { return SearchID(root,ufid);}
    std::vector<int> SearchName(const std::string &name);
    void SearchName(std::vector<int>& vector, std::shared_ptr<Node> root, const std::string &name);

    //Remove functions
    bool Remove(int ufid);
    // bool RemoveInorder(int N);
    std::shared_ptr<Node> Remove(std::shared_ptr<Node> root, int ufid);
    std::shared_ptr<Node> FindInorderSuccessor(std::shared_ptr<Node> root);
    // std::shared_ptr<Node> AnotherRemoveInorderHelper(std::shared_ptr<Node> root, int N, int counter);
    

    //Traversals
    std::vector<std::shared_ptr<Node>> TraversePreorder();
    void TraversePreorder(std::vector<std::shared_ptr<Node>>& vector, std::shared_ptr<Node> root);
    std::vector<std::shared_ptr<Node>> TraverseInorder();
    void TraverseInorder(std::vector<std::shared_ptr<Node>>& vector, std::shared_ptr<Node> root);
    std::vector<std::shared_ptr<Node>> TraversePostorder();
    void TraversePostorder(std::vector<std::shared_ptr<Node>>& vector, std::shared_ptr<Node> root);


    //rotations
    std::shared_ptr<Node> rotateRight(std::shared_ptr<Node> node);
    std::shared_ptr<Node> rotateLeft(std::shared_ptr<Node> node);
    std::shared_ptr<Node> rotateLeftRight(std::shared_ptr<Node> node);
    std::shared_ptr<Node> rotateRightLeft(std::shared_ptr<Node> node);



};

#endif //PQ4_GatorAVL_H
