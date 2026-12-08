#include "multilist.h"

int main() {
    listinduk L;
    CreateList(L);

    cout << "=== 1. INSERT INDUK ===" << endl;
    address P1 = alokasi(10);
    address P2 = alokasi(20);
    address P3 = alokasi(30);
    insertFirst(L, P1);
    insertLast(L, P3);
    insertAfter(L, P2, P1);
    printInfo(L);
    cout << "Jumlah Induk: " << nbList(L) << endl << endl;

    cout << "=== 2. INSERT ANAK ===" << endl;
    address induk10 = findElm(L, 10);
    if (induk10 != Nil) {
        insertFirstAnak(induk10->lanak, alokasiAnak(101));
        insertLastAnak(induk10->lanak, alokasiAnak(103));
        insertAfterAnak(induk10->lanak, alokasiAnak(102), findElm(induk10->lanak, 101));
    }

    address induk20 = findElm(L, 20);
    if (induk20 != Nil) {
        insertFirstAnak(induk20->lanak, alokasiAnak(201));
        insertLastAnak(induk20->lanak, alokasiAnak(202));
    }

    printInfo(L);
    cout << "Jumlah Anak pada Induk 10: " << nbListAnak(induk10->lanak) << endl << endl;

    cout << "=== 3. DELETE ANAK (102 dari Induk 10) ===" << endl;
    delPAnak(induk10->lanak, 102);
    printInfo(L);
    cout << endl;

    cout << "=== 4. DELETE INDUK (Induk 20 beserta anaknya) ===" << endl;
    delP(L, 20);
    printInfo(L);
    cout << "Jumlah Induk sekarang: " << nbList(L) << endl << endl;

    cout << "=== 5. DELETE ALL ===" << endl;
    delAll(L);
    printInfo(L);

    return 0;
}