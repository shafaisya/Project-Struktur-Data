#include <iostream>
#include <map>
#include <vector>
#include <queue>
#include <iomanip>
#include <algorithm>
#include <string>
using namespace std;

// Warna aesthetic
#define PINK  "\033[38;5;218m"
#define BLUE  "\033[38;5;153m"
#define WHITE "\033[97m"
#define RESET "\033[0m"

// ===============================
//        STRUCT MAHASISWA
// ===============================
struct Mahasiswa {
    string nim;
    string nama;
    string jurusan;
};

// ===============================
//        LINKED LIST
// ===============================
struct NodeList {
    Mahasiswa data;
    NodeList* next;
};
NodeList* head = nullptr;

void insertList(Mahasiswa m) {
    NodeList* baru = new NodeList{m, nullptr};
    if (!head) head = baru;
    else {
        NodeList* t = head;
        while (t->next) t = t->next;
        t->next = baru;
    }
}

// TABEL MAHASISWA 
void tampilList() {
    if (!head) {
        cout << PINK << "\nTidak ada data mahasiswa.\n" << RESET;
        return;
    }

    cout << BLUE << "\n+===============================================================+\n";
    cout << "|                        DAFTAR MAHASISWA                      |\n";
    cout << "+===============================================================+\n" << RESET;

    cout << PINK;
    cout << left << setw(15) << "  NIM"
         << setw(25) << "Nama"
         << setw(20) << "Jurusan" << endl;
    cout << "---------------------------------------------------------------\n";

    NodeList* t = head;
    while (t) {
        cout << WHITE;
        cout << left << setw(15) << t->data.nim
             << setw(25) << t->data.nama
             << setw(20) << t->data.jurusan << endl;
        t = t->next;
    }
    cout << RESET;
}

// ===============================
//     BINARY SEARCH TREE
// ===============================
struct BST {
    Mahasiswa data;
    BST *left, *right;
};
BST* root = nullptr;

BST* insertBST(BST* node, Mahasiswa m) {
    if (!node) return new BST{m, nullptr, nullptr};
    if (m.nim < node->data.nim) node->left = insertBST(node->left, m);
    else node->right = insertBST(node->right, m);
    return node;
}

BST* searchBST(BST* node, string nim) {
    if (!node) return nullptr;
    if (nim == node->data.nim) return node;
    if (nim < node->data.nim) return searchBST(node->left, nim);
    return searchBST(node->right, nim);
}

// Forward declarations for delete operations (defined later)
bool deleteList(string nim);
BST* deleteBST(BST* node, const string nim);
void removeFromGraph(const string nim);

// Pohon cantik aesthetic
void printTree(BST* node, string prefix = "", bool isLeft = false) {
    if (!node) return;

    // Use ASCII fallback (| and -) because some Windows consoles
    // don't render Unicode box-drawing characters correctly.
    cout << BLUE << prefix;
    cout << (isLeft ? "|- " : "+- ") << RESET;

    cout << PINK << node->data.nim << RESET;
    cout << WHITE << " (" << node->data.nama << ")\n" << RESET;

    printTree(node->left,  prefix + (isLeft ? "|   " : "    "), true);
    printTree(node->right, prefix + (isLeft ? "|   " : "    "), false);
}

// ===============================
//          GRAPH TEMANAN
// ===============================
map<string, vector<string>> graphTeman;

void showFriends(string nim) {
    cout << BLUE << "\nDaftar Teman " << PINK << nim << BLUE << ":\n";
    cout << "------------------------------------" << RESET << "\n";

    if (graphTeman[nim].empty()) {
        cout << PINK << "(Tidak punya teman)\n" << RESET;
        return;
    }

    for (string t : graphTeman[nim])
        cout << WHITE << "- " << t << endl;
}

bool isConnected(string a, string b) {
    map<string, bool> visited;
    queue<string> q;

    q.push(a);
    visited[a] = true;

    while (!q.empty()) {
        string cur = q.front(); q.pop();
        if (cur == b) return true;

        for (string t : graphTeman[cur]) {
            if (!visited[t]) {
                visited[t] = true;
                q.push(t);
            }
        }
    }
    return false;
}

