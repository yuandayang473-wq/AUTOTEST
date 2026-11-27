#include <linux/module.h>
#include <linux/delay.h>
#include <linux/kthread.h>
#include <linux/interrupt.h>
#include <linux/ntb.h>
#include <linux/list.h>
#include <linux/rbtree.h>
#include <linux/slab.h>
#include <linux/aer.h>

#include <linux/ntb.h>
#include <linux/pci.h>
#include <linux/version.h>
#include <asm/io.h>
#include <linux/mutex.h>
#include "../yd_ntb/yd_ntb_api.h"

typedef void (*yd_msg_func_t)(struct pci_dev *pdev, uint8_t *data, uint8_t msg_index, void *cb_arg);
typedef void (*yd_db_func_t)(struct pci_dev *pdev, uint8_t *data, uint8_t db_index, void *cb_arg);
typedef void (*yd_ntf_func_t)(struct pci_dev *pdev, uint8_t *data, size_t size, void *cb_arg);

extern int sudo_ntb_db_set_utd(struct pci_dev *pdev, uint64_t db_utd, uint32_t d_port_index);
extern int sudo_ntb_msg_set_utd(struct pci_dev *pdev, uint64_t msg_utd, uint32_t d_port_index);
extern int sudo_ntb_db_callback_register(struct pci_dev *pdev, yd_db_func_t func, void *arg);
extern int sudo_ntb_msg_callback_register(struct pci_dev *pdev, yd_msg_func_t func, void *arg);
extern int sudo_ntb_msg_callback_unregister(struct pci_dev *pdev);
extern int sudo_ntb_db_callback_unregister(struct pci_dev *pdev);
extern int sudo_ntb_id_set(struct pci_dev *pdev, uint32_t req_id, uint32_t port_index);
extern int sudo_ntb_id_clr(struct pci_dev *pdev, uint32_t req_id, uint32_t port_index);
extern int sudo_ntb_set_cs_port(struct pci_dev *pdev, uint32_t cs_index, uint32_t as_usp);
extern int sudo_ntb_set_src_ntf_port(struct pci_dev *pdev, uint32_t ntf_index, uint32_t d_port_index);
extern int sudo_ntf_set_win(struct pci_dev *pdev, uint32_t win_index, uint32_t d_port_index, uint32_t cs_index);
extern int sudo_ntb_set_req_id(struct pci_dev *pdev, uint32_t ntf_index, uint32_t req_id);
extern int sudo_ntb_get_local_ntf_bus_range(struct pci_dev *pdev);
extern int sudo_ntb_set_local_ntf_bus_range(struct pci_dev *pdev, uint32_t bus_range);
extern int sudo_ntb_set_remote_ntf_bus_range(struct pci_dev *pdev, uint32_t cs_index, uint32_t bus_range);
extern int sudo_ntb_mpmw_win_set(struct pci_dev *pdev, dma_addr_t win_utd, dma_addr_t win_limit, uint32_t d_port_index, uint32_t cs_index);
extern int sudo_ntb_spmw_mpsw_win_set(struct pci_dev *pdev, dma_addr_t win_utd, dma_addr_t win_limit, dma_addr_t win_td, uint32_t d_port_index);
extern int sudo_ntb_win_clr(struct pci_dev *pdev, dma_addr_t win_utd);
extern int sudo_ntb_get_partition_id(struct pci_dev *pdev);

#define DM_CNT 16
uint64_t g_db_base_addrs[DM_CNT];
uint64_t g_msg_base_addrs[DM_CNT];


#include <linux/moduleparam.h>


static ulong g_host_reqid = 0;
module_param(g_host_reqid, ulong, 0644);
MODULE_PARM_DESC(g_host_reqid, "Host request ID for test");


static ulong g_ep_reqid = 0;
module_param(g_ep_reqid, ulong, 0644);
MODULE_PARM_DESC(g_ep_reqid, "Endpoint request ID for test");

