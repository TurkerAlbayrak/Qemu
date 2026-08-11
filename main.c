#include <stdint.h>

/* =========================================================
   USART1
   ========================================================= */

#define USART1_BASE 0x40013800

#define USART1_SR   (*(volatile uint32_t *)(USART1_BASE + 0x00))
#define USART1_DR   (*(volatile uint32_t *)(USART1_BASE + 0x04))
#define USART1_BRR  (*(volatile uint32_t *)(USART1_BASE + 0x08))
#define USART1_CR1  (*(volatile uint32_t *)(USART1_BASE + 0x0C))

#define USART_SR_RXNE  (1 << 5)
#define USART_SR_TXE   (1 << 7)

#define USART_CR1_RE   (1 << 2)
#define USART_CR1_TE   (1 << 3)
#define USART_CR1_UE   (1 << 13)


/* =========================================================
   GPIOC
   ========================================================= */

#define GPIOC_BASE 0x40011000

#define GPIOC_CRL   (*(volatile uint32_t *)(GPIOC_BASE + 0x00))
#define GPIOC_CRH   (*(volatile uint32_t *)(GPIOC_BASE + 0x04))
#define GPIOC_ODR   (*(volatile uint32_t *)(GPIOC_BASE + 0x0C))


/* =========================================================
   RCC
   ========================================================= */

#define RCC_BASE 0x40021000

#define RCC_APB2ENR (*(volatile uint32_t *)(RCC_BASE + 0x18))

#define RCC_IOPCEN (1 << 4)


/* =========================================================
   LED
   ========================================================= */

#define LED_PIN (1 << 8)


/* =========================================================
   CLI
   ========================================================= */

#define BUFFER_SIZE 64


/* =========================================================
   Global Counter
   ========================================================= */

static uint32_t counter = 0;


/* =========================================================
   GPIO Initialization
   ========================================================= */

static void gpio_init(void)
{
    /*
     * GPIOC clock enable
     */
    RCC_APB2ENR |= RCC_IOPCEN;

    /*
     * PC8:
     *
     * MODE = 10
     * CNF  = 00
     *
     * Output mode
     * Push-pull
     * 2 MHz
     */

    GPIOC_CRH &= ~(0xF << 0);
    GPIOC_CRH |=  (0x2 << 0);

    /*
     * LED OFF
     */

    GPIOC_ODR &= ~LED_PIN;
}


/* =========================================================
   UART Initialization
   ========================================================= */

static void uart_init(void)
{
    /*
     * USART1 baud rate
     */

    USART1_BRR = 0x1D4C;

    /*
     * USART enable
     * Transmitter enable
     * Receiver enable
     */

    USART1_CR1 =
        USART_CR1_UE |
        USART_CR1_TE |
        USART_CR1_RE;
}


/* =========================================================
   UART Send Character
   ========================================================= */

static void uart_putc(char c)
{
    /*
     * Wait until transmit register is empty
     */

    while (!(USART1_SR & USART_SR_TXE))
    {
    }

    /*
     * Send character
     */

    USART1_DR = c;
}


/* =========================================================
   UART Receive Character
   ========================================================= */

static char uart_getc(void)
{
    /*
     * Wait until data arrives
     */

    while (!(USART1_SR & USART_SR_RXNE))
    {
    }

    /*
     * Read received character
     */

    return (char)USART1_DR;
}


/* =========================================================
   UART Send String
   ========================================================= */

static void uart_puts(const char *str)
{
    while (*str)
    {
        uart_putc(*str++);
    }
}


/* =========================================================
   String Compare
   ========================================================= */

static int str_equal(const char *a, const char *b)
{
    while (*a && *b)
    {
        if (*a != *b)
        {
            return 0;
        }

        a++;
        b++;
    }

    return (*a == '\0' && *b == '\0');
}


/* =========================================================
   LED ON
   ========================================================= */

static void led_on(void)
{
    GPIOC_ODR |= LED_PIN;

    uart_puts("\r\nLED: ON\r\n");
}


/* =========================================================
   LED OFF
   ========================================================= */

static void led_off(void)
{
    GPIOC_ODR &= ~LED_PIN;

    uart_puts("\r\nLED: OFF\r\n");
}


/* =========================================================
   LED TOGGLE
   ========================================================= */

static void led_toggle(void)
{
    GPIOC_ODR ^= LED_PIN;

    uart_puts("\r\nLED: TOGGLED\r\n");
}


/* =========================================================
   CLI HELP
   ========================================================= */