// ===============================
//            MENU UTAMA
// ===============================
void menu() {
    int pilih;

    do {
        cout << PINK << "\n=====================================================\n";
        cout << "              SISTEM INFORMASI MAHASISWA             \n";
        cout << "=====================================================\n" << RESET;

        cout << BLUE;
        cout << "1. Tambah Mahasiswa\n";
        cout << "2. Hapus Mahasiswa\n";
        cout << "3. Lihat Semua Mahasiswa\n";
        cout << "4. Cari Mahasiswa\n";
        cout << "5. Lihat Struktur Pohon Mahasiswa\n";
        cout << "6. Tambah Pertemanan\n";
        cout << "7. Lihat Teman Mahasiswa\n";
        cout << "8. Cek Keterhubungan Teman\n";
        cout << "0. Keluar\n";
        cout << "-----------------------------------------------------\n" << RESET;

        cout << WHITE << "Pilih menu: " << RESET;
        cin >> pilih;

        // -------------------------------
        // MENU 1 – Tambah Mahasiswa
        // -------------------------------
        if (pilih == 1) {
            Mahasiswa m;
            cout << PINK << "Masukkan NIM      : " << RESET; cin >> m.nim;
            cout << PINK << "Masukkan Nama     : " << RESET;
            cin.ignore(); getline(cin, m.nama);
            cout << PINK << "Masukkan Jurusan  : " << RESET;
            getline(cin, m.jurusan);

            insertList(m);
            root = insertBST(root, m);
            graphTeman[m.nim] = {};

            cout << BLUE << "\nMahasiswa berhasil ditambahkan!\n" << RESET;
        }

        // -------------------------------
        // MENU 2 – Hapus Mahasiswa
        // -------------------------------
        else if (pilih == 2) {
            string nim;
            cout << PINK << "Masukkan NIM yang akan dihapus: " << RESET; cin >> nim;

            bool listDeleted = deleteList(nim);
            BST* found = searchBST(root, nim);
            if (found) root = deleteBST(root, nim);
            removeFromGraph(nim);

            if (listDeleted || found) {
                cout << BLUE << "\nMahasiswa dengan NIM " << PINK << nim << BLUE << " berhasil dihapus." << RESET << "\n";
            } else {
                cout << PINK << "\nNIM tidak ditemukan. Tidak ada yang dihapus.\n" << RESET;
            }
        }

        // -------------------------------
        // MENU 3 – Lihat Tabel Mahasiswa
        // -------------------------------
        else if (pilih == 3) tampilList();

        // -------------------------------
        // MENU 4 – Cari Mahasiswa (Tabel)
        // -------------------------------
        else if (pilih == 4) {
            string nim;
            cout << PINK << "Masukkan NIM: " << RESET;
            cin >> nim;

            BST* h = searchBST(root, nim);

            cout << BLUE << "\n+===========================================+\n";
            cout << "|            HASIL PENCARIAN                |\n";
            cout << "+===========================================+\n" << RESET;

            if (!h)
                cout << PINK << "Data tidak ditemukan.\n" << RESET;
            else {
                cout << PINK;
                cout << left << setw(15) << "NIM"
                     << setw(25) << "Nama"
                     << setw(20) << "Jurusan" << endl;
                cout << "--------------------------------------------\n";

                cout << WHITE;
                cout << left << setw(15) << h->data.nim
                     << setw(25) << h->data.nama
                     << setw(20) << h->data.jurusan << endl << RESET;
            }
        }

        // -------------------------------
        // MENU 5 – Pohon Mahasiswa 
        // -------------------------------
        else if (pilih == 5) {
            cout << BLUE << "\n=== STRUKTUR POHON MAHASISWA ===\n\n" << RESET;
            if (!root) cout << PINK << "Pohon kosong.\n" << RESET;
            else printTree(root);
        }

        // -------------------------------
        // MENU 6 – Tambah Pertemanan
        // -------------------------------
        else if (pilih == 6) {
            string a, b;
            cout << PINK << "NIM Mahasiswa 1: " << RESET; cin >> a;
            cout << PINK << "NIM Mahasiswa 2: " << RESET; cin >> b;

            graphTeman[a].push_back(b);
            graphTeman[b].push_back(a);

            cout << BLUE << "\nPertemanan ditambahkan!\n" << RESET;
        }

        // -------------------------------
        // MENU 7 – Lihat Teman
        // -------------------------------
        else if (pilih == 7) {
            string nim;
            cout << PINK << "Masukkan NIM: " << RESET; cin >> nim;
            showFriends(nim);
        }

        // -------------------------------
        // MENU 8 – Cek Keterhubungan
        // -------------------------------
        else if (pilih == 8) {
            string a, b;
            cout << PINK << "Masukkan NIM 1: " << RESET; cin >> a;
            cout << PINK << "Masukkan NIM 2: " << RESET; cin >> b;

            if (isConnected(a, b))
                cout << BLUE << "\nMereka terhubung melalui jalur pertemanan.\n" << RESET;
            else
                cout << PINK << "\nTidak ada hubungan pertemanan.\n" << RESET;
        }

    } while (pilih != 0);

    cout << BLUE << "\nProgram selesai.\n" << RESET;
}

int main() {
    menu();
    return 0;
}

// ===============================
//      HAPUS MAHASISWA (DELETE)
// ===============================
bool deleteList(string nim) {
    if (!head) return false;
    NodeList* cur = head;
    NodeList* prev = nullptr;
    while (cur) {
        if (cur->data.nim == nim) {
            if (!prev) head = cur->next;
            else prev->next = cur->next;
            delete cur;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

BST* minValueNode(BST* node) {
    BST* current = node;
    while (current && current->left) current = current->left;
    return current;
}

BST* deleteBST(BST* node, const string nim) {
    if (!node) return node;

    if (nim < node->data.nim) node->left = deleteBST(node->left, nim);
    else if (nim > node->data.nim) node->right = deleteBST(node->right, nim);
    else {
        // node to be deleted found
        if (!node->left) {
            BST* temp = node->right;
            delete node;
            return temp;
        } else if (!node->right) {
            BST* temp = node->left;
            delete node;
            return temp;
        }

        // node with two children: get inorder successor
        BST* temp = minValueNode(node->right);
        node->data = temp->data;
        node->right = deleteBST(node->right, temp->data.nim);
    }
    return node;
}

void removeFromGraph(const string nim) {
    // remove node entry
    auto it = graphTeman.find(nim);
    if (it != graphTeman.end()) graphTeman.erase(it);

    // remove references in other adjacency lists
    for (auto &p : graphTeman) {
        auto &vec = p.second;
        vec.erase(remove(vec.begin(), vec.end(), nim), vec.end());
    }
}