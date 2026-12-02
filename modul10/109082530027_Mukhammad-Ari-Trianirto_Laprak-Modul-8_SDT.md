# <h1 align="center">Laporan Praktikum Modul 10 - TREE </h1>
<p align="center">Mukhammad Ari Trianirto - 109082530027</p>

## Dasar Teori
Rekursif merupakan suatu proses pengulangan dengan cara kesamaan-diri, di mana sebuah sub program (fungsi atau prosedur) memanggil dirinya sendiri selama kondisi pemanggilan masih terpenuhi [1]. Penggunaan sub program memberikan manfaat signifikan dalam pemrograman, seperti meningkatkan keterbacaan (*readability*), memecah program menjadi bagian yang lebih kecil (*modularity*), serta memungkinkan penggunaan ulang kode (*reusability*) [1]. Agar dapat berjalan dengan benar dan tidak mengalami perulangan tanpa batas, sebuah sub program rekursif wajib memenuhi dua kriteria utama, yaitu memiliki kondisi berhenti (*special condition* atau *base case*) serta mekanisme pemanggilan diri sendiri dengan parameter yang mendekati kondisi berhenti tersebut [1]. Meskipun pendekatan rekursif menghasilkan penulisan algoritma yang lebih singkat dan mudah dipahami, metode ini memiliki kekurangan secara algoritmis karena memerlukan alokasi memori tambahan untuk menyimpan *activation record* serta variabel lokal pada *stack* memori di setiap pemanggilannya [1], [3].