static ulong g_host_win_td = 0;
module_param(g_host_win_td, ulong, 0644);
MODULE_PARM_DESC(g_host_win_td, "Window TD address for test");

static ulong g_ep_win_td = 0;
module_param(g_ep_win_td, ulong, 0644);
MODULE_PARM_DESC(g_ep_win_td, "Window TD address for test");

static ulong g_d_port_index = 0;
module_param(g_d_port_index, ulong, 0644);
MODULE_PARM_DESC(g_d_port_index, "Destination port index for test");

static ulong g_cs_index1 = 0;
module_param(g_cs_index1, ulong, 0644);
MODULE_PARM_DESC(g_cs_index1, "crosslink port index for test");

static ulong g_cs_index2 = 0;
module_param(g_cs_index2, ulong, 0644);
MODULE_PARM_DESC(g_cs_index2, "crosslink port index for test");

static ulong g_src_ntf_index = 0;
module_param(g_src_ntf_index, ulong, 0644);
MODULE_PARM_DESC(g_src_ntf_index, "Source notification index for test");




#define NTB_VENDOR_ID 0x1b21
#define NTB_DEVICE_ID 0x1443
struct yd_packet {
    uint32_t cmd;
    uint32_t data[4];
    uint32_t ret;
};

static struct pci_dev *test_get_ntb_pdev(void)
{
    struct pci_dev *pdev = NULL;
    pdev = pci_get_device(NTB_VENDOR_ID, NTB_DEVICE_ID, NULL);
    if(!pdev)
    {
        printk("get ntb pdev err\n");
        return NULL;
    }
    return pdev;
}

static void yd_db_callback(struct pci_dev *pdev, uint8_t *data, uint8_t db_index, void *cb_arg)
{
    printk("yd_db_callback: pdev=%p, db_index=%u, data=%p, cb_arg=%p\n", pdev, db_index, data, cb_arg);
}

static void yd_msg_callback(struct pci_dev *pdev, uint8_t *data, uint8_t msg_index, void *cb_arg)
{
    printk("yd_msg_callback: pdev=%p, msg_index=%u, data=%p, cb_arg=%p\n", pdev, msg_index, data, cb_arg);
}


/*有dma的话可以一次8dw的msg，没有的话靠cpu只能一次一个dw*/
static int test_send_msg(uint64_t msg_utd, uint32_t *data, size_t data_len)
{
    if (!data || data_len == 0) {
        printk("test_send_msg: invalid argument\n");
        return -EINVAL;
    }

    void __iomem *msg_addr = ioremap(msg_utd, data_len * sizeof(uint32_t));
    if (!msg_addr) {
        printk("test_send_msg: ioremap failed\n");
        return -EIO;
    }

    size_t i;
    /*TODO:use dma*/
    for (i = 0; i < data_len; i++) {
        iowrite32(data[i], msg_addr + i * sizeof(uint32_t));
    }

    printk("test_send_msg: wrote %zu words to msg_utd 0x%llx\n", data_len, (unsigned long long)msg_utd);

    iounmap(msg_addr);
    return 0;
}

static int test_send_doorbell(uint64_t db_utd, uint32_t value)
{
    if (!db_utd) {
        printk("test_send_doorbell: invalid argument\n");
        return -EINVAL;
    }

    void __iomem *db_addr = ioremap(db_utd, sizeof(uint32_t));
    if (!db_addr) {
        printk("test_send_doorbell: ioremap failed\n");
        return -EIO;
    }

    /* 写入doorbell值 */
    iowrite32(value, db_addr);

    printk("test_send_doorbell: wrote 0x%x to db_utd 0x%llx\n", value, (unsigned long long)db_utd);

    iounmap(db_addr);
    return 0;
}
static int test_send_win(uint64_t win_utd, uint32_t *data, size_t data_len)
{
    if (!data || data_len == 0 || !win_utd) {
        printk("test_send_win: invalid argument\n");
        return -EINVAL;
    }

    void __iomem *win_addr = ioremap(win_utd, data_len * sizeof(uint32_t));
    if (!win_addr) {
        printk("test_send_win: ioremap failed\n");
        return -EIO;
    }

    size_t i;
    for (i = 0; i < data_len; i++) {
        iowrite32(data[i], win_addr + i * sizeof(uint32_t));
    }

    printk("test_send_win: wrote %zu words to win_utd 0x%llx\n", data_len, (unsigned long long)win_utd);

    iounmap(win_addr);
    return 0;
}


