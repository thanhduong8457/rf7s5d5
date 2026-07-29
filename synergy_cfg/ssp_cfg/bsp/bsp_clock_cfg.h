#ifndef BSP_CLOCK_CFG_H_
#define BSP_CLOCK_CFG_H_

#define BSP_CFG_XTAL_HZ                      (12000000)
#define BSP_CFG_PLL_SOURCE                   (CGC_CLOCK_MAIN_OSC)
#define BSP_CFG_HOCO_FREQUENCY               (2)
#define BSP_CFG_PLL_DIV                      (CGC_PLL_DIV_1)
#define BSP_CFG_PLL_MUL                      (20.0)
#define BSP_CFG_CLOCK_SOURCE                 (CGC_CLOCK_PLL)
#define BSP_CFG_ICK_DIV                      (CGC_SYS_CLOCK_DIV_2)
#define BSP_CFG_PCKA_DIV                     (CGC_SYS_CLOCK_DIV_2)
#define BSP_CFG_PCKB_DIV                     (CGC_SYS_CLOCK_DIV_8)
#define BSP_CFG_PCKC_DIV                     (CGC_SYS_CLOCK_DIV_4)
#define BSP_CFG_PCKD_DIV                     (CGC_SYS_CLOCK_DIV_2)
#define BSP_CFG_SDCLK_OUTPUT                 (1)
#define BSP_CFG_BCK_DIV                      (CGC_SYS_CLOCK_DIV_2)
#define BSP_CFG_BCLK_OUTPUT                  (2)
#define BSP_CFG_UCK_DIV                      (CGC_USB_CLOCK_DIV_5)
#define BSP_CFG_FCK_DIV                      (CGC_SYS_CLOCK_DIV_4)

#endif
