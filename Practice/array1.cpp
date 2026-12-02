#include <iostream>

using namespace std;

int main(){
    int arr[] = {-5, -12, -3, -9, -7};  //khoi tao mang
    int size = 5;  //kich thuoc mang

// Khối 1: sắp xếp tăng dần (Bubble Sort)
// Vòng ngoài: mỗi lượt đưa 1 phần tử lớn nhất về cuối phần chưa xếp
    for (int i = 0; i<size; i++){
        //so sanh tung cap ka nhau, phan cuoi da sx nen bot di i
        for (int j = 0; j<size-1-i; j++){  //mỗi lần so sánh dùng arr[i] va arr[j+1] de j khong chay vuot qua mang thi j: size-1
                                           //-i: sau moi luot i, phan tu i da xep xong nen ko can phai so sanh lai nua
            if (arr[j]>arr[j+1]){
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
            
        }
    }
//Phan 2: khoi in dang bang
    cout << "[";
    for (int i = 0; i<size; i++){
        cout << arr[i];
        // Chỉ in dấu phẩy giữa các phần tử, không in sau phần tử cuối
        if (i<size-1) cout << ",";
    }    
    cout << "]";
//Phan 3: Tim max: Mảng đã tăng dần nên phần tử lớn nhất nằm ở chỉ số cuối (size - 1)
    int maxValue = arr[size-1];
    cout << "\nPhan tu lon nhat cua mang la: " << maxValue << endl;
}
