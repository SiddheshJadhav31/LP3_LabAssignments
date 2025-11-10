/*
    Write a program non-recursive and recursive program to calculate Fibonacci numbers
    and analyze the time and space complexity.
*/
#include <iostream>
using namespace std;

int fib_rec(int n){
    //tc -> O(2^n)
    //sc -> O(n)
    if(n <= 1){
        return n;
    }
    return fib_rec(n-1)+fib_rec(n-2);
}

void fib_iter(int n){
    //tc -> O(n)
    //sc -> O(1)
    int a = 0, b=1, c;
    if( n<=0){
        return;
    }
    cout << "Fibonacci Sequence is: "<<endl;
    if( n >= 1){
        cout<< a<< " ";
    }
    if( n >= 2){
        cout << b << " ";
    }
    for(int i = 2; i<n ; i++){
        c = a+b;
        cout << c << " ";
        a = b;
        b = c;
    }
    cout << endl;
    
}


void display_recursive(int n) {
    cout << "Fibonacci sequence (Recursive): ";
    for (int i = 0; i < n; i++) {
        cout << fib_rec(i) << " ";
    }
    cout << endl;
}

int main() {
    int n, choice;

    do {
        cout << "\n==============================";
        cout << "\n   Fibonacci Number Program";
        cout << "\n==============================";
        cout << "\n1. Recursive Fibonacci";
        cout << "\n2. Iterative Fibonacci";
        cout << "\n3. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        if (choice == 1 || choice == 2) {
            cout << "Enter number of terms: ";
            cin >> n;
        }

        switch (choice) {
            case 1:
                display_recursive(n);
                break;
            case 2:
                fib_iter(n);
                break;
            case 3:
                cout << "Exiting program. Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while (choice != 3);

    return 0;
}