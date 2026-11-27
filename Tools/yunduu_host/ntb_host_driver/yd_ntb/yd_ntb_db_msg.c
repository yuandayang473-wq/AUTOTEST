#include "yd_ntb_common.h"
#include "yd_ntb_db_msg.h"
#define NTF_DM_BASE_IBOUND_BIT_POS  60
#define NTF_DM_BASE_IBOUND_BASE         BIT(NTF_DM_BASE_IBOUND_BIT_POS)   
#define NTF_DM_BASE_INBOUND_PER_SIZE    1024
#define NTF_DM_BASE_INBOUND_INDEX_BASE(index)  (NTF_DM_BASE_IBOUND_BASE + (index) * NTF_DM_BASE_INBOUND_PER_SIZE) /*每个cs index给 1024个byte大小*/

#define NTF_DM_NOBASE_IBOUND_BASE         0x0 
#define NTF_DM_NOBASE_INBOUND_PER_SIZE    BIT(21)
#define NTF_DM_NOBASE_INBOUND_INDEX_BASE(index) (NTF_DM_NOBASE_IBOUND_BASE + (index) * NTF_DM_NOBASE_INBOUND_PER_SIZE) /*每个cs index给 1024个byte大小*/


#define NTF_DB_MSG_DB_OFFSET    0
#define NTF_DB_MSG_MSG_OFFSET   8
#define NTF_DB_MSG_DB_SIZE      1
#define NTF_DB_MSG_MSG_SIZE     8

#define STATION_NUM 9

#define NTB_MSG_UTD_DEFAULT_VAL_L 0xfffffffc
#define NTB_MSG_UTD_DEFAULT_VAL_H 0xffffffff

#define NTB_DB_ENABLE   BIT(0)



#define NTB_DB_OUTBOUND_CFG_DONE    GENMASK(7, 0)
#define NTB_DB_INBOUND_CFG_DONE     GENMASK(4, 0)

#define NTB_MSG_OUTBOUND_CFG_DONE   GENMASK(11, 0)
#define NTB_MSG_INBOUND_CFG_DONE    GENMASK(7, 0)


#define NT_MAX_PORT (STATION_NUM * PORT_NUM_PER_STATION)
static uint32_t g_nt_order_cs_db_map[NT_MAX_PORT]= {0};
static uint32_t g_nt_order_cs_msg_map[NT_MAX_PORT]= {0};
static void yd_ntb_ntf_deal(yd_ntb_dev_t *yd_ndev, uint32_t val);

// typedef struct {
//     uint32_t dm_index;
//     uint32_t cs_index;
// }ntf_rsv_dm_set_data_t;


static void yd_ntb_db_init_update(ntb_reg_t *reg)
{
    int i;
    printk("[%s]: %d\n", __func__, __LINE__);

    for(i = 8; i < 12; i++)
    {
        iowrite32(BIT(i), &reg->ntmng4_obmsg_cfg.value);
        /*增加个回读，防止fifo满*/
        ioread32(&reg->ntmng4_obmsg_cfg.value);
    }
    for(i = 0; i < 8; i++)
    {
        iowrite32(BIT(i), &reg->ntmng5_ibmsg_cfg.value);
        /*增加个回读，防止fifo满*/
        ioread32(&reg->ntmng5_ibmsg_cfg.value);
    }
}

static void yd_ntb_bmsg_init_update(ntb_reg_t *reg)
{
    int i;
    printk("[%s]: %d\n", __func__, __LINE__);
    for(i = 4; i < 8; i++)
    {
        iowrite32(BIT(i), &reg->ntmng6_odb_cfg.value);
        /*增加个回读，防止fifo满*/
        ioread32(&reg->ntmng6_odb_cfg.value);
    }
    for(i = 0; i < 4; i++)
    {
        iowrite32(BIT(i), &reg->ntmng7_idb_cfg.value);
        /*增加个回读，防止fifo满*/
        ioread32(&reg->ntmng7_idb_cfg.value);
    }
}


static void ntf_dm_base_init(yd_ntb_dev_t *yd_ndev)
{
    uint64_t inboud_base;
    uint32_t val;
    int i;
    ntb_reg_t *reg = yd_ndev->reg;
    for(i = 0;i< NT_DB_CNT; i++)
    {
        inboud_base = NTF_DM_BASE_INBOUND_INDEX_BASE(i);
        val = ((inboud_base + NTF_DB_MSG_DB_OFFSET) & GENMASK(31, 0)) | NTB_DB_ENABLE;
        iowrite32(val, &reg->ntmng6_odb_td_base_l[i].value);
        iowrite32(val, &reg->ntmng7_idb_base_addr_l[i].value);


        val = ((inboud_base + NTF_DB_MSG_DB_OFFSET) & GENMASK(63, 32)) >> 32;
        iowrite32(val, &reg->ntmng6_odb_td_base_h[i].value);
        iowrite32(val, &reg->ntmng7_idb_base_addr_h[i].value);


        val = (inboud_base + NTF_DB_MSG_MSG_OFFSET) & GENMASK(31, 0);
        iowrite32(val, &reg->ntmng4_obmsg_td_base_l[i].value);
        iowrite32(val, &reg->ntmng5_ibmsg_base_addr_l[i].value);


        val = ((inboud_base + NTF_DB_MSG_MSG_OFFSET) & GENMASK(63, 32)) >> 32;
        iowrite32(val, &reg->ntmng4_obmsg_td_base_h[i].value);
        iowrite32(val, &reg->ntmng5_ibmsg_base_addr_h[i].value);


        val = (inboud_base + NTF_DB_MSG_MSG_OFFSET + NTF_DB_MSG_MSG_SIZE) & GENMASK(31, 0);
        iowrite32(val, &reg->ntmng5_ibmsg_limit_addr_l[i].value);

        val = ((inboud_base + NTF_DB_MSG_MSG_OFFSET + NTF_DB_MSG_MSG_SIZE) & GENMASK(63, 32)) >> 32;
        iowrite32(val, &reg->ntmng5_ibmsg_limit_addr_h[i].value);        

        

    }
    printk("[%s]: %d\n", __func__, __LINE__);
    yd_ntb_db_init_update(reg);

    printk("[%s]: %d\n", __func__, __LINE__);
    yd_ntb_bmsg_init_update(reg);
}

