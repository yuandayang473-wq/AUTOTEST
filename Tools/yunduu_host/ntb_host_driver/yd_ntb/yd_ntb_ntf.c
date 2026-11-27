#include "yd_ntb_common.h"

#include "yd_ntb_ntf.h"


#define NTF_RSV_PACKET_MAX_LEN  16

typedef struct {
    uint32_t cs_index;
    uint32_t as_usp;
}cs_set_data_t;

typedef struct {
    uint32_t dm_index;
    uint32_t d_port_index;
    uint32_t flag; /*1. doorbell ; 2. msg*/
}dm_set_data_t;

typedef struct {
    uint32_t d_port_index;
    uint32_t ntf_index;
}sn_set_data_t;


typedef struct {
    uint32_t win_index;
    uint32_t route_port_index;      /*0xff为switch内多partition的，其他值为跨swtich的*/
    uint32_t dst_port_index;  
    uint32_t flag;          /*0基础模式，1合成模式*/
}win_set_data_t;

typedef struct {
    uint32_t src_port_index;
    uint32_t dst_port_index;
    uint64_t utd_base;
    uint64_t td_base;
    uint64_t size;
}win_set_ext_data_t;

typedef struct {
    uint32_t bus_base;
}lb_set_data_t;

typedef struct {
    
}lb_get_data_t;

typedef struct {
    uint32_t cs_index;
    uint32_t bus_range;
}rb_set_data_t;

typedef struct {
    uint32_t ntf_index;
    uint32_t req_id;
}rid_set_data_t;


typedef struct {
    uint32_t code;
    uint32_t data[NTF_RSV_PACKET_MAX_LEN];
    uint32_t flag;
}ntf_rsv_packet_t;

#define NTB_COMP_TIMEOUT    3000

#define YD_NTB_RSVINT_ENABLE BIT(0)

void yd_ntb_rsvint_init(yd_ntb_dev_t *yd_ndev)
{
    ntb_reg_t *reg = yd_ndev->reg;
    int i;
    dma_addr_t addr;
    for(i = 0; i < NT_NTMNG8_RSVINT_SIZE; i++)
    {
        addr = yd_ndev->bar0_base + NTB_RSVINT_OFFSET + i * 4;
        iowrite32(((addr & GENMASK(31, 0)) | YD_NTB_RSVINT_ENABLE), &reg->ntmng8_rsvint_base_l_set[i].value);
        iowrite32(((addr >> 32)& GENMASK(31, 0)), &reg->ntmng8_rsvint_base_h_set[i].value);
    }

    mutex_init(&yd_ndev->rsvint_lock);
    init_completion(&yd_ndev->rsvint_comp);
}

void yd_ntb_rsvint_exit(yd_ntb_dev_t *yd_ndev)
{
    return;
}

static int yd_ntb_send_rsv_cmd(yd_ntb_dev_t *yd_ndev, ntf_rsv_code_t code, uint32_t *data, size_t size)
{
    /*上锁，固件返回msi/intx后解锁*/
    ntf_rsv_packet_t packet;
    ntb_reg_t *reg = yd_ndev->reg;
    int i, ret = 0;
    mutex_lock(&yd_ndev->rsvint_lock);
    packet.code = code;
    memcpy(&packet.data, data, size);
    

    for(i = 0; i < sizeof(ntf_rsv_packet_t) / 4; i++)
    {
        pci_dbg(yd_ndev->pdev, "[%s]: packet %d data is %x", __func__, i, *((uint32_t *)&packet + i));
        iowrite32(*((uint32_t *)&packet + i), &reg->ntmng10_swrsv[i].value);
    }

    /*trigger rsv int0*/

    iowrite32(YD_NTB_RSVINT_ENABLE, (void *)reg + NTB_RSVINT_OFFSET + 0x4);

    if(!wait_for_completion_timeout(&yd_ndev->rsvint_comp, msecs_to_jiffies(NTB_COMP_TIMEOUT)))
    {
        pci_err(yd_ndev->pdev, "[%s]: %d: wait timeout!!!", __func__, __LINE__);
        ret = -1;
    }

    mutex_unlock(&yd_ndev->rsvint_lock);

    return ret;
    

}


int yd_ntb_set_cs_port(struct pci_dev *pdev, uint32_t cs_index, uint32_t as_usp)
{
    cs_set_data_t data;
    yd_ntb_dev_t *yd_ndev = NULL;
    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        pci_err(pdev, "[%s]: get yd_ndev failed!!!", __func__);
        return -1;
    }
    pci_dbg(pdev, "[%s]: cs_index 0x%x, as_usp 0x%x", __func__, cs_index, as_usp);
    data.cs_index = cs_index;
    data.as_usp = as_usp;
    yd_ntb_fabric_top_cs_set(yd_ndev, cs_index);
    yd_ntb_fabric_top_update(yd_ndev);
    return yd_ntb_send_rsv_cmd(yd_ndev, NTF_RSV_CODE_CS_SET, (uint32_t *)&data, sizeof(cs_set_data_t));
}



int yd_ntb_set_src_ntf_port(struct pci_dev *pdev, uint32_t ntf_index, uint32_t route_port_index)
{
    sn_set_data_t data;
    yd_ntb_dev_t *yd_ndev = NULL;
    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        pci_err(pdev, "[%s]: get yd_ndev failed!!!", __func__);
        return -1;
    }
    pci_dbg(pdev, "[%s]: ntf_index 0x%x, route_port_index 0x%x", __func__, ntf_index, route_port_index);
    data.ntf_index = ntf_index;
    data.d_port_index = route_port_index;
    
    if(yd_ntb_send_rsv_cmd(yd_ndev, NTF_RSV_CODE_SN_SET, (uint32_t *)&data, sizeof(sn_set_data_t)))
    {
        pci_err(pdev, "[%s]: yd_ntb_send_rsv_cmd failed!!!", __func__);
        /*temp*/
        //return -1;
    }

    yd_ntb_fabric_top_update(yd_ndev);
    return 0;
}

