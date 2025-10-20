#include <iostream>
#include <queue>
using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
    Node(int k): key(k), left(nullptr), right(nullptr) {}
};

Node* insertNode(Node* root, int key) {
    if (!root) return new Node(key);
    if (key < root->key) root->left = insertNode(root->left, key);
    else if (key > root->key) root->right = insertNode(root->right, key);
    return root;
}

int findMax(Node* root) {
    if (!root) return -1;
    while (root->right) root = root->right;
    return root->key;
}

void levelOrder(Node* root) {
    if (!root) { cout << "(Tidak ada skor)\n"; return; }
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* cur = q.front(); q.pop();
        cout << cur->key << " ";
        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
    }
    cout << "\n";
}

int main() {
    Node* root = nullptr;
    int pilih, skor;
    
    cout << "=== SISTEM MANAJEMEN SKOR GAME ===\n\n";
    
    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Tambah skor pemain\n";
        cout << "2. Tampilkan semua skor (Level-order)\n";
        cout << "3. Tampilkan skor tertinggi\n";
        cout << "4. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;
        
        if (pilih == 1) {
            cout << "Masukkan skor: ";
            cin >> skor;
            root = insertNode(root, skor);
            cout << "Skor " << skor << " berhasil ditambahkan!\n";
        } else if (pilih == 2) {
            cout << "Semua skor (urutan level): ";
            levelOrder(root);
        } else if (pilih == 3) {
            int maxSkor = findMax(root);
            if (maxSkor == -1) {
                cout << "Belum ada skor yang tercatat.\n";
            } else {
                cout << "Skor tertinggi: " << maxSkor << "\n";
            }
        }
    } while (pilih != 4);
    
    cout << "\nTerima kasih!\n";
    return 0;
}