#define NTF_SUPPORT_MAX_PARTITION   4
#define NT_PER_PARTITION_DM         4

static void ntf_dm_nobase_init(yd_ntb_dev_t *yd_ndev)
{
    uint64_t inboud_base;
    uint32_t val;
    int td_pos;
    int i;
    ntb_reg_t *reg = yd_ndev->reg;
    printk("[%s]: %d\n", __func__, __LINE__);

    /*temp test*/
    // for(i = 0;i< NT_DB_CNT; i++)
    // {
    //     inboud_base = NTF_DM_NOBASE_INBOUND_INDEX_BASE(i);
    //     td_pos = i / 4 + ((i % 4) * 4);

    //     val = ((inboud_base + NTF_DB_MSG_DB_OFFSET) & GENMASK(31, 0)) | NTB_DB_ENABLE;
    //     iowrite32(val, &reg->ntmng7_idb_base_addr_l[i].value);
    //     iowrite32(val, &reg->ntmng6_odb_td_base_l[td_pos].value);


    //     iowrite32(0, &reg->ntmng6_odb_td_base_h[td_pos].value);
    //     iowrite32(0, &reg->ntmng7_idb_base_addr_h[i].value);

    //     val = (inboud_base + NTF_DB_MSG_MSG_OFFSET) & GENMASK(31, 0);
    //     iowrite32(val, &reg->ntmng4_obmsg_td_base_l[td_pos].value);
    //     iowrite32(val, &reg->ntmng5_ibmsg_base_addr_l[i].value);


    //     iowrite32(0, &reg->ntmng4_obmsg_td_base_h[td_pos].value);
    //     iowrite32(0, &reg->ntmng5_ibmsg_base_addr_h[i].value);

    //     val = (inboud_base + NTF_DB_MSG_MSG_OFFSET + NTF_DB_MSG_MSG_SIZE) & GENMASK(31, 0);
    //     iowrite32(val, &reg->ntmng5_ibmsg_limit_addr_l[i].value);

    //     val = ((inboud_base + NTF_DB_MSG_MSG_OFFSET + NTF_DB_MSG_MSG_SIZE) & GENMASK(63, 32)) >> 32;
    //     iowrite32(val, &reg->ntmng5_ibmsg_limit_addr_h[i].value);        

    // }

    for(i = 0;i< NT_DB_CNT; i++)
    {
        inboud_base = NTF_DM_NOBASE_INBOUND_INDEX_BASE(i);
        td_pos = i / 4 + ((i % 4) * 4);

        val = ((inboud_base + NTF_DB_MSG_DB_OFFSET) & GENMASK(31, 0)) | NTB_DB_ENABLE;
        iowrite32(val, &reg->ntmng7_idb_base_addr_l[i].value);
        //iowrite32(val, &reg->ntmng6_odb_td_base_l[td_pos].value);


        //iowrite32(0, &reg->ntmng6_odb_td_base_h[td_pos].value);
        iowrite32(0, &reg->ntmng7_idb_base_addr_h[i].value);

        val = (inboud_base + NTF_DB_MSG_MSG_OFFSET) & GENMASK(31, 0);
        //iowrite32(val, &reg->ntmng4_obmsg_td_base_l[td_pos].value);
        iowrite32(val, &reg->ntmng5_ibmsg_base_addr_l[i].value);


        //iowrite32(0, &reg->ntmng4_obmsg_td_base_h[td_pos].value);
        iowrite32(0, &reg->ntmng5_ibmsg_base_addr_h[i].value);

        val = (inboud_base + NTF_DB_MSG_MSG_OFFSET + NTF_DB_MSG_MSG_SIZE) & GENMASK(31, 0);
        iowrite32(val, &reg->ntmng5_ibmsg_limit_addr_l[i].value);

        val = ((inboud_base + NTF_DB_MSG_MSG_OFFSET + NTF_DB_MSG_MSG_SIZE) & GENMASK(63, 32)) >> 32;
        iowrite32(val, &reg->ntmng5_ibmsg_limit_addr_h[i].value);        

    }


    for(i = 0;i< NT_DB_CNT; i++)
    
    {
        inboud_base = NTF_DM_NOBASE_INBOUND_INDEX_BASE(i);
        td_pos = i / 4 + ((i % 4) * 4)  - (yd_ndev->partition_id * 4);
        if(td_pos < 0)
        {
            td_pos = NT_DB_CNT + td_pos;
        }

        val = ((inboud_base + NTF_DB_MSG_DB_OFFSET) & GENMASK(31, 0)) | NTB_DB_ENABLE;
        
        iowrite32(val, &reg->ntmng6_odb_td_base_l[td_pos].value);


        iowrite32(0, &reg->ntmng6_odb_td_base_h[td_pos].value);
     
        val = (inboud_base + NTF_DB_MSG_MSG_OFFSET) & GENMASK(31, 0);
        iowrite32(val, &reg->ntmng4_obmsg_td_base_l[td_pos].value);



        iowrite32(0, &reg->ntmng4_obmsg_td_base_h[td_pos].value);
     
    }


    // for(i = 0;i< (NT_DB_CNT - (yd_ndev->partition_id * 4)); i++)
    
    // {
    //     inboud_base = NTF_DM_NOBASE_INBOUND_INDEX_BASE(i + (yd_ndev->partition_id * 4));
    //     td_pos = i / 4 + ((i % 4) * 4);

    //     val = ((inboud_base + NTF_DB_MSG_DB_OFFSET) & GENMASK(31, 0)) | NTB_DB_ENABLE;
        
    //     iowrite32(val, &reg->ntmng6_odb_td_base_l[td_pos].value);


    //     iowrite32(0, &reg->ntmng6_odb_td_base_h[td_pos].value);
     
    //     val = (inboud_base + NTF_DB_MSG_MSG_OFFSET) & GENMASK(31, 0);
    //     iowrite32(val, &reg->ntmng4_obmsg_td_base_l[td_pos].value);



    //     iowrite32(0, &reg->ntmng4_obmsg_td_base_h[td_pos].value);
     
    // }

    // for(i = (NT_DB_CNT - (yd_ndev->partition_id * 4)); i < NT_DB_CNT; i++)
    // {
    //     inboud_base = NTF_DM_NOBASE_INBOUND_INDEX_BASE(i - (yd_ndev->partition_id * 4));
    //     td_pos = i / 4 + ((i % 4) * 4);

    //     val = ((inboud_base + NTF_DB_MSG_DB_OFFSET) & GENMASK(31, 0)) | NTB_DB_ENABLE;
        
    //     iowrite32(val, &reg->ntmng6_odb_td_base_l[td_pos].value);


    //     iowrite32(0, &reg->ntmng6_odb_td_base_h[td_pos].value);
     
    //     val = (inboud_base + NTF_DB_MSG_MSG_OFFSET) & GENMASK(31, 0);
    //     iowrite32(val, &reg->ntmng4_obmsg_td_base_l[td_pos].value);



    //     iowrite32(0, &reg->ntmng4_obmsg_td_base_h[td_pos].value);
    // }





    printk("[%s]: %d\n", __func__, __LINE__);
    yd_ntb_db_init_update(reg);

    printk("[%s]: %d\n", __func__, __LINE__);
    yd_ntb_bmsg_init_update(reg);
}

