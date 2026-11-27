#include "yd_ntb_api.h"



int sudo_ntb_db_set_utd(struct pci_dev *pdev, uint64_t db_utd, uint32_t route_port_index)
{
    return ntf_db_set_utd(pdev, db_utd, route_port_index);
}
EXPORT_SYMBOL(sudo_ntb_db_set_utd);

int sudo_ntb_msg_set_utd(struct pci_dev *pdev, uint64_t msg_utd, uint32_t route_port_index)
{
    return ntf_msg_set_utd(pdev, msg_utd, route_port_index);
}
EXPORT_SYMBOL(sudo_ntb_msg_set_utd);

int sudo_ntb_db_callback_register(struct pci_dev *pdev, yd_db_func_t func, void *arg)
{
    return yd_db_callback_register(pdev, func, arg);
}
EXPORT_SYMBOL(sudo_ntb_db_callback_register);

int sudo_ntb_msg_callback_register(struct pci_dev *pdev, yd_msg_func_t func, void *arg)
{
    return yd_msg_callback_register(pdev, func, arg);
}
EXPORT_SYMBOL(sudo_ntb_msg_callback_register);

int sudo_ntb_msg_callback_unregister(struct pci_dev *pdev)
{
    return yd_msg_callback_unregister(pdev);
}
EXPORT_SYMBOL(sudo_ntb_msg_callback_unregister);

int sudo_ntb_db_callback_unregister(struct pci_dev *pdev)
{
    return yd_db_callback_unregister(pdev);
}
EXPORT_SYMBOL(sudo_ntb_db_callback_unregister);
// int sudo_ntb_id_set(struct pci_dev *pdev, uint32_t req_id, uint32_t port_index)
// {
//     return yd_ntb_id_set(pdev, req_id, port_index);
// }
// EXPORT_SYMBOL(sudo_ntb_id_set);

// int sudo_ntb_id_clr(struct pci_dev *pdev, uint32_t req_id, uint32_t port_index)
// {
//     return yd_ntb_id_clr(pdev, req_id, port_index);
// }
// EXPORT_SYMBOL(sudo_ntb_id_clr);

int sudo_ntb_set_cs_port(struct pci_dev *pdev, uint32_t cs_index, uint32_t as_usp)
{
    return yd_ntb_set_cs_port(pdev, cs_index, as_usp);
}
EXPORT_SYMBOL(sudo_ntb_set_cs_port);

int sudo_ntb_set_src_ntf_port(struct pci_dev *pdev, uint32_t ntf_index, uint32_t route_port_index)
{
    return yd_ntb_set_src_ntf_port(pdev, ntf_index, route_port_index);
}
EXPORT_SYMBOL(sudo_ntb_set_src_ntf_port);

// int sudo_ntf_set_win(struct pci_dev *pdev, uint32_t win_index, uint32_t route_port_index, uint32_t cs_index)
// {
//     return yd_ntf_set_win(pdev, win_index, route_port_index, cs_index);
// }
// EXPORT_SYMBOL(sudo_ntf_set_win);

int sudo_ntb_set_req_id(struct pci_dev *pdev, uint32_t ntf_index, uint32_t req_id)
{
    return yd_ntb_set_req_id(pdev, ntf_index, req_id);
}
EXPORT_SYMBOL(sudo_ntb_set_req_id);

int sudo_ntb_get_local_ntf_bus_range(struct pci_dev *pdev)
{
    return yd_ntb_get_local_ntf_bus_range(pdev);
}
EXPORT_SYMBOL(sudo_ntb_get_local_ntf_bus_range);

int sudo_ntb_set_local_ntf_bus_range(struct pci_dev *pdev, uint32_t bus_base)
{
    return yd_ntb_set_local_ntf_bus_range(pdev, bus_base);
}
EXPORT_SYMBOL(sudo_ntb_set_local_ntf_bus_range);

int sudo_ntb_set_remote_ntf_bus_range(struct pci_dev *pdev, uint32_t cs_index, uint32_t sec_bus, uint32_t sub_bus)
{
    return yd_ntb_set_remote_ntf_bus_range(pdev, cs_index, sec_bus, sub_bus);
}
EXPORT_SYMBOL(sudo_ntb_set_remote_ntf_bus_range);

int sudo_ntb_win_set(struct pci_dev *pdev, dma_addr_t win_utd, dma_addr_t win_td, uint64_t win_size, uint32_t src_port_index, uint32_t dst_port_index)
{
    return ntf_win_set(pdev, win_utd, win_td, win_size, src_port_index, dst_port_index);
}
EXPORT_SYMBOL(sudo_ntb_win_set);

int sudo_ntb_mpmw_win_set(struct pci_dev *pdev, dma_addr_t win_utd, dma_addr_t win_limit, uint32_t d_port_index, uint32_t cs_index)
{
    return ntf_mpmw_win_set(pdev, win_utd, win_limit, d_port_index, cs_index);
}
EXPORT_SYMBOL(sudo_ntb_mpmw_win_set);

int sudo_ntb_spmw_mpsw_win_set(struct pci_dev *pdev, dma_addr_t win_utd, dma_addr_t win_limit, dma_addr_t win_td, uint32_t d_port_index)
{
    return ntf_spmw_mpsw_win_set(pdev, win_utd, win_limit, win_td, d_port_index);
}
EXPORT_SYMBOL(sudo_ntb_spmw_mpsw_win_set);

int sudo_ntb_win_clr(struct pci_dev *pdev, dma_addr_t win_utd)
{
    return ntf_win_clr(pdev, win_utd);
}
EXPORT_SYMBOL(sudo_ntb_win_clr);

int sudo_ntb_get_partition_id(struct pci_dev *pdev)
{
    return yd_ntb_get_partition_id(pdev);
}
EXPORT_SYMBOL(sudo_ntb_get_partition_id);