static void cli_help(void)
{
    uart_puts("\r\nCommands:\r\n");

    uart_puts("  help       - Show this help\r\n");
    uart_puts("  status     - Show system status\r\n");
    uart_puts("  counter    - Show counter\r\n");

    uart_puts("  led on     - Turn LED on\r\n");
    uart_puts("  led off    - Turn LED off\r\n");
    uart_puts("  led toggle - Toggle LED\r\n");

    uart_puts("  clear      - Clear screen\r\n");
}


/* =========================================================
   CLI STATUS
   ========================================================= */

static void cli_status(void)
{
    uart_puts("\r\n");

    uart_puts("CPU: Cortex-M3\r\n");
    uart_puts("UART: USART1\r\n");
    uart_puts("GPIO: GPIOC\r\n");
    uart_puts("LED: PC8\r\n");
    uart_puts("Status: OK\r\n");
}


/* =========================================================
   CLI CLEAR
   ========================================================= */

static void cli_clear(void)
{
    /*
     * ANSI escape sequence
     *
     * Clear terminal
     */

    uart_puts("\033[2J");

    /*
     * Move cursor to home
     */

    uart_puts("\033[H");
}


/* =========================================================
   CLI COUNTER
   ========================================================= */

static void cli_counter(void)
{
    uart_puts("\r\n");

    uart_puts("Counter feature is running.\r\n");
}


/* =========================================================
   CLI COMMAND EXECUTION
   ========================================================= */

static void cli_execute(char *command)
{
    /*
     * HELP
     */

    if (str_equal(command, "help"))
    {
        cli_help();
    }

    /*
     * STATUS
     */

    else if (str_equal(command, "status"))
    {
        cli_status();
    }

    /*
     * COUNTER
     */

    else if (str_equal(command, "counter"))
    {
        cli_counter();
    }

    /*
     * LED ON
     */

    else if (str_equal(command, "led on"))
    {
        led_on();
    }

    /*
     * LED OFF
     */

    else if (str_equal(command, "led off"))
    {
        led_off();
    }

    /*
     * LED TOGGLE
     */

    else if (str_equal(command, "led toggle"))
    {
        led_toggle();
    }

    /*
     * CLEAR
     */

    else if (str_equal(command, "clear"))
    {
        cli_clear();
    }

    /*
     * EMPTY COMMAND
     */

    else if (command[0] == '\0')
    {
        return;
    }

    /*
     * UNKNOWN COMMAND
     */

    else
    {
        uart_puts("\r\n");

        uart_puts("Unknown command: ");
        uart_puts(command);

        uart_puts("\r\n");

        uart_puts("Type 'help' for available commands.\r\n");
    }
}


/* =========================================================
   MAIN
   ========================================================= */

int main(void)
{
    /*
     * Initialize GPIO
     */

    gpio_init();

    /*
     * Initialize UART
     */

    uart_init();


    /*
     * CLI buffer
     */

    char buffer[BUFFER_SIZE];

    uint32_t index = 0;


    /*
     * Welcome message
     */

    uart_puts("\r\n");
    uart_puts("============================\r\n");
    uart_puts("       STM32 QEMU CLI\r\n");
    uart_puts("============================\r\n");

    uart_puts("CPU: Cortex-M3\r\n");
    uart_puts("UART: USART1\r\n");
    uart_puts("GPIO: PC8\r\n");

    uart_puts("\r\n");

    uart_puts("Type 'help' for commands.\r\n");

    uart_puts("\r\n> ");


    /* =====================================================
       Main Loop
       ===================================================== */

    while (1)
    {
        /*
         * Counter continuously increases.
         */

        counter++;


        /*
         * Wait for UART character
         */

        char c = uart_getc();


        /* =================================================
           ENTER
           ================================================= */

        if (c == '\r' || c == '\n')
        {
            /*
             * Terminate string
             */

            buffer[index] = '\0';


            /*
             * Execute command
             */

            cli_execute(buffer);


            /*
             * Reset buffer
             */

            index = 0;


            /*
             * Print prompt
             */

            uart_puts("\r\n> ");
        }


        /* =================================================
           BACKSPACE
           ================================================= */

        else if (c == '\b' || c == 127)
        {
            if (index > 0)
            {
                index--;

                /*
                 * Erase character on terminal
                 */

                uart_puts("\b \b");
            }
        }


        /* =================================================
           NORMAL CHARACTER
           ================================================= */

        else
        {
            /*
             * Prevent buffer overflow
             */

            if (index < BUFFER_SIZE - 1)
            {
                /*
                 * Store character
                 */

                buffer[index++] = c;


                /*
                 * Echo character
                 */

                uart_putc(c);
            }
        }
    }


    return 0;
}