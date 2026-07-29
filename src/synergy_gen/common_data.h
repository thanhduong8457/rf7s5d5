#ifndef COMMON_DATA_H_
#define COMMON_DATA_H_

#include "bsp_api.h"
#include "r_cgc.h"
#include "r_elc.h"
#include "r_fmi.h"
#include "r_ioport.h"

extern const cgc_instance_t g_cgc;
extern const elc_instance_t g_elc;
extern const fmi_instance_t g_fmi;
extern const ioport_instance_t g_ioport;

void g_common_init(void);

#endif
