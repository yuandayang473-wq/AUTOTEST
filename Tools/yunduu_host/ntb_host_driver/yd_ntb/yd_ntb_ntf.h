#include "yd_ntb_common.h"
#include "yd_ntb_fabric_top.h"

void yd_ntb_rsvint_init(yd_ntb_dev_t *yd_ndev);
void yd_ntb_rsvint_exit(yd_ntb_dev_t *yd_ndev);



int yd_ntb_set_cs_port(struct pci_dev *pdev, uint32_t cs_index, uint32_t as_usp);
int yd_ntb_set_src_ntf_port(struct pci_dev *pdev, uint32_t ntf_index, uint32_t route_port_index);
int yd_ntb_set_dm(struct pci_dev *pdev, uint32_t dm_index, uint32_t route_port_index, uint32_t flag);
int yd_ntf_set_win(struct pci_dev *pdev, uint32_t win_index, uint32_t route_port_index, uint32_t dst_port_index);
int yd_ntf_set_win_ext(struct pci_dev *pdev, dma_addr_t win_utd, dma_addr_t win_td, uint64_t win_size, uint32_t src_port_index, uint32_t dst_port_index);
int yd_ntb_set_req_id(struct pci_dev *pdev, uint32_t ntf_index, uint32_t req_id);
int yd_ntb_get_local_ntf_bus_range(struct pci_dev *pdev);
int yd_ntb_set_local_ntf_bus_range(struct pci_dev *pdev, uint32_t bus_range);
int yd_ntb_set_remote_ntf_bus_range(struct pci_dev *pdev, uint32_t cs_index, uint32_t sec_bus, uint32_t sub_bus);
