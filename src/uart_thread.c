#include "uart_thread.h"
#include "uart_data.h"

#define UART_THREAD_STACK_SIZE (1024U)
#define UART_RX_BUFFER_SIZE    (256U)
#define UART_TX_RETRY_TICKS    (1U)

TX_THREAD uart_thread;
TX_SEMAPHORE g_host_uart_rx_semaphore;
TX_SEMAPHORE g_host_uart_tx_semaphore;
TX_MUTEX g_host_uart_tx_mutex;

static uint8_t g_host_uart_rx_buffer[UART_RX_BUFFER_SIZE];
static volatile uint16_t g_host_uart_rx_head;
static volatile uint16_t g_host_uart_rx_tail;
static uint8_t g_host_uart_tx_byte;
static volatile bool g_host_uart_ready;
static uint8_t uart_thread_stack[UART_THREAD_STACK_SIZE] BSP_PLACE_IN_SECTION_V2(".stack.uart_thread") BSP_ALIGN_VARIABLE_V2(BSP_STACK_ALIGNMENT);

static void uart_thread_func(ULONG thread_input)
{
    SSP_PARAMETER_NOT_USED(thread_input);
    uart_thread_entry();
}

void tx_startup_err_callback(void * p_instance, void * p_data);
void tx_startup_common_init(void);
extern bool         g_ssp_common_initialized;
extern uint32_t     g_ssp_common_thread_count;
extern TX_SEMAPHORE g_ssp_common_initialized_semaphore;

void host_uart_callback(uart_callback_args_t * p_args)
{
    if (NULL == p_args)
    {
        return;
    }

    if (UART_EVENT_RX_CHAR == p_args->event)
    {
        uint16_t const next_head = (uint16_t) ((g_host_uart_rx_head + 1U) % UART_RX_BUFFER_SIZE);
        if (next_head != g_host_uart_rx_tail)
        {
            g_host_uart_rx_buffer[g_host_uart_rx_head] = (uint8_t) p_args->data;
            g_host_uart_rx_head = next_head;
            (void) tx_semaphore_put(&g_host_uart_rx_semaphore);
        }
    }
    else if (UART_EVENT_TX_COMPLETE == p_args->event)
    {
        (void) tx_semaphore_put(&g_host_uart_tx_semaphore);
    }
    else
    {
        /* Error events are reported by the driver but do not stop the echo service. */
    }
}

static bool uart_rx_pop(uint8_t * p_byte)
{
    if (g_host_uart_rx_tail == g_host_uart_rx_head)
    {
        return false;
    }

    *p_byte = g_host_uart_rx_buffer[g_host_uart_rx_tail];
    g_host_uart_rx_tail = (uint16_t) ((g_host_uart_rx_tail + 1U) % UART_RX_BUFFER_SIZE);
    return true;
}

void host_uart_send(uint8_t const * p_data, uint32_t length)
{
    uint32_t index;

    if ((false == g_host_uart_ready) || (NULL == p_data) || (0U == length))
    {
        return;
    }

    if (TX_SUCCESS != tx_mutex_get(&g_host_uart_tx_mutex, TX_WAIT_FOREVER))
    {
        return;
    }

    for (index = 0U; index < length; index++)
    {
        g_host_uart_tx_byte = p_data[index];
        while (SSP_SUCCESS != g_host_uart.p_api->write(g_host_uart.p_ctrl, &g_host_uart_tx_byte, 1U))
        {
            tx_thread_sleep(UART_TX_RETRY_TICKS);
        }
        (void) tx_semaphore_get(&g_host_uart_tx_semaphore, TX_WAIT_FOREVER);
    }

    (void) tx_mutex_put(&g_host_uart_tx_mutex);
}

static void uart_echo_byte(uint8_t byte)
{
    host_uart_send(&byte, 1U);
}

void uart_thread_create(void)
{
    UINT err;

    g_ssp_common_thread_count++;

    err = tx_semaphore_create(&g_host_uart_rx_semaphore, "Host UART RX", 0U);
    if (TX_SUCCESS != err)
    {
        tx_startup_err_callback(&g_host_uart_rx_semaphore, 0);
    }

    err = tx_semaphore_create(&g_host_uart_tx_semaphore, "Host UART TX", 0U);
    if (TX_SUCCESS != err)
    {
        tx_startup_err_callback(&g_host_uart_tx_semaphore, 0);
    }

    err = tx_mutex_create(&g_host_uart_tx_mutex, "Host UART TX Mutex", TX_NO_INHERIT);
    if (TX_SUCCESS != err)
    {
        tx_startup_err_callback(&g_host_uart_tx_mutex, 0);
    }

    err = tx_thread_create(&uart_thread,
                           (CHAR *) "UART Thread",
                           uart_thread_func,
                           0U,
                           uart_thread_stack,
                           UART_THREAD_STACK_SIZE,
                           2U,
                           2U,
                           1U,
                           TX_AUTO_START);
    if (TX_SUCCESS != err)
    {
        tx_startup_err_callback(&uart_thread, 0);
    }
}

void uart_thread_entry(void)
{
    uint8_t byte;
    ssp_err_t err;

    tx_startup_common_init();

    err = g_host_uart.p_api->open(g_host_uart.p_ctrl, g_host_uart.p_cfg);
    if (SSP_SUCCESS != err)
    {
        while (1)
        {
            tx_thread_sleep(TX_TIMER_TICKS_PER_SECOND);
        }
    }

    g_host_uart_ready = true;

    for (;;)
    {
        (void) tx_semaphore_get(&g_host_uart_rx_semaphore, TX_WAIT_FOREVER);
        while (uart_rx_pop(&byte))
        {
            uart_echo_byte(byte);
        }
    }
}