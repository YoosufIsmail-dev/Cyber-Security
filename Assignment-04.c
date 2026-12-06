
#include <stdio.h>

/*Q-01*/
void multiplication_table(int n)
{
    if (n <= 1) {
        printf("Number must be greater than 1.\n");
        return;
    }
    for (int i = 1; i <= 15; i++)
        printf("%d x %d = %d\n", i, n, i * n);
}

/*Q-02*/
void decompose(long n)
{
    if (n < 0) n = -n;
    if (n == 0) {
        printf("No. of 1s = 0\n");
        return;
    }
    long place = 1;
    while (n > 0) {
        printf("No. of %lds = %ld\n", place, n % 10);
        n /= 10;
        place *= 10;
    }
}

/*Q-3*/
long reverse(long n)
{
    long rev = 0;
    while (n > 0) {
        rev = rev * 10 + n % 10;
        n /= 10;
    }
    return rev;
}

/*Q-4*/

int is_rsrn(long n)
{
    return n * n == reverse(reverse(n) * reverse(n));
}

int main(void)
{
    int n;
    long x;

    
    printf("=== Q1: Multiplication table ===\nEnter a number (> 1): ");
    if (scanf("%d", &n) != 1) return 1;
    multiplication_table(n);

   
    printf("\n=== Q2: Decompose a number ===\nEnter a number: ");
    if (scanf("%ld", &x) != 1) return 1;
    decompose(x);

    printf("\n=== Q3: Reverse a number ===\nEnter a number: ");
    if (scanf("%ld", &x) != 1) return 1;
    printf("Reverse of %ld = %ld\n", x, reverse(x));

 
    printf("\n=== Q4: Reverse Square Reverse Numbers (1 to 100) ===\n");
    for (long i = 1; i <= 100; i++)
        if (is_rsrn(i))
            printf("%ld is a reverse square number "
                   "(sqr(%ld) = %ld, rev of sqr(%ld) = %ld)\n",
                   i, i, i * i, reverse(i), reverse(reverse(i) * reverse(i)));
    return 0;
}
