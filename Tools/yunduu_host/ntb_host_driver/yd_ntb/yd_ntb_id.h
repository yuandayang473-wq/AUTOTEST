
#ifndef YD_NTB_ID_H
#define YD_NTB_ID_H
#include "yd_ntb_common.h"
int yd_ntb_id_set(struct pci_dev *pdev, uint32_t req_id, uint32_t port_index);
int yd_ntb_id_clr(struct pci_dev *pdev, uint32_t req_id, uint32_t port_index);
#endif // YD_NTB_ID_H