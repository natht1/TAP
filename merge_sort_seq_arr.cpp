#include<iostream>
#include<algorithm>
using namespace std;

void merge(int* A, int from,int mid, int to){
    

    int* B = new int[to-from];        // ¿cuántos elementos hay entre from y to?
    int i = from;                  // inicio de la mitad izquierda
    int j = mid;                  // inicio de la mitad derecha
    int k = 0;                    // posición donde se escribe en B

    // Bloque 1: comparar mientras AMBAS mitades tengan elementos
    while( i<mid && j<to ){
        if( A[i] <= A[j] ){
            B[k] = A[i];
            i++;
        } else {
            B[k] = A[j];
            j++;
        }
        k++;
    }

    // Bloque 2: copiar lo que sobró de la izquierda (si sobró algo)
    while( i<mid ){
        B[k]=A[i];
        i++;
        k++;
    }

    // Bloque 3: copiar lo que sobró de la derecha (si sobró algo)
    while( j<to ){
        B[k]=A[j];
        j++;
        k++;
    }

    // Bloque 4: devolver el resultado a A, en el tramo from..to
    for(int p = 0; p < to-from; p++){
        A[from+p] = B[p];
    }

    delete[] B;
}

void mergesort(int* A, int from, int to){
    int tam=1;
    for(; tam<to-from; tam*=2){
        for(int i=from; i<to; i+=tam*2){
            int mid=tam+i;
            if(mid>=to){
                break;
            }
            else
            merge(A,i,mid,min(mid+tam,to));
        }
    }
}

int main(){
    int a[] = {6, 2, 9, 1, 7, 3, 8};
    int b[] = {6, 2, 9, 1, 7, 3, 8};
    int n = 7;

    mergesort(a, 0, n);

    for(int i = 0; i < n; i++) cout << a[i] << ' ';
    cout << endl;

    return 0;
}