void ntf_db_msg_init(yd_ntb_dev_t *yd_ndev, uint32_t nobase)
{
    //uint64_t inboud_base, base;
    //uint32_t val;
    //ntb_reg_t *reg = yd_ndev->reg;
    printk("[%s]: %d\n", __func__, __LINE__);
    yd_ndev->nobase = nobase;
    if(!nobase)
    {
    printk("[%s]: %d\n", __func__, __LINE__);
        //base = NTF_DB_MSG_BASE_IBOUND_BASE;
        ntf_dm_base_init(yd_ndev);
    }
    else{
    printk("[%s]: %d\n", __func__, __LINE__);
       // base = NTF_DB_MSG_NOBASE_IBOUND_BASE;
       ntf_dm_nobase_init(yd_ndev);
    }
    
}


static int ntf_msg_get_free_entry(yd_ntb_dev_t *yd_ndev, uint8_t pos)
{
    int msg_index = -1;
    ntb_reg_t *reg = yd_ndev->reg;
    int i;
    uint32_t u_l, u_h, l_l, l_h;
    //if(yd_ndev->nobase)
    if(0)
    {
        for(i = pos; i < (pos + 4); i++)
        {
            u_l = ioread32(&reg->ntmng4_obmsg_utd_base_l[i].value);
            u_h = ioread32(&reg->ntmng4_obmsg_utd_base_h[i].value);
            l_l = ioread32(&reg->ntmng4_obmsg_utd_limit_l[i].value);
            l_h = ioread32(&reg->ntmng4_obmsg_utd_limit_h[i].value);
            if(u_l == NTB_MSG_UTD_DEFAULT_VAL_L && u_h == NTB_MSG_UTD_DEFAULT_VAL_H && l_l == 0x0 && l_h == 0x0)
            {
                printk("[%s]: i = %d return\n", __func__, i);
                msg_index = i;
                return msg_index;
            }
        }
    }
    else{
        for(i = 0; i < NT_DB_CNT; i++)
        {
            u_l = ioread32(&reg->ntmng4_obmsg_utd_base_l[i].value);
            u_h = ioread32(&reg->ntmng4_obmsg_utd_base_h[i].value);
            l_l = ioread32(&reg->ntmng4_obmsg_utd_limit_l[i].value);
            l_h = ioread32(&reg->ntmng4_obmsg_utd_limit_h[i].value);
            if(u_l == NTB_MSG_UTD_DEFAULT_VAL_L && u_h == NTB_MSG_UTD_DEFAULT_VAL_H && l_l == 0x0 && l_h == 0x0)
            {
                printk("[%s]: i = %d return\n", __func__, i);
                msg_index = i;
                return msg_index;
            }
        }
    }
    printk("[%s]: failed\n", __func__);
    return msg_index;
}