/*
DRIVER_CV_01	单switch多partition db测试
DRIVER_CV_02	单switch多partition msg测试
DRIVER_CV_03	单switch多partition win测试
DRIVER_CV_04	多swtich单partition db测试
DRIVER_CV_05	多switch单partition msg测试
DRIVER_CV_06	多switch单partition win测试
DRIVER_CV_07	多swtich多partition db测试
DRIVER_CV_08	多switch多partition msg测试
DRIVER_CV_09	多switch多partition win测试
DRIVER_CV_10	多swtich多partition db测试（三switch）
DRIVER_CV_11	多switch多partition msg测试（三switch）
DRIVER_CV_12	多switch多partition win测试（三switch）
*/
/* DRIVER_CV_01: 单switch多partition db测试 */

#define TEST_DB_MIN_SIZE    0b100
#define TEST_MSG_MIN_SIZE   4 * 8
static void driver_cv_01_db_test(struct pci_dev *pdev)
{
    printk("DRIVER_CV_01: 单switch多partition db测试\n");
    // 实现 db 测试逻辑
    resource_size_t bar_start;
    struct pci_dev *pdev_ntb = pdev;

    bar_start = pci_resource_start(pdev_ntb, 2);
    if (!bar_start) {
        printk("Failed to get BAR2 base address\n");
    } else {
        printk("NTB BAR2 base address: 0x%llx\n", (unsigned long long)bar_start);
    }
    int i;
    for (i = 0; i < DM_CNT; i++)
    {
        g_db_base_addrs[i] = bar_start + i * TEST_DB_MIN_SIZE;
        sudo_ntb_db_set_utd(pdev, g_db_base_addrs[i], g_d_port_index);
    }
    
}

/* DRIVER_CV_02: 单switch多partition msg测试 */
static void driver_cv_02_msg_test(struct pci_dev *pdev)
{
    printk("DRIVER_CV_02: 单switch多partition msg测试\n");
    // 实现 msg 测试逻辑
    resource_size_t bar_start;
    struct pci_dev *pdev_ntb = pdev;

    bar_start = pci_resource_start(pdev_ntb, 2);
    if (!bar_start) {
        printk("Failed to get BAR2 base address\n");
    } else {
        printk("NTB BAR2 base address: 0x%llx\n", (unsigned long long)bar_start);
    }
    int i;
 
     for (i = 0; i < DM_CNT; i++)
    {
        g_msg_base_addrs[i] = bar_start + i * TEST_MSG_MIN_SIZE;
        sudo_ntb_msg_set_utd(pdev, g_msg_base_addrs[i], g_d_port_index);
    }
}

/* DRIVER_CV_03: 单switch多partition win测试 */
static void driver_cv_03_win_test(struct pci_dev *pdev)
{
    printk("DRIVER_CV_03: 单switch多partition win测试\n");
    // 实现 win 测试逻辑
    resource_size_t bar_start;
    struct pci_dev *pdev_ntb = pdev;
    uint32_t usp_ntf_index, remote_usp_ntf_index;

    
    sudo_ntb_set_src_ntf_port(pdev, g_src_ntf_index, g_d_port_index);
    sudo_ntb_set_src_ntf_port(pdev, usp_ntf_index, g_d_port_index);

    bar_start = pci_resource_start(pdev_ntb, 2);
    if (!bar_start) {
        printk("Failed to get BAR2 base address\n");
    } else {
        printk("NTB BAR2 base address: 0x%llx\n", (unsigned long long)bar_start);
    }
    sudo_ntb_spmw_mpsw_win_set(pdev, bar_start, bar_start + 0x200000, g_host_win_td, remote_usp_ntf_index);


    sudo_ntb_spmw_mpsw_win_set(pdev, bar_start + 0x500000, bar_start + 0x700000, g_ep_win_td, g_d_port_index);

    sudo_ntb_set_req_id(pdev, g_src_ntf_index, g_ep_reqid);
    sudo_ntb_set_req_id(pdev, usp_ntf_index, g_host_reqid);

    printk("Set win: win1 [0x%llx - 0x%llx],  win2 [0x%llx - 0x%llx]\n",
           (unsigned long long)bar_start,
           (unsigned long long)(bar_start + 0x200000),
           (unsigned long long)(bar_start + 0x500000),
           (unsigned long long)(bar_start + 0x700000));
}

