#include "yd_ntb_win.h"

#define NT_WIN_UTD_L_DEFAULT_VAL      0xfffff000
#define NT_WIN_UTD_H_DEFAULT_VAL    0xffffffff

static int yd_ntb_get_free_win(yd_ntb_dev_t *yd_ndev)
{
    int win_index = -1;
    ntb_reg_t *reg = yd_ndev->reg;
    uint32_t l, h, i;
    
    for(i = 0;i < NT_WIN_CNT; i++)
    {
        l = ioread32(&reg->ntmng3a_ntat[i].value);
        h = ioread32(&reg->ntmng3b_ntat[i].value);

        if(l == NT_WIN_UTD_L_DEFAULT_VAL && h == NT_WIN_UTD_H_DEFAULT_VAL)
        {
            return i;
        }
        
    }
    return win_index;
}



static int yd_ntb_get_win_update_bit(uint32_t win_index)
{
    return win_index / 8;
}


#define NTF_CS_WIN_BASE BIT(55)
#define NTF_CS_WIN_SIZE BIT(32)

/* mpnb:mulit partition mulit sw*/
int ntf_mpmw_win_set(struct pci_dev *pdev, dma_addr_t win_utd, dma_addr_t win_limit, uint32_t route_port_index, uint32_t dst_port_index)
{
    int win_index;
    uint32_t l, h, udt;
    ntb_reg_t *reg = NULL;
    uint64_t win_td;

    yd_ntb_dev_t *yd_ndev = NULL;

    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        return -1;
    }

    reg = yd_ndev->reg;

    if(win_utd < yd_ndev->bar2_base || win_limit > (yd_ndev->bar2_size + yd_ndev->bar2_base))
    {
        printk("[%s]: enter %d err", __func__, __LINE__);
        return -1;
    }


    win_td = NTF_CS_WIN_BASE + NTF_CS_WIN_SIZE * dst_port_index;

    /*get free db utd*/
    win_index = yd_ntb_get_free_win(yd_ndev);
    if(win_index < 0)
    {
        return win_index;
    }
    l = win_utd & GENMASK(31, 0);
    h = (win_utd & GENMASK(63, 32))>> 32;
    iowrite32(l, &reg->ntmng3a_ntat[win_index].value);
    iowrite32(h, &reg->ntmng3b_ntat[win_index].value);

    l = win_limit & GENMASK(31, 0);
    h = (win_limit & GENMASK(63, 32))>> 32;

    iowrite32(l, &reg->ntmng3c_ntat[win_index].value);
    iowrite32(h, &reg->ntmng3d_ntat[win_index].value);

    l = win_td & GENMASK(31, 0);
    h = (win_td & GENMASK(63, 32))>> 32;

    iowrite32(l, &reg->ntmng3e_ntat[win_index].value);
    iowrite32(h, &reg->ntmng3f_ntat[win_index].value);

    udt = yd_ntb_get_win_update_bit(win_index);
    printk("[%s]: udt bit is %d", __func__, udt);
    iowrite32(BIT(udt), &reg->ntmng3set_ntat_utdbase_l_udt.value);
    ioread32(&reg->ntmng3set_ntat_utdbase_l_udt.value);

    iowrite32(BIT(udt), &reg->ntmng3set_ntat_utdbase_h_udt.value);
    ioread32(&reg->ntmng3set_ntat_utdbase_h_udt.value);


    iowrite32(BIT(udt), &reg->ntmng3set_ntat_utdlimit_l_udt.value);
    ioread32(&reg->ntmng3set_ntat_utdlimit_l_udt.value);

    iowrite32(BIT(udt), &reg->ntmng3set_ntat_utdlimit_h_udt.value);
    ioread32(&reg->ntmng3set_ntat_utdlimit_h_udt.value);


    iowrite32(BIT(udt), &reg->ntmng3set_ntat_tdbase_l_udt.value);
    ioread32(&reg->ntmng3set_ntat_tdbase_l_udt.value);

    iowrite32(BIT(udt), &reg->ntmng3set_ntat_tdbase_h_udt.value);
    ioread32(&reg->ntmng3set_ntat_tdbase_h_udt.value);


    yd_ntf_set_win(pdev, win_index, route_port_index, dst_port_index);
    return 0;
}