static int ntf_db_get_free_entry(yd_ntb_dev_t *yd_ndev, uint8_t pos)
{
    int db_index = -1;
    ntb_reg_t *reg = yd_ndev->reg;
    uint32_t l, i;
    //if(yd_ndev->nobase)
    if(0)
    {
        for(i = pos; i < (pos+4); i++)
        {
            l = ioread32(&reg->ntmng6_odb_utd_base_l[i].value);
            printk("[%s]: i = %d, l = %d\n", __func__, i, l);
            if(!(l & NTB_DB_ENABLE))
            {
                printk("[%s]: i = %d, l = %d return\n", __func__, i, l);
                db_index = i;
                return db_index;
            }
        }
    }
    else
    {
        for(i = 0; i < NT_DB_CNT; i++)
        {
            l = ioread32(&reg->ntmng6_odb_utd_base_l[i].value);
            printk("[%s]: i = %d, l = %d\n", __func__, i, l);
            if(!(l & NTB_DB_ENABLE))
            {
                printk("[%s]: i = %d, l = %d return\n", __func__, i, l);
                db_index = i;
                return db_index;
            }
        }
    }
    return db_index;
}

static void yd_ntb_odb_update(ntb_reg_t *reg, uint32_t db_index)
{
    // if(db_index < 8)
    // {
    //     iowrite32(BIT(0), &reg->ntmng6_odb_cfg.value);
    //     ioread32(&reg->ntmng6_odb_cfg.value);
    //     iowrite32(BIT(2), &reg->ntmng6_odb_cfg.value);
    //     ioread32(&reg->ntmng6_odb_cfg.value);
       
    // }
    // else{
    //     iowrite32(BIT(1), &reg->ntmng6_odb_cfg.value);
    //     ioread32(&reg->ntmng6_odb_cfg.value);
    //     iowrite32(BIT(3), &reg->ntmng6_odb_cfg.value);
    //     ioread32(&reg->ntmng6_odb_cfg.value);
       
    // }
    iowrite32(BIT(0), &reg->ntmng6_odb_cfg.value);
    ioread32(&reg->ntmng6_odb_cfg.value);
    iowrite32(BIT(1), &reg->ntmng6_odb_cfg.value);
    ioread32(&reg->ntmng6_odb_cfg.value);
    iowrite32(BIT(2), &reg->ntmng6_odb_cfg.value);
    ioread32(&reg->ntmng6_odb_cfg.value);
    iowrite32(BIT(3), &reg->ntmng6_odb_cfg.value);
    ioread32(&reg->ntmng6_odb_cfg.value);
}
#define NT_CS_PER_PARTITION_DM  4

int ntf_db_set_utd(struct pci_dev *pdev, uint64_t db_utd, uint32_t route_port_index)
{
    int db_index;
    uint32_t l, h;
    ntb_reg_t *reg = NULL;
    yd_ntb_dev_t *yd_ndev = NULL;

    printk("[%s]: db_utd = 0x%llx, d port = %d", __func__, db_utd, route_port_index);

    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        printk("[%s]: yd ndev null\n", __func__);
        return -1;
    }
    printk("[%s]: enter %d\n", __func__, __LINE__);

    reg = yd_ndev->reg;
    printk("[%s]: enter %d\n", __func__, __LINE__);
    if(db_utd < yd_ndev->bar2_base || (db_utd + NTF_DB_MSG_DB_SIZE) > (yd_ndev->bar2_size + yd_ndev->bar2_base))
    {
        printk("[%s]: enter %d err\n", __func__, __LINE__);
        return -1;
    }

    /*get free db utd*/
    db_index = ntf_db_get_free_entry(yd_ndev, g_nt_order_cs_db_map[route_port_index] * NT_CS_PER_PARTITION_DM);
    if(db_index < 0)
    {
        printk("[%s]: get free entry failed\n", __func__);
        return db_index;
    }
    g_nt_order_cs_db_map[route_port_index]++;
    printk("[%s]: get free db index 0x%x\n", __func__, db_index);
    l = (db_utd & GENMASK(31, 0)) | NTB_DB_ENABLE;
    h = (db_utd & GENMASK(63, 32))>> 32;
    iowrite32(l, &reg->ntmng6_odb_utd_base_l[db_index].value);
    iowrite32(h, &reg->ntmng6_odb_utd_base_h[db_index].value);
    //iowrite32(NTB_DB_OUTBOUND_CFG_DONE, reg->ntmng4_obmsg_cfg.value);
    yd_ntb_odb_update(reg, db_index);
    yd_ntb_set_dm(pdev, db_index, route_port_index, 1);
    return 0;
}

