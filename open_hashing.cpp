#include <iostream>
#include <string>
using namespace std;
 
const int TABLE_SIZE = 7;
 
// Nút sách trong danh sách liên kết đơn
struct Book {
    int code;       // Mã sách (số nguyên dương)
    string title;   // Tên sách
    int copies;     // Số bản sách
    Book* next;
};
 
// Bảng băm: 7 con trỏ đầu danh sách
Book* hashTable[TABLE_SIZE] = {nullptr};
 
// Hàm băm h(k) = k mod 7
int hashFunc(int code) {
    return code % TABLE_SIZE;
}
 
// Tìm sách theo mã, trả về nullptr nếu không có
Book* searchBook(int code) {
    Book* cur = hashTable[hashFunc(code)];
    while (cur != nullptr && cur->code != code) {
        cur = cur->next;
    }
    return cur;
}
 
// Chèn vào đầu danh sách; từ chối nếu mã đã tồn tại (không ghi đè)
bool insertBook(int code, const string& title, int copies) {
    if (searchBook(code) != nullptr) return false;
    int idx = hashFunc(code);
    hashTable[idx] = new Book{code, title, copies, hashTable[idx]};
    return true;
}
 
// Xóa sách: dùng prev để nối lại chuỗi, không làm đứt các nút phía sau
bool deleteBook(int code) {
    int idx = hashFunc(code);
    Book* prev = nullptr;
    Book* cur = hashTable[idx];
    while (cur != nullptr && cur->code != code) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr) return false;
    if (prev == nullptr) hashTable[idx] = cur->next;  // Xóa nút đầu
    else prev->next = cur->next;                      // Xóa nút giữa/cuối
    delete cur;
    return true;
}
 
void displayTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        cout << "O " << i << ": ";
        for (Book* cur = hashTable[i]; cur != nullptr; cur = cur->next) {
            cout << "[" << cur->code << " | " << cur->title
                 << " | " << cur->copies << "] -> ";
        }
        cout << "NULL" << endl;
    }
}
 
// Giải phóng toàn bộ bộ nhớ
void freeTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        while (hashTable[i] != nullptr) {
            Book* temp = hashTable[i];
            hashTable[i] = temp->next;
            delete temp;
        }
    }
}
 
int main() {
    int choice;
    do {
        cout << "\n===== QUAN LY SACH =====\n"
             << "1. Them sach\n2. Tim sach\n3. Xoa sach\n"
             << "4. Hien thi bang bam\n0. Thoat\nChon: ";
        cin >> choice;
        if (choice == 1 || choice == 2 || choice == 3) {
            int code;
            cout << "Nhap ma sach (so nguyen duong): ";
            cin >> code;
            if (code <= 0) { cout << "Ma sach khong hop le!" << endl; continue; }
            if (choice == 1) {
                string title; int copies;
                cin.ignore();
                cout << "Nhap ten sach: ";
                getline(cin, title);
                cout << "Nhap so ban: ";
                cin >> copies;
                if (insertBook(code, title, copies)) cout << "Them thanh cong." << endl;
                else cout << "Ma sach da ton tai, tu choi them moi!" << endl;
            } else if (choice == 2) {
                Book* found = searchBook(code);
                if (found) cout << "Tim thay: " << found->title << " - " << found->copies << " ban" << endl;
                else cout << "Khong tim thay sach." << endl;
            } else {
                if (deleteBook(code)) cout << "Xoa thanh cong." << endl;
                else cout << "Khong tim thay sach de xoa." << endl;
            }
        } else if (choice == 4) {
            displayTable();
        }
    } while (choice != 0);
    freeTable();
    return 0;
}