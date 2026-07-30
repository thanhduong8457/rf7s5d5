#include "hal_data.h"

#if SCI_UART_CFG_RX_ENABLE
SSP_VECTOR_DEFINE_CHAN(sci_uart_rxi_isr, SCI, RXI, 7);
#endif
#if SCI_UART_CFG_TX_ENABLE
SSP_VECTOR_DEFINE_CHAN(sci_uart_txi_isr, SCI, TXI, 7);
SSP_VECTOR_DEFINE_CHAN(sci_uart_tei_isr, SCI, TEI, 7);
#endif
SSP_VECTOR_DEFINE_CHAN(sci_uart_eri_isr, SCI, ERI, 7);

void g_uart_console_callback(uart_callback_args_t *p_args);

static sci_uart_instance_ctrl_t g_uart_console_ctrl;
static const uart_on_sci_cfg_t g_uart_console_extend = {
    .clk_src = SCI_CLK_SRC_INT,
    .baudclk_out = false,
    .rx_edge_start = true,
    .noisecancel_en = false,
    .rx_fifo_trigger = SCI_UART_RX_FIFO_TRIGGER_1,
    .p_extpin_ctrl = NULL,
    .bitrate_modulation = true,
    .baud_rate_error_x_1000 = 2000U,
    .uart_comm_mode = UART_MODE_RS232,
    .uart_rs485_mode = UART_RS485_HD,
    .rs485_de_pin = IOPORT_PORT_04_PIN_00};

static const uart_cfg_t g_uart_console_cfg = {
    .channel = 7U,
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
    .p_callback = g_uart_console_callback,
    .p_context = NULL,
    .p_extend = &g_uart_console_extend};

const uart_instance_t g_uart_console = {.p_ctrl = &g_uart_console_ctrl,
                                        .p_cfg = &g_uart_console_cfg,
                                        .p_api = &g_uart_on_sci};

static gpt_instance_ctrl_t g_motor_pwm_ctrl;
static const timer_on_gpt_cfg_t g_motor_pwm_extend = {
    .gtioca = {.output_enabled = true, .stop_level = GPT_PIN_LEVEL_LOW},
    .gtiocb = {.output_enabled = false, .stop_level = GPT_PIN_LEVEL_LOW},
    .shortest_pwm_signal = GPT_SHORTEST_LEVEL_OFF};

static const timer_cfg_t g_motor_pwm_cfg = {.mode = TIMER_MODE_PWM,
                                            .period = 20000U,
                                            .unit = TIMER_UNIT_FREQUENCY_HZ,
                                            .duty_cycle = 0U,
                                            .duty_cycle_unit =
                                                TIMER_PWM_UNIT_PERCENT_X_1000,
                                            .channel = 8U,
                                            .irq_ipl = BSP_IRQ_DISABLED,
                                            .autostart = false,
                                            .p_callback = NULL,
                                            .p_context = NULL,
                                            .p_extend = &g_motor_pwm_extend};

const timer_instance_t g_motor_pwm = {.p_ctrl = &g_motor_pwm_ctrl,
                                      .p_cfg = &g_motor_pwm_cfg,
                                      .p_api = &g_timer_on_gpt};

static gpt_instance_ctrl_t g_motor_encoder_ctrl;
static const timer_on_gpt_cfg_t g_motor_encoder_extend = {
    .gtioca = {.output_enabled = false, .stop_level = GPT_PIN_LEVEL_LOW},
    .gtiocb = {.output_enabled = false, .stop_level = GPT_PIN_LEVEL_LOW},
    .shortest_pwm_signal = GPT_SHORTEST_LEVEL_OFF};

static const timer_cfg_t g_motor_encoder_cfg = {
    .mode = TIMER_MODE_PERIODIC,
    .period = 0xFFFFU,
    .unit = TIMER_UNIT_PERIOD_RAW_COUNTS,
    .duty_cycle = 50U,
    .duty_cycle_unit = TIMER_PWM_UNIT_PERCENT,
    .channel = 3U,
    .irq_ipl = BSP_IRQ_DISABLED,
    .autostart = false,
    .p_callback = NULL,
    .p_context = NULL,
    .p_extend = &g_motor_encoder_extend};

const timer_instance_t g_motor_encoder = {.p_ctrl = &g_motor_encoder_ctrl,
                                          .p_cfg = &g_motor_encoder_cfg,
                                          .p_api = &g_timer_on_gpt};

void g_hal_init(void) { g_common_init(); }