Berbeda dengan struktur data linear seperti *list*, *stack*, dan *queue*, *Tree* (pohon) merupakan struktur data *non-linear* yang direpresentasikan sebagai graf tak berarah yang terhubung dan tidak mengandung sirkuit [1]. Suatu *Tree* memiliki karakteristik khusus, yakni dapat berupa pohon kosong (*empty tree*), hanya memiliki tepat satu simpul tanpa pendahulu yang disebut akar (*root*), dan setiap simpul lainnya hanya memiliki tepat satu simpul pendahulu (*parent*) [1]. Dalam struktur *Tree*, terdapat beberapa terminologi fundamental seperti anak (*child*), saudara kandung (*sibling*), lintasan (*path*), derajat (*degree*) atau jumlah anak pada simpul, daun (*leaf*) yang berderajat nol, simpul dalam (*internal nodes*), serta tinggi atau kedalaman pohon (*height*/*depth*) [1]. Salah satu jenis *Tree* yang paling banyak digunakan adalah *Binary Tree*, yaitu pohon di mana setiap simpul maksimal hanya memiliki dua anak (*left child* dan *right child*) [2]. Pengembangan dari *Binary Tree* yang terurut disebut *Binary Search Tree* (BST), yang menerapkan aturan bahwa seluruh nilai pada *left subtree* harus lebih kecil dari *parent*-nya, sedangkan seluruh nilai pada *right subtree* harus lebih besar dari *parent*-nya [2].

Implementasi *Binary Search Tree* (BST) memanfaatkan pendekatan rekursif dan *pointer* untuk menjalankan berbagai operasi dasar secara efisien, meliputi penyisipan data (*Insert*), pembaruan data (*Update*) yang memerlukan regenerasi apabila melanggar aturan BST, pencarian data (*Search*) menggunakan perbandingan dari *root* ke cabang kiri atau kanan, serta penghapusan simpul (*Delete*) yang dibagi menjadi kasus penghapusan *leaf*, simpul dengan satu anak, dan simpul dengan dua anak [2]. Selain itu, sifat keterurutan BST memungkinkan pencarian nilai terkecil melalui simpul paling kiri (*Most-Left*) dan nilai terbesar melalui simpul paling kanan (*Most-Right*) [2]. Untuk mengunjungi seluruh simpul dalam *Binary Tree* tepat satu kali, digunakan metode penelusuran (*traversal*) yang terdiri dari tiga pola utama secara rekursif: *Pre-order* dengan urutan kunjungan akar–kiri–kanan (*Root, Left, Right*), *In-order* dengan urutan kiri–akar–kanan (*Left, Root, Right*) yang sekaligus menghasilkan data terurut pada BST, serta *Post-order* dengan urutan kiri–kanan–akar (*Left, Right, Root*) [3].

## Guided 

### 1. Rekursif

#### rekursif.h

```C++
#ifndef REKURSIF_H
#define REKURSIF_H

// Deklarasi fungsi rekursif pangkat 2.
int pangkat_2(int x);

#endif
```

### rekursif.cpp

```C++
#include "rekursif.h"

// implementasi fungsi rekrusif pangkat 2.
int pangkat_2(int x) {
    // kondisi khusus (base case).
    if (x == 0) {
        return 1;
    }// Pemanggilan fungsi itu sendiri (recursive case).
    else {
        return 2 * pangkat_2(x -1);
    }
}
```

### main.cpp

```C++
#include <iostream>
#include "rekursif.h"

using namespace std;

int main() {
    int x;

    cout << "Menghitung pangkat 2 secara rekursif" << endl;
    cout << "Masukkan nilai x: ";
    cin >> x;

    if (x < 0) {
        cout << "Nilai x harus lebih besar atau sama dengan 0." << endl;
    } else {
        cout << "2^" << x << " = " << pangkat_2(x) << endl;
    }

    return 0;
}
```
Program ini mengimplementasikan konsep fungsi rekursif dalam bahasa C++ untuk menghitung hasil perpangkatan bilangan 2 (2^x) yang dipisahkan ke dalam tiga berkas, yaitu `rekursif.h`, `rekursif.cpp`, dan `main.cpp`. Fungsi `pangkat_2(int x)` bekerja dengan menerapkan dua kriteria utama rekursif: kondisi berhenti (*base case*) yang mengembalikan nilai `1` apabila `x == 0`, serta pemanggilan diri sendiri (*recursive case*) yang mengembalikan hasil `2 * pangkat_2(x - 1)` selama nilai `x` lebih besar dari 0. Pada fungsi utama (`main.cpp`), program menerima input bilangan bulat `x` dari pengguna, melakukan validasi agar nilai `x` tidak negatif, lalu memanggil fungsi rekursif tersebut untuk menampilkan hasil perhitungan ke layar.

### 2. Binary Search Tree (BST)

#### bst.h

```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif
```

### bst.cpp

```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}
```

### main.cpp

```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```
Program ini mengimplementasikan *Abstract Data Type* (ADT) *Binary Search Tree* (BST) berbasis *pointer* yang terstruktur dalam berkas `bst.h`, `bst.cpp`, dan `main.cpp` dengan antarmuka menu interaktif. Struktur data dibangun menggunakan `struct BST` yang menyimpan data bilangan bulat (`angka`) beserta dua *pointer* penunjuk anak (`left` dan `right`). Program menyediakan berbagai operasi fundamental BST secara rekursif maupun iteratif, meliputi penambahan simpul (`insertNode`), pencarian data beserta informasi *parent*, *sibling*, dan *child* (`searchByData`), penelusuran pohon (*traversal*) secara `preOrder`, `inOrder`, dan `postOrder`, penghapusan simpul dengan penanganan empat kasus termasuk penggantian *successor* menggunakan *most-left* dari *subtree* kanan (`deleteNode`), pencarian nilai ekstrem (`mostLeft` dan `mostRight`), perhitungan jumlah simpul (`size`) dan tinggi pohon (`height`), hingga penghapusan seluruh pohon dari memori (`deleteTree`).

## Unguided

### 1. Implementasi ADT Binary Search Tree (BST)

#### bstree.h
```cpp
#ifndef BSTREE_H
#define BSTREE_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
void InOrder(address root);

#endif
```

#### bstree.cpp
```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
    // Jika x == root->info (duplikat), tidak disisipkan kembali
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

void InOrder(address root) {
    printInorder(root);
}
```

#### main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello world!" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    InOrder(root);
    return 0;
}
```

#### Output Unguided 1 :
##### Output 1
![Screenshot Output Unguided 1_1](https://raw.githubusercontent.com/rayennn-v1/praktikum-struktur-data/main/modul10/unguided-1/Screenshot-unguided-1.png)

Program ini mengimplementasikan Abstract Data Type (ADT) Binary Search Tree (BST) berbasis linked list (pointer) yang terbagi ke dalam berkas bstree.h, bstree.cpp, dan main.cpp. Setiap simpul direpresentasikan oleh struct Node yang menyimpan data bertipe integer (info) serta dua pointer anak (left dan right). Proses penambahan data dilakukan secara rekursif melalui prosedur insertNode, di mana nilai yang lebih kecil dari root->info disisipkan ke left subtree, nilai yang lebih besar disisipkan ke right subtree, dan nilai duplikat (seperti angka 6 yang dimasukkan dua kali pada main.cpp) diabaikan. Selain menyediakan fungsi pencarian rekursif findNode, program menampilkan seluruh isi pohon menggunakan penelusuran In-order (printInorder / InOrder) dengan urutan Left–Root–Right, sehingga data yang dimasukkan secara acak tetap tercetak terurut secara menaik (1 - 2 - 3 - 4 - 5 - 6 - 7 -).

### 2. Menghitung Jumlah Node, Total Info, dan Kedalaman BST

#### bstree.h
```C++
#ifndef BSTREE_H
#define BSTREE_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
void InOrder(address root);

int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

// Fungsi pembungkus agar sesuai dengan pemanggilan di main.cpp
int hitungNode(address root);
int hitungTotal(address root);

#endif
```

#### bstree.cpp
```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

void InOrder(address root) {
    printInorder(root);
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }
    return start + root->info + hitungTotalInfo(root->left, 0) + hitungTotalInfo(root->right, 0);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    return (kiri > kanan) ? kiri : kanan;
}

int hitungNode(address root) {
    return hitungJumlahNode(root);
}

int hitungTotal(address root) {
    return hitungTotalInfo(root, 0);
}
```

#### main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello world!" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    InOrder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node : " << hitungNode(root) << endl;
    cout << "total : " << hitungTotal(root) << endl;
    return 0;
}
```
### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://raw.githubusercontent.com/rayennn-v1/praktikum-struktur-data/main/modul10/unguided-2/Screenshot-unguided-2.png)

Program ini memperluas ADT Binary Search Tree (BST) dari latihan sebelumnya dengan menambahkan tiga fungsi rekursif untuk menganalisis struktur pohon, yaitu hitungJumlahNode, hitungTotalInfo, dan hitungKedalaman. Fungsi hitungJumlahNode (dipanggil melalui hitungNode) menghitung total simpul secara rekursif dengan mengembalikan 0 saat mencapai Nil dan menjumlahkan 1 untuk setiap simpul beserta anak kiri dan kanannya, sehingga menghasilkan 7. Fungsi hitungTotalInfo (dipanggil melalui hitungTotal) mengakumulasikan seluruh nilai info pada setiap simpul yang dikunjungi, menghasilkan total 28 ($1+2+3+4+5+6+7$). Sementara itu, fungsi hitungKedalaman menelusuri setiap cabang dari root dengan menaikkan parameter start sebesar 1 di tiap level, lalu membandingkan kedalaman maksimum antara left subtree dan right subtree hingga diperoleh kedalaman maksimal sebesar 5.  

### 3. Traversal Pre-Order dan Post-Order pada Binary Search Tree

#### bstree.h

```C++
#ifndef BSTREE_H
#define BSTREE_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
void printPreorder(address root);
void printPostorder(address root);

#endif
```

#### bstree.cpp
```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}
```

#### main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    address root = Nil;

    // Urutan insert sesuai ilustrasi Tree (Gambar 10-18)
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    cout << "Pre-order  : ";
    printPreorder(root);
    cout << endl;

    cout << "Post-order : ";
    printPostorder(root);
    cout << endl;

    return 0;
}
```
### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 3_1](https://raw.githubusercontent.com/rayennn-v1/praktikum-struktur-data/main/modul10/unguided-3/Screenshot-unguided-3.png)


Program ini mengimplementasikan dua metode penelusuran (traversal) rekursif pada Binary Search Tree (BST), yaitu printPreorder dan printPostorder, untuk menampilkan struktur pohon sesuai ilustrasi pada soal (dengan 6 sebagai root, 4 dan 7 sebagai anaknya, 2 dan 5 sebagai anak dari 4, serta 1 dan 3 sebagai anak dari 2). Prosedur printPreorder mengunjungi simpul dengan urutan Root–Left–Right, sehingga mencetak 6 - 4 - 2 - 1 - 3 - 5 - 7 -. Sementara itu, prosedur printPostorder mengunjungi simpul dengan urutan Left–Right–Root, sehingga mencetak seluruh simpul anak terlebih dahulu sebelum parent-nya dan menghasilkan keluaran 1 - 3 - 2 - 5 - 4 - 7 - 6 -. 

## Kesimpulan

Berdasarkan praktikum Modul 10 mengenai Rekursif dan Struktur Data *Tree*, dapat disimpulkan beberapa hal berikut:

1. **Konsep dan Kriteria Rekursif**: Fungsi rekursif bekerja dengan memanggil dirinya sendiri untuk menyelesaikan masalah yang terpola secara lebih ringkas dan terstruktur. Agar tidak terjadi perulangan tak terbatas, fungsi rekursif wajib memiliki dua elemen utama, yaitu kondisi berhenti (*base case*) dan pemanggilan diri sendiri (*recursive case*) yang mendekati kondisi berhenti tersebut, seperti yang diimplementasikan pada perhitungan pangkat 2 maupun operasi pada *tree*.
2. **Struktur Data Non-Linear *Binary Search Tree* (BST)**: Berbeda dengan struktur data linear, *Tree* merupakan struktur data *non-linear* berbentuk hierarki yang terdiri dari *root*, *parent*, *child*, dan *leaf*. Pada *Binary Search Tree* (BST) berbasis *pointer*, setiap simpul maksimal memiliki dua anak dengan aturan keterurutan: nilai pada *left subtree* selalu lebih kecil daripada *parent*, sedangkan nilai pada *right subtree* selalu lebih besar daripada *parent*.
3. **Operasi Dasar dan Analisis BST**: Implementasi BST menggunakan pendekatan rekursif dan manajemen memori dinamis (*alokasi* dan *dealokasi*) mempermudah berbagai operasi seperti penyisipan (`insertNode`), pencarian (`findNode`/`searchByData`), penghapusan simpul (`deleteNode`), serta pencarian nilai ekstrem (*most-left* untuk nilai terkecil dan *most-right* untuk nilai terbesar). Selain itu, rekursi memungkinkan penghitungan properti pohon secara langsung, meliputi jumlah seluruh simpul (`hitungJumlahNode`/`size`), total akumulasi nilai (`hitungTotalInfo`), serta kedalaman atau tinggi pohon (`hitungKedalaman`/`height`).
4. **Metode Penelusuran (*Traversal*)**: Pengunjungan seluruh simpul pada *Binary Tree* dilakukan melalui tiga metode utama secara rekursif:
   - ***Pre-order* (*Root–Left–Right*)**: Mengunjungi akar terlebih dahulu sebelum menelusuri cabang kiri dan kanan.
   - ***In-order* (*Left–Root–Right*)**: Menelusuri cabang kiri, akar, lalu cabang kanan; pada BST, metode ini selalu menghasilkan keluaran data yang terurut secara menaik.
   - ***Post-order* (*Left–Right–Root*)**: Mengunjungi seluruh simpul anak terlebih dahulu sebelum *parent*-nya, yang sangat berguna dalam proses penghapusan seluruh pohon (*deleteTree*).

## Referensi
[1] R. Munir dan L. Lidya, *Algoritma dan Pemrograman dalam Bahasa Pascal, C, dan C++*, Edisi Keenam. Bandung: Informatika, 2020.

[2] E. P. Malau dan H. P. Sirait, "Implementasi Teknik Binary Search Tree Pada Pencarian Data Penduduk," *KAKIFIKOM (Kumpulan Artikel Karya Ilmiah Fakultas Ilmu Komputer)*, vol. 3, no. 2, hal. 87–94, Okt. 2021.

[3] H. Li, "Binary Tree's Recursion Traversal Algorithm and Its Improvement," *Journal of Computer and Communications*, vol. 4, no. 7, pp. 42–47, May 2016.