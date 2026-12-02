#include <iostream>
 
using namespace std;

int main(){
    // int a = 5, b = 8;
    // int *pa = &a, *pb = &b;
    // cout << "Gia tri ban dau cua a la: " << a << endl 
    //      << "Gia tri ban dau cua b la: " << b << endl;
    
    // int temp = *pa;
    // *pa = *pb;
    // *pb = temp;
    // cout << "Gia tri cua a sau bien doi: " << a << endl 
    //      << "Gia tri cua b sau bien doi: " << b << endl;
    int* p = nullptr;  //nhan chua gan hop nao
    p = new int;   // xin 1 hop mơi, gan nhan p vao
    *p = 20;        //bo do vao hop
    cout << "Gia tri trong hop: " << *p << endl;
    *p+=5;      //cong them 5 gia tri
    cout << "Gia tri trong hop sau do: " << *p << endl;
    delete p;
    p = nullptr;   //go nhan ra, de khong con tro vao hop da tra
    return 0;
}