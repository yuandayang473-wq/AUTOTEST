#include "yd_ntb_common.h"
#define YD_NTB_GROUP10_PARTITION_ID_POS 30
void yd_ntb_set_partition_id(yd_ntb_dev_t *yd_ndev)
{

    yd_ndev->partition_id = ioread32(&yd_ndev->reg->ntmng10_swrsv[YD_NTB_GROUP10_PARTITION_ID_POS].value); // 先读取当前值，确保寄存器已被正确映射
    printk("yd_ntb_set_partition_id: read partition_id=%u\n", yd_ndev->partition_id);
   
    
}

int yd_ntb_get_partition_id(struct pci_dev *pdev)
{
    yd_ntb_dev_t *yd_ndev = pci_get_drvdata(pdev);
    if (!yd_ndev) {
        printk("yd_ntb_get_partition_id: failed to get yd_ntb_dev_t from pci_dev\n");
        return -1; // 或者返回一个错误码
    }   

    return yd_ndev->partition_id;
}