int ntf_win_set(struct pci_dev *pdev, dma_addr_t win_utd, dma_addr_t win_td, uint64_t win_size, uint32_t src_port_index, uint32_t dst_port_index)
{
    yd_ntf_set_win_ext(pdev, win_utd, win_td, win_size, src_port_index, dst_port_index);
    return 0;
}

/*spmw: single partition mulit switch ;mpsw: mulite partition single switch*/
int ntf_spmw_mpsw_win_set(struct pci_dev *pdev, dma_addr_t win_utd, dma_addr_t win_limit, dma_addr_t win_td, uint32_t route_port_index)
{
    int win_index;
    uint32_t l, h, udt;
    ntb_reg_t *reg = NULL;

    yd_ntb_dev_t *yd_ndev = NULL;

    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        return -1;
    }

    reg = yd_ndev->reg;

    if(win_utd < yd_ndev->bar2_base || win_limit > (yd_ndev->bar2_size + yd_ndev->bar2_base))
    {
        printk("[%s]: enter %d err", __func__, __LINE__);
        return -1;
    }

    /*get free db utd*/
    win_index = yd_ntb_get_free_win(yd_ndev);
    if(win_index < 0)
    {
        return win_index;
    }
    l = win_utd & GENMASK(31, 0);
    h = (win_utd & GENMASK(63, 32))>> 32;
    iowrite32(l, &reg->ntmng3a_ntat[win_index].value);
    iowrite32(h, &reg->ntmng3b_ntat[win_index].value);

    l = win_limit & GENMASK(31, 0);
    h = (win_limit & GENMASK(63, 32))>> 32;

    iowrite32(l, &reg->ntmng3c_ntat[win_index].value);
    iowrite32(h, &reg->ntmng3d_ntat[win_index].value);


    l = win_td & GENMASK(31, 0);
    h = (win_td & GENMASK(63, 32))>> 32;

    iowrite32(l, &reg->ntmng3e_ntat[win_index].value);
    iowrite32(h, &reg->ntmng3f_ntat[win_index].value);

    udt = yd_ntb_get_win_update_bit(win_index);
    printk("[%s]: udt bit is %d", __func__, udt);
    iowrite32(BIT(udt), &reg->ntmng3set_ntat_utdbase_l_udt.value);
    ioread32(&reg->ntmng3set_ntat_utdbase_l_udt.value);

    iowrite32(BIT(udt), &reg->ntmng3set_ntat_utdbase_h_udt.value);
    ioread32(&reg->ntmng3set_ntat_utdbase_h_udt.value);


    iowrite32(BIT(udt), &reg->ntmng3set_ntat_utdlimit_l_udt.value);
    ioread32(&reg->ntmng3set_ntat_utdlimit_l_udt.value);

    iowrite32(BIT(udt), &reg->ntmng3set_ntat_utdlimit_h_udt.value);
    ioread32(&reg->ntmng3set_ntat_utdlimit_h_udt.value);

    iowrite32(BIT(udt), &reg->ntmng3set_ntat_tdbase_l_udt.value);
    ioread32(&reg->ntmng3set_ntat_tdbase_l_udt.value);

    iowrite32(BIT(udt), &reg->ntmng3set_ntat_tdbase_h_udt.value);
    ioread32(&reg->ntmng3set_ntat_tdbase_h_udt.value);

    yd_ntf_set_win(pdev, win_index, route_port_index, 0);
    return 0;
}

#define NTB_DMA_ADDR_L(addr)    (addr & GENMASK(31, 0))
#define NTB_DMA_ADDR_H(addr)    (addr >> 32 & GENMASK(31, 0))

int ntf_win_clr(struct pci_dev *pdev, dma_addr_t win_utd)
{
    uint32_t l, h, i;
    ntb_reg_t *reg = NULL;

    yd_ntb_dev_t *yd_ndev = NULL;

    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        return -1;
    }

    reg = yd_ndev->reg;

    for(i = 0;i < NT_WIN_CNT; i++)
    {
        l = ioread32(&reg->ntmng3a_ntat[i].value);
        h = ioread32(&reg->ntmng3b_ntat[i].value);

        if(l == NTB_DMA_ADDR_L(win_utd) && h == NTB_DMA_ADDR_H(win_utd))
        {
            iowrite32(NT_WIN_UTD_L_DEFAULT_VAL, &reg->ntmng3a_ntat[i].value);
            iowrite32(NT_WIN_UTD_H_DEFAULT_VAL, &reg->ntmng3b_ntat[i].value);
            return 0;
        }
        
    }
    return -1;
}
