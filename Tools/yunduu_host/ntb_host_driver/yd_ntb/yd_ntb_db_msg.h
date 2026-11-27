#include "yd_ntb_common.h"
#include "yd_ntb_ntf.h"
void ntf_db_msg_init(yd_ntb_dev_t *yd_ndev, uint32_t nobase);
int ntf_db_set_utd(struct pci_dev *pdev, uint64_t db_utd, uint32_t d_port_index);
int ntf_msg_set_utd(struct pci_dev *pdev, uint64_t msg_utd, uint32_t d_port_index);
int yd_db_callback_register(struct pci_dev *pdev, yd_db_func_t func, void *arg);
int yd_msg_callback_register(struct pci_dev *pdev, yd_msg_func_t func, void *arg);
int yd_msg_callback_unregister(struct pci_dev *pdev);
int yd_db_callback_unregister(struct pci_dev *pdev);
int yd_ntb_init_db_msg(yd_ntb_dev_t *yd_ndev);