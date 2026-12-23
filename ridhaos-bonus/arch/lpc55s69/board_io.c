#include <stdint.h>
#include <stdarg.h>
#include "board.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_power.h"
#include "fsl_usart.h"
#include "os.h"
#include "os_arch.h"
#include "os_sync.h"
#include "board_port.h"

static os_mutex_t console_mutex;

void uart_init(void)
{
    /* Reuse the official SDK clock/pin setup, not the SDK RTOS. */
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    CLOCK_AttachClk(BOARD_DEBUG_UART_CLK_ATTACH);
    RESET_ClearPeripheralReset(BOARD_DEBUG_UART_RST);
    usart_config_t cfg;
    USART_GetDefaultConfig(&cfg);
    cfg.baudRate_Bps = BOARD_DEBUG_UART_BAUDRATE;
    cfg.enableTx = true;
    cfg.enableRx = false;
    if (USART_Init(USART0, &cfg, BOARD_DEBUG_UART_CLK_FREQ)
            != kStatus_Success) {
        for (;;) {}
    }
    (void)os_mutex_init(&console_mutex);
    /* Board startup is privileged, MSP-based and uses soft-float.
     * Explicitly reject a boot context that cannot use our simple frames. */
    if ((__get_CONTROL() & (CONTROL_nPRIV_Msk | CONTROL_SPSEL_Msk |
                            CONTROL_FPCA_Msk)) != 0U ||
        __get_IPSR() != 0U || __get_PRIMASK() != 0U) {
        os_printf("[BOARD] unsupported initial context\r\n");
        for (;;) {}
    }
    SCB->CPACR &= ~(0xFUL << 20);
    SCB->SCR &= ~SCB_SCR_SLEEPDEEP_Msk; /* WFI stays in normal sleep */
    __DSB();
    __ISB();
}

void board_led_init(void)
{
    GPIO_PortInit(GPIO, BOARD_LED_GREEN_GPIO_PORT);
    LED_GREEN_INIT(1U);    /* active-low, initially off */
}
void board_led_toggle(void)
{
    LED_GREEN_TOGGLE();
}

static void uart_putc(char c)
{
    uint8_t byte = (uint8_t)c;
    USART_WriteBlocking(USART0, &byte, 1U);
}

/*
 * Convert an unsigned integer to a string.
 */

static void print_unsigned(unsigned long value,
                            unsigned int base)
{
    char buffer[16];

    unsigned int index = 0;

    if (value == 0)
    {
        uart_putc('0');
        return;
    }

    while (value != 0)
    {
        unsigned int digit = value % base;

        if (digit < 10)
        {
            buffer[index++] = '0' + digit;
        }
        else
        {
            buffer[index++] = 'A' + (digit - 10);
        }

        value /= base;
    }

    while (index > 0)
    {
        uart_putc(buffer[--index]);
    }
}


/*
 * Minimal os_printf implementation.
 */

int os_printf(const char *format, ...)
{
    va_list args;

    int count = 0;

    /* Before os_start, only main can use the console. After it,
     * use a task mutex rather than masking interrupts during UART TX. */
    if (arch_in_exception()) return -1;
    const int scheduled = (os_current_task != 0);
    if (scheduled && os_mutex_lock(&console_mutex) != 0) return -1;

    va_start(args, format);

    while (*format != '\0')
    {
        if (*format != '%')
        {
            uart_putc(*format++);
            count++;
            continue;
        }

        format++;

        if (*format == '%')
        {
            uart_putc('%');
            count++;
            format++;
            continue;
        }

        int is_long = 0;

        if (*format == 'l')
        {
            is_long = 1;
            format++;
        }

        switch (*format)
        {
            case 'c':
            {
                char c = (char)va_arg(args, int);

                uart_putc(c);
                count++;

                break;
            }

            case 's':
            {
                const char *str = va_arg(args, const char *);

                if (str == 0)
                {
                    str = "(null)";
                }

                while (*str != '\0')
                {
                    uart_putc(*str++);
                    count++;
                }

                break;
            }

            case 'd':
            {
                long value;

                if (is_long)
                {
                    value = va_arg(args, long);
                }
                else
                {
                    value = va_arg(args, int);
                }

                if (value < 0)
                {
                    uart_putc('-');
                    count++;

                    unsigned long magnitude =
                        (unsigned long)(-(value + 1)) + 1UL;

                    print_unsigned(magnitude, 10);
                }
                else
                {
                    print_unsigned((unsigned long)value, 10);
                }

                break;
            }

            case 'u':
            {
                unsigned long value;

                if (is_long)
                {
                    value = va_arg(args, unsigned long);
                }
                else
                {
                    value = va_arg(args, unsigned int);
                }

                print_unsigned(value, 10);

                break;
            }

            case 'x':
            {
                unsigned long value;

                if (is_long)
                {
                    value = va_arg(args, unsigned long);
                }
                else
                {
                    value = va_arg(args, unsigned int);
                }

                print_unsigned(value, 16);

                break;
            }

            default:
            {
                uart_putc('%');
                uart_putc(*format);

                count += 2;

                break;
            }
        }

        format++;
    }

    va_end(args);

    if (scheduled) (void)os_mutex_unlock(&console_mutex);

    return count;
}