/* DRIVER_CV_04: 多switch单partition db测试 */
static void driver_cv_04_db_test(struct pci_dev *pdev)
{
    printk("DRIVER_CV_04: 多switch单partition db测试\n");
    // 实现 db 测试逻辑
    printk("DRIVER_CV_01: 单switch多partition db测试\n");
    // 实现 db 测试逻辑
    resource_size_t bar_start;
    struct pci_dev *pdev_ntb = pdev;

    bar_start = pci_resource_start(pdev_ntb, 2);
    if (!bar_start) {
        printk("Failed to get BAR2 base address\n");
    } else {
        printk("NTB BAR2 base address: 0x%llx\n", (unsigned long long)bar_start);
    }
    int i;
    for (i = 0; i < DM_CNT; i++)
    {
        g_db_base_addrs[i] = bar_start + i * TEST_DB_MIN_SIZE;
        sudo_ntb_db_set_utd(pdev, g_db_base_addrs[i], g_cs_index1);
    }
}

/* DRIVER_CV_05: 多switch单partition msg测试 */
static void driver_cv_05_msg_test(struct pci_dev *pdev)
{
    printk("DRIVER_CV_05: 多switch单partition msg测试\n");
    // 实现 msg 测试逻辑
    printk("DRIVER_CV_02: 单switch多partition msg测试\n");
    // 实现 msg 测试逻辑
    resource_size_t bar_start;
    struct pci_dev *pdev_ntb = pdev;

    bar_start = pci_resource_start(pdev_ntb, 2);
    if (!bar_start) {
        printk("Failed to get BAR2 base address\n");
    } else {
        printk("NTB BAR2 base address: 0x%llx\n", (unsigned long long)bar_start);
    }
    int i;
 
     for (i = 0; i < DM_CNT; i++)
    {
        g_msg_base_addrs[i] = bar_start + i * TEST_MSG_MIN_SIZE;
        sudo_ntb_msg_set_utd(pdev, g_msg_base_addrs[i], g_cs_index1);
    }
}

/* DRIVER_CV_06: 多switch单partition win测试 */
static void driver_cv_06_win_test(struct pci_dev *pdev)
{
    printk("DRIVER_CV_06: 多switch单partition win测试\n");
    // 实现 win 测试逻辑

    // 实现 win 测试逻辑
    resource_size_t bar_start;
    struct pci_dev *pdev_ntb = pdev;
    uint32_t usp_ntf_index, remote_usp_ntf_index;

    
    sudo_ntb_set_src_ntf_port(pdev, g_src_ntf_index, g_cs_index1);
    sudo_ntb_set_src_ntf_port(pdev, usp_ntf_index, g_cs_index1);

    bar_start = pci_resource_start(pdev_ntb, 2);
    if (!bar_start) {
        printk("Failed to get BAR2 base address\n");
    } else {
        printk("NTB BAR2 base address: 0x%llx\n", (unsigned long long)bar_start);
    }

    sudo_ntb_set_remote_ntf_bus_range(pdev, g_cs_index1, 0xef);
    sudo_ntb_spmw_mpsw_win_set(pdev, bar_start, bar_start + 0x200000, g_host_win_td, g_cs_index1);
    

    sudo_ntb_spmw_mpsw_win_set(pdev, bar_start + 0x500000, bar_start + 0x700000, g_ep_win_td, g_cs_index1);

    sudo_ntb_set_req_id(pdev, g_src_ntf_index, g_ep_reqid);
    sudo_ntb_set_req_id(pdev, usp_ntf_index, g_host_reqid);

    printk("Set win: win1 [0x%llx - 0x%llx],  win2 [0x%llx - 0x%llx]\n",
           (unsigned long long)bar_start,
           (unsigned long long)(bar_start + 0x200000),
           (unsigned long long)(bar_start + 0x500000),
           (unsigned long long)(bar_start + 0x700000));
}

