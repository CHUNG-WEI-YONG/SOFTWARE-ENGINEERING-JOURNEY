#include <iostream>
#include <queue>
#include <cassert>
#include <vector>
using namespace std;

class Record{
public:
    int val;

    Record(int value) : val(value) {}

};

class Node{
public:
    bool isleaf;
    Node* parent;

    Node(bool Isleaf)
        : isleaf(Isleaf), parent(nullptr) {}

    virtual ~Node() = default;
};

class InternalNode:public Node{
public:
    vector<Node*> child;
    vector<int> val;

    InternalNode()
        : Node(false){}

};

class LeafNode:public Node{
public:
    vector<Record> leaf;
    LeafNode* next;

    LeafNode():Node(true),next(nullptr){};
};





struct b_tree{
    Node* root;
    int max_place;
    LeafNode* leaf;

    b_tree(int place):max_place(place){
        leaf=new LeafNode();
        root=leaf;
    }

    void printLeaf();
    void printTree();
    bool checkParent(Node* curr);
    bool checkCapacity(Node* curr);
    bool checkLeafDepth(Node* curr, int depth, int& expected);
    bool checkOrder();
    bool validate();

    LeafNode* findLeaf(int val);
    bool search(int val);
    void insert(int val);
    void splitting (LeafNode* curr);
    void adding_internal(int record,Node* left , Node* right);
    void splitting_internal(InternalNode* n);
};


LeafNode* b_tree::findLeaf(int val){
    Node* curr=root;
    while(!curr->isleaf){
        InternalNode* inner =
            static_cast<InternalNode*>(curr);
        int i = 0;

        for(; i < inner->val.size(); i++){
            if(val < inner->val[i]){
                break;
            }
        }

        curr = inner->child[i];
    }

    return static_cast<LeafNode*>(curr);
}

bool b_tree::search(int val){
    LeafNode* leaf=findLeaf(val);
    for(const Record& v :leaf->leaf){
        if(v.val==val){
            return true;
        }

    }
    return false;
}

void b_tree::insert(int val){
    Record r=Record(val);
    LeafNode* place=findLeaf(val);
    int i=0;
    for(;i<place->leaf.size();i++){
        if(place->leaf[i].val>=val){
            break;
        }
    }

    if(i < place->leaf.size() &&
    place->leaf[i].val == val){
        return;
    }
    place->leaf.insert(place->leaf.begin()+i,r);

    if(place->leaf.size()>max_place){
        splitting(place);
    }
}

void b_tree::splitting(LeafNode* place){
    int index=place->leaf.size()/2;
    int val=place->leaf[index].val;
    LeafNode* r=new LeafNode();
    r->leaf.assign(
        place->leaf.begin()+index,
        place->leaf.end()
    );

    r->next=place->next;
    place->next=r;
    place->leaf.erase(place->leaf.begin()+index,place->leaf.end());

    adding_internal(val,place,r);
    


}

void b_tree::adding_internal(int separator,Node* left,Node* right){
    if(left->parent == nullptr){
        InternalNode* p = new InternalNode();

        p->val.push_back(separator);
        p->child.push_back(left);
        p->child.push_back(right);

        left->parent = p;
        right->parent = p;

        root = p;
        return;
    }
    InternalNode* p=static_cast<InternalNode*> (left->parent);
    int i=0;
    for(;i<p->val.size();i++){
        if(p->val[i]>separator){
            break;
        }
    }
    p->val.insert(p->val.begin()+i,separator);
    p->child.insert(p->child.begin()+i+1,right);
    right->parent=p;

    if(p->val.size()>=max_place){
        splitting_internal(p);
    }
}


void b_tree::splitting_internal(InternalNode* n){
    int mid=n->val.size()/2;
    int separator=n->val[mid];
    InternalNode* r=new InternalNode();
    r->child.assign(n->child.begin()+mid+1,n->child.end());
    n->child.erase(n->child.begin()+mid+1,n->child.end());
    r->val.assign(n->val.begin()+mid+1,n->val.end());
    n->val.erase(n->val.begin()+mid,n->val.end());
    for(Node* c : r->child){
        c->parent = r;
    }
    adding_internal(separator,n,r);
}