static void yd_ntb_obmsg_update(ntb_reg_t *reg, uint32_t msg_index)
{
    // if(msg_index < 8)
    // {
    //     iowrite32(BIT(0), &reg->ntmng4_obmsg_cfg.value);
    //     ioread32(&reg->ntmng4_obmsg_cfg.value);
    //     iowrite32(BIT(2), &reg->ntmng4_obmsg_cfg.value);
    //     ioread32(&reg->ntmng4_obmsg_cfg.value);
    //     iowrite32(BIT(4), &reg->ntmng4_obmsg_cfg.value);
    //     ioread32(&reg->ntmng4_obmsg_cfg.value);
    //     iowrite32(BIT(6), &reg->ntmng4_obmsg_cfg.value);
    //     ioread32(&reg->ntmng4_obmsg_cfg.value);
    // }
    // else{
    //     iowrite32(BIT(1), &reg->ntmng4_obmsg_cfg.value);
    //     ioread32(&reg->ntmng4_obmsg_cfg.value);
    //     iowrite32(BIT(3), &reg->ntmng4_obmsg_cfg.value);
    //     ioread32(&reg->ntmng4_obmsg_cfg.value);
    //     iowrite32(BIT(5), &reg->ntmng4_obmsg_cfg.value);
    //     ioread32(&reg->ntmng4_obmsg_cfg.value);
    //     iowrite32(BIT(7), &reg->ntmng4_obmsg_cfg.value);
    //     ioread32(&reg->ntmng4_obmsg_cfg.value);
    // }

    iowrite32(BIT(0), &reg->ntmng4_obmsg_cfg.value);
    ioread32(&reg->ntmng4_obmsg_cfg.value);
    iowrite32(BIT(1), &reg->ntmng4_obmsg_cfg.value);
    ioread32(&reg->ntmng4_obmsg_cfg.value);
    iowrite32(BIT(2), &reg->ntmng4_obmsg_cfg.value);
    ioread32(&reg->ntmng4_obmsg_cfg.value);
    iowrite32(BIT(3), &reg->ntmng4_obmsg_cfg.value);
    ioread32(&reg->ntmng4_obmsg_cfg.value);
    iowrite32(BIT(4), &reg->ntmng4_obmsg_cfg.value);
    ioread32(&reg->ntmng4_obmsg_cfg.value);
    iowrite32(BIT(5), &reg->ntmng4_obmsg_cfg.value);
    ioread32(&reg->ntmng4_obmsg_cfg.value);
    iowrite32(BIT(6), &reg->ntmng4_obmsg_cfg.value);
    ioread32(&reg->ntmng4_obmsg_cfg.value);
    iowrite32(BIT(7), &reg->ntmng4_obmsg_cfg.value);
    ioread32(&reg->ntmng4_obmsg_cfg.value);
}


int ntf_msg_set_utd(struct pci_dev *pdev, uint64_t msg_utd, uint32_t route_port_index)
{
    int msg_index;
    uint32_t l, h;
    ntb_reg_t *reg =  NULL;
    yd_ntb_dev_t *yd_ndev = NULL;

    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        return -1;
    }

    reg = yd_ndev->reg;
    if(msg_utd < yd_ndev->bar2_base || (msg_utd + NTF_DB_MSG_MSG_SIZE) > (yd_ndev->bar2_size + yd_ndev->bar2_base))
    {
        printk("[%s]: enter %d err\n", __func__, __LINE__);
        return -1;
    }

    /*get free db utd*/
    msg_index = ntf_msg_get_free_entry(yd_ndev, g_nt_order_cs_msg_map[route_port_index] * NT_CS_PER_PARTITION_DM);
    if(msg_index < 0)
    {
        return msg_index;
    }
    g_nt_order_cs_msg_map[route_port_index]++;
    l = msg_utd & GENMASK(31, 0);
    h = (msg_utd & GENMASK(63, 32))>> 32;
    iowrite32(l, &reg->ntmng4_obmsg_utd_base_l[msg_index]);
    iowrite32(h, &reg->ntmng4_obmsg_utd_base_h[msg_index]);

    l = (msg_utd + NTF_DB_MSG_MSG_SIZE) & GENMASK(31, 0);
    h = ((msg_utd + NTF_DB_MSG_MSG_SIZE)  & GENMASK(63, 32))>> 32;
    iowrite32(l, &reg->ntmng4_obmsg_utd_limit_l[msg_index].value);
    iowrite32(h, &reg->ntmng4_obmsg_utd_limit_h[msg_index].value);

    //iowrite32(NTB_MSG_OUTBOUND_CFG_DONE, reg->ntmng4_obmsg_cfg.value);
    yd_ntb_obmsg_update(reg, msg_index);

    yd_ntb_set_dm(pdev, msg_index, route_port_index, 2);
    return 0;
}


