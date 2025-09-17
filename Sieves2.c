#include <time.h>


#include <stdlib.h> 
#include <stdio.h>

#define COLUMNS 6
int column_counter = 0;


/*This function checks if n is a prime number.
 It returns 1 if n is prime, and 0 otherwise.
 Inparameter: n (int), the number to check.
 Outparameter: result (int), 1 if n is prime, 0 otherwise.
*/
int is_prime(int n){
    int result = 1; // Assume n is prime.
    for (int i = 2; i < n; i++){ //If n is divisble by any number between 2 and n-1, it is not a prime.
        if (n % i == 0){
            result = 0; // n is not prime.
            break;
}
    }
    return result;
} 

/*This function prints a number to the terminal. When the specified
 number of columns is reached, a new line is started.
 Inparameter: n (int), the number to print.
 Outparameter: none.
*/
void print_number(int n){
    printf("%10d ", n);
    column_counter++;
    if(column_counter == COLUMNS){
        printf("\n");
        column_counter = 0;
    }
}

/*
This function prints all prime numbers less than n using the Sieve of Eratosthenes algorithm.
This function allocates the data on the stack.
Inparameter: n (int), the upper limit.
Outparameter: none.
*/
void print_sieves(int n){
    if (n < 2) {
        return; // No primes less than 2.
    }

    char *composites = malloc(n * sizeof(char)); // Array on heap: 1 byte * n
    if(n>1) composites[1] = 1;

    for (int i = 2; i < n; i++) {
        composites[i] = 0;
    }
    //mark all composites = 1
    for(int j = 2; j * j < n; j++) {
        if(composites[j] == 0){
            for(int multiple = j*j; multiple < n; multiple += j) {
                composites[multiple] = 1;
            }
        }
    }

    //print all primes
    for(int i = 2; i < n; i++) {
        if(composites[i] == 0) {
            print_number(i);
        }
    }
    free(composites);
}

// Funktion som mäter körtid för en valfri funktion       // numbers to check är de vi ska räkna upp till 
void benchmark(void (*func)(int), int numbers_to_check) { // *funk pekar på den funktion(som har int som inparameter) som vi vill mäta tid på
    clock_t start, end;                                   // numbers_to_check är upp till de numret vi vill mäta
    double time_used;                                     // tid i sekunder                                  

    start = clock();            // Starta klockan
    func(numbers_to_check);     // Kör funktionen (print_sieves)
    end = clock();              // Stoppa klockan

    time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("\nBenchmark: function took %.3f seconds for n = %d\n", time_used, numbers_to_check);
}

// 'argc' contains the number of program arguments, and
// 'argv' is an array of char pointers, where each
// char pointer points to a null-terminated string.
int main(int argc, char *argv[]){
    if(argc == 2)
    {
        int n = atoi(argv[1]);
        benchmark(print_sieves, n);
    }
  else
    printf("Please state an integer number.\n");
  return 0;
}
// för att köra genom terminalen: 
// gcc Sieves2.c -o Sieves2  
// ./Sieves2 105


/* TASK "2"
1(1.068)  sekund = 60000000 ungefär
10 sekunder = 574000000 ungefär
*/

/*
Första gången (gcc ... -o Sieves2) bygger du programmet.
Andra gången (./Sieves2 ...) kör du programmet.
Du måste alltså kompilera → sen köra.
Om du ändrar i koden, måste du kompilera igen innan du kör på nytt.
*/

/*
gcc Sieves2.c -o Sieves2
Här kompilerar du källkoden Sieves2.c.
Flaggan -o Sieves2 betyder att den färdiga körbara filen ska heta Sieves2.
Efter detta har du en programfil Sieves2 i din mapp.
*/
/*
./Sieves2 105
Här kör du samma programfil, men du skickar med ett argument: 105.
Då blir argc == 2 och argv[1] == "105".
atoi(argv[1]) omvandlar "105" (en sträng) till heltalet 105.
Sen körs print_sieves(105) → du får primtalen upp till 105.
*/