void b_tree::printLeaf(){
    LeafNode* curr = leaf;

    while(curr != nullptr){
        cout << "[ ";

        for(const Record& r : curr->leaf){
            cout << r.val << " ";
        }

        cout << "]";

        if(curr->next != nullptr){
            cout << " -> ";
        }

        curr = curr->next;
    }

    cout << endl;
}

void b_tree::printTree(){
    queue<Node*> q;
    q.push(root);

    int level = 0;

    while(!q.empty()){
        int size = q.size();

        cout << "Level " << level << ": ";

        for(int i = 0; i < size; i++){
            Node* curr = q.front();
            q.pop();

            cout << "[ ";

            if(curr->isleaf){
                LeafNode* l =
                    static_cast<LeafNode*>(curr);

                for(const Record& r : l->leaf){
                    cout << r.val << " ";
                }
            }
            else{
                InternalNode* p =
                    static_cast<InternalNode*>(curr);

                for(int v : p->val){
                    cout << v << " ";
                }

                for(Node* c : p->child){
                    q.push(c);
                }
            }

            cout << "] ";
        }

        cout << endl;
        level++;
    }
}


bool b_tree::checkParent(Node* curr){
    if(curr == root && curr->parent != nullptr){
        return false;
    }

    if(curr->isleaf){
        return true;
    }

    InternalNode* p =
        static_cast<InternalNode*>(curr);

    for(Node* c : p->child){
        if(c == nullptr || c->parent != p){
            return false;
        }

        if(!checkParent(c)){
            return false;
        }
    }

    return true;
}

bool b_tree::checkCapacity(Node* curr){
    if(curr->isleaf){
        LeafNode* l =
            static_cast<LeafNode*>(curr);

        int size = l->leaf.size();

        if(size > max_place - 1){
            return false;
        }

        if(curr != root && size < max_place / 2){
            return false;
        }

        return true;
    }

    InternalNode* p =
        static_cast<InternalNode*>(curr);

    int keys = p->val.size();
    int children = p->child.size();

    if(keys > max_place - 1){
        return false;
    }

    if(children != keys + 1){
        return false;
    }

    if(curr == root){
        if(children < 2){
            return false;
        }
    }
    else{
        int minChildren = (max_place + 1) / 2;

        if(children < minChildren){
            return false;
        }
    }

    for(Node* c : p->child){
        if(!checkCapacity(c)){
            return false;
        }
    }

    return true;
}

bool b_tree::checkLeafDepth(
    Node* curr,
    int depth,
    int& expected
){
    if(curr->isleaf){
        if(expected == -1){
            expected = depth;
        }

        return depth == expected;
    }

    InternalNode* p =
        static_cast<InternalNode*>(curr);

    for(Node* c : p->child){
        if(!checkLeafDepth(c, depth + 1, expected)){
            return false;
        }
    }

    return true;
}

bool b_tree::checkOrder(){
    LeafNode* curr = leaf;

    bool first = true;
    int previous = 0;

    while(curr != nullptr){
        for(const Record& r : curr->leaf){
            if(!first && r.val <= previous){
                return false;
            }

            previous = r.val;
            first = false;
        }

        curr = curr->next;
    }

    return true;
}

bool b_tree::validate(){
    int expected = -1;

    if(!checkParent(root)){
        cout << "Parent Pointer Error" << endl;
        return false;
    }

    if(!checkCapacity(root)){
        cout << "Capacity Error" << endl;
        return false;
    }

    if(!checkLeafDepth(root, 0, expected)){
        cout << "Leaf Depth Error" << endl;
        return false;
    }

    if(!checkOrder()){
        cout << "Order Error" << endl;
        return false;
    }

    return true;
}

int main(){
    b_tree tree(4);

    for(int i = 1; i <= 100; i++){
        tree.insert(i);

        assert(tree.validate());
    }

    tree.printTree();
    tree.printLeaf();

    for(int i = 1; i <= 100; i++){
        assert(tree.search(i));
    }

    assert(!tree.search(101));
    assert(!tree.search(-1));

    cout << "All tests passed!" << endl;

    return 0;
}
