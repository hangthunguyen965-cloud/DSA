#include <iostream>
 
using namespace std;

int main(){
    int score = 9;  //luu gia tri cua score = 9
    // int* p = &score;  //p luu dia chi cua score
    int* p = nullptr; //p chua chi vao dau ca

    //kiem tra truoc khi dung: chi doc *p khi p khac nullptr
    if (p == nullptr){
        cout << "p chua tro vao dau" << endl;
    }
    p = &score; // bay gio p chi vao score
    if (p != nullptr){
        cout << "Gia tri cua score qua p: " << *p << endl;
    }
    // cout << "Gia tri cua score: " << score << endl;
    // cout << "Gia tri p chi toi: " << *p << endl;

    // *p = 10; //sua gia tri thong qua con tro
    // cout << "score sau khi da sua: " << score << endl;
    // cout << "Dia chi:  " << p << endl;
    return 0;
}