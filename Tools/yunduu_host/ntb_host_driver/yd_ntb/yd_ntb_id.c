#include "yd_ntb_id.h"

#define NTB_NTID_ENABLE BIT(24)

/*成功返回devfn*/
int yd_ntb_id_set(struct pci_dev *pdev, uint32_t req_id, uint32_t port_index)
{
    yd_ntb_dev_t *yd_ndev      = NULL;
    uint32_t val, i;
    ntb_reg_t *reg = NULL;
    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        return -1;
    }

    reg = yd_ndev->reg;
    for(i = 0; i< NTB_NTID_CNT; i++)
    {
        val = ioread32(&reg->ntmng1_ntid[i].value);
        if(!(val & NTB_NTID_ENABLE))
        {
            val = req_id | (i < 8) | NTB_NTID_ENABLE;
            iowrite32(val, &reg->ntmng1_ntid[i].value);
            return yd_ndev->ntf_port_bus[port_index] << 16 | i;
        }
    }
    return -1;

}


int yd_ntb_id_clr(struct pci_dev *pdev, uint32_t req_id, uint32_t port_index)
{
    yd_ntb_dev_t *yd_ndev      = NULL;
    uint32_t val, i;
    ntb_reg_t *reg = NULL;
    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        return -1;
    }

    reg = yd_ndev->reg;
    for(i = 0; i< NTB_NTID_CNT; i++)
    {
        val = ioread32(&reg->ntmng1_ntid[i].value);
        if(val & NTB_NTID_ENABLE && (val & req_id))
        {
            
            iowrite32(0, &reg->ntmng1_ntid[i].value);
            return 0;
        }
    }
    return -1;
}