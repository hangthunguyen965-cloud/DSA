#include <iostream>
 
using namespace std;

int main(){
    int arr[] = {5, -12, 3, 9, 7};
    int size = 5;
    //Khoi 1: sap xep
    for (int i = 0; i<size; i++){
        for (int j = 0; j<size-1-i; j++){
            if (arr[j]<arr[j+1]){
            int temp = arr[j];
            arr[j] = arr[j+1];
            arr[j+1] = temp;
            }
        }
    }

    //khoi 2: in
    cout << "[";
    for (int i = 0; i<size; i++){
        cout << arr[i];
        if (i<size-1) cout << ",";
    }
    cout << "]";
    //Khoi 3: tim min
    int minValue = arr[size-1];
    cout <<"\nPhan tu be nhat mang la: " << minValue <<endl;
    return 0;
    
}