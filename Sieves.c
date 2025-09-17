#include <time.h>
#include <stdio.h>
#include <stdlib.h> 


int is_prime(int n) {
    if (n <= 1) {
        return 0;
    }
    
    for (int i = 2; i < n; i++) {
        if (n % i == 0) {
            return 0; // rest = 0 inge primtal
        }
    }
    return 1; //annars returnera 1
}
# define Columns 6
int column_counter = 0;

void print_number(int value){
    printf(" %d ", value);
     column_counter ++;

    if(column_counter == Columns){
        printf("\n");
        column_counter = 0;
    }
}

void print_sieves(int n) {
    // array på stacken, storlek n+1 
    char is_prime[n+1];  
    for (int i = 0; i <= n; i++) {
        is_prime[i] = 1;   // sätter alla index som primtal
    }
    is_prime[0] = is_prime[1] = 0; // index 0 och 1 är inte primtal

    // Sikte-algoritmen
    for (int k = 2; k * k <= n; k++) {              // startar från index 2 
        if (is_prime[k]) {                          // kollar om det är primtal
            for (int j = k * k; j <= n; j += k) {   // om de är primtal går vi igenom varje multipel 
                is_prime[j] = 0;                    // och sätter vi de som inte primtal(0)
            }
        }
    }
    // Skriv ut primtalen
    for (int i = 2; i <= n; i++) {
        if (is_prime[i]) {
            print_number(i);
        }
    }
}

// Funktion som mäter körtid för en valfri funktion
void benchmark(void (*func)(int), int n) {
    clock_t start, end;
    double cpu_time_used;

    start = clock();            // Starttid
    func(n);                    // Kör funktionen (t.ex. print_primes eller print_sieves)
    end = clock();              // Sluttid

    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("\nBenchmark: function took %.3f seconds for n = %d\n", cpu_time_used, n);
}

int main() {
    benchmark(print_sieves, 105);   // rätt!
    return 0;
}

