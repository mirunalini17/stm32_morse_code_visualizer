#include <stdint.h>

#define RCC_APB2ENR (*(volatile unsigned int*)0x40021018)
#define RCC_APB1ENR (*(volatile unsigned int*)0x4002101C)

#define GPIOA_CRL   (*(volatile unsigned int*)0x40010800)

#define USART2_SR   (*(volatile unsigned int*)0x40004400)
#define USART2_DR   (*(volatile unsigned int*)0x40004404)
#define USART2_BRR  (*(volatile unsigned int*)0x40004408)
#define USART2_CR1  (*(volatile unsigned int*)0x4000440C)

// ---------------- UART ----------------
void uart_tx(char c)
{
    while(!(USART2_SR & (1<<7)));
    USART2_DR = c;
}

// ---------------- UART INIT ----------------
void uart_init()
{
    RCC_APB2ENR |= (1<<2);
    RCC_APB1ENR |= (1<<17);

    GPIOA_CRL &= ~(0xF << 8);
    GPIOA_CRL |=  (0xB << 8);

    USART2_BRR = 0x341;

    USART2_CR1 = (1<<13) | (1<<3) | (1<<2);
}

// ---------------- MORSE TABLE ----------------
char* morse_table[26] = {
".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..",
".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-",
".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."
};

// ---------------- SEND ----------------
void send1(int n)
{
    for(int i=0;i<n;i++)
        uart_tx('1');
}

void send0(int n)
{
    for(int i=0;i<n;i++)
        uart_tx('0');
}

// ---------------- SEND MORSE ----------------
void send_morse(char c)
{
    if(c < 'A' || c > 'Z')
        return;

    char *code = morse_table[c - 'A'];

    uart_tx('<'); // frame start

    for(int i=0; code[i]; i++)
    {
        if(code[i] == '.')
            send1(20);

        else
            send1(60);

        send0(20);
    }

    uart_tx('>'); // frame end
}

// ---------------- MAIN ----------------
int main()
{
    uart_init();

    while(1)
    {
        while(!(USART2_SR & (1<<5)));

        char c = USART2_DR;

        if(c >= 'a' && c <= 'z')
            c -= 32;

        send_morse(c);
    }
}