/* DRIVER_CV_07: 多switch多partition db测试 */
static void driver_cv_07_db_test(struct pci_dev *pdev)
{
    printk("DRIVER_CV_07: 多switch多partition db测试\n");
    // 实现 db 测试逻辑
    resource_size_t bar_start;
    struct pci_dev *pdev_ntb = pdev;

    bar_start = pci_resource_start(pdev_ntb, 2);
    if (!bar_start) {
        printk("Failed to get BAR2 base address\n");
    } else {
        printk("NTB BAR2 base address: 0x%llx\n", (unsigned long long)bar_start);
    }
    int i, j;
     i = 0;
    for (j = 0; j < 4; j++)
    {
        g_db_base_addrs[i] = bar_start + j * TEST_DB_MIN_SIZE;
        sudo_ntb_db_set_utd(pdev, g_db_base_addrs[i], g_cs_index1);
        i++;
    }

    for(j = 0; j < 4; j++)
    {
        g_db_base_addrs[i] = bar_start + i * TEST_DB_MIN_SIZE;
        sudo_ntb_db_set_utd(pdev, g_db_base_addrs[i], g_cs_index2);
        i++;
    }
}

/* DRIVER_CV_08: 多switch多partition msg测试 */
static void driver_cv_08_msg_test(struct pci_dev *pdev)
{
    printk("DRIVER_CV_08: 多switch多partition msg测试\n");
    // 实现 msg 测试逻辑

    printk("DRIVER_CV_07: 多switch多partition db测试\n");
    // 实现 db 测试逻辑
    resource_size_t bar_start;
    struct pci_dev *pdev_ntb = pdev;

    bar_start = pci_resource_start(pdev_ntb, 2);
    if (!bar_start) {
        printk("Failed to get BAR2 base address\n");
    } else {
        printk("NTB BAR2 base address: 0x%llx\n", (unsigned long long)bar_start);
    }
    int i, j;
     i = 0;
    for (j = 0; j < 4; j++)
    {
        g_db_base_addrs[i] = bar_start + j * TEST_DB_MIN_SIZE;
        sudo_ntb_msg_set_utd(pdev, g_db_base_addrs[i], g_cs_index1);
        i++;
    }

    for(j = 0; j < 4; j++)
    {
        g_db_base_addrs[i] = bar_start + i * TEST_DB_MIN_SIZE;
        sudo_ntb_msg_set_utd(pdev, g_db_base_addrs[i], g_cs_index2);
        i++;
    }
}

