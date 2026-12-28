// Learn pointer
#include <stdio.h>

void _to_zero(int *ptr)
{
    *ptr = 0;
}

void _exchange(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

int main(void)
{
    int x = 42;
    int a = 22;
    int b = 24;

    printf("%d to zero: ", x);
    _to_zero(&x);
    printf("%d\n", x);
    printf("a = %d, b = %d\n", a, b);
    _exchange(&a, &b);
    printf("swaped: a = %d, b = %d\n", a, b);
    return (0);
}