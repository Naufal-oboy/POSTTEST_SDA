#include <iostream>
using namespace std;
#include <stack> // untuk struktur data stack

// Struktur Node untuk Binary Tree
struct Node {
    int data;
    Node* left;
    Node* right;

    // Constructor
    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};

// Fungsi insert untuk membangun tree
Node* insert(Node* root, int val) {
    if (root == nullptr) {
        return new Node(val);
    }
    if (val < root->data) {
        root->left = insert(root->left, val);
    } else if (val > root->data) {
        root->right = insert(root->right, val);
    }
    return root;
}

/**
 * @brief Fungsi untuk menghitung jumlah total node dalam tree secara iteratif.
 * @param root Pointer ke node root dari tree.
 * @return Jumlah total node.
 * @logic
 * 1. Jika root kosong, kembalikan 0.
 * 2. Gunakan stack untuk melakukan traversal mirip preorder.
 * 3. Setiap kali node di-pop dari stack, tambahkan penghitung.
 * 4. Masukkan anak kanan dan anak kiri ke stack agar semua node dikunjungi.
 */
int countNodes(Node* root) {
    if (root == nullptr)
        return 0;

    int count = 0;
    stack<Node*> s;
    s.push(root);

    while (!s.empty()) {
        Node* current = s.top();
        s.pop();
        count++;

        // Masukkan anak kanan terlebih dahulu agar anak kiri diproses lebih dulu
        if (current->right != nullptr)
            s.push(current->right);
        if (current->left != nullptr)
            s.push(current->left);
    }

    return count;
}

int main() {
    Node* root = nullptr;
    root = insert(root, 50);
    insert(root, 30);
    insert(root, 70);
    insert(root, 20);

    cout << "Jumlah total node dalam tree adalah: " << countNodes(root) << endl; 
    // Output: 4

    return 0;
}