static irqreturn_t yd_dm_msg_notify(int irq, void *dev)
{
    yd_ntb_dev_t *yd_ndev = (yd_ntb_dev_t *)dev;
    ntb_reg_t *reg = yd_ndev->reg;
    /*判断dm valid寄存器，以及自定义的寄存器，如果有值wake thread,没有则irq_none*/
    printk("[%s]: enter\n", __func__);
    if(ioread32(&reg->ntmng0_source_is.value) || ioread32(&reg->ntmng10_swrsv[NT_NTMNG10_DW_SIZE - 1].value))
    {   
        printk("[%s]: source %x\n", __func__, ioread32(&reg->ntmng0_source_is.value));

        return IRQ_WAKE_THREAD;
    }

    
    return IRQ_NONE;
}

#define NTB_DB_MSG_BIT0_VALID(val)  (val & BIT(0)) 
#define NTB_DB_MSG_BIT8_VALID(val)  (val & BIT(8)) 
#define NTB_DB_MSG_BIT16_VALID(val)  (val & BIT(16)) 
#define NTB_DB_MSG_BIT24_VALID(val)  (val & BIT(24)) 

#define NTB_DB_MSG_DB_INDEX0    0
#define NTB_DB_MSG_DB_INDEX4    4
#define NTB_DB_MSG_DB_INDEX8    8
#define NTB_DB_MSG_DB_INDEX12   12

typedef enum {
    NTB_DM_VALID_SET_0 = 0,
    NTB_DM_VALID_SET_1,
    NTB_DM_VALID_SET_2,
    NTB_DM_VALID_SET_3,
}ntb_dm_valid_set_num_t;

typedef enum {
    NTB_DM_TYPE_DB,
    NTB_DM_TYPE_MSG,
}ntb_dm_type_t;

static void yd_ntb_db_callback(yd_ntb_dev_t *yd_ndev, uint32_t db, uint32_t index_base)
{
    ntb_reg_t *reg = yd_ndev->reg;
	uint32_t data;
    if(!yd_ndev->db_callback.callback_info.cb_func)
    {
        return;
    }

    
    if(NTB_DB_MSG_BIT0_VALID(db))
    {
        printk("[%s]: will NTB_DB_MSG_BIT0_VALID\n", __func__);
	data =ioread32(&reg->ntmng7_idb_data[index_base + 0].value);
        yd_ndev->db_callback.callback_info.cb_func(yd_ndev->pdev, (uint8_t *)&data, (index_base + 0), yd_ndev->db_callback.callback_info.cb_arg);
    }

    if(NTB_DB_MSG_BIT8_VALID(db))
    {
	data =ioread32(&reg->ntmng7_idb_data[index_base + 1].value);
        yd_ndev->db_callback.callback_info.cb_func(yd_ndev->pdev, (uint8_t *)&data, (index_base + 1), yd_ndev->db_callback.callback_info.cb_arg);
    }

    if(NTB_DB_MSG_BIT16_VALID(db))
    {
	data =ioread32(&reg->ntmng7_idb_data[index_base + 2].value);
        yd_ndev->db_callback.callback_info.cb_func(yd_ndev->pdev, (uint8_t *)&data, (index_base + 2), yd_ndev->db_callback.callback_info.cb_arg);
    }

    if(NTB_DB_MSG_BIT24_VALID(db))
    {
        if((index_base + 3) ==  15)
        {
            printk("[%s]: db 15 use to rsvint\n", __func__);
            yd_ntb_ntf_deal(yd_ndev, ioread32(&reg->ntmng10_swrsv[-1].value));
            iowrite32(0, &reg->ntmng10_swrsv[-1].value);
        }
        else{
	        data =ioread32(&reg->ntmng7_idb_data[index_base + 3].value);
            yd_ndev->db_callback.callback_info.cb_func(yd_ndev->pdev, (uint8_t *)&data, (index_base + 3), yd_ndev->db_callback.callback_info.cb_arg);
        }
    }
}
static void yd_ntb_db_deal(yd_ntb_dev_t *yd_ndev)
{
    ntb_reg_t *reg = yd_ndev->reg;
    uint32_t val, db;
    val = ioread32(&reg->ntmng0_idb_is.value);
    if(NTB_DB_MSG_BIT0_VALID(val))
    {
        printk("[%s]: will NTB_DB_MSG_BIT0_VALID\n", __func__);
        db = ioread32(&reg->ntmng7_idb_set_0.value);
        iowrite32(db, &reg->ntmng7_idb_set_0.value);
        yd_ntb_db_callback(yd_ndev, db, NTB_DB_MSG_DB_INDEX0);
        
    }
    if(NTB_DB_MSG_BIT8_VALID(val))
    {
        printk("[%s]: will NTB_DB_MSG_BIT8_VALID\n", __func__);
        db = ioread32(&reg->ntmng7_idb_set_1.value);
        iowrite32(db, &reg->ntmng7_idb_set_1.value);
        yd_ntb_db_callback(yd_ndev, db, NTB_DB_MSG_DB_INDEX4);
    }
    if(NTB_DB_MSG_BIT16_VALID(val))
    {
        printk("[%s]: will NTB_DB_MSG_BIT16_VALID\n", __func__);
        db = ioread32(&reg->ntmng7_idb_set_2.value);
        iowrite32(db, &reg->ntmng7_idb_set_2.value);
        yd_ntb_db_callback(yd_ndev, db, NTB_DB_MSG_DB_INDEX8);
    }
    if(NTB_DB_MSG_BIT24_VALID(val))
    {
        printk("[%s]: will NTB_DB_MSG_BIT24_VALID\n", __func__);
        db = ioread32(&reg->ntmng7_idb_set_3.value);
        iowrite32(db, &reg->ntmng7_idb_set_3.value);
        yd_ntb_db_callback(yd_ndev, db, NTB_DB_MSG_DB_INDEX12);
    }
}

