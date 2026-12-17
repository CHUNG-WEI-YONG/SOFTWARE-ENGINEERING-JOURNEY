#include <iostream>
#include <climits>
using namespace std;

struct Node
{
    int val;
    Node *left;
    Node *right;
    Node *parent;
    bool red;

    Node(int value = 0, bool color = true) : val(value),
                                             left(nullptr),
                                             right(nullptr),
                                             parent(nullptr),
                                             red(color) {}
};

struct Tree
{
    Node *root;
    Node *null;

    Tree()
    {
        null = new Node(0, false);

        null->left = null;
        null->right = null;
        null->parent = null;

        root = null;
    }

    ~Tree();

    Tree(const Tree &) = delete;
    Tree &operator=(const Tree &) = delete;

    void insert(int val);
    Node *search(int val);
    void delete_node(Node *x);
};

// Function declarations

void LeftRotate(Tree *t, Node *x);
void RightRotate(Tree *t, Node *x);
void InsertFix(Tree *t, Node *x);
void DeleteFixup(Tree *t, Node *x);
void transplant(Tree *t, Node *u, Node *v);

Node *FindMinimum(Tree *t, Node *x);

// ========================================
// INSERTION
// ========================================

void Tree::insert(int val)
{
    Node *parent = null;
    Node *curr = root;

    while (curr != null)
    {
        parent = curr;

        if (val > curr->val)
        {
            curr = curr->right;
        }
        else if (val < curr->val)
        {
            curr = curr->left;
        }
        else
        {
            return;
        }
    }

    Node *x = new Node(val);

    x->left = null;
    x->right = null;
    x->parent = parent;

    if (parent == null)
    {
        root = x;
    }
    else if (val > parent->val)
    {
        parent->right = x;
    }
    else
    {
        parent->left = x;
    }

    InsertFix(this, x);
}

// ========================================
// SEARCH
// ========================================

Node *Tree::search(int val)
{
    Node *curr = root;

    while (curr != null)
    {
        if (val > curr->val)
        {
            curr = curr->right;
        }
        else if (val < curr->val)
        {
            curr = curr->left;
        }
        else
        {
            return curr;
        }
    }

    return null;
}

// ========================================
// LEFT ROTATION
// ========================================

void LeftRotate(Tree *t, Node *x)
{
    if (!t || !x || x == t->null ||
        x->right == t->null)
    {
        return;
    }

    Node *y = x->right;

    x->right = y->left;

    if (y->left != t->null)
    {
        y->left->parent = x;
    }

    y->parent = x->parent;

    if (x->parent == t->null)
    {
        t->root = y;
    }
    else if (x == x->parent->left)
    {
        x->parent->left = y;
    }
    else
    {
        x->parent->right = y;
    }

    y->left = x;
    x->parent = y;
}

// ========================================
// RIGHT ROTATION
// ========================================

void RightRotate(Tree *t, Node *x)
{
    if (!t || !x || x == t->null ||
        x->left == t->null)
    {
        return;
    }

    Node *y = x->left;

    x->left = y->right;

    if (y->right != t->null)
    {
        y->right->parent = x;
    }

    y->parent = x->parent;

    if (x->parent == t->null)
    {
        t->root = y;
    }
    else if (x == x->parent->left)
    {
        x->parent->left = y;
    }
    else
    {
        x->parent->right = y;
    }

    y->right = x;
    x->parent = y;
}

// ========================================
// INSERTION FIXUP
// ========================================

void InsertFix(Tree *t, Node *x)
{
    while (x->parent->red)
    {

        Node *p = x->parent;
        Node *g = p->parent;

        Node *u = (p == g->left)
                      ? g->right
                      : g->left;

        // Red uncle

        if (u->red)
        {
            u->red = false;
            p->red = false;
            g->red = true;

            x = g;
            continue;
        }

        // Parent is left child

        if (p == g->left)
        {

            // Left Left

            if (x == p->left)
            {
                p->red = false;
                g->red = true;

                RightRotate(t, g);
            }

            // Left Right

            else
            {
                x->red = false;
                g->red = true;

                LeftRotate(t, p);
                RightRotate(t, g);
            }
        }

        // Parent is right child

        else
        {

            // Right Right

            if (x == p->right)
            {
                p->red = false;
                g->red = true;

                LeftRotate(t, g);
            }

            // Right Left

            else
            {
                x->red = false;
                g->red = true;

                RightRotate(t, p);
                LeftRotate(t, g);
            }
        }

        break;
    }

    t->root->red = false;
}

// ========================================
// TRANSPLANT
// ========================================

void transplant(Tree *t, Node *u, Node *v)
{

    if (u->parent == t->null)
    {
        t->root = v;
    }
    else if (u == u->parent->left)
    {
        u->parent->left = v;
    }
    else
    {
        u->parent->right = v;
    }

    // Update parent even when v is NIL

    v->parent = u->parent;
}

// ========================================
// FIND MINIMUM
// ========================================

Node *FindMinimum(Tree *t, Node *x)
{

    if (x == t->null)
    {
        return t->null;
    }

    while (x->left != t->null)
    {
        x = x->left;
    }

    return x;
}

// ========================================
// DELETION
// ========================================