/* DRIVER_CV_09: 多switch多partition win测试 */
static void driver_cv_09_win_test(struct pci_dev *pdev)
{
    printk("DRIVER_CV_09: 多switch多partition win测试\n");
    // 实现 win 测试逻辑
    resource_size_t bar_start;
    struct pci_dev *pdev_ntb = pdev;
    uint32_t usp_ntf_index, remote_usp_ntf_index;

    
    sudo_ntb_set_src_ntf_port(pdev, g_src_ntf_index, g_cs_index1);
    sudo_ntb_set_src_ntf_port(pdev, usp_ntf_index, g_cs_index1);

    bar_start = pci_resource_start(pdev_ntb, 2);
    if (!bar_start) {
        printk("Failed to get BAR2 base address\n");
    } else {
        printk("NTB BAR2 base address: 0x%llx\n", (unsigned long long)bar_start);
    }

    sudo_ntb_mpmw_win_set(pdev, bar_start + 0x200000, bar_start + 0x400000, g_d_port_index, g_cs_index1);
    sudo_ntb_mpmw_win_set(pdev, bar_start + 0x500000, bar_start + 0x700000, remote_usp_ntf_index, g_cs_index1);


    sudo_ntb_set_req_id(pdev, g_src_ntf_index, g_ep_reqid);
    sudo_ntb_set_req_id(pdev, usp_ntf_index, g_host_reqid);

    sudo_ntb_set_remote_ntf_bus_range(pdev, g_cs_index1, 0xef);

    printk("Set win: win1 [0x%llx - 0x%llx],  win2 [0x%llx - 0x%llx]\n",
           (unsigned long long)bar_start,
           (unsigned long long)(bar_start + 0x200000),
           (unsigned long long)(bar_start + 0x500000),
           (unsigned long long)(bar_start + 0x700000));
}
static int ntb_dev_open(struct inode *inode, struct file *filp)
{
	
	return 0;
}

static int ntb_dev_release(struct inode *inode, struct file *filp)
{
	

	return 0;
}
/*cmd-param....*/
/*
    0-sudo_ntb_db_set_utd
    1-sudo_ntb_msg_set_utd
    2-sudo_ntb_db_callback_register
    3-sudo_ntb_msg_callback_register
    4-sudo_ntb_msg_callback_unregister
    5-sudo_ntb_db_callback_unregister
    6-sudo_ntb_id_set
    7-sudo_ntb_id_clr
    8-sudo_ntb_set_cs_port
    9-sudo_ntb_set_src_ntf_port
    10-sudo_ntf_set_win
    11-sudo_ntb_set_req_id
    12-sudo_ntb_get_local_ntf_bus_range
    13-sudo_ntb_set_local_ntf_bus_range
    14-sudo_ntb_set_remote_ntf_bus_range
    15-sudo_ntb_mpmw_win_set
    16-sudo_ntb_spmw_mpsw_win_set
    17-sudo_ntb_win_clr
    18-sudo_ntb_get_partition_id
*/
typedef enum {
    CMD_SET_DB_UTD = 0,
    CMD_SET_MSG_UTD,
    CMD_REGISTER_DB_CB,
    CMD_REGISTER_MSG_CB,
    CMD_UNREGISTER_MSG_CB,
    CMD_UNREGISTER_DB_CB,
    CMD_ID_SET,
    CMD_ID_CLR,
    CMD_SET_CS_PORT,
    CMD_SET_SRC_NTF_PORT,
    CMD_SET_WIN,
    CMD_SET_REQ_ID,
    CMD_GET_LOCAL_NTF_BUS_RANGE,
    CMD_SET_LOCAL_NTF_BUS_RANGE,
    CMD_SET_REMOTE_NTF_BUS_RANGE,
    CMD_MPMW_WIN_SET,
    CMD_SPMW_MPSW_WIN_SET,
    CMD_WIN_CLR,
    CMD_GET_PARTITION_ID
} test_cmd_t;
static ssize_t ntb_dev_write(struct file *filp, const char __user *data,
				   size_t size, loff_t *off)
{
    char buf[512];
    uint64_t cmd, param1, param2, param3, param4;
    if(copy_from_user(buf, data, size))
    {
	
    }
    sscanf(buf, "%llu-%llu-%llu-%llu-%llu", &cmd, &param1, &param2, &param3, &param4);
    printk("cmd=%llu, param1=%llu, param2=%llu, param3=%llu, param4=%llu", cmd, param1, param2, param3, param4);
     struct pci_dev *pdev = test_get_ntb_pdev();
    switch(cmd)
    {
        case CMD_SET_DB_UTD:
            sudo_ntb_db_set_utd(pdev, param1, param2);
            break;
        case CMD_SET_MSG_UTD:
            sudo_ntb_msg_set_utd(pdev, param1, param2);
            break;
        case CMD_REGISTER_DB_CB:
            sudo_ntb_db_callback_register(pdev, yd_db_callback, NULL);
            break;
        case CMD_REGISTER_MSG_CB:
            sudo_ntb_msg_callback_register(pdev, yd_msg_callback, NULL);
            break;
        case CMD_UNREGISTER_MSG_CB:
            sudo_ntb_msg_callback_unregister(pdev);
            break;
        case CMD_UNREGISTER_DB_CB:
            sudo_ntb_db_callback_unregister(pdev);
            break;
        case CMD_ID_SET:
            sudo_ntb_id_set(pdev, param1, param2);
            break;
        case CMD_ID_CLR:
            sudo_ntb_id_clr(pdev, param1, param2);
            break;
        case CMD_SET_CS_PORT:
            sudo_ntb_set_cs_port(pdev, param1, param2);
            break;
        case CMD_SET_SRC_NTF_PORT:
            sudo_ntb_set_src_ntf_port(pdev, param1, param2);
            break;
        case CMD_SET_WIN:
            sudo_ntf_set_win(pdev, param1, param2, param3);
            break;
        case CMD_SET_REQ_ID:
            sudo_ntb_set_req_id(pdev, param1, param2);
            break;
        case CMD_GET_LOCAL_NTF_BUS_RANGE:
            sudo_ntb_get_local_ntf_bus_range(pdev);
            break;
        case CMD_SET_LOCAL_NTF_BUS_RANGE:
            sudo_ntb_set_local_ntf_bus_range(pdev, param1);
            break;
        case CMD_SET_REMOTE_NTF_BUS_RANGE:
            sudo_ntb_set_remote_ntf_bus_range(pdev, param1, param2);
            break;
        case CMD_MPMW_WIN_SET:
            sudo_ntb_mpmw_win_set(pdev, param1, param2, param3, param4);
            break;
        case CMD_SPMW_MPSW_WIN_SET:
            sudo_ntb_spmw_mpsw_win_set(pdev, param1, param2, param3, param4);
            break;
        case CMD_WIN_CLR:
            sudo_ntb_win_clr(pdev, param1);
            break;
        case CMD_GET_PARTITION_ID:
            sudo_ntb_get_partition_id(pdev);
            break;
        default:
            printk("Invalid command\n");
            break;
    }
   
    return size;
}


