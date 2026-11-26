#include<stdio.h>
#include<limits.h>
#include<stdint.h>

uint32_t remove_rightmost_setbit(unsigned int value)
{
    return (value & (value-1));
}

void printf_binary(unsigned int value)
{
    int NoOfBits = sizeof(value) * CHAR_BIT; // CHAR_BIT = 8 in most of the libraries, convertes bytes to bits

    printf("\n");
    for(int i = NoOfBits - 1; i>=0;i--)
    {
        printf("%u ", (value>>i) & 1u);
    }
}

int main(void)
{
    uint32_t num = 15;
    uint32_t removed_last_set_bit = 0;

    printf_binary(num);

    removed_last_set_bit = remove_rightmost_setbit(num);

    printf_binary(removed_last_set_bit);

    return 0;
}