static void yd_ntb_msg_read_data(yd_ntb_dev_t *yd_ndev, uint32_t *msg_data, uint32_t msg_index)
{
    
    msg_data[0] = ioread32(&yd_ndev->reg->ntmng5_ibmsg_data_dw[msg_index][0].value);
    msg_data[1] = ioread32(&yd_ndev->reg->ntmng5_ibmsg_data_dw[msg_index][1].value);
    msg_data[2] = ioread32(&yd_ndev->reg->ntmng5_ibmsg_data_dw[msg_index][2].value);
    msg_data[3] = ioread32(&yd_ndev->reg->ntmng5_ibmsg_data_dw[msg_index][3].value);
    msg_data[4] = ioread32(&yd_ndev->reg->ntmng5_ibmsg_data_dw[msg_index][4].value);
    msg_data[5] = ioread32(&yd_ndev->reg->ntmng5_ibmsg_data_dw[msg_index][5].value);
    msg_data[6] = ioread32(&yd_ndev->reg->ntmng5_ibmsg_data_dw[msg_index][6].value);
    msg_data[7] = ioread32(&yd_ndev->reg->ntmng5_ibmsg_data_dw[msg_index][7].value);
}


static void yd_ntb_msg_callback(yd_ntb_dev_t *yd_ndev, uint32_t msg, uint32_t index_base)
{

    uint32_t msg_data[NT_MSG_SIZE] = {0};
    if(!yd_ndev->msg_callback.callback_info.cb_func)
    {
        return;
    }

    if(NTB_DB_MSG_BIT0_VALID(msg))
    {
        yd_ntb_msg_read_data(yd_ndev, msg_data, (index_base + 0));
        yd_ndev->msg_callback.callback_info.cb_func(yd_ndev->pdev, (uint8_t *)msg_data, (index_base + 0), yd_ndev->msg_callback.callback_info.cb_arg);
    }

    if(NTB_DB_MSG_BIT8_VALID(msg))
    {
        yd_ntb_msg_read_data(yd_ndev, msg_data, (index_base + 1));
        yd_ndev->msg_callback.callback_info.cb_func(yd_ndev->pdev, (uint8_t *)msg_data, (index_base + 1), yd_ndev->msg_callback.callback_info.cb_arg);
    }

    if(NTB_DB_MSG_BIT16_VALID(msg))
    {
        yd_ntb_msg_read_data(yd_ndev, msg_data, (index_base + 2));
        yd_ndev->msg_callback.callback_info.cb_func(yd_ndev->pdev, (uint8_t *)msg_data, (index_base + 2), yd_ndev->msg_callback.callback_info.cb_arg);
    }

    if(NTB_DB_MSG_BIT24_VALID(msg))
    {
        yd_ntb_msg_read_data(yd_ndev, msg_data, (index_base + 3));
        yd_ndev->msg_callback.callback_info.cb_func(yd_ndev->pdev, (uint8_t *)msg_data, (index_base + 3), yd_ndev->msg_callback.callback_info.cb_arg);
    }

}

static void yd_ntb_msg_deal(yd_ntb_dev_t *yd_ndev)
{
    ntb_reg_t *reg = yd_ndev->reg;
    uint32_t val, msg;
    val = ioread32(&reg->ntmng0_imsg_is.value);
    if(NTB_DB_MSG_BIT0_VALID(val))
    {
        msg = ioread32(&reg->ntmng5_ibmsg_set_0.value);
        iowrite32(msg, &reg->ntmng5_ibmsg_set_0.value);
        yd_ntb_msg_callback(yd_ndev, msg, NTB_DB_MSG_DB_INDEX0);
    }
    if(NTB_DB_MSG_BIT8_VALID(val))
    {
        msg = ioread32(&reg->ntmng5_ibmsg_set_1.value);
        iowrite32(msg, &reg->ntmng5_ibmsg_set_1.value);
        yd_ntb_msg_callback(yd_ndev, msg, NTB_DB_MSG_DB_INDEX4);
    }
    if(NTB_DB_MSG_BIT16_VALID(val))
    {
        msg = ioread32(&reg->ntmng5_ibmsg_set_2.value);
        iowrite32(msg, &reg->ntmng5_ibmsg_set_2.value);
        yd_ntb_msg_callback(yd_ndev, msg, NTB_DB_MSG_DB_INDEX8);
    }
    if(NTB_DB_MSG_BIT24_VALID(val))
    {
        msg = ioread32(&reg->ntmng5_ibmsg_set_3.value);
        iowrite32(msg, &reg->ntmng5_ibmsg_set_3.value);
        yd_ntb_msg_callback(yd_ndev, msg, NTB_DB_MSG_DB_INDEX12);
    }
}

#define NTB_INT_SOURCE_IS_DB    BIT(0)
#define NTB_INT_SOURCE_IS_MSG   BIT(8)

