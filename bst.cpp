#include <iostream>
using namespace std;

struct Node {
    int val;
    Node* left;
    Node* right;
    
    Node(int x) {
        val = x;
        left = nullptr;
        right = nullptr;
    }
    
    
    Node(const Node& other) {
        val = other.val;
        left = other.left;
        right = other.right;
    }
    
    Node(const Node* ptr) {
        val = ptr->val;
        left = ptr->left;
        right = ptr->right;
    }
    
};

Node* insertion(Node* r, int val) {
    Node* dad{nullptr};
    Node* current{r};
    bool is_left;
    while (current != nullptr) {
        if (val < r->val){
            dad = current;
            current = current->left;
            is_left = true;
        }
        else if (val > current->val) {
            dad = current;
            current = current->right;
            is_left = false;
        }
    }
    if (is_left) {
        dad->left = new Node(val);
    } 
    else if (!is_left) {
        dad->right = new Node(val);
    }
    return r;
}

Node* insert(Node* r, int val) {
    if (r == NULL) {
        return new Node(val);
    }
    if (r->val == val) {
        return r;
    }
    if (val > r->val) {
        r->right = insert(r->right, val);
    }
    else if (val < r->val) {
        r->left = insert(r->left, val);
    }
    return r;
}

bool ricercaIterattiva(Node* r, int val) {
    Node* current = r;
    while (current != nullptr) {
        if (current->val == val)
            return true;
        else if (val < current->val)
            current = current->left;
        else
            current = current->right;
    }
    return false;
}

bool ricercaRicorsiva(Node* r, int val) {
    if (r == nullptr) {
        return false;
    }
    if (r->val == val) {
        return true;
    }
    if (val < r->val) {
        return ricercaRicorsiva(r->left, val);
    }
    else {
        return ricercaRicorsiva(r->right, val);
    }
}

void preOrder(Node* node) {
    if (node == nullptr) {
        return;
    }
    
    cout << node->val << " ";
    preOrder(node->left);
    preOrder(node->right);
}

void inOrder(Node* node) {
    if (node == nullptr) {
        return;
    }
    inOrder(node->left);
    cout << node->val << " ";
    inOrder(node->right);
}

void postOrder(Node* node) {
    if (node == nullptr) {
        return;
    }
    postOrder(node->left);
    postOrder(node->right);
    cout << node->val << " ";
}

Node* minValue(Node* node) {
    Node* current = node;
    while (current && current->left != nullptr)
        current = current->left;
    return current;
}

Node* deleteNode(Node* root, int key) {
    if (root == nullptr) {
        return root;
    }

    if (key < root->val)
        root->left = deleteNode(root->left, key);
    else if (key > root->val)
        root->right = deleteNode(root->right, key);
    else {
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* temp = minValue(root->right);  
        root->val = temp->val;                 
        root->right = deleteNode(root->right, temp->val); 
    }

    return root;
}

int main()
{
	Node* root = nullptr;

    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 70);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 60);
    root = insert(root, 80);
    
    if (ricercaIterattiva(root, 30)) {
        cout << "trovato" << endl;
    }
    else {
        cout << "non trovato" << endl;
    }
    
    if (ricercaRicorsiva(root, 60)) {
        cout << "trovato" << endl;
    }
    else {
        cout << "non trovato" << endl;
    }

    preOrder(root);
    cout << endl;
    
    inOrder(root);
    cout << endl;

    postOrder(root);
    cout << endl;
    
    root = deleteNode(root, 50);
    inOrder(root);
    
	return 0;
}
