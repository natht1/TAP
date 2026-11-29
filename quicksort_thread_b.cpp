#include <iostream>
#include <random>
#include <chrono>
#include <fstream>
#include <thread>

using namespace std;

int particion(int* v, int from, int to){
    int mid = from + (to - from) / 2;
    swap(v[mid], v[to]);              // pivote al final
    int pivote = v[to];
    int i = from, j = to - 1;
    while(i <= j){
        if(v[i] > pivote){
            if(v[j] < pivote){
                swap(v[i], v[j]);
                i++;
                j--;
            }
            else j--;
        }
        else i++;
    }
    swap(v[i], v[to]);                // pivote a su lugar definitivo
    return i;
}

void quicksort(int* v, int from, int to){
    if(from < to){
        int p = particion(v, from, to);
        quicksort(v, from, p - 1);
        quicksort(v, p + 1, to);
    }
}

void quicksort_par(int* v, int from, int to){
    
    if(from < to){
        int p = particion(v, from, to);
        thread t1(quicksort,v, from, p-1);
        thread t2(quicksort,v, p+1, to);
        
        t1.join();
        t2.join();
    }

}

vector<int> merge(vector<int> izq, vector<int> der){
    vector<int> res;
    int i=0, j=0;
    for(; i<izq.size() && j<der.size();){
        if(izq[i]<=der[j]){
            res.push_back(izq[i]);
            i++;
        }
        else{
            res.push_back(der[j]);
            j++;
        }
    }
    for(;j<der.size() || i<izq.size();){
            if(i==izq.size()){
                res.push_back(der[j]);
                j++;
            }
            else{
                res.push_back(izq[i]);
                i++;
            }
        }
    return res;
}

int generarAleatorio(int min, int max) {
    // 'static' hace que se inicialice una sola vez en todo el programa
    static random_device rd;
    static mt19937 gen(rd());
    
    uniform_int_distribution<> distrib(min, max);
    return distrib(gen);
}

template<class T>
void fillar(T* ar, int n){
    for(int i=0; i<n; i++){
        *(ar+i)=generarAleatorio(0,100);
    }
}

template<class T>
void copyar(T* arq, T* ar, int n){
    for(int i=0; i<n; i++){
        *(arq+i)=*(ar+i);
    }
}



int main()
{
    /*
    ofstream f("/Users/nani/Desktop/tiempos.csv");
    f << "n,pivot1,pivot2,pivot3,pivot4\n";
    for(int n=1000; n<= 50000; n+=1000){
        int* ar=new int[n], *ar1=new int[n], *ar2=new int[n], *ar3=new int[n];
        fillar(ar,n);
        copyar(ar1,ar,n);
        copyar(ar2,ar,n);
        copyar(ar3,ar,n);
        Minor<int> l;
        Greater<int> g;
        Pivot1<int> p1;
        Pivot2<int> p2;
        Pivot3<int> p3;
        Pivot4<int> p4;

        auto t0 = chrono::high_resolution_clock::now();
        quicksort(ar,0,n-1,l,g,p1);
        auto t1 = chrono::high_resolution_clock::now();
        quicksort(ar1,0,n-1,l,g,p2);
        auto t2 = chrono::high_resolution_clock::now();
        quicksort(ar2,0,n-1,l,g,p3);
        auto t3 = chrono::high_resolution_clock::now();
        quicksort(ar3,0,n-1,l,g,p4);
        auto t4 = chrono::high_resolution_clock::now();
        
        double ms1 = chrono::duration<double, milli>(t1 - t0).count();
        double ms2 = chrono::duration<double, milli>(t2 - t1).count();
        double ms3 = chrono::duration<double, milli>(t3 - t2).count();
        double ms4 = chrono::duration<double, milli>(t4 - t3).count();
        
        f << n << ',' << ms1 << ',' << ms2 << ',' << ms3 << ',' << ms4 << '\n';
        
        delete[] ar;
        delete[] ar1;
        delete[] ar2;
        delete[] ar3;
    }
    f.close();
    */
    
    
    //int* ar;
    int const n=10;
    //ar= new int[n];
    //fillar(ar,n);
    int ar[] = {9, 4, 7, 1, 8, 3, 6, 2, 10, 5};
    /*
    cout<<"Array sin ordenar"<<endl;
    for(int i=0; i<n; i++){
        cout<<*(ar+i)<<',';
    }
    cout<<endl;
        
    
    quicksort_par(ar,0,n-1);

    cout<<"Array ordenada"<<endl;
     
     
     */
    int nThreads=4;
    int traza=n/nThreads;
    int residuo=n%nThreads;
    int tamaño;
    vector<int> frontera;
    vector<thread> ths(nThreads);
    int from=0;
    
    frontera.push_back(from);
    
    for(int i=0; i<nThreads; i++){
        if(residuo>0){
            tamaño=traza+1;
            residuo--;
        }
        else tamaño=traza;
        
        int to=from+tamaño-1;
        
        ths[i]=thread(quicksort,ar, from, to);
        
        frontera.push_back(to+1);
        
        from=to+1;
        
    }
    
    for(int i=0; i<nThreads; i++)
        ths[i].join();
    
    for(int j=0; j<nThreads-1; j++){
        
        vector<int> izq(ar+ frontera[0], ar+frontera[j+1]);
        vector<int> der(ar+frontera[j+1], ar+frontera[j+2]);
        
        vector<int> res= merge(izq,der);
        
        for(int k=0; k<res.size(); k++){
            ar[k]=res[k];
        }
    }
    
    
    
    for(int i=0; i<n; i++){
        cout<<*(ar+i)<<',';
    }
    cout<<endl;
    
    
    
    return 0;
}
