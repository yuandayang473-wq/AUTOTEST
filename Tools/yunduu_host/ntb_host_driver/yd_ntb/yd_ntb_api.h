#include "yd_ntb_common.h"
#include "yd_ntb_win.h"
#include "yd_ntb_ntf.h"
#include "yd_ntb_id.h"
#include "yd_ntb_db_msg.h"

int sudo_ntb_db_set_utd(struct pci_dev *pdev, uint64_t db_utd, uint32_t d_port_index);

int sudo_ntb_msg_set_utd(struct pci_dev *pdev, uint64_t msg_utd, uint32_t d_port_index);

int sudo_ntb_db_callback_register(struct pci_dev *pdev, yd_db_func_t func, void *arg);

int sudo_ntb_msg_callback_register(struct pci_dev *pdev, yd_msg_func_t func, void *arg);

int sudo_ntb_msg_callback_unregister(struct pci_dev *pdev);

int sudo_ntb_db_callback_unregister(struct pci_dev *pdev);

int sudo_ntb_id_set(struct pci_dev *pdev, uint32_t req_id, uint32_t port_index);

int sudo_ntb_id_clr(struct pci_dev *pdev, uint32_t req_id, uint32_t port_index);

int sudo_ntb_set_cs_port(struct pci_dev *pdev, uint32_t cs_index, uint32_t as_usp);

int sudo_ntb_set_src_ntf_port(struct pci_dev *pdev, uint32_t ntf_index, uint32_t d_port_index);

int sudo_ntf_set_win(struct pci_dev *pdev, uint32_t win_index, uint32_t d_port_index, uint32_t cs_index);

int sudo_ntb_set_req_id(struct pci_dev *pdev, uint32_t ntf_index, uint32_t req_id);

int sudo_ntb_get_local_ntf_bus_range(struct pci_dev *pdev);

int sudo_ntb_set_local_ntf_bus_range(struct pci_dev *pdev, uint32_t bus_base);

int sudo_ntb_set_remote_ntf_bus_range(struct pci_dev *pdev, uint32_t cs_index, uint32_t sec_bus, uint32_t sub_bus);

int sudo_ntb_win_set(struct pci_dev *pdev, dma_addr_t win_utd, dma_addr_t win_td, uint64_t win_size, uint32_t src_port_index, uint32_t dst_port_index);

int sudo_ntb_mpmw_win_set(struct pci_dev *pdev, dma_addr_t win_utd, dma_addr_t win_limit, uint32_t d_port_index, uint32_t cs_index);

int sudo_ntb_spmw_mpsw_win_set(struct pci_dev *pdev, dma_addr_t win_utd, dma_addr_t win_limit, dma_addr_t win_td, uint32_t d_port_index);

int sudo_ntb_win_clr(struct pci_dev *pdev, dma_addr_t win_utd);

int sudo_ntb_get_partition_id(struct pci_dev *pdev);

