#include "uart_data.h"

/* SCI0 is routed to TB-S5D5 header J2: P411 (TXD0) and P410 (RXD0). */
sci_uart_instance_ctrl_t g_host_uart_ctrl;

const uart_on_sci_cfg_t g_host_uart_cfg_extend =
{
    .clk_src = SCI_CLK_SRC_INT,
    .baudclk_out = false,
    .rx_edge_start = true,
    .noisecancel_en = false,
    .p_extpin_ctrl = NULL,
    .bitrate_modulation = true,
    .rx_fifo_trigger = SCI_UART_RX_FIFO_TRIGGER_1,
    .baud_rate_error_x_1000 = 2000U,
    .uart_comm_mode = UART_MODE_RS232,
    .uart_rs485_mode = UART_RS485_HD,
    .rs485_de_pin = IOPORT_PORT_00_PIN_00,
};

const uart_cfg_t g_host_uart_cfg =
{
    .channel = 0U,
    .baud_rate = 115200U,
    .data_bits = UART_DATA_BITS_8,
    .parity = UART_PARITY_OFF,
    .stop_bits = UART_STOP_BITS_1,
    .ctsrts_en = false,
    .rxi_ipl = 5U,
    .txi_ipl = 5U,
    .tei_ipl = 5U,
    .eri_ipl = 5U,
    .p_transfer_rx = NULL,
    .p_transfer_tx = NULL,
    .p_callback = host_uart_callback,
    .p_context = NULL,
    .p_extend = &g_host_uart_cfg_extend,
};

const uart_instance_t g_host_uart =
{
    .p_ctrl = &g_host_uart_ctrl,
    .p_cfg = &g_host_uart_cfg,
    .p_api = &g_uart_on_sci,
};

/* Route SCI0 interrupts to the SSP SCI UART driver. */
SSP_VECTOR_DEFINE_CHAN(sci_uart_rxi_isr, SCI, RXI, 0);
SSP_VECTOR_DEFINE_CHAN(sci_uart_txi_isr, SCI, TXI, 0);
SSP_VECTOR_DEFINE_CHAN(sci_uart_tei_isr, SCI, TEI, 0);
SSP_VECTOR_DEFINE_CHAN(sci_uart_eri_isr, SCI, ERI, 0);