#include <linux/device.h>

static const struct file_operations ntb_fops = {
	.owner = THIS_MODULE,
	.open = ntb_dev_open,
	.release = ntb_dev_release,
	.write = ntb_dev_write,
};


#define CHRDEVBASE_MAJOR	200

static struct class *ntb_class;
static void ntb_cdev_init(void)
{
    register_chrdev(CHRDEVBASE_MAJOR,"ntb_test",&ntb_fops);
#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 0, 0)
    ntb_class = class_create("ntb_class");
#else
    
    ntb_class = class_create(THIS_MODULE, "ntb_class");
#endif
 
	device_create(ntb_class, NULL, MKDEV(CHRDEVBASE_MAJOR,0), NULL, "ntb");


}


static void ntb_cdev_exit(void)
{
    device_destroy(ntb_class, MKDEV(CHRDEVBASE_MAJOR, 0));
	class_destroy(ntb_class);
}






static int __init test_init(void)
{
    printk("test init\n");
    ntb_cdev_init();
    // sudo_ntb_set_local_ntf_bus_range(pdev, 0xef);
    // sudo_ntb_msg_callback_register(pdev, test_msg_callback, NULL);
    // sudo_ntb_db_callback_register(pdev, test_db_callback, NULL);
    
   
    /*switch内 mpsw: mulite partition single switch*/
    /*多switch单partition spmw: single partition multi switch*/
    /*多switch多partition mpmw: multi partition multi switch*/
    return 0;
}

static void __exit test_exit(void)
{
    ntb_cdev_exit();
    printk("test exit\n");   
}

module_init(test_init);
module_exit(test_exit);
MODULE_LICENSE("GPL");