static void yd_ntb_ntf_deal(yd_ntb_dev_t *yd_ndev, uint32_t val)
{
    ntb_reg_t *reg = yd_ndev->reg;
    //uint32_t data = 0;
    iowrite32(0, &reg->ntmng10_swrsv[NT_NTMNG10_DW_SIZE-1].value);

    /*0是成功*/
    if((yd_ndev->rsvint_ret = ioread32(&reg->ntmng10_swrsv[NT_NTMNG10_DW_SIZE-2].value)))
    {
        printk("[%s]: rsvint ret not 0, %d\n", __func__, yd_ndev->rsvint_ret);
        goto final;
    }

    printk("[%s]: val is 0x%x\n", __func__, val);
    switch(val)
    {
        case NTF_RSV_CODE_CS_SET:
        case NTF_RSV_CODE_DM_SET:
        case NTF_RSV_CODE_SN_SET:
        case NTF_RSV_CODE_WIN_SET:
        case NTF_RSV_CODE_LB_SET:
        case NTF_RSV_CODE_RB_SET:

            break;

        case NTF_RSV_CODE_LB_GET:
        case NTF_RSV_CODE_RID_SET:
            yd_ndev->rsvint_data = ioread32(&reg->ntmng10_swrsv[NT_NTMNG10_DW_SIZE-3].value);
            break;
        default:
            yd_ndev->rsvint_ret = 0xff;
            break;
    }
final:
    complete(&yd_ndev->rsvint_comp);
    
}


static irqreturn_t yd_dm_msg_isr(int irq, void *dev)
{
    yd_ntb_dev_t *yd_ndev = (yd_ntb_dev_t *)dev;
    ntb_reg_t *reg = yd_ndev->reg;

    uint32_t val;
    printk("[%s]: enter\n", __func__);
    val = ioread32(&reg->ntmng0_source_is.value);
    if(val & NTB_INT_SOURCE_IS_DB)
    {
        printk("[%s]: will db deal\n", __func__);
        yd_ntb_db_deal(yd_ndev);
        
    }

    if(val & NTB_INT_SOURCE_IS_MSG)
    {

        printk("[%s]: will msg deal\n", __func__);
        yd_ntb_msg_deal(yd_ndev);
    }

    /*倒数第一个表示中断，以及code,0是无效值，倒数第二个表示ret，倒数第三个表示data*/
    if((val = ioread32(&reg->ntmng10_swrsv[NT_NTMNG10_DW_SIZE-1].value)))
    {
        yd_ntb_ntf_deal(yd_ndev, val);
        iowrite32(0, &reg->ntmng10_swrsv[NT_NTMNG10_DW_SIZE-1].value);
    }
    
    return IRQ_HANDLED;
}




int yd_db_callback_register(struct pci_dev *pdev, yd_db_func_t func, void *arg)
{
    yd_ntb_dev_t *yd_ndev              = NULL;
    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        return -1;
    }

    if(yd_ndev->db_callback.callback_info.cb_func)
    {
        return -1;
    }

    yd_ndev->db_callback.callback_info.cb_func = func;
    yd_ndev->db_callback.callback_info.cb_arg = arg;
    return 0;
 
}


int yd_msg_callback_register(struct pci_dev *pdev, yd_msg_func_t func, void *arg)
{
    yd_ntb_dev_t *yd_ndev              = NULL;
    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        return -1;
    }

    if(yd_ndev->msg_callback.callback_info.cb_func)
    {
        return -1;
    }

    yd_ndev->msg_callback.callback_info.cb_func = func;
    yd_ndev->msg_callback.callback_info.cb_arg = arg;
    return 0;
 
}

int yd_msg_callback_unregister(struct pci_dev *pdev)
{
    yd_ntb_dev_t *yd_ndev              = NULL;
    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        return -1;
    }

    if(!yd_ndev->msg_callback.callback_info.cb_func)
    {
        return -1;
    }

    yd_ndev->msg_callback.callback_info.cb_func = NULL;
    yd_ndev->msg_callback.callback_info.cb_arg = NULL;
    return 0;
}


int yd_db_callback_unregister(struct pci_dev *pdev)
{
    yd_ntb_dev_t *yd_ndev              = NULL;
    yd_ndev = (yd_ntb_dev_t *)pci_get_drvdata(pdev);
    if(!yd_ndev)
    {
        return -1;
    }

    if(!yd_ndev->db_callback.callback_info.cb_func)
    {
        return -1;
    }

    yd_ndev->db_callback.callback_info.cb_func = NULL;
    yd_ndev->db_callback.callback_info.cb_arg = NULL;
    return 0;
}




int yd_ntb_init_db_msg(yd_ntb_dev_t *yd_ndev)
{
    /*获取中断号，给每个中断进行注册回调函数*/
    int ret, i;
    struct device *dev                      = NULL;
    //uint8_t i;
    dev = &yd_ndev->pdev->dev;


    ret = request_threaded_irq(yd_ndev->irq, yd_dm_msg_notify, yd_dm_msg_isr,
                    IRQF_SHARED, KBUILD_MODNAME, yd_ndev);

    if(ret)
    {
        return ret;
    }
    for(i = 0; i< NT_MAX_PORT; i++)
    {
      
        g_nt_order_cs_db_map[i] = 0;
        g_nt_order_cs_msg_map[i] = 0;


    }


    
    return 0;
}
