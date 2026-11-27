#include "yd_ntb_common.h"
#include "yd_ntb_ntf.h"

int ntf_mpmw_win_set(struct pci_dev *pdev, dma_addr_t win_utd, dma_addr_t win_limit, uint32_t d_port_index, uint32_t cs_index);
int ntf_spmw_mpsw_win_set(struct pci_dev *pdev, dma_addr_t win_utd, dma_addr_t win_limit, dma_addr_t win_td, uint32_t d_port_index);
int ntf_win_set(struct pci_dev *pdev, dma_addr_t win_utd, dma_addr_t win_td, uint64_t win_size, uint32_t src_port_index, uint32_t dst_port_index);

int ntf_win_clr(struct pci_dev *pdev, dma_addr_t win_utd);