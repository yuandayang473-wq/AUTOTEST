#ifndef __YD_NTB_FABRIC_TOP_H_
#define __YD_NTB_FABRIC_TOP_H_

#include "yd_ntb_common.h"

void yd_ntb_fabric_top_init(yd_ntb_dev_t *yd_ndev);
void yd_ntb_fabric_top_update(yd_ntb_dev_t *yd_ndev);
void yd_ntb_fabric_top_cs_set(yd_ntb_dev_t *yd_ndev, uint32_t cs_index);
#endif