int yd_ntb_set_dm(struct pci_dev *pdev, uint32_t dm_index, uint32_t route_port_index, uint32_t flag)
{
    dm_set_data_t data;
    yd_ntb_dev_t *yd_ndev = NULL;
    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        pci_err(pdev, "[%s]: get yd_ndev failed!!!", __func__);
        return -1;
    }
    pci_dbg(pdev, "[%s]: dm_index 0x%x, route_port_index 0x%x, flag 0x%x", __func__, dm_index, route_port_index, flag);
    data.dm_index = dm_index;
    data.flag = flag;
    data.d_port_index = route_port_index;
    
    return yd_ntb_send_rsv_cmd(yd_ndev, NTF_RSV_CODE_DM_SET, (uint32_t *)&data, sizeof(dm_set_data_t));
}


int yd_ntf_set_win(struct pci_dev *pdev, uint32_t win_index, uint32_t route_port_index, uint32_t dst_port_index)
{

    win_set_data_t data;
    yd_ntb_dev_t *yd_ndev = NULL;
    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        pci_err(pdev, "[%s]: get yd_ndev failed!!!", __func__);
        return -1;
    }
    pci_dbg(pdev, "[%s]: win_index 0x%x, route_port_index 0x%x, dst_port_index 0x%x", __func__, win_index, route_port_index, dst_port_index);

    data.route_port_index = route_port_index;
    data.win_index = win_index;
    data.dst_port_index = dst_port_index;
    
    return yd_ntb_send_rsv_cmd(yd_ndev, NTF_RSV_CODE_WIN_SET, (uint32_t *)&data, sizeof(win_set_data_t));
    
}

int yd_ntf_set_win_ext(struct pci_dev *pdev, dma_addr_t win_utd, dma_addr_t win_td, uint64_t win_size, uint32_t src_port_index, uint32_t dst_port_index)
{
    win_set_ext_data_t data;
    yd_ntb_dev_t *yd_ndev = NULL;
    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        pci_err(pdev, "[%s]: get yd_ndev failed!!!", __func__);
        return -1;
    }
    pci_dbg(pdev, "[%s]: src_port %d, dst_port %d, utd_base 0x%llx, td_base 0x%llx, win_size 0x%llx", __func__,
        src_port_index, dst_port_index, win_utd, win_td, win_size);

    data.src_port_index = src_port_index;
    data.dst_port_index = dst_port_index;
    data.utd_base = win_utd;
    data.td_base = win_td;
    data.size = win_size;

    return yd_ntb_send_rsv_cmd(yd_ndev, NTF_RSV_CODE_WIN_SET_EXT, (uint32_t *)&data, sizeof(win_set_ext_data_t));
}


/*return 代理bdf*/
int yd_ntb_set_req_id(struct pci_dev *pdev, uint32_t ntf_index, uint32_t req_id)
{

    rid_set_data_t data;
    yd_ntb_dev_t *yd_ndev = NULL;
    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        pci_err(pdev, "[%s]: get yd_ndev failed", __func__);
        return -1;
    }
    pci_dbg(pdev, "[%s]: ntf_index 0x%x, req_id 0x%x", __func__, ntf_index, req_id);
    data.ntf_index = ntf_index;
    data.req_id = req_id;
    
    return yd_ntb_send_rsv_cmd(yd_ndev, NTF_RSV_CODE_RID_SET, (uint32_t *)&data, sizeof(rid_set_data_t));

}


int yd_ntb_get_local_ntf_bus_range(struct pci_dev *pdev)
{

    lb_get_data_t data;
    yd_ntb_dev_t *yd_ndev = NULL;
    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        pci_err(pdev, "[%s]: get yd_ndev failed", __func__);
        return -1;
    }

    pci_dbg(pdev, "[%s]: enter", __func__);
    return yd_ntb_send_rsv_cmd(yd_ndev, NTF_RSV_CODE_LB_GET, (uint32_t *)&data, sizeof(lb_get_data_t));
}

int yd_ntb_set_local_ntf_bus_range(struct pci_dev *pdev, uint32_t bus_base)
{
    lb_set_data_t data;
    yd_ntb_dev_t *yd_ndev = NULL;
    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        pci_err(pdev, "[%s]: get yd_ndev failed", __func__);
        return -1;
    }
    pci_dbg(pdev, "[%s]: bus_base 0x%x", __func__, bus_base);
    data.bus_base = bus_base;
    
    return yd_ntb_send_rsv_cmd(yd_ndev, NTF_RSV_CODE_LB_SET, (uint32_t *)&data, sizeof(lb_set_data_t));
}


int yd_ntb_set_remote_ntf_bus_range(struct pci_dev *pdev, uint32_t cs_index, uint32_t sec_bus, uint32_t sub_bus)
{
    rb_set_data_t data;
    yd_ntb_dev_t *yd_ndev = NULL;
    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        pci_err(pdev, "[%s]: get yd_ndev failed", __func__);
        return -1;
    }
    data.cs_index = cs_index;
    data.bus_range = (sub_bus << 24) | (sec_bus << 16);
    
    return yd_ntb_send_rsv_cmd(yd_ndev, NTF_RSV_CODE_RB_SET, (uint32_t *)&data, sizeof(rb_set_data_t));
}