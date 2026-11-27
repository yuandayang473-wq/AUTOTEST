#include "yd_ntb.h"

#define YD_NTB_MIN_IRQ  1
#define YD_NTB_MAX_IRQ  1 
#define YD_NTB_VEC_NUM  0



static int yd_ntb_init_isr(yd_ntb_dev_t *yd_ndev)
{
    int nvecs;
    int irq;
    int ret;
  
printk("[%s]: %d", __func__, __LINE__);
    nvecs = pci_alloc_irq_vectors(yd_ndev->pdev, YD_NTB_MIN_IRQ, YD_NTB_MAX_IRQ, PCI_IRQ_ALL_TYPES);
printk("[%s]: %d", __func__, __LINE__);
    if (nvecs < 1)
    {
        pci_err(yd_ndev->pdev, "[%s]: pci_alloc_irq_vectors failed\n", __func__);
        return nvecs;
    }

printk("[%s]: %d", __func__, __LINE__);
    irq = pci_irq_vector(yd_ndev->pdev, YD_NTB_VEC_NUM);
    if(irq < 0)
    {
        pci_err(yd_ndev->pdev, "[%s]: pci_irq_vector failed\n", __func__);
        ret = irq;
        goto error;
    }

    yd_ndev->irq = irq;
    return 0;
error:
    pci_free_irq_vectors(yd_ndev->pdev);
    return ret;
}

#define YD_NTB_GROUP10_SW_MODE_POS 29
static int yd_ntb_device_add(struct pci_dev *pdev)
{
    yd_ntb_dev_t *yd_ndev = NULL;

    yd_ndev = pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        pci_err(pdev, "[%s]: pci_get_drvdata failed\n", __func__);
        return -1; 
    }

    yd_ntb_set_partition_id(yd_ndev);
    
    yd_ntb_init_db_msg(yd_ndev);

    yd_ntb_rsvint_init(yd_ndev);

    ntf_db_msg_init(yd_ndev, ioread32(&yd_ndev->reg->ntmng10_swrsv[YD_NTB_GROUP10_SW_MODE_POS].value));

    

    yd_ntb_fabric_top_init(yd_ndev);
    return 0;

}

static int yd_ntb_device_del(struct pci_dev *pdev)
{
    yd_ntb_dev_t *yd_ndev = NULL;

    yd_ndev = pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        pci_err(pdev, "[%s]: pci_get_drvdata failed\n", __func__);
        return -1; 
    }

    
    return 0;
}

#define YD_NTB_CONFIG_BAR_ID    0
#define YD_NTB_RSVINT_BAR_ID    2

#define YD_NTB_DEV_INIT_NAME    "SudoNtbEP"

static int yd_ntb_pci_probe(struct pci_dev *pdev,
                   const struct pci_device_id *id)
{
    int ret;
    yd_ntb_dev_t *yd_ndev  = NULL;
    struct device *dev          = NULL;
    resource_size_t res_start, res_len;
    dev = &pdev->dev;

    yd_ndev = devm_kzalloc(dev, sizeof(yd_ntb_dev_t), GFP_KERNEL);
    if(!yd_ndev)
    {
        return -1;
    }

    ret = pcim_enable_device(pdev);
    if(ret)
    {
        return ret;
    }


    pci_set_master(pdev);

    res_start = pci_resource_start(pdev, YD_NTB_CONFIG_BAR_ID);
    res_len = pci_resource_len(pdev, YD_NTB_CONFIG_BAR_ID);
    if(!devm_request_mem_region(dev, res_start, res_len, KBUILD_MODNAME))
    {
        pci_err(pdev, "[%s]: devm_request_mem_region failed\n", __func__);
        return -1;
    }
    yd_ndev->bar0_base = res_start;

    yd_ndev->reg = (ntb_reg_t *)ioremap(res_start, res_len);

    if(!yd_ndev->reg)
    {
        pci_err(pdev, "[%s]: cfg bar ioremap failed\n", __func__);
	    return -1;
    }
    printk("[%s]: bar0 map base %llx, len %llx", __func__, (unsigned long long)yd_ndev->reg, res_len);

    res_start = pci_resource_start(pdev, YD_NTB_RSVINT_BAR_ID);
    res_len = pci_resource_len(pdev, YD_NTB_RSVINT_BAR_ID);

    printk("[%s]: res start = 0x%llx", __func__, (unsigned long long)res_start);
    yd_ndev->bar2_base = res_start;
    yd_ndev->bar2_size = res_len;
    //yd_ndev->rsvint = (void *)ioremap(res_start, res_len);

    //printk("rsvint = %llx", yd_ndev->rsvint);
    printk("[%s]: %d", __func__, __LINE__);
    // if(!yd_ndev->rsvint)
    // {
    //    pci_err(pdev, "[%s]: rsvint bar ioremap failed\n", __func__);
    //     return -1;
    // }


    yd_ndev->pdev = pdev;
    printk("[%s]: %d", __func__, __LINE__);
    ret = yd_ntb_init_isr(yd_ndev);
    printk("[%s]: %d ret = %d", __func__, __LINE__, ret);
    if(ret)
    {
        pci_err(pdev, "[%s]: yd_ntb_init_isr failed\n", __func__);
        return ret;
    }

    printk("[%s]: %d", __func__, __LINE__);
    pci_set_drvdata(pdev, yd_ndev);

    printk("[%s]: %d", __func__, __LINE__);

    return yd_ntb_device_add(pdev);
}
static void yd_ntb_pci_remove(struct pci_dev *pdev)
{

    yd_ntb_dev_t *yd_ndev  = pci_get_drvdata(pdev);

    yd_ntb_device_del(pdev);

    iounmap((volatile void __iomem *)yd_ndev->reg);
    iounmap((volatile void __iomem *)yd_ndev->rsvint);

    pci_free_irq_vectors(pdev);

    pci_info(pdev, "yd ntb remove\n");

}

#define YD_NTB_HEADER_VENDOR_ID    0x205e
#define YD_NTB_HEADER_DEVICE_ID    0x0010





static const struct pci_device_id yd_ntb_ids[] = {
	{ YD_NTB_HEADER_VENDOR_ID, YD_NTB_HEADER_DEVICE_ID, PCI_ANY_ID, PCI_ANY_ID, 0, 0, 0 },
	{ 0, }
};

MODULE_DEVICE_TABLE(pci, yd_ntb_ids);

static struct pci_driver yd_ntb_pci_driver = {
    .name        = KBUILD_MODNAME,
    .id_table    = yd_ntb_ids,
    .probe        = yd_ntb_pci_probe,
    .remove        = yd_ntb_pci_remove,
    //.err_handler    = &yd_pci_err_handler,
};


module_pci_driver(yd_ntb_pci_driver);


MODULE_LICENSE("GPL");