void Tree::delete_node(Node *x)
{
    if (!x || x == null)
    {
        return;
    }
    bool originalRed = x->red;
    Node *replacement = null;
    // Case 1: No left child
    if (x->left == null)
    {
        replacement = x->right;
        transplant(this, x, x->right);
    }
    // Case 2: No right child
    else if (x->right == null)
    {
        replacement = x->left;
        transplant(this, x, x->left);
    }
    // Case 3: Two children
    else
    {
        Node *close = FindMinimum(this,x->right);
        originalRed = close->red;
        replacement=close->right;

        transplant(this, close, close->right);
        close->right = x->right;
        transplant(this, x, close);
        close->left = x->left;
        if (close->right)
            close->right->parent = close;
        close->left->parent = close;
        close->red=x->red;
    }


    delete x;
    if(originalRed)return;
    if(replacement->red){
        replacement->red=false;
        return;
    }
    DeleteFixup(this,replacement);

}

// ========================================
// CHECK BLACK HEIGHT
// ========================================

int CheckBlackHeight(Tree *t, Node *x)
{

    if (x == t->null)
    {
        return 1;
    }

    int left = CheckBlackHeight(t, x->left);
    int right = CheckBlackHeight(t, x->right);

    if (left == -1 || right == -1)
    {
        return -1;
    }

    if (left != right)
    {
        return -1;
    }

    return left + (x->red ? 0 : 1);
}

// ========================================
// CHECK RED CONFLICT
// ========================================

bool CheckRedConflict(Tree *t, Node *x, bool parent)
{

    if (x == t->null)
    {
        return false;
    }

    if (parent && x->red)
    {
        return true;
    }

    return CheckRedConflict(t, x->left, x->red) || CheckRedConflict(t, x->right, x->red);
}

// ========================================
// CHECK BST PROPERTY
// ========================================

bool CheckBST(Tree *t, Node *x,
              long long minVal,
              long long maxVal)
{

    if (x == t->null)
    {
        return true;
    }

    if (x->val <= minVal || x->val >= maxVal)
    {
        return false;
    }

    return CheckBST(t, x->left, minVal, x->val) && CheckBST(t, x->right, x->val, maxVal);
}

// ========================================
// CHECK PARENT POINTER
// ========================================

bool CheckParent(Tree *t, Node *x)
{

    if (x == t->null)
    {
        return true;
    }

    if (x->left != t->null &&
        x->left->parent != x)
    {
        return false;
    }

    if (x->right != t->null &&
        x->right->parent != x)
    {
        return false;
    }

    return CheckParent(t, x->left) && CheckParent(t, x->right);
}

// ========================================
// VALIDATE RED BLACK TREE
// ========================================

bool ValidateTree(Tree *t)
{

    if (t->null->red ||
        t->null->left != t->null ||
        t->null->right != t->null)
    {
        return false;
    }

    if (t->root == t->null)
    {
        return true;
    }

    if (t->root->red)
    {
        return false;
    }

    if (t->root->parent != t->null)
    {
        return false;
    }

    return CheckBST(t, t->root, LLONG_MIN, LLONG_MAX) && CheckParent(t, t->root) && !CheckRedConflict(t, t->root, false) && CheckBlackHeight(t, t->root) != -1;
}

// ========================================
// INORDER TRAVERSAL
// ========================================

void inorder_traversal(Tree *t, Node *x)
{

    if (x == t->null)
    {
        return;
    }

    inorder_traversal(t, x->left);

    cout << x->val << " ";

    inorder_traversal(t, x->right);
}

// ========================================
// MEMORY MANAGEMENT
// ========================================

void DestroyTree(Tree *t, Node *x)
{

    if (x == t->null)
    {
        return;
    }

    DestroyTree(t, x->left);
    DestroyTree(t, x->right);

    delete x;
}

void DeleteFixup(Tree *t, Node *x){
    if(!t ||!x)return;

    while(x!=t->root &&!x->red){
        Node *p=x->parent;
        Node *s=(x==p->left?p->right:p->left);

        if(s->red){
            s->red=false;
            p->red=true;
            if (x == p->left)
                LeftRotate(t, p);
            else
                RightRotate(t, p);

            s = (x == p->left
                 ? p->right : p->left);
        }

        if(!s->red &&!s->left->red &&!s->right->red){
            s->red=true;
            x=p;
            continue;
        }

        bool isleft=(x==p->left);
        Node* near=(isleft?s->left:s->right);
        Node* far=(isleft?s->right:s->left);

        if(near->red &&!far->red){
            s->red = true;
            near->red = false;
            if(isleft){
                RightRotate(t,s);

            }
            else{
                LeftRotate(t,s);
            }
            s = (isleft ? p->right : p->left);
            near = (isleft ? s->left : s->right);
            far = (isleft ? s->right : s->left);
        }

        if(far->red){
            s->red = p->red;
            p->red = false;
            far->red=false;
            if(isleft){
                LeftRotate(t,p);
            }
            else{
                RightRotate(t,p);
            }
        }
        break;

    }
    x->red=false;
}

Tree::~Tree()
{

    DestroyTree(this, root);

    delete null;
}

// ========================================
// MAIN
// ========================================

int main()
{

    Tree t;

    for (int i = 0; i < 10; i++)
    {

        t.insert(i);

        if (!ValidateTree(&t))
        {
            cout << "Insertion failed: " << i << endl;
            return 1;
        }
    }

    cout << "Before deletion: ";
    inorder_traversal(&t, t.root);
    cout << endl;

    t.delete_node(t.search(5));

    cout << "After deletion: ";
    inorder_traversal(&t, t.root);
    cout << endl;

    cout << "Valid Tree: "
         << boolalpha
         << ValidateTree(&t)
         << endl;

    // Delete all remaining nodes

    for (int i = 0; i < 10; i++)
    {

        t.delete_node(t.search(i));

        if (!ValidateTree(&t))
        {
            cout << "Deletion failed: " << i << endl;
            return 1;
        }
    }

    cout << "All deletion tests passed." << endl;

    return 0;
}
