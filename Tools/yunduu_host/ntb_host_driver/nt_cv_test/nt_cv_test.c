#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>

#include "nt_cv_test.h"
#include "../yd_ntb/yd_ntb_api.h"
#include "../yd_ntb/yd_ntb_common.h"

#define USE_WORKQUEUE   0

#define MAX_CASE_NUM    256
#define MAX_PARA_NUM    8

extern int sudo_ntb_get_partition_id(struct pci_dev *pdev);


MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("NTB/NTF CV test module");


static int case_id = 1;
static int switch_id = 0;
static int partition_id = 0;
static int test_times = 1;
static int case_list[MAX_CASE_NUM];
static int case_count;
static int para_list[MAX_PARA_NUM];
static int para_count;
static bool show_report = true;
static bool run_test = false;
static bool run_nt_config = false;
static bool idmap_disable = false;

module_param(case_id, int, 0644);
MODULE_PARM_DESC(case_id, "case id (1-157)");

module_param(switch_id, int, 0644);
MODULE_PARM_DESC(switch_id, "switch id");

module_param(partition_id, int, 0644);
MODULE_PARM_DESC(partition_id, "partition id");

module_param(test_times, int, 0644);
MODULE_PARM_DESC(test_times, "the number of times these test cases are executed");

module_param_array(case_list, int, &case_count, 0644);
MODULE_PARM_DESC(case_list, "case id list to test");

module_param_array(para_list, int, &para_count, 0644);
MODULE_PARM_DESC(para_list, "parameter list of case");

module_param(show_report, bool, 0644);
MODULE_PARM_DESC(show_report, "show the all test report");

static int run_test_set(const char *val, const struct kernel_param *kp);
static int run_test_get(char *val, const struct kernel_param *kp);
static const struct kernel_param_ops test_ops = {
	.set = run_test_set,
	.get = run_test_get,
};
module_param_cb(run_test, &test_ops, &run_test, 0644);
MODULE_PARM_DESC(run_test, "run case test");

static int run_nt_config_set(const char *val, const struct kernel_param *kp);
static int run_nt_config_get(char *val, const struct kernel_param *kp);
static const struct kernel_param_ops run_nt_config_ops = {
	.set = run_nt_config_set,
	.get = run_nt_config_get,
};
module_param_cb(run_nt_config, &run_nt_config_ops, &run_nt_config, 0644);
MODULE_PARM_DESC(run_nt_config, "run nt config");

static int idmap_disable_set(const char *val, const struct kernel_param *kp);
static int idmap_disable_get(char *val, const struct kernel_param *kp);
static const struct kernel_param_ops idmap_disable_ops = {
	.set = idmap_disable_set,
	.get = idmap_disable_get,
};
module_param_cb(idmap_disable, &idmap_disable_ops, &idmap_disable, 0644);
MODULE_PARM_DESC(idmap_disable, "idmap disable");

#define NTB_DSP_VENDOR_ID       0x205e
#define NTB_DSP_DEVICE_ID       0x5144

#define NTB_EP_VENDOR_ID        0x205e
#define NTB_EP_DEVICE_ID        0x0010

#define NT_CV_RSVINT_ADDR_OFF   0x8100
#define NT_CV_TIMEOUT           500000

#define MAX_PORT                36
#define MAX_PARTITION           8
#define PORT_ADDR_SIZE          0x8000000
#define WIN_SIZE                0x7f00000
#define CROSSLINK_OFFSET        0x40000000
#define CROSSLINK_WIN_SIZE      0x3f000000
#define DOORBELL_OFFSET         0x70000000
#define NTMSG_OFFSET            0x71000000
#define RSVINT_OFFSET           0x72000000
#define NTMSG_SIZE              0x100

/* NT config for a switch */
typedef struct nt_config {
        uint8_t port_num;
        uint8_t ntf_bus_start;
        uint8_t main_partition;
        uint8_t role[MAX_PORT];
        uint8_t cs_conn_sw[MAX_PORT];
        uint16_t cs_rb[MAX_PORT];        /* remote bus range */
        uint8_t ntf_index[MAX_PORT];
        uint8_t partition[MAX_PORT];
        uint16_t req_id[MAX_PORT];
        uint64_t utd_base[MAX_PORT];
        uint64_t ntmsg_base[MAX_PORT];
        uint64_t db_base[MAX_PORT];
        uint64_t td_base[MAX_PORT];
} nt_config_t;

typedef struct nt_win {
        uint64_t utd_base;
        uint64_t td_base;
        uint64_t size;
        uint32_t src_port;      /* -1 represents all the ports of the current partition */
        uint32_t dst_port;
} nt_win_t;

/* port role */
typedef enum {
        PORT_ROLE_DSP,
        PORT_ROLE_USP,
        PORT_ROLE_CS_DSP,
        PORT_ROLE_CS_USP,
} port_role_e;

static int run_nt_cv_test_case_1(void *para);
static int run_nt_cv_test_case_2(void *para);
static int run_nt_cv_test_case_3(void *para);
static int run_nt_cv_test_case_4(void *para);
static int run_nt_cv_test_case_8(void *para);
static int run_nt_cv_test_case_10(void *para);
static int run_nt_cv_test_case_11(void *para);
static int run_nt_cv_test_case_12(void *para);
static int run_nt_cv_test_case_13(void *para);
static int run_nt_cv_test_case_14(void *para);
static int run_nt_cv_test_case_15(void *para);
static int run_nt_cv_test_case_32(void *para);
static int run_nt_cv_test_case_33(void *para);
static int run_nt_cv_test_case_34(void *para);
static int run_nt_cv_test_case_35(void *para);
static int run_nt_cv_test_case_36(void *para);
static int run_nt_cv_test_case_37(void *para);
static int run_nt_cv_test_case_38(void *para);
static int run_nt_cv_test_case_39(void *para);
static int run_nt_cv_test_case_40(void *para);
static int run_nt_cv_test_case_41(void *para);
static int run_nt_cv_test_case_42(void *para);
static int run_nt_cv_test_case_43(void *para);
static int run_nt_cv_test_case_44(void *para);
static int run_nt_cv_test_case_45(void *para);
static int run_nt_cv_test_case_46(void *para);
static int run_nt_cv_test_case_48(void *para);
static int run_nt_cv_test_case_49(void *para);
static int run_nt_cv_test_case_51(void *para);
static int run_nt_cv_test_case_53(void *para);
static int run_nt_cv_test_case_54(void *para);
static int run_nt_cv_test_case_55(void *para);
static int run_nt_cv_test_case_56(void *para);
static int run_nt_cv_test_case_57(void *para);
static int run_nt_cv_test_case_58(void *para);
static int run_nt_cv_test_case_59(void *para);
static int run_nt_cv_test_case_60(void *para);
static int run_nt_cv_test_case_61(void *para);
static int run_nt_cv_test_case_62(void *para);
static int run_nt_cv_test_case_63(void *para);
static int run_nt_cv_test_case_64(void *para);
static int run_nt_cv_test_case_65(void *para);
static int run_nt_cv_test_case_66(void *para);
static int run_nt_cv_test_case_67(void *para);
static int run_nt_cv_test_case_68(void *para);
static int run_nt_cv_test_case_69(void *para);
static int run_nt_cv_test_case_70(void *para);
static int run_nt_cv_test_case_72(void *para);
static int run_nt_cv_test_case_74(void *para);
static int run_nt_cv_test_case_75(void *para);
static int run_nt_cv_test_case_78(void *para);
static int run_nt_cv_test_case_79(void *para);
static int run_nt_cv_test_case_80(void *para);
static int run_nt_cv_test_case_81(void *para);
static int run_nt_cv_test_case_82(void *para);
static int run_nt_cv_test_case_83(void *para);
static int run_nt_cv_test_case_85(void *para);
static int run_nt_cv_test_case_88(void *para);
static int run_nt_cv_test_case_91(void *para);
static int run_nt_cv_test_case_92(void *para);
static int run_nt_cv_test_case_94(void *para);
static int run_nt_cv_test_case_97(void *para);
static int run_nt_cv_test_case_104(void *para);
static int run_nt_cv_test_case_105(void *para);
static int run_nt_cv_test_case_106(void *para);
static int run_nt_cv_test_case_107(void *para);
static int run_nt_cv_test_case_112(void *para);
static int run_nt_cv_test_case_116(void *para);
static int run_nt_cv_test_case_117(void *para);
static int run_nt_cv_test_case_118(void *para);
static int run_nt_cv_test_case_119(void *para);
static int run_nt_cv_test_case_120(void *para);
static int run_nt_cv_test_case_125(void *para);
static int run_nt_cv_test_case_126(void *para);
static int run_nt_cv_test_case_127(void *para);
static int run_nt_cv_test_case_128(void *para);
static int run_nt_cv_test_case_129(void *para);
static int run_nt_cv_test_case_131(void *para);
static int run_nt_cv_test_case_136(void *para);
static int run_nt_cv_test_case_138(void *para);
static int run_nt_cv_test_case_139(void *para);
static int run_nt_cv_test_case_144(void *para);
static int run_nt_cv_test_case_145(void *para);
static int run_nt_cv_test_case_152(void *para);
static int run_nt_cv_test_case_153(void *para);
static int run_nt_cv_test_case_155(void *para);
static int run_nt_cv_test_case_158(void *para);
static int run_nt_cv_test_case_159(void *para);
static int run_nt_cv_test_case_160(void *para);



static int set_idmap_disable_1(void *para);
static int set_idmap_disable_0(void *para);

static struct pci_dev *gp_idsp_dev = NULL;
static struct pci_dev *gp_iep_dev = NULL;
static yd_ntb_dev_t *gp_yd_ndev = NULL;
static nt_cv_report_t g_nt_cv_report[MAX_CASE_NUM] = {0};
static bool g_nt_cross_partition_config = false;

static struct work_struct g_nt_cv_work;

static nt_cv_test_case_handler g_nt_cv_test_case[] = {
        NULL,
        [1] = run_nt_cv_test_case_1,
        [2] = run_nt_cv_test_case_2,
        // run_nt_cv_test_case_3,
        // run_nt_cv_test_case_4,
        // [8] = run_nt_cv_test_case_8,
        [10] = run_nt_cv_test_case_10,
        [11] = run_nt_cv_test_case_11,
        [12] = run_nt_cv_test_case_12,
        [13] = run_nt_cv_test_case_13,
        [14] = run_nt_cv_test_case_14,
        [15] = run_nt_cv_test_case_15,
        // [32] = run_nt_cv_test_case_32,
        [33] = run_nt_cv_test_case_33,
        // [34] = run_nt_cv_test_case_34,
        [35] = run_nt_cv_test_case_35,
        // [36] = run_nt_cv_test_case_36,
        // [37] = run_nt_cv_test_case_37,
        // [38] = run_nt_cv_test_case_38,
        [39] = run_nt_cv_test_case_39,
        [40] = run_nt_cv_test_case_40,
        [41] = run_nt_cv_test_case_41,
        // [42] = run_nt_cv_test_case_42,
        // [43] = run_nt_cv_test_case_43,
        [44] = run_nt_cv_test_case_44,
        [45] = run_nt_cv_test_case_45,
        [46] = run_nt_cv_test_case_46,
        [48] = run_nt_cv_test_case_48,
        [49] = run_nt_cv_test_case_49,
        [51] = run_nt_cv_test_case_51,
        [53] = run_nt_cv_test_case_53,        
        [54] = run_nt_cv_test_case_54, 
        [55] = run_nt_cv_test_case_55, 
        [56] = run_nt_cv_test_case_56,
        [57] = run_nt_cv_test_case_57,
        [58] = run_nt_cv_test_case_58,
        [59] = run_nt_cv_test_case_59,
        [60] = run_nt_cv_test_case_60,
        // [61] = run_nt_cv_test_case_61,
        // [62] = run_nt_cv_test_case_62,
        // [63] = run_nt_cv_test_case_63,
        // [64] = run_nt_cv_test_case_64,
        [65] = run_nt_cv_test_case_65,
        [66] = run_nt_cv_test_case_66,
        [67] = run_nt_cv_test_case_67,
        [68] = run_nt_cv_test_case_68,
        [69] = run_nt_cv_test_case_69,
        [70] = run_nt_cv_test_case_70,
        [72] = run_nt_cv_test_case_72,
        [74] = run_nt_cv_test_case_74,
        // [75] = run_nt_cv_test_case_75,
        [78] = run_nt_cv_test_case_78,
        //[79] = run_nt_cv_test_case_79,
        [80] = run_nt_cv_test_case_80,
        //[81] = run_nt_cv_test_case_81,
        //[82] = run_nt_cv_test_case_82,
        [83] = run_nt_cv_test_case_83,
        [85] = run_nt_cv_test_case_85,
        [88] = run_nt_cv_test_case_88,
        [91] = run_nt_cv_test_case_91,
        [92] = run_nt_cv_test_case_92,
        [94] = run_nt_cv_test_case_94,
        [97] = run_nt_cv_test_case_97,
        [104] = run_nt_cv_test_case_104,
        [105] = run_nt_cv_test_case_105,
        [106] = run_nt_cv_test_case_106,
        [107] = run_nt_cv_test_case_107,
        [112] = run_nt_cv_test_case_112,
        [116] = run_nt_cv_test_case_116,
        [117] = run_nt_cv_test_case_117,
        [118] = run_nt_cv_test_case_118,
        [119] = run_nt_cv_test_case_119,
        [120] = run_nt_cv_test_case_120,
        [125] = run_nt_cv_test_case_125,
        [126] = run_nt_cv_test_case_126,
        [127] = run_nt_cv_test_case_127,
        [128] = run_nt_cv_test_case_128,
        [129] = run_nt_cv_test_case_129,
        [131] = run_nt_cv_test_case_131,
        [136] = run_nt_cv_test_case_136,
        [138] = run_nt_cv_test_case_138,
        [139] = run_nt_cv_test_case_139,
        [144] = run_nt_cv_test_case_144,
        [145] = run_nt_cv_test_case_145,
        // [152] = run_nt_cv_test_case_152,
        // [153] = run_nt_cv_test_case_153,
        // [155] = run_nt_cv_test_case_155,
        [158] = run_nt_cv_test_case_158,
        [159] = run_nt_cv_test_case_159,
        [160] = run_nt_cv_test_case_160,
};

#define VDK_FORM_FABRIC_2SW     0
#define VDK_FORM_FABRIC_3SW     1
#define VDK_FORM_FABRIC_4SW     2

#define SWITCH_FORM             VDK_FORM_FABRIC_2SW
#define USE_WIN_SET_EXT_FUNC    0

#if (SWITCH_FORM == VDK_FORM_FABRIC_2SW)
/* NT configurations
 * switch0:
 * partition0:
 * usp: s0p0
 * dsp: s1p0, s2p0
 * partition1:
 * usp: s5p0
 * dsp: s3p0, s4p0
 * partition2:
 * xsp-usp: s6p0
 * 
 * switch1:
 * partition2:
 * xsp-dsp: s1p0
 * partition3:
 * usp: s0p0
 * dsp: s2p0, s3p0
 */
static nt_config_t g_nt_config_sw[2] = {
        {
                .port_num = 7,
                .ntf_bus_start = 0xe0,
                .main_partition = 0,
                .ntf_index = {0, 4, 8, 12, 16, 20, 24},
                .partition = {0, 0, 0, 1, 1, 1, -1},
                .role = {PORT_ROLE_USP, PORT_ROLE_DSP, PORT_ROLE_DSP, PORT_ROLE_DSP, PORT_ROLE_DSP, PORT_ROLE_USP, PORT_ROLE_CS_USP},
                .cs_conn_sw = {-1, -1, -1, -1, -1, -1, 1},
                .cs_rb = {-1, -1, -1, -1, -1, -1, 0xbfa0},
                .req_id = {0x0, 0x300, 0x400, 0x300, 0x400, 0x0},
                .utd_base = {0, PORT_ADDR_SIZE, 2 * PORT_ADDR_SIZE, 3 * PORT_ADDR_SIZE, 4 * PORT_ADDR_SIZE, 5 * PORT_ADDR_SIZE, CROSSLINK_OFFSET},
                .ntmsg_base = {WIN_SIZE, WIN_SIZE, WIN_SIZE, WIN_SIZE, WIN_SIZE, WIN_SIZE, CROSSLINK_WIN_SIZE},
                .db_base = {WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, CROSSLINK_WIN_SIZE + NTMSG_SIZE},
                .td_base = {0x80000000, 0xe0000000, 0xe6000000, 0xe0000000, 0xe6000000, 0x80000000}
        },
        {
                .port_num = 4,
                .ntf_bus_start = 0xa0,
                .main_partition = 2,
                .ntf_index = {0, 4, 8, 12},
                .partition = {2, -1, 2, 2},
                .role = {PORT_ROLE_USP, PORT_ROLE_CS_DSP, PORT_ROLE_DSP, PORT_ROLE_DSP},
                .cs_conn_sw = {-1, 0, -1, -1},
                .cs_rb = {-1, 0xffe0, -1, -1},
                .req_id = {0x0, 0x0, 0x300, 0x400},
                .utd_base = {0, CROSSLINK_OFFSET, PORT_ADDR_SIZE, 2 * PORT_ADDR_SIZE},
                .ntmsg_base = {WIN_SIZE, CROSSLINK_WIN_SIZE, WIN_SIZE, WIN_SIZE},
                .db_base = {WIN_SIZE + NTMSG_SIZE, CROSSLINK_WIN_SIZE + 2 * NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE},
                .td_base = {0x80000000, 0x0, 0xe0000000, 0xe6000000}
        }
};

static nt_win_t g_nt_atu_map[3][10] =
{
        {
                {0x1018000000, 0xe0000000, 0x7f00000, -1, 12},          /* partition0 -> EP3 */
                {0x1020000000, 0xe8000000, 0x7f00000, -1, 16},          /* partition0 -> EP4 */
                {0x1028000000, 0x80000000, 0x7f00000, -1, 20},          /* partition0 -> host1 */
                {0x1030000000, 0x1030000000, 0x7f00000, -1, 24},        /* partition0 -> crosslink (-> host2) */
                {0x1038000000, 0x1038000000, 0x7f00000, -1, 24},        /* partition0 -> crosslink (-> EP5) */
                {0x1040000000, 0x1040000000, 0x7f00000, -1, 24},        /* partition0 -> crosslink (-> EP6) */
                {0x1000000000, 0x80000000, 0x7f00000, 24, 0},           /* (partition2 ->) crosslink -> host0 */
                {0x1008000000, 0xe0000000, 0x7f00000, 24, 4},           /* (partition2 ->) crosslink -> EP1 */
                {0x1010000000, 0xe8000000, 0x7f00000, 24, 8},           /* (partition2 ->) crosslink -> EP2 */
        },
        {
                {0x1000000000, 0x80000000, 0x7f00000, -1, 0},           /* partition1 -> host0 */
                {0x1008000000, 0xe0000000, 0x7f00000, -1, 4},           /* partition1 -> EP1 */
                {0x1010000000, 0xe8000000, 0x7f00000, -1, 8},           /* partition1 -> EP2 */
                {0x1030000000, 0x1030000000, 0x7f00000, -1, 24},        /* partition1 -> crosslink (-> host2) */
                {0x1038000000, 0x1038000000, 0x7f00000, -1, 24},        /* partition1 -> crosslink (-> EP5) */
                {0x1040000000, 0x1040000000, 0x7f00000, -1, 24},        /* partition1 -> crosslink (-> EP6) */
                {0x1018000000, 0xe0000000, 0x7f00000, 24, 12},          /* (partition2 ->) crosslink -> EP3 */
                {0x1020000000, 0xe8000000, 0x7f00000, 24, 16},          /* (partition2 ->) crosslink -> EP4 */
                {0x1028000000, 0x80000000, 0x7f00000, 24, 20},          /* (partition2 ->) crosslink -> host1 */
        },
        {
                {0x1000000000, 0x1000000000, 0x7f00000, -1, 4},         /* partition2 -> crosslink (-> host0) */
                {0x1008000000, 0x1008000000, 0x7f00000, -1, 4},         /* partition2 -> crosslink (-> EP1) */
                {0x1010000000, 0x1010000000, 0x7f00000, -1, 4},         /* partition2 -> crosslink (-> EP2) */
                {0x1018000000, 0x1018000000, 0x7f00000, -1, 4},         /* partition2 -> crosslink (-> EP3) */
                {0x1020000000, 0x1020000000, 0x7f00000, -1, 4},         /* partition2 -> crosslink (-> EP4) */
                {0x1028000000, 0x1028000000, 0x7f00000, -1, 4},         /* partition2 -> crosslink (-> host1) */
                {0x1030000000, 0x80000000, 0x7f00000, 4, 0},            /* (partition0/1 ->) crosslink -> host2 */
                {0x1038000000, 0xe0000000, 0x7f00000, 4, 8},            /* (partition0/1 ->) crosslink -> EP5 */
                {0x1040000000, 0xe8000000, 0x7f00000, 4, 12},           /* (partition0/1 ->) crosslink -> EP6 */
        }
};
#elif (SWITCH_FORM == VDK_FORM_FABRIC_3SW)
static nt_config_t g_nt_config_sw[3] = {
        {
                .port_num = 7,
                .ntf_bus_start = 0xe0,
                .main_partition = 0,
                .ntf_index = {0, 4, 8, 12, 16, 20, 24},
                .partition = {0, 0, 0, 1, 1, 1, -1},
                .role = {PORT_ROLE_USP, PORT_ROLE_DSP, PORT_ROLE_DSP, PORT_ROLE_DSP, PORT_ROLE_DSP, PORT_ROLE_USP, PORT_ROLE_CS_USP},
                .cs_conn_sw = {-1, -1, -1, -1, -1, -1, 1},
                .cs_rb = {-1, -1, -1, -1, -1, -1, 0xdfa0},
                .req_id = {0x0, 0x300, 0x400, 0x300, 0x400, 0x0},
                .ntmsg_base = {WIN_SIZE, WIN_SIZE, WIN_SIZE, WIN_SIZE, WIN_SIZE, WIN_SIZE, CROSSLINK_WIN_SIZE},
                .db_base = {WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, CROSSLINK_WIN_SIZE + NTMSG_SIZE},
        },
        {
                .port_num = 5,
                .ntf_bus_start = 0xc0,
                .main_partition = 2,
                .ntf_index = {0, 4, 8, 12, 16},
                .partition = {2, -1, 2, 2, -1},
                .role = {PORT_ROLE_USP, PORT_ROLE_CS_DSP, PORT_ROLE_DSP, PORT_ROLE_DSP, PORT_ROLE_CS_USP},
                .cs_conn_sw = {-1, 0, -1, -1, 2},
                .cs_rb = {-1, 0xffe0, -1, -1, 0xbfa0},
                .req_id = {0x0, 0x0, 0x300, 0x400, 0x0},
                .ntmsg_base = {WIN_SIZE, CROSSLINK_WIN_SIZE, WIN_SIZE, WIN_SIZE, CROSSLINK_WIN_SIZE},
                .db_base = {WIN_SIZE + NTMSG_SIZE, CROSSLINK_WIN_SIZE + 2 * NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, CROSSLINK_WIN_SIZE + 2 * NTMSG_SIZE},
        },
        {
                .port_num = 4,
                .ntf_bus_start = 0xa0,
                .main_partition = 3,
                .ntf_index = {0, 4, 8, 12},
                .partition = {3, -1, 3, 3},
                .role = {PORT_ROLE_USP, PORT_ROLE_CS_DSP, PORT_ROLE_DSP, PORT_ROLE_DSP},
                .cs_conn_sw = {-1, 1, -1, -1},
                .cs_rb = {-1, 0xffc0, -1, -1},
                .req_id = {0x0, 0x0, 0x300, 0x400},
                .ntmsg_base = {WIN_SIZE, CROSSLINK_WIN_SIZE, WIN_SIZE, WIN_SIZE},
                .db_base = {WIN_SIZE + NTMSG_SIZE, CROSSLINK_WIN_SIZE + 2 * NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE},
        }
};

static nt_win_t g_nt_atu_map[4][32] =
{
        {
                {0x1018000000, 0xe0000000, 0x7f00000, -1, 12},          /* partition0 -> EP3 */
                {0x1020000000, 0xe8000000, 0x7f00000, -1, 16},          /* partition0 -> EP4 */
                {0x1028000000, 0x80000000, 0x7f00000, -1, 20},          /* partition0 -> host1 */
                {0x1030000000, 0x1030000000, 0x7f00000, -1, 24},        /* partition0 -> crosslink (-> host2) */
                {0x1038000000, 0x1038000000, 0x7f00000, -1, 24},        /* partition0 -> crosslink (-> EP5) */
                {0x1040000000, 0x1040000000, 0x7f00000, -1, 24},        /* partition0 -> crosslink (-> EP6) */
                {0x1048000000, 0x1048000000, 0x7f00000, -1, 24},        /* partition0 -> crosslink (-> host3) */
                {0x1050000000, 0x1050000000, 0x7f00000, -1, 24},        /* partition0 -> crosslink (-> EP7) */
                {0x1058000000, 0x1058000000, 0x7f00000, -1, 24},        /* partition0 -> crosslink (-> EP8) */
                {0x1000000000, 0x80000000, 0x7f00000, 24, 0},           /* (partition2/3 ->) crosslink -> host0 */
                {0x1008000000, 0xe0000000, 0x7f00000, 24, 4},           /* (partition2/3 ->) crosslink -> EP1 */
                {0x1010000000, 0xe8000000, 0x7f00000, 24, 8},           /* (partition2/3 ->) crosslink -> EP2 */
        },
        {
                {0x1000000000, 0x80000000, 0x7f00000, -1, 0},           /* partition1 -> host0 */
                {0x1008000000, 0xe0000000, 0x7f00000, -1, 4},           /* partition1 -> EP1 */
                {0x1010000000, 0xe8000000, 0x7f00000, -1, 8},           /* partition1 -> EP2 */
                {0x1030000000, 0x1030000000, 0x7f00000, -1, 24},        /* partition1 -> crosslink (-> host2) */
                {0x1038000000, 0x1038000000, 0x7f00000, -1, 24},        /* partition1 -> crosslink (-> EP5) */
                {0x1040000000, 0x1040000000, 0x7f00000, -1, 24},        /* partition1 -> crosslink (-> EP6) */
                {0x1048000000, 0x1048000000, 0x7f00000, -1, 24},        /* partition1 -> crosslink (-> host3) */
                {0x1050000000, 0x1050000000, 0x7f00000, -1, 24},        /* partition1 -> crosslink (-> EP7) */
                {0x1058000000, 0x1058000000, 0x7f00000, -1, 24},        /* partition1 -> crosslink (-> EP8) */
                {0x1018000000, 0xe0000000, 0x7f00000, 24, 12},          /* (partition2/3 ->) crosslink -> EP3 */
                {0x1020000000, 0xe8000000, 0x7f00000, 24, 16},          /* (partition2/3 ->) crosslink -> EP4 */
                {0x1028000000, 0x80000000, 0x7f00000, 24, 20},          /* (partition2/3 ->) crosslink -> host1 */
        },
        {
                {0x1000000000, 0x1000000000, 0x7f00000, -1, 4},         /* partition2 -> crosslink (-> host0) */
                {0x1008000000, 0x1008000000, 0x7f00000, -1, 4},         /* partition2 -> crosslink (-> EP1) */
                {0x1010000000, 0x1010000000, 0x7f00000, -1, 4},         /* partition2 -> crosslink (-> EP2) */
                {0x1018000000, 0x1018000000, 0x7f00000, -1, 4},         /* partition2 -> crosslink (-> EP3) */
                {0x1020000000, 0x1020000000, 0x7f00000, -1, 4},         /* partition2 -> crosslink (-> EP4) */
                {0x1028000000, 0x1028000000, 0x7f00000, -1, 4},         /* partition2 -> crosslink (-> host1) */
                {0x1048000000, 0x1048000000, 0x7f00000, -1, 16},        /* partition2 -> crosslink (-> host3) */
                {0x1050000000, 0x1050000000, 0x7f00000, -1, 16},        /* partition2 -> crosslink (-> EP7) */
                {0x1058000000, 0x1058000000, 0x7f00000, -1, 16},        /* partition2 -> crosslink (-> EP8) */
                {0x1048000000, 0x1048000000, 0x7f00000, 4, 16},         /* (partition0/1 ->) crosslink -> crosslink (-> host3) */
                {0x1050000000, 0x1050000000, 0x7f00000, 4, 16},         /* (partition0/1 ->) crosslink -> crosslink (-> EP7) */
                {0x1058000000, 0x1058000000, 0x7f00000, 4, 16},         /* (partition0/1 ->) crosslink -> crosslink (-> EP8) */
                {0x1000000000, 0x1000000000, 0x7f00000, 16, 4},         /* (partition3 ->) crosslink -> crosslink (-> host0) */
                {0x1008000000, 0x1008000000, 0x7f00000, 16, 4},         /* (partition3 ->) crosslink -> crosslink (-> EP1) */
                {0x1010000000, 0x1010000000, 0x7f00000, 16, 4},         /* (partition3 ->) crosslink -> crosslink (-> EP2) */
                {0x1018000000, 0x1018000000, 0x7f00000, 16, 4},         /* (partition3 ->) crosslink -> crosslink (-> EP3) */
                {0x1020000000, 0x1020000000, 0x7f00000, 16, 4},         /* (partition3 ->) crosslink -> crosslink (-> EP4) */
                {0x1028000000, 0x1028000000, 0x7f00000, 16, 4},         /* (partition3 ->) crosslink -> crosslink (-> host1) */
                {0x1030000000, 0x80000000, 0x7f00000, 4, 0},            /* (partition0/1 ->) crosslink -> host2 */
                {0x1038000000, 0xe0000000, 0x7f00000, 4, 8},            /* (partition0/1 ->) crosslink -> EP5 */
                {0x1040000000, 0xe8000000, 0x7f00000, 4, 12},           /* (partition0/1 ->) crosslink -> EP6 */
                {0x1030000000, 0x80000000, 0x7f00000, 16, 0},           /* (partition3 ->) crosslink -> host2 */
                {0x1038000000, 0xe0000000, 0x7f00000, 16, 8},           /* (partition3 ->) crosslink -> EP5 */
                {0x1040000000, 0xe8000000, 0x7f00000, 16, 12},          /* (partition3 ->) crosslink -> EP6 */
        },
        {
                {0x1000000000, 0x1000000000, 0x7f00000, -1, 4},         /* partition3 -> crosslink (-> host0) */
                {0x1008000000, 0x1008000000, 0x7f00000, -1, 4},         /* partition3 -> crosslink (-> EP1) */
                {0x1010000000, 0x1010000000, 0x7f00000, -1, 4},         /* partition3 -> crosslink (-> EP2) */
                {0x1018000000, 0x1018000000, 0x7f00000, -1, 4},         /* partition3 -> crosslink (-> EP3) */
                {0x1020000000, 0x1020000000, 0x7f00000, -1, 4},         /* partition3 -> crosslink (-> EP4) */
                {0x1028000000, 0x1028000000, 0x7f00000, -1, 4},         /* partition3 -> crosslink (-> host1) */
                {0x1030000000, 0x1030000000, 0x7f00000, -1, 4},         /* partition3 -> crosslink (-> host2) */
                {0x1038000000, 0x1038000000, 0x7f00000, -1, 4},         /* partition3 -> crosslink (-> EP5) */
                {0x1040000000, 0x1040000000, 0x7f00000, -1, 4},         /* partition3 -> crosslink (-> EP6) */
                {0x1048000000, 0x80000000, 0x7f00000, 4, 0},            /* (partition0/1/2 ->) crosslink -> host3 */
                {0x1050000000, 0xe0000000, 0x7f00000, 4, 8},            /* (partition0/1/2 ->) crosslink -> EP7 */
                {0x1058000000, 0xe8000000, 0x7f00000, 4, 12},           /* (partition0/1/2 ->) crosslink -> EP8 */
        }
};
#elif (SWITCH_FORM == VDK_FORM_FABRIC_4SW)
static nt_config_t g_nt_config_sw[4] = {
        {
                .port_num = 9,
                .ntf_bus_start = 0xe0,
                .main_partition = 0,
                .ntf_index = {0, 4, 8, 12, 16, 20, 24, 28, 32},
                .partition = {0, 0, 0, 1, 1, 1, -1, -1, -1},
                .role = {PORT_ROLE_USP, PORT_ROLE_DSP, PORT_ROLE_DSP, PORT_ROLE_DSP, PORT_ROLE_DSP, PORT_ROLE_USP, PORT_ROLE_CS_USP, PORT_ROLE_CS_USP, PORT_ROLE_CS_USP},
                .cs_conn_sw = {-1, -1, -1, -1, -1, -1, 1, 2, 3},
                .cs_rb = {-1, -1, -1, -1, -1, -1, 0xdfc0, 0xbfa0, 0x9f80},
                .req_id = {0x0, 0x300, 0x400, 0x300, 0x400, 0x0, 0x0, 0x0},
                .ntmsg_base = {WIN_SIZE, WIN_SIZE, WIN_SIZE, WIN_SIZE, WIN_SIZE, WIN_SIZE, CROSSLINK_WIN_SIZE, CROSSLINK_WIN_SIZE, CROSSLINK_WIN_SIZE},
                .db_base = {WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, CROSSLINK_WIN_SIZE + NTMSG_SIZE, CROSSLINK_WIN_SIZE + NTMSG_SIZE, CROSSLINK_WIN_SIZE + NTMSG_SIZE},
        },
        {
                .port_num = 6,
                .ntf_bus_start = 0xc0,
                .main_partition = 2,
                .ntf_index = {0, 4, 8, 12, 16, 20},
                .partition = {2, -1, 2, 2, -1, -1},
                .role = {PORT_ROLE_USP, PORT_ROLE_CS_DSP, PORT_ROLE_DSP, PORT_ROLE_DSP, PORT_ROLE_CS_USP, PORT_ROLE_CS_USP},
                .cs_conn_sw = {-1, 0, -1, -1, 2, 3},
                .cs_rb = {-1, 0xffe0, -1, -1, 0xbfa0, 0x9f80},
                .req_id = {0x0, 0x0, 0x300, 0x400, 0x0, 0x0},
                .ntmsg_base = {WIN_SIZE, CROSSLINK_WIN_SIZE, WIN_SIZE, WIN_SIZE, CROSSLINK_WIN_SIZE, CROSSLINK_WIN_SIZE},
                .db_base = {WIN_SIZE + NTMSG_SIZE, CROSSLINK_WIN_SIZE + 2 * NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, CROSSLINK_WIN_SIZE + 2 * NTMSG_SIZE, CROSSLINK_WIN_SIZE + 2 * NTMSG_SIZE},
        },
        {
                .port_num = 6,
                .ntf_bus_start = 0xa0,
                .main_partition = 3,
                .ntf_index = {0, 4, 8, 12, 16, 20},
                .partition = {3, -1, 3, 3, -1, -1},
                .role = {PORT_ROLE_USP, PORT_ROLE_CS_DSP, PORT_ROLE_DSP, PORT_ROLE_DSP, PORT_ROLE_CS_DSP, PORT_ROLE_CS_USP},
                .cs_conn_sw = {-1, 0, -1, -1, 1, 2},
                .cs_rb = {-1, 0xffe0, -1, -1, 0xdfc0, 0x9f80},
                .req_id = {0x0, 0x0, 0x300, 0x400, 0x0, 0x0},
                .ntmsg_base = {WIN_SIZE, CROSSLINK_WIN_SIZE, WIN_SIZE, WIN_SIZE, CROSSLINK_WIN_SIZE, CROSSLINK_WIN_SIZE},
                .db_base = {WIN_SIZE + NTMSG_SIZE, CROSSLINK_WIN_SIZE + 2 * NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, CROSSLINK_WIN_SIZE + 2 * NTMSG_SIZE, CROSSLINK_WIN_SIZE + 2 * NTMSG_SIZE},
        },
        {
                .port_num = 6,
                .ntf_bus_start = 0x80,
                .main_partition = 4,
                .ntf_index = {0, 4, 8, 12, 16, 20},
                .partition = {4, -1, 4, 4, -1, -1},
                .role = {PORT_ROLE_USP, PORT_ROLE_CS_DSP, PORT_ROLE_DSP, PORT_ROLE_DSP, PORT_ROLE_CS_DSP, PORT_ROLE_CS_DSP},
                .cs_conn_sw = {-1, 2, -1, -1, 0, 1},
                .cs_rb = {-1, 0xbfa0, -1, -1, 0xffe0, 0xdfc0},
                .req_id = {0x0, 0x0, 0x300, 0x400},
                .ntmsg_base = {WIN_SIZE, CROSSLINK_WIN_SIZE, WIN_SIZE, WIN_SIZE, CROSSLINK_WIN_SIZE, CROSSLINK_WIN_SIZE},
                .db_base = {WIN_SIZE + NTMSG_SIZE, CROSSLINK_WIN_SIZE + 2 * NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, WIN_SIZE + NTMSG_SIZE, CROSSLINK_WIN_SIZE + 2 * NTMSG_SIZE, CROSSLINK_WIN_SIZE + 2 * NTMSG_SIZE},
        }
};

static nt_win_t g_nt_atu_map[5][32] =
{
        {
                {0x1018000000, 0xe0000000, 0x7f00000, -1, 12},          /* partition0 -> EP3 */
                {0x1020000000, 0xe8000000, 0x7f00000, -1, 16},          /* partition0 -> EP4 */
                {0x1028000000, 0x80000000, 0x7f00000, -1, 20},          /* partition0 -> host1 */
                {0x1030000000, 0x1030000000, 0x7f00000, -1, 24},        /* partition0 -> crosslink (-> host2) */
                {0x1038000000, 0x1038000000, 0x7f00000, -1, 24},        /* partition0 -> crosslink (-> EP5) */
                {0x1040000000, 0x1040000000, 0x7f00000, -1, 24},        /* partition0 -> crosslink (-> EP6) */
                {0x1048000000, 0x1048000000, 0x7f00000, -1, 28},        /* partition0 -> crosslink (-> host3) */
                {0x1050000000, 0x1050000000, 0x7f00000, -1, 28},        /* partition0 -> crosslink (-> EP7) */
                {0x1058000000, 0x1058000000, 0x7f00000, -1, 28},        /* partition0 -> crosslink (-> EP8) */
                {0x1060000000, 0x1060000000, 0x7f00000, -1, 32},        /* partition0 -> crosslink (-> host4) */
                {0x1068000000, 0x1068000000, 0x7f00000, -1, 32},        /* partition0 -> crosslink (-> EP9) */
                {0x1070000000, 0x1070000000, 0x7f00000, -1, 32},        /* partition0 -> crosslink (-> EP10) */
                {0x1000000000, 0x80000000, 0x7f00000, 24, 0},           /* (partition2 ->) crosslink -> host0 */
                {0x1008000000, 0xe0000000, 0x7f00000, 24, 4},           /* (partition2 ->) crosslink -> EP1 */
                {0x1010000000, 0xe8000000, 0x7f00000, 24, 8},           /* (partition2 ->) crosslink -> EP2 */
                {0x1000000000, 0x80000000, 0x7f00000, 28, 0},           /* (partition3 ->) crosslink -> host0 */
                {0x1008000000, 0xe0000000, 0x7f00000, 28, 4},           /* (partition3 ->) crosslink -> EP1 */
                {0x1010000000, 0xe8000000, 0x7f00000, 28, 8},           /* (partition3 ->) crosslink -> EP2 */
                {0x1000000000, 0x80000000, 0x7f00000, 32, 0},           /* (partition4 ->) crosslink -> host0 */
                {0x1008000000, 0xe0000000, 0x7f00000, 32, 4},           /* (partition4 ->) crosslink -> EP1 */
                {0x1010000000, 0xe8000000, 0x7f00000, 32, 8},           /* (partition4 ->) crosslink -> EP2 */
        },
        {
                {0x1000000000, 0x80000000, 0x7f00000, -1, 0},           /* partition1 -> host0 */
                {0x1008000000, 0xe0000000, 0x7f00000, -1, 4},           /* partition1 -> EP1 */
                {0x1010000000, 0xe8000000, 0x7f00000, -1, 8},           /* partition1 -> EP2 */
                {0x1030000000, 0x1030000000, 0x7f00000, -1, 24},        /* partition1 -> crosslink (-> host2) */
                {0x1038000000, 0x1038000000, 0x7f00000, -1, 24},        /* partition1 -> crosslink (-> EP5) */
                {0x1040000000, 0x1040000000, 0x7f00000, -1, 24},        /* partition1 -> crosslink (-> EP6) */
                {0x1048000000, 0x1048000000, 0x7f00000, -1, 28},        /* partition1 -> crosslink (-> host3) */
                {0x1050000000, 0x1050000000, 0x7f00000, -1, 28},        /* partition1 -> crosslink (-> EP7) */
                {0x1058000000, 0x1058000000, 0x7f00000, -1, 28},        /* partition1 -> crosslink (-> EP8) */
                {0x1060000000, 0x1060000000, 0x7f00000, -1, 32},        /* partition1 -> crosslink (-> host4) */
                {0x1068000000, 0x1068000000, 0x7f00000, -1, 32},        /* partition1 -> crosslink (-> EP9) */
                {0x1070000000, 0x1070000000, 0x7f00000, -1, 32},        /* partition1 -> crosslink (-> EP10) */
                {0x1018000000, 0xe0000000, 0x7f00000, 24, 12},          /* (partition2 ->) crosslink -> EP3 */
                {0x1020000000, 0xe8000000, 0x7f00000, 24, 16},          /* (partition2 ->) crosslink -> EP4 */
                {0x1028000000, 0x80000000, 0x7f00000, 24, 20},          /* (partition2 ->) crosslink -> host1 */
                {0x1018000000, 0xe0000000, 0x7f00000, 28, 12},          /* (partition3 ->) crosslink -> EP3 */
                {0x1020000000, 0xe8000000, 0x7f00000, 28, 16},          /* (partition3 ->) crosslink -> EP4 */
                {0x1028000000, 0x80000000, 0x7f00000, 28, 20},          /* (partition3 ->) crosslink -> host1 */
                {0x1018000000, 0xe0000000, 0x7f00000, 32, 12},          /* (partition4 ->) crosslink -> EP3 */
                {0x1020000000, 0xe8000000, 0x7f00000, 32, 16},          /* (partition4 ->) crosslink -> EP4 */
                {0x1028000000, 0x80000000, 0x7f00000, 32, 20},          /* (partition4 ->) crosslink -> host1 */
        },
        {
                {0x1000000000, 0x1000000000, 0x7f00000, -1, 4},         /* partition2 -> crosslink (-> host0) */
                {0x1008000000, 0x1008000000, 0x7f00000, -1, 4},         /* partition2 -> crosslink (-> EP1) */
                {0x1010000000, 0x1010000000, 0x7f00000, -1, 4},         /* partition2 -> crosslink (-> EP2) */
                {0x1018000000, 0x1018000000, 0x7f00000, -1, 4},         /* partition2 -> crosslink (-> EP3) */
                {0x1020000000, 0x1020000000, 0x7f00000, -1, 4},         /* partition2 -> crosslink (-> EP4) */
                {0x1028000000, 0x1028000000, 0x7f00000, -1, 4},         /* partition2 -> crosslink (-> host1) */
                {0x1048000000, 0x1048000000, 0x7f00000, -1, 16},        /* partition2 -> crosslink (-> host3) */
                {0x1050000000, 0x1050000000, 0x7f00000, -1, 16},        /* partition2 -> crosslink (-> EP7) */
                {0x1058000000, 0x1058000000, 0x7f00000, -1, 16},        /* partition2 -> crosslink (-> EP8) */
                {0x1060000000, 0x1060000000, 0x7f00000, -1, 20},        /* partition2 -> crosslink (-> host4) */
                {0x1068000000, 0x1068000000, 0x7f00000, -1, 20},        /* partition2 -> crosslink (-> EP9) */
                {0x1070000000, 0x1070000000, 0x7f00000, -1, 20},        /* partition2 -> crosslink (-> EP10) */
                {0x1030000000, 0x80000000, 0x7f00000, 4, 0},            /* (partition0/1 ->) crosslink -> host2 */
                {0x1038000000, 0xe0000000, 0x7f00000, 4, 8},            /* (partition0/1 ->) crosslink -> EP5 */
                {0x1040000000, 0xe8000000, 0x7f00000, 4, 12},           /* (partition0/1 ->) crosslink -> EP6 */
                {0x1030000000, 0x80000000, 0x7f00000, 16, 0},           /* (partition3 ->) crosslink -> host2 */
                {0x1038000000, 0xe0000000, 0x7f00000, 16, 8},           /* (partition3 ->) crosslink -> EP5 */
                {0x1040000000, 0xe8000000, 0x7f00000, 16, 12},          /* (partition3 ->) crosslink -> EP6 */
                {0x1030000000, 0x80000000, 0x7f00000, 20, 0},           /* (partition4 ->) crosslink -> host2 */
                {0x1038000000, 0xe0000000, 0x7f00000, 20, 8},           /* (partition4 ->) crosslink -> EP5 */
                {0x1040000000, 0xe8000000, 0x7f00000, 20, 12},          /* (partition4 ->) crosslink -> EP6 */
        },
        {
                {0x1000000000, 0x1000000000, 0x7f00000, -1, 4},         /* partition3 -> crosslink (-> host0) */
                {0x1008000000, 0x1008000000, 0x7f00000, -1, 4},         /* partition3 -> crosslink (-> EP1) */
                {0x1010000000, 0x1010000000, 0x7f00000, -1, 4},         /* partition3 -> crosslink (-> EP2) */
                {0x1018000000, 0x1018000000, 0x7f00000, -1, 4},         /* partition3 -> crosslink (-> EP3) */
                {0x1020000000, 0x1020000000, 0x7f00000, -1, 4},         /* partition3 -> crosslink (-> EP4) */
                {0x1028000000, 0x1028000000, 0x7f00000, -1, 4},         /* partition3 -> crosslink (-> host1) */
                {0x1030000000, 0x1030000000, 0x7f00000, -1, 16},        /* partition3 -> crosslink (-> host2) */
                {0x1038000000, 0x1038000000, 0x7f00000, -1, 16},        /* partition3 -> crosslink (-> EP5) */
                {0x1040000000, 0x1040000000, 0x7f00000, -1, 16},        /* partition3 -> crosslink (-> EP6) */
                {0x1060000000, 0x1060000000, 0x7f00000, -1, 20},        /* partition3 -> crosslink (-> host4) */
                {0x1068000000, 0x1068000000, 0x7f00000, -1, 20},        /* partition3 -> crosslink (-> EP9) */
                {0x1070000000, 0x1070000000, 0x7f00000, -1, 20},        /* partition3 -> crosslink (-> EP10) */
                {0x1048000000, 0x80000000, 0x7f00000, 4, 0},            /* (partition0/1 ->) crosslink -> host3 */
                {0x1050000000, 0xe0000000, 0x7f00000, 4, 8},            /* (partition0/1 ->) crosslink -> EP7 */
                {0x1058000000, 0xe8000000, 0x7f00000, 4, 12},           /* (partition0/1 ->) crosslink -> EP8 */
                {0x1048000000, 0x80000000, 0x7f00000, 16, 0},           /* (partition2 ->) crosslink -> host3 */
                {0x1050000000, 0xe0000000, 0x7f00000, 16, 8},           /* (partition2 ->) crosslink -> EP7 */
                {0x1058000000, 0xe8000000, 0x7f00000, 16, 12},          /* (partition2 ->) crosslink -> EP8 */
                {0x1048000000, 0x80000000, 0x7f00000, 20, 0},           /* (partition4 ->) crosslink -> host3 */
                {0x1050000000, 0xe0000000, 0x7f00000, 20, 8},           /* (partition4 ->) crosslink -> EP7 */
                {0x1058000000, 0xe8000000, 0x7f00000, 20, 12},          /* (partition4 ->) crosslink -> EP8 */
        },
        {
                {0x1000000000, 0x1000000000, 0x7f00000, -1, 16},        /* partition4 -> crosslink (-> host0) */
                {0x1008000000, 0x1008000000, 0x7f00000, -1, 16},        /* partition4 -> crosslink (-> EP1) */
                {0x1010000000, 0x1010000000, 0x7f00000, -1, 16},        /* partition4 -> crosslink (-> EP2) */
                {0x1018000000, 0x1018000000, 0x7f00000, -1, 16},        /* partition4 -> crosslink (-> EP3) */
                {0x1020000000, 0x1020000000, 0x7f00000, -1, 16},        /* partition4 -> crosslink (-> EP4) */
                {0x1028000000, 0x1028000000, 0x7f00000, -1, 16},        /* partition4 -> crosslink (-> host1) */
                {0x1030000000, 0x1030000000, 0x7f00000, -1, 20},        /* partition4 -> crosslink (-> host2) */
                {0x1038000000, 0x1038000000, 0x7f00000, -1, 20},        /* partition4 -> crosslink (-> EP5) */
                {0x1040000000, 0x1040000000, 0x7f00000, -1, 20},        /* partition4 -> crosslink (-> EP6) */
                {0x1048000000, 0x1048000000, 0x7f00000, -1, 4},         /* partition4 -> crosslink (-> host3) */
                {0x1050000000, 0x1050000000, 0x7f00000, -1, 4},         /* partition4 -> crosslink (-> EP7) */
                {0x1058000000, 0x1058000000, 0x7f00000, -1, 4},         /* partition4 -> crosslink (-> EP8) */
                {0x1060000000, 0x80000000, 0x7f00000, 16, 0},           /* (partition0/1 ->) crosslink -> host4 */
                {0x1068000000, 0xe0000000, 0x7f00000, 16, 8},           /* (partition0/1 ->) crosslink -> EP9 */
                {0x1070000000, 0xe8000000, 0x7f00000, 16, 12},          /* (partition0/1 ->) crosslink -> EP10 */
                {0x1060000000, 0x80000000, 0x7f00000, 20, 0},           /* (partition2 ->) crosslink -> host4 */
                {0x1068000000, 0xe0000000, 0x7f00000, 20, 8},           /* (partition2 ->) crosslink -> EP9 */
                {0x1070000000, 0xe8000000, 0x7f00000, 20, 12},          /* (partition2 ->) crosslink -> EP10 */
                {0x1060000000, 0x80000000, 0x7f00000, 4, 0},            /* (partition3 ->) crosslink -> host4 */
                {0x1068000000, 0xe0000000, 0x7f00000, 4, 8},            /* (partition3 ->) crosslink -> EP9 */
                {0x1070000000, 0xe8000000, 0x7f00000, 4, 12},           /* (partition3 ->) crosslink -> EP10 */
        }
};
#endif

static void ntmsg_handler(struct pci_dev *pdev, uint8_t *data, uint8_t msg_index, void *cb_arg) {
        printk("[NT ntmsg] msg_index: %d, data: 0x%x\n", msg_index, *(uint32_t *)data);
}

static void doorbell_handler(struct pci_dev *pdev, uint8_t *data, uint8_t db_index, void *cb_arg) {
        printk("[NT doorbell] db_index: %d, data: 0x%x\n", db_index, *(uint32_t *)data);
}

static int nt_cross_partition_config(void) {
        int ret;
        uint8_t cur_partition = partition_id;
        uint8_t port_num = g_nt_config_sw[switch_id].port_num;
        uint8_t ntf_bus_start = g_nt_config_sw[switch_id].ntf_bus_start;
        uint8_t *p_role = g_nt_config_sw[switch_id].role;
        uint8_t *p_ntf_index = g_nt_config_sw[switch_id].ntf_index;
        uint8_t *p_partition = g_nt_config_sw[switch_id].partition;
        uint16_t *p_req_id = g_nt_config_sw[switch_id].req_id;
        uint64_t *p_utd_base = g_nt_config_sw[switch_id].utd_base;
        uint64_t *p_td_base = g_nt_config_sw[switch_id].td_base;

        uint64_t utd_base;
        uint64_t utd_limit;

        printk("config switch %d partition %d NT", switch_id, partition_id);

        if (g_nt_cross_partition_config) {
                printk("NT cross partition is already configured!");
                return 0;
        }

        /* init ntmsg_base and db_base */
        for (uint8_t sw_i = 0; sw_i < 2; sw_i++) {
                for (uint8_t port_i = 0; port_i < g_nt_config_sw[sw_i].port_num; port_i++) {
                        g_nt_config_sw[sw_i].ntmsg_base[port_i] += g_nt_config_sw[sw_i].utd_base[port_i];
                        g_nt_config_sw[sw_i].db_base[port_i] += g_nt_config_sw[sw_i].utd_base[port_i];
                }
        }

        /* set all NTF bus from 0xe0 */
        printk("set ntf bus from 0x%x", ntf_bus_start);
        ret = sudo_ntb_set_local_ntf_bus_range(gp_iep_dev, ntf_bus_start);
        if (ret != 0) {
                printk("sudo_ntb_set_local_ntf_bus_range error: %d", ret);
                return ret;
        }

        /* config crosslink port */
        for (uint8_t src_i = 0; src_i < port_num; src_i++) {
                if ((p_role[src_i] == PORT_ROLE_CS_USP) || (p_role[src_i] == PORT_ROLE_CS_DSP)) {
                        printk("set crosslink port: %d", p_ntf_index[src_i]);
                        ret = sudo_ntb_set_cs_port(gp_iep_dev, p_ntf_index[src_i], p_role[src_i] == PORT_ROLE_CS_USP);
                        if (ret != 0) {
                                printk("set crosslink port error: %d", ret);
                                return ret;
                        }
                }
        }
        /* config crosslink bus range */
        for (uint8_t cs_i = 0; cs_i < port_num; cs_i++) {
                if ((p_role[cs_i] == PORT_ROLE_CS_USP) || (p_role[cs_i] == PORT_ROLE_CS_DSP)) {
                        uint8_t sec_bus, sub_bus;
                        // uint8_t remote_sw = g_nt_config_sw[switch_id].cs_conn_sw[cs_i];
                        sec_bus = g_nt_config_sw[switch_id].cs_rb[cs_i] & 0xFF;
                        sub_bus = g_nt_config_sw[switch_id].cs_rb[cs_i] >> 8;
                        printk("set crosslink(port %d) bus range : 0x%x - 0x%x", p_ntf_index[cs_i], sec_bus, sub_bus);
                        ret = sudo_ntb_set_remote_ntf_bus_range(gp_iep_dev, p_ntf_index[cs_i], sec_bus, sub_bus);
                        if (ret != 0) {
                                printk("set crosslink bus range error: %d", ret);
                                return ret;
                        }
                }
        }

        /* configure source ports to destination port */
        for (uint8_t src_i = 0; src_i < port_num; src_i++) {
                for (uint8_t dst_i = 0; dst_i < port_num; dst_i++) {
                        if ((p_partition[src_i] == cur_partition) && (p_ntf_index[src_i] != p_ntf_index[dst_i]) && (p_partition[src_i] != p_partition[dst_i])) {
                                printk("set src port: ntf%d -> ntf%d", p_ntf_index[src_i], p_ntf_index[dst_i]);
                                ret = sudo_ntb_set_src_ntf_port(gp_iep_dev, p_ntf_index[src_i], p_ntf_index[dst_i]);
                                if (ret != 0) {
                                        printk("set src ntf port error: %d", ret);
                                        return ret;
                                }
                        }
                }
        }
        /* set reqid map (ntmng1) for all existing port */
        for (uint8_t src_i = 0; src_i < port_num; src_i++) {
                if (p_partition[src_i] == cur_partition) {
                        ret = sudo_ntb_set_req_id(gp_iep_dev, p_ntf_index[src_i], p_req_id[src_i]);
                        printk("set ntf%d reqId map: 0x%x", p_ntf_index[src_i], p_req_id[src_i]);
                        if (ret != 0) {
                                printk("set req_id error: %d", ret);
                                return ret;
                        }
                }
        }
#if !USE_WIN_SET_EXT_FUNC
        /* set spmw/mpsw win (ntmng3) */
        for (uint8_t dst_i = 0; dst_i < port_num; dst_i++) {
                if ((cur_partition != p_partition[dst_i]) && (p_role[dst_i] != PORT_ROLE_CS_USP) && (p_role[dst_i] != PORT_ROLE_CS_DSP)) {
                        utd_base = gp_yd_ndev->bar2_base + p_utd_base[dst_i];
                        utd_limit = utd_base + WIN_SIZE - 1;
                        printk("set partition%d win: (0x%llx - 0x%llx) -> 0x%llx", cur_partition, utd_base, utd_limit, p_td_base[dst_i]);
                        ret = sudo_ntb_spmw_mpsw_win_set(gp_iep_dev, utd_base, utd_limit, p_td_base[dst_i], p_ntf_index[dst_i]);
                        if (ret != 0) {
                                printk("set win error: %d", ret);
                                return ret;
                        }
                }
        }
        /* set mpmw win (ntmng3) */
        for (uint8_t src_i = 0; src_i < port_num; src_i++) {
                if ((p_role[src_i] == PORT_ROLE_CS_USP) || (p_role[src_i] == PORT_ROLE_CS_DSP)) {
                        uint8_t remote_sw = g_nt_config_sw[switch_id].cs_conn_sw[src_i];
                        uint8_t *p_remote_sw_ntf_index = g_nt_config_sw[remote_sw].ntf_index;
                        uint8_t remote_sw_port_num = g_nt_config_sw[remote_sw].port_num;
                        for (uint8_t dst_i = 0; dst_i < remote_sw_port_num; dst_i++) {
                                if (g_nt_config_sw[remote_sw].partition[dst_i] != p_partition[src_i]) {
                                        utd_base = gp_yd_ndev->bar2_base + p_utd_base[src_i] + PORT_ADDR_SIZE * dst_i;
                                        utd_limit = utd_base + WIN_SIZE - 1;
                                        printk("set crosslink(port %d) win: (0x%llx - 0x%llx) -> ...", p_ntf_index[src_i], utd_base, utd_limit);
                                        ret = sudo_ntb_mpmw_win_set(gp_iep_dev, utd_base, utd_limit, p_ntf_index[src_i], p_remote_sw_ntf_index[dst_i] * 2);
                                        if (ret != 0) {
                                                printk("set crosslink win error: %d", ret);
                                                return ret;
                                        }
                                }
                        }
                }
        }
#else
        /* set win (ntmng3) */
        for (uint32_t i = 0; i < sizeof(g_nt_atu_map[partition_id]) / sizeof(nt_win_t); i++) {
                if (g_nt_atu_map[partition_id][i].utd_base == 0)
                        continue;
                printk("set port %d -> port %d win: 0x%llx -> 0x%llx, size 0x%llx", g_nt_atu_map[partition_id][i].src_port, g_nt_atu_map[partition_id][i].dst_port,
                        g_nt_atu_map[partition_id][i].utd_base, g_nt_atu_map[partition_id][i].td_base, g_nt_atu_map[partition_id][i].size);
                ret = sudo_ntb_win_set(gp_iep_dev, g_nt_atu_map[partition_id][i].utd_base, g_nt_atu_map[partition_id][i].td_base, g_nt_atu_map[partition_id][i].size,
                        g_nt_atu_map[partition_id][i].src_port, g_nt_atu_map[partition_id][i].dst_port);
                if (ret != 0) {
                        printk("set win error: %d", ret);
                        return ret;
                }
        }
#endif

#if (SWITCH_FORM < VDK_FORM_FABRIC_3SW)
        /* set doorbell and ntmsg */
        for (uint8_t dst_i = 0; dst_i < port_num; dst_i++) {
                if ((p_role[dst_i] != PORT_ROLE_DSP) && (cur_partition != p_partition[dst_i])) {
                        utd_base = gp_yd_ndev->bar2_base + g_nt_config_sw[switch_id].db_base[dst_i];
                        sudo_ntb_db_set_utd(gp_iep_dev, utd_base, p_ntf_index[dst_i]);
                        utd_base = gp_yd_ndev->bar2_base + g_nt_config_sw[switch_id].ntmsg_base[dst_i];
                        sudo_ntb_msg_set_utd(gp_iep_dev, utd_base, p_ntf_index[dst_i]);
                }
        }
        sudo_ntb_db_callback_register(gp_iep_dev, doorbell_handler, NULL);
        sudo_ntb_msg_callback_register(gp_iep_dev, ntmsg_handler, NULL);
#endif

        if (ret == 0)
              g_nt_cross_partition_config = true;  

        return ret;
}

static int write_dsp_config_space(uint32_t addr, uint32_t val, uint32_t len) {
        int ret;

        if (len == 4) {
                ret = pci_write_config_dword(gp_idsp_dev, addr, val);
        } else if (len == 2) {
                ret = pci_write_config_word(gp_idsp_dev, addr, (uint16_t)val);
        } else if (len == 1) {
                ret = pci_write_config_byte(gp_idsp_dev, addr, (uint8_t)val);
        } else {
                printk("Config space access data len error: %d", len);
                ret = -1;
        }

        return ret;
}

static int read_dsp_config_space(uint32_t addr, uint32_t *p_val, uint32_t len) {
        int ret;

        if (len == 4) {
                ret = pci_read_config_dword(gp_idsp_dev, addr, p_val);
        } else if (len == 2) {
                ret = pci_read_config_word(gp_idsp_dev, addr, (uint16_t *)p_val);
        } else if (len == 1) {
                ret = pci_read_config_byte(gp_idsp_dev, addr, (uint8_t *)p_val);
        } else {
                printk("Config space access data len error: %d", len);
                ret = -1;
        }

        return ret;
}

static int write_ep_config_space(uint32_t addr, uint32_t val, uint32_t len) {
        int ret;

        if (len == 4) {
                ret = pci_write_config_dword(gp_iep_dev, addr, val);
        } else if (len == 2) {
                ret = pci_write_config_word(gp_iep_dev, addr, (uint16_t)val);
        } else if (len == 1) {
                ret = pci_write_config_byte(gp_iep_dev, addr, (uint8_t)val);
        } else {
                printk("Config space access data len error: %d", len);
                ret = -1;
        }

        return ret;
}

static int read_ep_config_space(uint32_t addr, uint32_t *p_val, uint32_t len) {
        int ret;

        if (len == 4) {
                ret = pci_read_config_dword(gp_iep_dev, addr, p_val);
        } else if (len == 2) {
                ret = pci_read_config_word(gp_iep_dev, addr, (uint16_t *)p_val);
        } else if (len == 1) {
                ret = pci_read_config_byte(gp_iep_dev, addr, (uint8_t *)p_val);
        } else {
                printk("Config space access data len error: %d", len);
                ret = -1;
        }

        return ret;
}

static void write_ep_bar(uint32_t bar_id, uint32_t offset, uint32_t val) {
        if (bar_id == 0) {
                iowrite32(val, (void __iomem *)gp_yd_ndev->reg + offset);
        } else if (bar_id == 2) {
                if (!gp_yd_ndev->rsvint)
                        gp_yd_ndev->rsvint = (void *)ioremap(gp_yd_ndev->bar2_base, gp_yd_ndev->bar2_size);
                iowrite32(val, gp_yd_ndev->rsvint + offset);
        } else {
                printk("Error: invalid bar id: %d", bar_id);
        }
}

static uint32_t read_ep_bar(uint32_t bar_id, uint32_t offset) {
        uint32_t val;

        if (bar_id == 0) {
                val = ioread32((void __iomem *)gp_yd_ndev->reg + offset);
        } else if (bar_id == 2) {
                if (!gp_yd_ndev->rsvint)
                        gp_yd_ndev->rsvint = (void *)ioremap(gp_yd_ndev->bar2_base, gp_yd_ndev->bar2_size);
                val = ioread32(gp_yd_ndev->rsvint + offset);
        } else {
                val = 0xFFFFFFFF;
                printk("Error: invalid bar id: %d", bar_id);
        }

        return val;
}

static void start_fw_case_test(uint32_t case_id, uint32_t *p_payload, uint32_t payload_len) {
        /* write case info to firmware */
        iowrite32(case_id, &gp_yd_ndev->reg->ntmng10_swrsv[0].value);

        iowrite32(payload_len, &gp_yd_ndev->reg->ntmng10_swrsv[1].value);
        if (p_payload && (payload_len != 0)) {
                uint32_t len_in_dword = payload_len / 4 + ((payload_len % 4) != 0);
                for (uint32_t i = 0; i < len_in_dword; i++)
                        iowrite32(p_payload[i], &gp_yd_ndev->reg->ntmng10_swrsv[4 + i].value);
        }
        iowrite32(CV_NT_CASE_STA_NOT_START, &gp_yd_ndev->reg->ntmng10_swrsv[2].value);
        
        /* send rsvint to firmware */
        iowrite32(0x1, (void __iomem *)gp_yd_ndev->reg + NT_CV_RSVINT_ADDR_OFF);

        printk("[case %d] start firmware case test\n", case_id);
}

static int wait_fw_case_state(uint32_t case_id, uint32_t timeout_in_us, cv_nt_case_sta_e state) {
        int ret;
        uint32_t wait_time_in_us = 0;
        uint32_t case_state;

        printk("[case %d] Waiting case to state %d\n", case_id, state);

        while (true) {
                case_state = ioread32(&gp_yd_ndev->reg->ntmng10_swrsv[2].value);
                if (case_state == state) {
                        if (case_state == CV_NT_CASE_STA_END) {
                                ret = ioread32(&gp_yd_ndev->reg->ntmng10_swrsv[0].value) >> 16;
                                printk("[case %d] firmware case %d end, ret = 0x%x!\n", case_id, case_id, ret);
                        }
                        break;
                }

                usleep_range(9, 11);
                wait_time_in_us += 10;
                if (wait_time_in_us >= timeout_in_us) {
                        printk("[case %d] firmware case %d timeout!\n", case_id, case_id);
                        ret = -1;
                        break;
                }
        }

        return ret;
}
 
static void set_idsp_mem(uint32_t val)
{
        uint32_t value;
        if(val)
        {
                read_dsp_config_space(0x4,&value,4);
                value|=BIT(1);
                write_dsp_config_space(0x4, value,4);     
        }
        else
        {
                read_dsp_config_space(0x4,&value,4);
                value &= ~BIT(1);
                write_dsp_config_space(0x4, value,4);
        }
        return;
}

static void set_iep_mem(uint32_t val)
{
        uint32_t value;
        if(val)
        {
                read_ep_config_space(0x4,&value,4);
                value|=BIT(1);
                write_ep_config_space(0x4, value,4);    
        }
        else
        {
                read_ep_config_space(0x4,&value,4);
                value &= ~BIT(1);
                write_ep_config_space(0x4, value,4);
        }
        return;
}

static int test_nt_cv_fw_case(uint32_t case_id, uint32_t timeout_in_us) {
        int ret=0;

        start_fw_case_test(case_id, NULL, 0);

        ret = wait_fw_case_state(case_id, timeout_in_us, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_1(void *para) {
        return test_nt_cv_fw_case(1, NT_CV_TIMEOUT);
}

#define REG_NUM 29
#define NO_RW_NUM 13

static int run_nt_cv_test_case_2(void *para) {

        enum CV_RET_CODE ret = CV_PASS;
        ntb_reg_t *reg = gp_yd_ndev->reg;
        uint32_t rd_val=0;
        uint32_t wr_val=0;
        uint32_t ck_val=0;
        uint32_t valid_mask = 0;
        uint32_t mask_back=0;
        uint8_t case2_flag=1;
        unsigned long long ntmng_base[REG_NUM] = {0x0, 0x100, 0x600, 0x1700, 0x1b00, 0x1f00, 0x2300, 0x2700, 0x2b00, 0x2f00, 0x3000, 0x3940,/*yaun 3600*/
                0x3c00, 0x3f00, 0x4000, 0x4100, 0x4120, 0x4200, 0x4600, 0x5000, 0x5800, 0x6500, 0x6800,0x7000,0x7200,0x7500,0x7900,0x8000,0x8c00};

        uint32_t ntmng_size[REG_NUM] = {0x100, 0x500, 0x1000, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x100, 0x600, 0x2c0,/*0x600*/
                0x200, 0x100, 0x100, 0x20, 0xe0, 0x400, 0x400, 0x800, 0xd00, 0x300, 0x800,0x200,0x300,0x400,0x700,0xc00,3400};

        uint32_t off_border[REG_NUM]={0xd4,0x540,0x900,0x1afc,0x1efc,0x22fc,0x26fc,0x2afc,0x2efc,0x2f14,0x3180,0x3a40,0x3dc0,0x3fc0,
                                0x4040,0x411c,0x41fc,0x455c,0x4828,0x5328,0x6128,0x6730,0x68e0,0x702c,0x7200,0x78ec,0x7a84,0x8824,0x8c08};

        char ntmng_name [REG_NUM][10]={"0","1","2","3a","3b","3c","3d","3e","3f","3set","4","5","6","7","8","9","10",
                                "11","12","13","14","15","16","17","18","19","20","ntbset","ntfset"};

        uint32_t no_rw_offset[REG_NUM][NO_RW_NUM]={
                {0x60,0x70,0x74,0x78,0x7c,0x80,0x84,0x90,0x94,0x9c,0xb0,0xd4},
                {0x540},
                {0x620,0x660,0x900},
                {},
                {},
                {},
                {},
                {},
                {},
                {},//3set
                {},
                {},//ntmng5 
                {},
                {0xd00},
                {}, 
                {0x4040},
                {},//10
                {0x4200,0x4210,0x4214,0x421c,0x4530,0x4534,0x4540,0x4544,0x4550,0x4554},
                {0x4600,0x4610,0x4614,0x461c},
                {0x5000,0x5004,0x5010,0x5014,0x5018,0x501c,0x5020,0x5024,0x5028,0x502c,0x5030,0x5034,0x5038},//13
                {0x5800,0x5810,0x5814,0x582c},
                {0x6500,0x6510,0x651c},
                {0x6800,0x6810,0x681c,},//16
                {0x7020},
                {0x7248,0x7250,0x7254},//18
                {},
                {},
                {0x8200,0x8204,0x8224,0x8300,0x8304,0x8364,0x8800}, //ntbset
                {}//ntf set       
                };
        uint32_t *p_data_saved=NULL;

        for(uint32_t i = 0;i<REG_NUM;i++)
        {
                for(uint32_t j=0;j<NO_RW_NUM;j++)
                {
                        if(no_rw_offset[i][j] == 0)
                        {
                                no_rw_offset[i][j]=0xffffffff;
                        }
                }
        }

        for (uint32_t i = 0; i < REG_NUM; i++) 
        {
                if(i>22)
                {
                        continue;
                }

                ntmng_base[i] += (uintptr_t)reg;

                /* save registers value */
                p_data_saved = kmalloc(ntmng_size[i],GFP_KERNEL);
                if (!p_data_saved) 
                {
                        printk("error: malloc failed!");
                        ret = CV_FAIL;
                        break;
                }
                for (uint32_t j = 0; j < ntmng_size[i] / 4; j++)
                {
                        p_data_saved[j] = ioread32((void __iomem *)(ntmng_base[i] + j * 4));
                }

                
                /* rw reg test */
                for(uint32_t j = 0; j < ntmng_size[i] / 4; j++)
                {
                        if((ntmng_base[i] + j*4) > (ntmng_base[0] + off_border[i]))
                        {
                                break;
                        }

                        for(uint32_t k = 0;k < NO_RW_NUM;k++)
                        {
                                case2_flag=1;
                                if(ntmng_base[i] + j*4 == ntmng_base[0] + no_rw_offset[i][k])
                                {
                                case2_flag=0;
                                //printk("i = %d ntmng_base_%s base addr 0x%016llx skip\n",i,ntmng_name[i],ntmng_base[i] + j*4);
                                break; 
                                }
                        }
                        if(case2_flag)
                        {

                                if((ntmng_base[i] + j*4) > (ntmng_base[0] + off_border[i]))
                                {
                                        break;
                                }
                                /*get VALID_MASK*/
                                mask_back=ioread32((void __iomem *)(ntmng_base[i] + j*4));
                                iowrite32(0xFFFFFFFF,(void __iomem *)(ntmng_base[i] + j*4));

                                valid_mask=ioread32((void __iomem *)(ntmng_base[i] + j*4));
                                iowrite32(mask_back,(void __iomem *)(ntmng_base[i] + j*4));
                                
                                wr_val=valid_mask;
                                iowrite32(wr_val,(void __iomem *)(ntmng_base[i] + j*4));

                                rd_val=ioread32((void __iomem *)(ntmng_base[i] + j*4));

                                if((rd_val & valid_mask) != wr_val)
                                {
                                        ret = CV_FAIL;
                                        printk(" i = %d,ntmng_base_%s base+offset= 0x%016llx FAIL ,wr_val = 0x%08x rd_val = 0x%08x valid_mask=0x%08x\n ",i,ntmng_name[i],ntmng_base[i] + j*4,wr_val,rd_val,valid_mask);
                                        break; 
                                }
                        }
                        
                }
                

                
                /* restore registers value */
                for (uint32_t j = 0; j < ntmng_size[i] / 4; j++)
                {
                        iowrite32(p_data_saved[j],(void __iomem *)(ntmng_base[i] + j * 4));
                }
                
                if (p_data_saved)
                kfree(p_data_saved);

                if(ret == CV_PASS )
                {
                        printk("i = %d ntmng_base_%s test success\n",i,ntmng_name[i]);
                }
                else
                {
                        break;
                }
        }

        /*ntmng4567 cfg done*/
        for(uint32_t i = 0;i<NT_MSG_CNT;i++)
        {
                iowrite32(BIT(i), &gp_yd_ndev->reg->ntmng4_obmsg_cfg.value);
                iowrite32(BIT(i), &gp_yd_ndev->reg->ntmng5_ibmsg_cfg.value);
                iowrite32(BIT(i), &gp_yd_ndev->reg->ntmng6_odb_cfg.value);
                iowrite32(BIT(i), &gp_yd_ndev->reg->ntmng7_idb_cfg.value);
        }
        
    return ret;
}

static int run_nt_cv_test_case_3(void *para) {
        int ret;

        start_fw_case_test(3, NULL, 0);
        ret = wait_fw_case_state(3, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_4(void *para) {
        int ret;

        start_fw_case_test(4, NULL, 0);
        ret = wait_fw_case_state(4, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_8(void *para) {
        int ret = 0;

        start_fw_case_test(8, NULL, 0);
        ret = wait_fw_case_state(8, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_10(void *para){
        int ret;

        start_fw_case_test(10, NULL, 0);
        ret = wait_fw_case_state(10, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;

}



static int run_nt_cv_test_case_11(void *para){
        int ret;
        uint32_t case_id = 11;
        uint32_t station_id = 0;
        uint32_t ori_val, write_val;

        start_fw_case_test(case_id, &station_id, 1);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        read_dsp_config_space(0x3C, &ori_val, 4);
        printk("[case %d] ori_val: 0x%x", case_id, ori_val);
        write_val = ori_val | (BIT(6) << 16);
        printk("[case %d] write_val: 0x%x", case_id, write_val);
        write_dsp_config_space(0x18, write_val, 4);
        write_val = ori_val;
        printk("[case %d] write_val: 0x%x", case_id, write_val);
        write_dsp_config_space(0x18, write_val, 4);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_12(void *para){

        int ret;
        uint32_t case_id = 12;
        uint32_t station_id = 0;
        uint32_t ori_val, write_val;
        uint32_t pos;

        start_fw_case_test(case_id, &station_id, 1);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

                
        pos=pci_find_ext_capability(gp_iep_dev, PCI_EXP_LNKCTL);
        if (pos == 0) 
        {
                dev_err(&gp_iep_dev->dev, "not find link ctrl\n");
                return -1;
        }

        read_dsp_config_space(pos, &ori_val, 4);
        printk("[case %d] ori_val: 0x%x", case_id, ori_val);
        write_val = ori_val | BIT(4);
        printk("[case %d] write_val: 0x%x", case_id, write_val);
        write_dsp_config_space(0x18, write_val, 4);
        write_val = ori_val;
        printk("[case %d] write_val: 0x%x", case_id, write_val);
        write_dsp_config_space(0x18, write_val, 4);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}


static int run_nt_cv_test_case_13(void *para) {
        int ret;
        uint32_t case_id = 13;
        uint32_t station_id = 0;
        uint32_t ori_val, write_val;
        uint8_t sec_bus;

        start_fw_case_test(case_id, &station_id, 1);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* set secondary bus to the original value plus 1 */
        read_dsp_config_space(0x18, &ori_val, 4);
        printk("[case %d] ori_val: 0x%x", case_id, ori_val);
        sec_bus = ((ori_val >> 8) & 0xFF) + 1;
        printk("[case %d] sec_bus: 0x%x", case_id, sec_bus);
        write_val = ori_val & 0xFF0000FF;
        write_val |= (sec_bus << 16) | (sec_bus << 8);
        write_dsp_config_space(0x18, write_val, 4);
        printk("[case %d] set dsp sec_bus and sub_bus to 0x%x", case_id, sec_bus);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        /* restore the original value */
        write_dsp_config_space(0x18, ori_val, 4);
        printk("[case %d] restore dsp sec_bus and sub_bus to 0x%x", case_id, (ori_val >> 8) & 0xFF);

        return ret;
}

static int run_nt_cv_test_case_14(void *para) {
        int ret;
        uint32_t case_id = 14;
        uint32_t station_id = 0;
        uint32_t val;

        start_fw_case_test(case_id, &station_id, 1);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* set bmen to its complement */
        read_dsp_config_space(0x4, &val, 1);
        val ^= (1 << 2);
        write_dsp_config_space(0x4, val, 1);
        printk("[case %d] set dsp bmen to %d", case_id, (val >> 2) & 0x1);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        /* restore the original value */
        val ^= (1 << 2);
        write_dsp_config_space(0x4, val, 1);
        printk("[case %d] restore dsp bmen to %d", case_id, (val >> 2) & 0x1);

        return ret;
}

static int run_nt_cv_test_case_15(void *para) {
        int ret;
        uint32_t case_id = 15;
        uint32_t station_id = 0;
        uint32_t val;

        start_fw_case_test(case_id, &station_id, 1);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* set bmen to its complement */
        read_ep_config_space(0x4, &val, 1);
        val ^= (1 << 2);
        write_ep_config_space(0x4, val, 1);
        printk("[case %d] set ep bmen to %d", case_id, (val >> 2) & 0x1);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        /* restore the original value */
        val ^= (1 << 2);
        write_ep_config_space(0x4, val, 1);
        printk("[case %d] restore ep bmen to %d", case_id, (val >> 2) & 0x1);

        return ret;
}

static int run_nt_cv_test_case_32(void *para) {
        int ret;
        uint32_t case_id = 32;
        uint32_t station_id = 0;
        uint32_t val;

        start_fw_case_test(case_id, &station_id, 1);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* read ntb_dsp_bus:ntb_dsp_dev.1 offset 0x0 */
        pci_bus_read_config_dword(gp_idsp_dev->bus, gp_idsp_dev->devfn | 0x1, 0, &val);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_33(void *para) {
        int ret;
        uint32_t case_id = 33;
        uint32_t station_id = 0;
        uint32_t val;

        start_fw_case_test(case_id, &station_id, 1);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* read ntb_dsp_bus:1.0 offset 0x0 */
        pci_bus_read_config_dword(gp_iep_dev->bus, 0x08, 0, &val);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_34(void *para) {
        int ret;
        uint32_t case_id = 34;
        uint32_t station_id = 0;

        start_fw_case_test(case_id, &station_id, 1);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* write bar0 data */
        iowrite64(0x12345678, (void __iomem *)gp_yd_ndev->reg + pci_resource_len(gp_iep_dev, 0) - 0x4);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_35(void *para) {
        int ret;
        uint32_t case_id = 35;
        uint32_t station_id = 0;

        start_fw_case_test(case_id, &station_id, 1);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* write bar2 last dword */
        write_ep_bar(2, gp_yd_ndev->bar2_size - 0x4, 0x123);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_36(void *para) {
        int ret;
        uint32_t case_id = 36;
        uint32_t station_id = 0;

        start_fw_case_test(case_id, &station_id, 1);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* TODO: dmwr bar0 */

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_37(void *para) {
        int ret;
        uint32_t case_id = 37;
        uint32_t station_id = 0;

        start_fw_case_test(case_id, &station_id, 1);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* TODO: dmwr bar2 offset 0x0 */

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_38(void *para) {
        int ret;
        uint32_t case_id = 38;
        uint32_t station_id = 0;

        start_fw_case_test(case_id, &station_id, 1);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* read bar0 data */
        ioread64((void __iomem *)gp_yd_ndev->reg + pci_resource_len(gp_iep_dev, 0) - 0x4);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_39(void *para) {
        int ret;
        uint32_t case_id = 39;
        uint32_t station_id = 0;
        uint32_t val;

        start_fw_case_test(case_id, &station_id, 1);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* read bar2 offset 0x0 */
        val = read_ep_bar(2, gp_yd_ndev->bar2_size - 0x4);
        printk("[case %d] BAR2 offset 0x0: 0x%x", case_id, val);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_40(void *para) {
        int ret;
        uint32_t case_id = 40;
        uint32_t station_id = 0;
        uint32_t cfg_space_cmd;

        start_fw_case_test(case_id, &station_id, 1);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* set idsp msen to 0 */
        read_dsp_config_space(0x4, &cfg_space_cmd, 1);
        cfg_space_cmd &= ~(1 << 1);
        write_dsp_config_space(0x4, cfg_space_cmd, 1);
        printk("[case %d] set idsp msen to 0", case_id);

        /* write bar0 */
        write_ep_bar(0, 0x8, 0x123);

        cfg_space_cmd |= 1 << 1;
        write_dsp_config_space(0x4, cfg_space_cmd, 1);
        printk("[case %d] set idsp msen to 1", case_id);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_41(void *para) {
        int ret;
        uint32_t case_id = 41;
        uint32_t station_id = 0;
        uint32_t cfg_space_cmd;

        start_fw_case_test(case_id, &station_id, 1);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* set iep msen to 0 */
        read_ep_config_space(0x4, &cfg_space_cmd, 1);
        cfg_space_cmd &= ~(1 << 1);
        write_ep_config_space(0x4, cfg_space_cmd, 1);
        printk("[case %d] set iep msen to 0", case_id);

        /* write bar0 */
        write_ep_bar(0, 0x8, 0x123);

        cfg_space_cmd |= 1 << 1;
        write_ep_config_space(0x4, cfg_space_cmd, 1);
        printk("[case %d] set iep msen to 1", case_id);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_42(void *para) {
        int ret;
        uint32_t case_id = 42;
        uint32_t station_id = 0;
        uint32_t cfg_space_cmd;

        start_fw_case_test(case_id, &station_id, 1);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* set idsp msen to 0 */
        read_dsp_config_space(0x4, &cfg_space_cmd, 1);
        cfg_space_cmd &= ~(1 << 1);
        write_dsp_config_space(0x4, cfg_space_cmd, 1);
        printk("[case %d] set idsp msen to 0", case_id);

        /* TODO: dmwr */

        cfg_space_cmd |= 1 << 1;
        write_dsp_config_space(0x4, cfg_space_cmd, 1);
        printk("[case %d] set idsp msen to 1", case_id);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_43(void *para) {
        int ret;
        uint32_t case_id = 43;
        uint32_t station_id = 0;
        uint32_t cfg_space_cmd;

        start_fw_case_test(case_id, &station_id, 1);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* set iep msen to 0 */
        read_ep_config_space(0x4, &cfg_space_cmd, 1);
        cfg_space_cmd &= ~(1 << 1);
        write_ep_config_space(0x4, cfg_space_cmd, 1);
        printk("[case %d] set iep msen to 0", case_id);

        /* TODO: dmwr */

        cfg_space_cmd |= 1 << 1;
        write_ep_config_space(0x4, cfg_space_cmd, 1);
        printk("[case %d] set iep msen to 1", case_id);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_44(void *para) {
        int ret;
        uint32_t case_id = 44;
        uint32_t station_id = 0;
        uint32_t cfg_space_cmd;
        uint32_t val;

        start_fw_case_test(case_id, &station_id, 1);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* set idsp msen to 0 */
        read_dsp_config_space(0x4, &cfg_space_cmd, 1);
        cfg_space_cmd &= ~(1 << 1);
        write_dsp_config_space(0x4, cfg_space_cmd, 1);
        printk("[case %d] set idsp msen to 0", case_id);

        /* read bar0 */
        val = read_ep_bar(0, 0x0);
        printk("[case %d] BAR0 offset 0x0: 0x%x", case_id, val);

        cfg_space_cmd |= 1 << 1;
        write_dsp_config_space(0x4, cfg_space_cmd, 1);
        printk("[case %d] set idsp msen to 1", case_id);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_45(void *para) {
        int ret;
        uint32_t case_id=45;
        uint32_t station_id = 0;
        uint32_t value;

        start_fw_case_test(case_id, &station_id, 1);

        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /*set idsp mem +*/
        read_dsp_config_space(0x4,&value,4);
        value|=BIT(1);
        write_dsp_config_space(0x4, value,4);

        /*set iep mem -*/
        read_ep_config_space(0x4,&value,4);
        value &= ~BIT(1);
        write_ep_config_space(0x4, value,4);

        /*host start test */
        //read_ep_config_space(0x4,&value,4);
        read_ep_bar(0,4);

        value|=BIT(1);
        write_ep_config_space(0x4, value,4);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_46(void *para) {
        int ret;
        uint32_t case_id=46;
        uint32_t station_id = 0;
        uint32_t value;
        start_fw_case_test(case_id, &station_id, 1);

        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /*set idsp mem +*/
        read_dsp_config_space(0x4,&value,4);
        value|=BIT(1);
        write_dsp_config_space(0x4, value,4);

        /*set iep mem +*/
        read_ep_config_space(0x4,&value,4);
        value|=BIT(1);
        write_ep_config_space(0x4, value,4);

        write_ep_bar(0,0x8200,0x12345678);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_48(void *para) {
        int ret;
        uint32_t case_id=48;
        uint32_t station_id = 0;
        uint32_t value;
        start_fw_case_test(case_id, &station_id, 1);

        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /*set idsp mem +*/
        read_dsp_config_space(0x4,&value,4);
        value|=BIT(1);
        write_dsp_config_space(0x4, value,4);

        /*set iep mem +*/
        read_ep_config_space(0x4,&value,4);
        value|=BIT(1);
        write_ep_config_space(0x4, value,4);

        read_ep_bar(0,0x8000);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}


static int run_nt_cv_test_case_49(void *para) {
        int ret;
        uint32_t case_id=49;
        uint32_t station_id = 0;
        uint32_t value;
        start_fw_case_test(case_id, &station_id, 1);

        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /*set idsp mem +*/
        read_dsp_config_space(0x4,&value,4);
        value|=BIT(1);
        write_dsp_config_space(0x4, value,4);

        /*set iep mem +*/
        read_ep_config_space(0x4,&value,4);
        value|=BIT(1);
        write_ep_config_space(0x4, value,4);

        iowrite64(0x12345678, (void __iomem *)gp_yd_ndev->reg);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}


static int run_nt_cv_test_case_51(void *para) {

        int ret;
        uint32_t case_id=51;
        uint32_t station_id = 0;
        // uint32_t value;
        uint64_t val_64;

        start_fw_case_test(case_id, &station_id, 1);
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /*set idsp mem +*/
        // read_dsp_config_space(0x4,&value,4);
        // value|=BIT(1);
        // write_dsp_config_space(0x4, value,4);
        set_idsp_mem(1);
        /*set iep mem +*/
        // read_ep_config_space(0x4,&value,4);
        // value|=BIT(1);
        // write_ep_config_space(0x4, value,4);
        set_iep_mem(1);

        val_64=ioread64((void __iomem *)gp_yd_ndev->reg);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_53(void *para) {

        int ret=CV_PASS;
        uint32_t case_id=53;
        uint32_t station_id = 0;
        uint32_t win_index = 0;
        uint64_t utd_base = gp_yd_ndev->bar2_base;
        uint64_t utd_limit = gp_yd_ndev->bar2_base + 0x2000000;

        uint64_t ob_msg_base_bak = 0;
        uint64_t ob_msg_limit_bak = 0;
        uint64_t val;



        /*save data */
        val = ioread32(&gp_yd_ndev->reg->ntmng4_obmsg_utd_base_l[win_index].value);
        ob_msg_base_bak = val;
        val = ioread32(&gp_yd_ndev->reg->ntmng4_obmsg_utd_base_h[win_index].value);
        ob_msg_base_bak |= val << 32;
        val = ioread32(&gp_yd_ndev->reg->ntmng4_obmsg_utd_limit_l[win_index].value);
        ob_msg_limit_bak = val;
        val = ioread32(&gp_yd_ndev->reg->ntmng4_obmsg_utd_limit_h[win_index].value);
        ob_msg_limit_bak |= val << 32;


        /*set test data*/
        iowrite32(utd_base & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng4_obmsg_utd_base_l[win_index].value);
        iowrite32((utd_base >>32) & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng4_obmsg_utd_base_h[win_index].value);

        iowrite32(utd_limit & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng4_obmsg_utd_limit_l[win_index].value);
        iowrite32((utd_limit >>32) & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng4_obmsg_utd_limit_h[win_index].value);
        iowrite32(0x55, &gp_yd_ndev->reg->ntmng4_obmsg_cfg.value);
        
        
        start_fw_case_test(case_id, &station_id, 1);

        

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);
        
        //printk("bar2 base addr =%llx\n",gp_yd_ndev->bar2_base);
        //write_ep_bar(2,0x0,0x12345678);
        if (!gp_yd_ndev->rsvint)
        {
                gp_yd_ndev->rsvint = (void *)ioremap(gp_yd_ndev->bar2_base, gp_yd_ndev->bar2_size);

        }       
        
        iowrite8(0x55, gp_yd_ndev->rsvint);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        /*recover data*/
        iowrite32(ob_msg_base_bak & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng4_obmsg_utd_base_l[win_index].value);
        iowrite32((ob_msg_base_bak >>32) & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng4_obmsg_utd_base_h[win_index].value);
        iowrite32(ob_msg_limit_bak & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng4_obmsg_utd_limit_l[win_index].value);
        iowrite32((ob_msg_limit_bak >>32) & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng4_obmsg_utd_limit_h[win_index].value);
        iowrite32(0x55, &gp_yd_ndev->reg->ntmng4_obmsg_cfg.value);

        return ret;
}

static int run_nt_cv_test_case_54(void *para) {

        int ret=CV_PASS;
        uint32_t case_id=54;
        uint32_t station_id = 0;
        uint32_t win_index = 0;
        uint64_t utd_base = gp_yd_ndev->bar2_base;

        uint64_t ob_db_base_bak = 0;
        uint64_t val;



        /*save data */
        val = ioread32(&gp_yd_ndev->reg->ntmng6_odb_utd_base_l[win_index].value);
        ob_db_base_bak = val;
        val = ioread32(&gp_yd_ndev->reg->ntmng6_odb_utd_base_h[win_index].value);
        ob_db_base_bak |= val << 32;



        /*set test data*/
        iowrite32((utd_base & GENMASK(31, 0))|BIT(0), &gp_yd_ndev->reg->ntmng6_odb_utd_base_l[win_index].value);
        iowrite32((utd_base >>32) & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng6_odb_utd_base_h[win_index].value);

        iowrite32(0x5, &gp_yd_ndev->reg->ntmng6_odb_cfg.value);
        
        
        start_fw_case_test(case_id, &station_id, 1);

        

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);
        
        //printk("bar2 base addr =%llx\n",gp_yd_ndev->bar2_base);

        if (!gp_yd_ndev->rsvint)
        {
                gp_yd_ndev->rsvint = (void *)ioremap(gp_yd_ndev->bar2_base, gp_yd_ndev->bar2_size);

        }       
        
        iowrite32(0x55, gp_yd_ndev->rsvint);

        //write_ep_bar(2,0x0,0x12345678);
        
        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        /*recover data*/
        iowrite32(ob_db_base_bak & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng6_odb_utd_base_l[win_index].value);
        iowrite32((ob_db_base_bak >>32) & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng6_odb_utd_base_h[win_index].value);
        iowrite32(0x5, &gp_yd_ndev->reg->ntmng6_odb_cfg.value);

        return ret;
}


static int run_nt_cv_test_case_55(void *para) {

        int ret=CV_PASS;
        uint32_t case_id=55;
        uint32_t station_id = 0;
        uint32_t win_index = 0;
        uint64_t utd_base = gp_yd_ndev->bar2_base;

        uint64_t ob_db_base_bak = 0;
        uint64_t val;



        /*save data */
        val = ioread32(&gp_yd_ndev->reg->ntmng6_odb_utd_base_l[win_index].value);
        ob_db_base_bak = val;
        val = ioread32(&gp_yd_ndev->reg->ntmng6_odb_utd_base_h[win_index].value);
        ob_db_base_bak |= val << 32;



        /*set test data*/
        iowrite32((utd_base & GENMASK(31, 0))|BIT(0), &gp_yd_ndev->reg->ntmng6_odb_utd_base_l[win_index].value);
        iowrite32((utd_base >>32) & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng6_odb_utd_base_h[win_index].value);

        iowrite32(0x5, &gp_yd_ndev->reg->ntmng6_odb_cfg.value);
        
        
        start_fw_case_test(case_id, &station_id, 1);

        

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);
        
        //printk("bar2 base addr =%llx\n",gp_yd_ndev->bar2_base);

        if (!gp_yd_ndev->rsvint)
        {
                gp_yd_ndev->rsvint = (void *)ioremap(gp_yd_ndev->bar2_base, gp_yd_ndev->bar2_size);

        }       
        
        iowrite8(0x55, gp_yd_ndev->rsvint);

        //write_ep_bar(2,0x0,0x12345678);
        
        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        /*recover data*/
        iowrite32(ob_db_base_bak & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng6_odb_utd_base_l[win_index].value);
        iowrite32((ob_db_base_bak >>32) & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng6_odb_utd_base_h[win_index].value);
        iowrite32(0x5, &gp_yd_ndev->reg->ntmng6_odb_cfg.value);

        return ret;
}

static int run_nt_cv_test_case_56(void *para) {

        int ret=CV_PASS;
        uint32_t case_id=56;
        uint32_t station_id = 0;
        uint32_t win_index = 0;
        uint64_t utd_base = gp_yd_ndev->bar2_base;
        uint64_t ob_db_base_bak = 0;
        uint64_t val;



        /*save data */
        val = ioread32(&gp_yd_ndev->reg->ntmng6_odb_utd_base_l[win_index].value);
        ob_db_base_bak = val;
        val = ioread32(&gp_yd_ndev->reg->ntmng6_odb_utd_base_h[win_index].value);
        ob_db_base_bak |= val << 32;



        /*set test data*/
        iowrite32((utd_base & GENMASK(31, 0))|BIT(0), &gp_yd_ndev->reg->ntmng6_odb_utd_base_l[win_index].value);
        iowrite32((utd_base >>32) & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng6_odb_utd_base_h[win_index].value);

        iowrite32(0x5, &gp_yd_ndev->reg->ntmng6_odb_cfg.value);
        
        
        start_fw_case_test(case_id, &station_id, 1);

        

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);
        
        //printk("bar2 base addr =%llx\n",gp_yd_ndev->bar2_base);

        // if (!gp_yd_ndev->rsvint)
        // {
        //         gp_yd_ndev->rsvint = (void *)ioremap(gp_yd_ndev->bar2_base, gp_yd_ndev->bar2_size);

        // }       
        
        // iowrite8(0x55, gp_yd_ndev->rsvint);

        write_ep_bar(2,0x0,0x12345678);
        
        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        /*recover data*/
        iowrite32(ob_db_base_bak & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng6_odb_utd_base_l[win_index].value);
        iowrite32((ob_db_base_bak >>32) & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng6_odb_utd_base_h[win_index].value);
        iowrite32(0x5, &gp_yd_ndev->reg->ntmng6_odb_cfg.value);

        return ret;
}


static int run_nt_cv_test_case_57(void *para) {

        int ret=CV_PASS;
        uint32_t case_id=57;
        uint32_t station_id = 0;
        uint32_t win_index = 0;
        uint64_t utd_base = gp_yd_ndev->bar2_base;
        uint64_t ob_db_base_bak = 0;
        uint64_t val;



        /*save data */
        val = ioread32(&gp_yd_ndev->reg->ntmng6_odb_utd_base_l[win_index].value);
        ob_db_base_bak = val;
        val = ioread32(&gp_yd_ndev->reg->ntmng6_odb_utd_base_h[win_index].value);
        ob_db_base_bak |= val << 32;



        /*set test data*/
        iowrite32((utd_base & GENMASK(31, 0))|BIT(0), &gp_yd_ndev->reg->ntmng6_odb_utd_base_l[win_index].value);
        iowrite32((utd_base >>32) & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng6_odb_utd_base_h[win_index].value);

        iowrite32(0x5, &gp_yd_ndev->reg->ntmng6_odb_cfg.value);
        
        
        start_fw_case_test(case_id, &station_id, 1);

        

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);
        
        //printk("bar2 base addr =%llx\n",gp_yd_ndev->bar2_base);

        // if (!gp_yd_ndev->rsvint)
        // {
        //         gp_yd_ndev->rsvint = (void *)ioremap(gp_yd_ndev->bar2_base, gp_yd_ndev->bar2_size);

        // }       
        
        // iowrite8(0x55, gp_yd_ndev->rsvint);

        write_ep_bar(2,0x0,0x12345678);
        
        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        /*recover data*/
        iowrite32(ob_db_base_bak & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng6_odb_utd_base_l[win_index].value);
        iowrite32((ob_db_base_bak >>32) & GENMASK(31, 0), &gp_yd_ndev->reg->ntmng6_odb_utd_base_h[win_index].value);
        iowrite32(0x5, &gp_yd_ndev->reg->ntmng6_odb_cfg.value);

        return ret;
}


static int run_nt_cv_test_case_60(void *para){

        int ret=CV_PASS;
        uint32_t win_index = 2;
        uint32_t case_id=60;
        uint64_t utd_base = gp_yd_ndev->bar2_base;
        uint32_t station_id = 0;
        uint64_t read_addr;
        uint32_t rd_val;
        uint32_t wr_val=0x55555555;
        uint64_t val;


        val = ioread32(&gp_yd_ndev->reg->ntmng3a_ntat[win_index].value);
        read_addr = val;
        val = ioread32(&gp_yd_ndev->reg->ntmng3b_ntat[win_index].value);
        read_addr |= val << 32;

        start_fw_case_test(case_id, &station_id, 1);

        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        write_ep_bar(2,read_addr-utd_base,wr_val);

        rd_val=read_ep_bar(2, read_addr-utd_base);

        if(rd_val != wr_val)
        {
                ret = CV_FAIL;
        }

        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_58(void *para) {
        return test_nt_cv_fw_case(58, NT_CV_TIMEOUT);
}
static int run_nt_cv_test_case_59(void *para) {
        return test_nt_cv_fw_case(59, NT_CV_TIMEOUT);
}
static int run_nt_cv_test_case_61(void *para) {
        return test_nt_cv_fw_case(61, NT_CV_TIMEOUT);
}
static int run_nt_cv_test_case_62(void *para) {
        return test_nt_cv_fw_case(62, NT_CV_TIMEOUT);
}
static int run_nt_cv_test_case_63(void *para) {
        return test_nt_cv_fw_case(63, NT_CV_TIMEOUT);
}
static int run_nt_cv_test_case_64(void *para) {
        return test_nt_cv_fw_case(64, NT_CV_TIMEOUT);
}
static int run_nt_cv_test_case_65(void *para) {
        return test_nt_cv_fw_case(65, NT_CV_TIMEOUT);
}
static int run_nt_cv_test_case_66(void *para) {
        return test_nt_cv_fw_case(66, NT_CV_TIMEOUT);
}
static int run_nt_cv_test_case_67(void *para) {
        return test_nt_cv_fw_case(67, NT_CV_TIMEOUT);
}
static int run_nt_cv_test_case_68(void *para) {
        return test_nt_cv_fw_case(68, NT_CV_TIMEOUT);
}
static int run_nt_cv_test_case_69(void *para) {
        return test_nt_cv_fw_case(69, NT_CV_TIMEOUT);
}
void clr_nt_dsr(uint32_t type)
{      
        uint32_t val;
        if(type==0)
        {
                read_ep_config_space(0x70+0x8,&val,4);
                write_ep_config_space(0x70+0x8,val,4);   
        }
        if(type==1)
        {
                read_dsp_config_space(0x70+0x8,&val,4);
                write_dsp_config_space(0x70+0x8,val,4);
        }

}

static int run_nt_cv_test_case_70(void *para) {
        int ret=0;
        uint32_t case_id=70;
        uint32_t val;

        /*clr idsp dsr*/
        clr_nt_dsr(1);
        /*clr iep dsr*/
        clr_nt_dsr(0);

        start_fw_case_test(case_id, NULL, 0);

        ret=wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        read_ep_config_space(0x70+0x8,&val,4);
        if( !(val & GENMASK(19,16)))
        {
                ret = 1;
        }
        read_dsp_config_space(0x70+0x8,&val,4);
        if( !(val & GENMASK(19,16)))
        {
                ret = 2;
        }
        return ret;
}

void clr_nt_header_sta(uint32_t type)
{
        uint32_t val;
        if(type==0)
        {
                read_ep_config_space(4,&val,4);
                //val|=GENMASK(31,27);
                //val|=BIT(24);
                write_ep_config_space(4,val,4);   
        }
        if(type==1)
        {
                read_dsp_config_space(4,&val,4);
                write_dsp_config_space(4,val,4);
        }   
}
static int run_nt_cv_test_case_72(void *para) {
        int ret=0;
        uint32_t case_id=72;
        uint32_t val;
        uint32_t ver_val=0;

        /*clr idsp header*/
        clr_nt_header_sta(1);
        /*clr iep header*/
        clr_nt_header_sta(0);

        start_fw_case_test(case_id, NULL, 0);

        ret=wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        ver_val|=GENMASK(31,27);
        ver_val |= BIT(24);

        read_ep_config_space(4,&val,4);

        if( !(val & ver_val))
        {
                ret = 1;
        }
        read_dsp_config_space(4,&val,4);
        if( !(val & ver_val))
        {
                ret = 2;
        }
        return ret;
}

void clr_aer_all_sta(uint32_t type,uint32_t pos)
{
        uint32_t val;


        if(type==0)        /*clr uce*/
        {       
                read_ep_config_space(pos+0x4,&val,4);
                write_ep_config_space(pos+0x4,val,4);   

                read_ep_config_space(pos+0x10,&val,4);
                write_ep_config_space(pos+0x10,val,4);   
        }
        if(type==1)         /*clr ce*/
        {
                read_dsp_config_space(pos+0x4,&val,4);
                write_dsp_config_space(pos+0x4,val,4);

                read_dsp_config_space(pos+0x10,&val,4);
                write_dsp_config_space(pos+0x10,val,4);
        }   
}


static int run_nt_cv_test_case_74(void *para) {
        int ret=0;
        uint32_t case_id=74;
        uint32_t val;
        uint32_t ver_val=0;
        uint32_t pos;

        pos=pci_find_ext_capability(gp_iep_dev, PCI_EXT_CAP_ID_ERR);
        if (pos == 0) 
        {
                dev_err(&gp_iep_dev->dev, "Device does not support AER capability\n");
                return -1;
        }
        clr_aer_all_sta(0,pos);

        start_fw_case_test(case_id, NULL, 0);

        ret=wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        ver_val|=GENMASK(20,12)|BIT(4)|BIT(22);
        read_ep_config_space(pos+0x4,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 1;
        }

        ver_val=0;
        ver_val|=BIT(0) | GENMASK(8,6)| GENMASK(15,12);
        read_ep_config_space(pos+0x10,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 2;
        }
        return ret;
}

static int run_nt_cv_test_case_75(void *para) {
        int ret=0;
        uint32_t case_id=75;
        uint32_t val;
        uint32_t ver_val=0;
        uint32_t pos;

        pos=pci_find_ext_capability(gp_idsp_dev, PCI_EXT_CAP_ID_ERR);
        if (pos == 0) 
        {
                dev_err(&gp_idsp_dev->dev, "Device does not support AER capability\n");
                return -1;
        }
        clr_aer_all_sta(1,pos);

        start_fw_case_test(case_id, NULL, 0);

        ret=wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        ver_val|=GENMASK(20,12)|BIT(4)|BIT(22)|BIT(25);
        read_dsp_config_space(pos+0x4,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 1;
        }

        ver_val=0;
        ver_val|=BIT(0) | GENMASK(8,6)| GENMASK(15,12);
        read_dsp_config_space(pos+0x10,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 2;
        }
        return ret;
}

void clr_dsp_sec_sta(void)
{
        uint32_t val;


        read_dsp_config_space(0x1c,&val,4);
        write_dsp_config_space(0x1c,val,4);


}

static int run_nt_cv_test_case_78(void *para) {
        int ret=0;
        uint32_t case_id=78;
        uint32_t val;
        uint32_t ver_val=0;

        clr_dsp_sec_sta();

        start_fw_case_test(case_id, NULL, 0);

        ret=wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        ver_val|=GENMASK(31,27)|BIT(24);
        read_dsp_config_space(0x1c,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 1;
        }
        return ret;
}

static int run_nt_cv_test_case_79(void *para) {
        int ret=0;
        uint32_t case_id=79;
        uint32_t val;
        uint32_t ver_val=0;
        uint32_t pos;

        pos=pci_find_ext_capability(gp_idsp_dev, PCI_EXT_CAP_ID_ERR);
        if (pos == 0) 
        {
                dev_err(&gp_idsp_dev->dev, "Device does not support AER capability\n");
                return -1;
        }
        start_fw_case_test(case_id, NULL, 0);

        ret=wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        ver_val=0xffffffff;
        read_dsp_config_space(pos+0x1c,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 1;
        }

        read_dsp_config_space(pos+0x1c+4,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 2;
        }

        read_dsp_config_space(pos+0x1c+8,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 3;
        }

        read_dsp_config_space(pos+0x1c+12,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 4;
        }

        ver_val=0;
        ver_val=GENMASK(4,0);
        read_dsp_config_space(pos+0x18,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 5;
        }

        return ret;
}

static int run_nt_cv_test_case_80(void *para) {
        int ret=0;
        uint32_t case_id=80;
        uint32_t val;
        uint32_t ver_val=0;
        uint32_t pos;

        pos=pci_find_ext_capability(gp_iep_dev, PCI_EXT_CAP_ID_ERR);
        if (pos == 0) 
        {
                dev_err(&gp_idsp_dev->dev, "Device does not support AER capability\n");
                return -1;
        }
        start_fw_case_test(case_id, NULL, 0);

        ret=wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        ver_val=0xffffffff;
        read_dsp_config_space(pos+0x1c,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 1;
        }

        read_dsp_config_space(pos+0x1c+4,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 2;
        }

        read_dsp_config_space(pos+0x1c+8,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 3;
        }

        read_dsp_config_space(pos+0x1c+12,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 4;
        }

        ver_val=0;
        ver_val=GENMASK(4,0);
        read_dsp_config_space(pos+0x18,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 5;
        }

        return ret;
}

static int run_nt_cv_test_case_81(void *para) {
        int ret=0;
        uint32_t case_id=81;
        uint32_t val;
        uint32_t ver_val=0;
        uint32_t pos;

        pos=pci_find_ext_capability(gp_idsp_dev, PCI_EXT_CAP_ID_ERR);
        if (pos == 0) 
        {
                dev_err(&gp_idsp_dev->dev, "Device does not support AER capability\n");
                return -1;
        }
        start_fw_case_test(case_id, NULL, 0);

        ret=wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        ver_val=0xffffffff;
        read_dsp_config_space(pos+0x38,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 1;
        }

        read_dsp_config_space(pos+0x3c,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 2;
        }

        read_dsp_config_space(pos+0x40,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 3;
        }

        read_dsp_config_space(pos+0x44,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 4;
        }

        return ret;
}

static int run_nt_cv_test_case_82(void *para) {
        int ret=0;
        uint32_t case_id=82;
        uint32_t val;
        uint32_t ver_val=0;
        uint32_t pos;

        pos=pci_find_ext_capability(gp_iep_dev, PCI_EXT_CAP_ID_ERR);
        if (pos == 0) 
        {
                dev_err(&gp_idsp_dev->dev, "Device does not support AER capability\n");
                return -1;
        }
        start_fw_case_test(case_id, NULL, 0);

        ret=wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        ver_val=0xffffffff;
        read_dsp_config_space(pos+0x38,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 1;
        }

        read_dsp_config_space(pos+0x3c,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 2;
        }

        read_dsp_config_space(pos+0x40,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 3;
        }

        read_dsp_config_space(pos+0x44,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 4;
        }

        return ret;
}

static int run_nt_cv_test_case_83(void *para)
{
        int ret=0;
        uint32_t case_id=83;
        uint32_t val;

        /*clr idsp dsr*/
        clr_nt_dsr(1);
        /*clr iep dsr*/
        clr_nt_dsr(0);

        start_fw_case_test(case_id, NULL, 0);

        ret=wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        read_ep_config_space(0x70+0x8,&val,4);
        if( !(val & GENMASK(19,16)))
        {
                ret = 1;
        }
        read_dsp_config_space(0x70+0x8,&val,4);
        if( !(val & GENMASK(19,16)))
        {
                ret = 2;
        }

        /*clr idsp dsr*/
        clr_nt_dsr(1);
        /*clr iep dsr*/
        clr_nt_dsr(0);

        usleep_range(150,300);
        read_ep_config_space(0x70+0x8,&val,4);
        if( (val & GENMASK(19,16)))
        {
                ret = 3;
        }
        read_dsp_config_space(0x70+0x8,&val,4);
        if( (val & GENMASK(19,16)))
        {
                ret = 4;
        }

        return ret; 
}

static int run_nt_cv_test_case_85(void *para)
{
        int ret=0;
        uint32_t case_id=85;
        uint32_t val;
        uint32_t ver_val=0;

        /*clr idsp header*/
        clr_nt_header_sta(1);
        /*clr iep header*/
        clr_nt_header_sta(0);

        start_fw_case_test(case_id, NULL, 0);

        ret=wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        ver_val|=GENMASK(31,27);
        ver_val |= BIT(24);

        read_ep_config_space(4,&val,4);

        if( !(val & ver_val))
        {
                ret = 1;
        }
        read_dsp_config_space(4,&val,4);
        if( !(val & ver_val))
        {
                ret = 2;
        }

        /*clr idsp header*/
        clr_nt_header_sta(1);
        /*clr iep header*/
        clr_nt_header_sta(0);

        usleep_range(150,300);
        read_ep_config_space(4,&val,4);

        if( (val & ver_val))
        {
                ret = 3;
        }
        read_dsp_config_space(4,&val,4);
        if( (val & ver_val))
        {
                ret = 4;
        }

        return ret; 
}

static int run_nt_cv_test_case_88(void *para) {
        int ret=0;
        uint32_t case_id=88;
        uint32_t val;
        uint32_t ver_val=0;
        uint32_t pos;

        pos=pci_find_ext_capability(gp_iep_dev, PCI_EXT_CAP_ID_ERR);
        if (pos == 0) 
        {
                dev_err(&gp_iep_dev->dev, "Device does not support AER capability\n");
                return -1;
        }
        clr_aer_all_sta(0,pos);

        start_fw_case_test(case_id, NULL, 0);

        ret=wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        ver_val|=GENMASK(20,12)|BIT(4)|BIT(22)|BIT(25);
        read_ep_config_space(pos+0x4,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 1;
        }

        ver_val=0;
        ver_val|=BIT(0) | GENMASK(8,6)| GENMASK(15,12);
        read_ep_config_space(pos+0x10,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 2;
        }

        clr_aer_all_sta(0,pos);

        ver_val|=GENMASK(20,12)|BIT(4)|BIT(22)|BIT(25);
        read_ep_config_space(pos+0x4,&val,4);
        
        if( (val & ver_val))
        {
                ret = 3;
        }

        ver_val=0;
        ver_val|=BIT(0) | GENMASK(8,6)| GENMASK(15,12);
        read_ep_config_space(pos+0x10,&val,4);
        
        if( (val & ver_val))
        {
                ret = 4;
        }

        return ret;
}

static int run_nt_cv_test_case_91(void *para) {
        int ret=0;
        uint32_t case_id=91;
        uint32_t val;
        uint32_t ver_val=0;

        clr_dsp_sec_sta();

        start_fw_case_test(case_id, NULL, 0);

        ret=wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        ver_val|=GENMASK(31,27)|BIT(24);
        read_dsp_config_space(0x1c,&val,4);
        
        if( !(val & ver_val))
        {
                ret = 1;
        }

        clr_dsp_sec_sta();
        usleep_range(150,300);
        read_dsp_config_space(0x1c,&val,4);
        
        if( (val & ver_val))
        {
                ret = 2;
        }
        
        return ret;
}

static int run_nt_cv_test_case_92(void *para) {
        return test_nt_cv_fw_case(92, NT_CV_TIMEOUT);
}

static int run_nt_cv_test_case_94(void *para) {
        int ret;
        uint32_t case_id = 94;
        uint32_t payload = 0;   /* station 0, ntf 0 */
        uint32_t win_index = 0xFFFFFFFF;
        uint64_t utd_base;

        /* Set the win range to be smaller than the lut */
        for (uint32_t i = 0; i < 256; i++) {
                uint64_t val;
                val = ioread32(&gp_yd_ndev->reg->ntmng3a_ntat[i].value);
                utd_base = val;
                val = ioread32(&gp_yd_ndev->reg->ntmng3b_ntat[i].value);
                utd_base |= val << 32;
                if ((utd_base >= gp_yd_ndev->bar2_base) && (utd_base < (gp_yd_ndev->bar2_base + gp_yd_ndev->bar2_size))) {
                        win_index = i;
                        iowrite32((utd_base + 0x1000) & 0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3a_ntat[i].value);
                        iowrite32(1 << (i / 8), &gp_yd_ndev->reg->ntmng3set_ntat_utdbase_l_udt.value);
                        break;
                }
        }
        if (win_index == 0xFFFFFFFF)
                return CV_FAIL;

        start_fw_case_test(case_id, &payload, 2);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* access memory within the LUT range but not within the win range */
        printk("access bar2: 0x%llx", utd_base);
        read_ep_bar(2, utd_base - gp_yd_ndev->bar2_base);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        /* restore win */
        iowrite32(utd_base & 0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3a_ntat[win_index].value);
        iowrite32(1 << (win_index / 8), &gp_yd_ndev->reg->ntmng3set_ntat_utdbase_l_udt.value);

        return ret;
}

static int run_nt_cv_test_case_97(void *para) {
        int ret;
        uint32_t case_id = 97;
        uint32_t payload = 0;   /* station 0, ntf 0 */
        uint64_t addr = gp_yd_ndev->bar2_base + g_nt_config_sw[0].utd_base[3];   /* s3p0 */

        start_fw_case_test(case_id, &payload, 2);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* access memory */
        printk("access bar2: 0x%llx", addr);
        read_ep_bar(2, addr - gp_yd_ndev->bar2_base);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_104(void *para) {
        int ret;
        uint32_t case_id = 104;
        uint32_t payload = 0;   /* station 0, ntf 0 */
        uint32_t ntmng4_index = 0xFFFFFFFF;
        uint64_t addr;
        uint64_t ntmng3_utd_base, ntmng3_utd_limit, ntmng4_utd_base, ntmng4_utd_limit;

        /* Set ntmng4 window to overlap with ntmng3 window */
        for (uint32_t i = 0; i < 256; i++) {
                uint64_t val;
                val = ioread32(&gp_yd_ndev->reg->ntmng3a_ntat[i].value);
                ntmng3_utd_base = val;
                val = ioread32(&gp_yd_ndev->reg->ntmng3b_ntat[i].value);
                ntmng3_utd_base |= val << 32;
                val = ioread32(&gp_yd_ndev->reg->ntmng3c_ntat[i].value);
                ntmng3_utd_limit = val;
                val = ioread32(&gp_yd_ndev->reg->ntmng3d_ntat[i].value);
                ntmng3_utd_limit |= val << 32;
                printk("[ntmng3] %d: 0x%llx - 0x%llx", i, ntmng3_utd_base, ntmng3_utd_limit);
                if ((ntmng3_utd_base >= gp_yd_ndev->bar2_base) && (ntmng3_utd_base < (gp_yd_ndev->bar2_base + gp_yd_ndev->bar2_size))
                        && (ntmng3_utd_base < ntmng3_utd_limit)) {
                        for (uint8_t j = 0; j < 16; j++) {
                                val = ioread32(&gp_yd_ndev->reg->ntmng4_obmsg_utd_base_l[j].value);
                                ntmng4_utd_base = val;
                                val = ioread32(&gp_yd_ndev->reg->ntmng4_obmsg_utd_base_h[j].value);
                                ntmng4_utd_base |= val << 32;
                                val = ioread32(&gp_yd_ndev->reg->ntmng4_obmsg_utd_limit_l[j].value);
                                ntmng4_utd_limit = val;
                                val = ioread32(&gp_yd_ndev->reg->ntmng4_obmsg_utd_limit_h[j].value);
                                ntmng4_utd_limit |= val << 32;
                                printk("[ntmng4] %d: 0x%llx - 0x%llx", j, ntmng4_utd_base, ntmng4_utd_limit);
                                if(ntmng4_utd_base > ntmng4_utd_limit)
                                {
                                        ntmng4_index = j;
                                        addr = ntmng3_utd_base;
                                        iowrite32(ntmng3_utd_base & 0xFFFFFFFF, &gp_yd_ndev->reg->ntmng4_obmsg_utd_base_l[j].value);
                                        iowrite32(ntmng3_utd_base >> 32, &gp_yd_ndev->reg->ntmng4_obmsg_utd_base_h[j].value);
                                        iowrite32(ntmng3_utd_limit & 0xFFFFFFFF, &gp_yd_ndev->reg->ntmng4_obmsg_utd_limit_l[j].value);
                                        iowrite32(ntmng3_utd_limit >> 32, &gp_yd_ndev->reg->ntmng4_obmsg_utd_limit_h[j].value);
                                        iowrite32(1 << (j / 8), &gp_yd_ndev->reg->ntmng4_obmsg_cfg.value);
                                        iowrite32(1 << (j / 8 + 2), &gp_yd_ndev->reg->ntmng4_obmsg_cfg.value);
                                        iowrite32(1 << (j / 8 + 4), &gp_yd_ndev->reg->ntmng4_obmsg_cfg.value);
                                        iowrite32(1 << (j / 8 + 6), &gp_yd_ndev->reg->ntmng4_obmsg_cfg.value);
                                        break;
                                }
                        }
                        break;
                }
        }
        if (ntmng4_index == 0xFFFFFFFF)
                return CV_FAIL;

        start_fw_case_test(case_id, &payload, 2);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* access memory */
        printk("access bar2: 0x%llx", addr);
        write_ep_bar(2, addr - gp_yd_ndev->bar2_base, 0x123);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        /* restore ntmng4 */
        iowrite32(0xFFFFFFFc, &gp_yd_ndev->reg->ntmng4_obmsg_utd_base_l[ntmng4_index].value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng4_obmsg_utd_base_h[ntmng4_index].value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng4_obmsg_utd_limit_l[ntmng4_index].value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng4_obmsg_utd_limit_h[ntmng4_index].value);
        iowrite32(1 << (ntmng4_index / 8), &gp_yd_ndev->reg->ntmng4_obmsg_cfg.value);
        iowrite32(1 << (ntmng4_index / 8 + 2), &gp_yd_ndev->reg->ntmng4_obmsg_cfg.value);
        iowrite32(1 << (ntmng4_index / 8 + 4), &gp_yd_ndev->reg->ntmng4_obmsg_cfg.value);
        iowrite32(1 << (ntmng4_index / 8 + 6), &gp_yd_ndev->reg->ntmng4_obmsg_cfg.value);
        

        return ret;
}

static int run_nt_cv_test_case_105(void *para) {
        int ret;
        uint32_t case_id = 105;
        uint32_t payload = 0;   /* station 0, ntf 0 */
        uint32_t ntmng6_index = 0xFFFFFFFF;
        uint64_t addr;
        uint64_t ntmng3_utd_base, ntmng3_utd_limit;

        /* Set ntmng6 base address to overlap with ntmng3 window */
        for (uint32_t i = 0; i < 256; i++) {
                uint64_t val;
                val = ioread32(&gp_yd_ndev->reg->ntmng3a_ntat[i].value);
                ntmng3_utd_base = val;
                val = ioread32(&gp_yd_ndev->reg->ntmng3b_ntat[i].value);
                ntmng3_utd_base |= val << 32;
                val = ioread32(&gp_yd_ndev->reg->ntmng3c_ntat[i].value);
                ntmng3_utd_limit = val;
                val = ioread32(&gp_yd_ndev->reg->ntmng3d_ntat[i].value);
                ntmng3_utd_limit |= val << 32;
                if ((ntmng3_utd_base >= gp_yd_ndev->bar2_base) && (ntmng3_utd_base < (gp_yd_ndev->bar2_base + gp_yd_ndev->bar2_size))
                        && (ntmng3_utd_base < ntmng3_utd_limit)) {
                        for (uint8_t j = 0; j < 16; j++) {
                                val = ioread32(&gp_yd_ndev->reg->ntmng6_odb_utd_base_l[j].value);
                                if(!(val & 0x1))
                                {
                                        ntmng6_index = j;
                                        addr = ntmng3_utd_base;
                                        iowrite32((ntmng3_utd_base & 0xFFFFFFFF) | 0x1, &gp_yd_ndev->reg->ntmng6_odb_utd_base_l[j].value);
                                        iowrite32(ntmng3_utd_base >> 32, &gp_yd_ndev->reg->ntmng6_odb_utd_base_h[j].value);
                                        iowrite32(1 << (j / 8), &gp_yd_ndev->reg->ntmng6_odb_cfg.value);
                                        iowrite32(1 << (j / 8 + 2), &gp_yd_ndev->reg->ntmng6_odb_cfg.value);
                                        break;
                                }
                        }
                        break;
                }
        }
        if (ntmng6_index == 0xFFFFFFFF)
                return CV_FAIL;

        start_fw_case_test(case_id, &payload, 2);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* access memory */
        printk("access bar2: 0x%llx", addr);
        write_ep_bar(2, addr - gp_yd_ndev->bar2_base, 0x123);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        /* restore ntmng6 */
        iowrite32(0, &gp_yd_ndev->reg->ntmng6_odb_utd_base_l[ntmng6_index].value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng6_odb_utd_base_h[ntmng6_index].value);
        iowrite32(1 << (ntmng6_index / 8), &gp_yd_ndev->reg->ntmng6_odb_cfg.value);
        iowrite32(1 << (ntmng6_index / 8 + 2), &gp_yd_ndev->reg->ntmng6_odb_cfg.value);

        return ret;
}

static int run_nt_cv_test_case_106(void *para) {
        int ret;
        uint32_t case_id = 106;
        uint32_t payload = 0;   /* station 0, ntf 0 */
        uint32_t cfg_space_cmd;
        uint64_t addr = gp_yd_ndev->bar2_base + g_nt_config_sw[0].utd_base[3];

        start_fw_case_test(case_id, &payload, 2);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* set idsp msen to 0 */
        read_dsp_config_space(0x4, &cfg_space_cmd, 1);
        cfg_space_cmd &= ~(1 << 1);
        write_dsp_config_space(0x4, cfg_space_cmd, 1);
        printk("[case %d] set idsp msen to 0", case_id);

        /* access memory */
        printk("access bar2: 0x%llx", addr);
        read_ep_bar(2, addr - gp_yd_ndev->bar2_base);

        /* set idsp msen to 1 */
        cfg_space_cmd |= 1 << 1;
        write_dsp_config_space(0x4, cfg_space_cmd, 1);
        printk("[case %d] set idsp msen to 1", case_id);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_107(void *para) {
        int ret;
        uint32_t case_id = 107;
        uint32_t payload = 0 | (10 << 8);       /* station 0, ntf 10 */
        uint64_t addr = gp_yd_ndev->bar2_base + g_nt_config_sw[0].db_base[5];

        start_fw_case_test(case_id, &payload, 2);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* access memory */
        printk("access bar2: 0x%llx", addr);
        write_ep_bar(2, addr - gp_yd_ndev->bar2_base, 0x123);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_112(void *para) {
        int ret;
        uint32_t case_id = 112;
        uint32_t payload = 0;   /* station 0, ntf 0 */
        uint64_t addr = 0;
        uint64_t ntmng3_utd_base, ntmng3_utd_limit;

        for (uint32_t i = 0; i < 256; i++) {
                uint64_t val;
                val = ioread32(&gp_yd_ndev->reg->ntmng3a_ntat[i].value);
                ntmng3_utd_base = val;
                val = ioread32(&gp_yd_ndev->reg->ntmng3b_ntat[i].value);
                ntmng3_utd_base |= val << 32;
                val = ioread32(&gp_yd_ndev->reg->ntmng3c_ntat[i].value);
                ntmng3_utd_limit = val;
                val = ioread32(&gp_yd_ndev->reg->ntmng3d_ntat[i].value);
                ntmng3_utd_limit |= val << 32;
                if (ntmng3_utd_base < ntmng3_utd_limit) {
                        addr = ntmng3_utd_base;
                        break;
                }
        }
        if (addr == 0)
                return CV_FAIL;

        start_fw_case_test(case_id, &payload, 2);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* access memory */
        printk("access bar2: 0x%llx", addr);
        write_ep_bar(2, addr - gp_yd_ndev->bar2_base, 0x123);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_116(void *para) {
        int ret;
        uint32_t case_id = 116;
        uint32_t payload[3] = {0};   /* station 0, ntf 0 */
        uint64_t addr = gp_yd_ndev->bar2_base + g_nt_config_sw[0].utd_base[3];  /* dst port: s3p0 */
        uint64_t ntmng3_utd_base;
        uint32_t ntmng3_index;

        payload[1] = addr & 0xFFFFFFFF;
        payload[2] = addr >> 32;

        /* Set ntmng6 base address to overlap with ntmng3 window */
        for (uint32_t i = 0; i < 256; i++) {
                uint64_t val;
                val = ioread32(&gp_yd_ndev->reg->ntmng3a_ntat[i].value);
                ntmng3_utd_base = val;
                val = ioread32(&gp_yd_ndev->reg->ntmng3b_ntat[i].value);
                ntmng3_utd_base |= val << 32;
                if (ntmng3_utd_base == addr) {
                        ntmng3_index = i;
                        iowrite32((ntmng3_utd_base & 0xFFFFFFFF) + 0x1000, &gp_yd_ndev->reg->ntmng3a_ntat[i].value);
                        iowrite32(1 << (i / 8), &gp_yd_ndev->reg->ntmng3set_ntat_utdbase_l_udt.value);
                        break;
                }
        }

        start_fw_case_test(case_id, payload, 12);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* access memory */
        printk("access bar2: 0x%llx", addr);
        write_ep_bar(2, addr - gp_yd_ndev->bar2_base, 0x123);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        /* restore ntmng3 */
        iowrite32((ntmng3_utd_base & 0xFFFFFFFF), &gp_yd_ndev->reg->ntmng3a_ntat[ntmng3_index].value);
        iowrite32(1 << (ntmng3_index / 8), &gp_yd_ndev->reg->ntmng3set_ntat_tdbase_l_udt.value);

        return ret;
}

static int run_nt_cv_test_case_117(void *para) {
        int ret;
        uint32_t case_id = 117;
        uint32_t payload[3] = {0};   /* station 0, ntf 0 */
        uint64_t addr = gp_yd_ndev->bar2_base + g_nt_config_sw[0].utd_base[3];  /* dst port: s3p0 */
        uint64_t ntmng3_utd_base;
        uint32_t ntmng3_index;

        payload[1] = addr & 0xFFFFFFFF;
        payload[2] = addr >> 32;

        /* Set ntmng6 base address to overlap with ntmng3 window */
        for (uint32_t i = 0; i < 256; i++) {
                uint64_t val;
                val = ioread32(&gp_yd_ndev->reg->ntmng3a_ntat[i].value);
                ntmng3_utd_base = val;
                val = ioread32(&gp_yd_ndev->reg->ntmng3b_ntat[i].value);
                ntmng3_utd_base |= val << 32;
                if (ntmng3_utd_base == addr) {
                        ntmng3_index = i;
                        iowrite32((ntmng3_utd_base & 0xFFFFFFFF) + 0x1000, &gp_yd_ndev->reg->ntmng3a_ntat[i].value);
                        iowrite32(1 << (i / 8), &gp_yd_ndev->reg->ntmng3set_ntat_utdbase_l_udt.value);
                        break;
                }
        }

        start_fw_case_test(case_id, payload, 12);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* access memory */
        printk("access bar2: 0x%llx", addr);
        write_ep_bar(2, addr - gp_yd_ndev->bar2_base, 0x123);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        /* restore ntmng3 */
        iowrite32((ntmng3_utd_base & 0xFFFFFFFF), &gp_yd_ndev->reg->ntmng3a_ntat[ntmng3_index].value);
        iowrite32(1 << (ntmng3_index / 8), &gp_yd_ndev->reg->ntmng3set_ntat_tdbase_l_udt.value);

        return ret;
}

static int run_nt_cv_test_case_118(void *para) {
        return test_nt_cv_fw_case(118, NT_CV_TIMEOUT);
}

static int run_nt_cv_test_case_119(void *para) {
        int ret;
        ntmng0_mask0_t ntmng0_mask0;
        ntmng13_ur_mask_t ntmng13_ur_mask;

        /* mask rsvint and ntb_bar0wr_8000 */
        ntmng0_mask0.value = ioread32(&gp_yd_ndev->reg->ntmng0_mask0.value);
        ntmng0_mask0.rsvint_msk = 1;
        iowrite32(ntmng0_mask0.value, &gp_yd_ndev->reg->ntmng0_mask0.value);
        ntmng13_ur_mask.value = ioread32(&gp_yd_ndev->reg->ntmng13_ur_mask.value);
        ntmng13_ur_mask.ntb_bar0wr_8000_mask = 1;
        iowrite32(ntmng13_ur_mask.value, &gp_yd_ndev->reg->ntmng13_ur_mask.value);

        /* test rsvint */
        ret = test_nt_cv_fw_case(118, NT_CV_TIMEOUT / 10);
        ret = ret == -1 ? CV_PASS : CV_FAIL;

        /* unmask rsvint */
        ntmng0_mask0.rsvint_msk = 0;
        iowrite32(ntmng0_mask0.value, &gp_yd_ndev->reg->ntmng0_mask0.value);

        return ret;
}

static int run_nt_cv_test_case_120(void *para) {
        int ret = CV_TO_BE_CONFIRMED;
        uint32_t case_id = 120;
        uint32_t payload[2];
        uint64_t addr = gp_yd_ndev->bar2_base + g_nt_config_sw[0].utd_base[3];  /* dst port: s3p0 */

        payload[0] = 0;         /* station 0, ntf 0 */
        payload[1] = 20;        /* ntmng_cfg.2nd_bus_num keep time */
        start_fw_case_test(case_id, payload, 8);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* access memory */
        printk("access bar2: 0x%llx", addr);
        write_ep_bar(2, addr - gp_yd_ndev->bar2_base, 0x123);

        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_125(void *para) {
        return test_nt_cv_fw_case(125, NT_CV_TIMEOUT);
}

static int run_nt_cv_test_case_126(void *para) {
        int ret;
        uint32_t payload = 0x55;
        uint32_t case_id = 126;

        iowrite32(1, &gp_yd_ndev->reg->ntmng2_fabric_pub_g0_info0.value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng2_fabric_pub_g1_info0.value);
        iowrite32(1, &gp_yd_ndev->reg->ntmng2_fabric_pub_g2_info0.value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng2_fabric_pub_g3_info0.value);
        iowrite32(1, &gp_yd_ndev->reg->ntmng2_fabric_pub_g4_info0.value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng2_fabric_pub_g5_info0.value);
        iowrite32(1, &gp_yd_ndev->reg->ntmng2_fabric_pub_g6_info0.value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng2_fabric_pub_g7_info0.value);

        for (uint8_t i = 0; i < 8; i++)
                iowrite32(1 << i, &gp_yd_ndev->reg->ntmng2_fabric_pub_cfg.value);
        
        start_fw_case_test(case_id, &payload, 4);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        /* restore ntmng2_fabric_pub_g[n]_info0 */
        iowrite32(0, &gp_yd_ndev->reg->ntmng2_fabric_pub_g0_info0.value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng2_fabric_pub_g1_info0.value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng2_fabric_pub_g2_info0.value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng2_fabric_pub_g3_info0.value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng2_fabric_pub_g4_info0.value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng2_fabric_pub_g5_info0.value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng2_fabric_pub_g6_info0.value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng2_fabric_pub_g7_info0.value);

        for (uint8_t i = 0; i < 8; i++)
                iowrite32(1 << i, &gp_yd_ndev->reg->ntmng2_fabric_pub_cfg.value);

        return ret;
}

static int run_nt_cv_test_case_127(void *para) {
        int ret;
        uint32_t payload[2];
        uint32_t case_id = 127;
        uint32_t ntmng1_index = NTB_NTID_CNT - 1;
        uint32_t ntmng1_val = 0x1ff80f9;


        /* write ntmng1 */
        iowrite32(ntmng1_val, &gp_yd_ndev->reg->ntmng1_ntid[ntmng1_index].value);
        iowrite32(1 << (ntmng1_index / 8), &gp_yd_ndev->reg->ntmng1_ntid_udt.value);

        payload[0] = 0 | (ntmng1_index << 16);
        payload[1] = ntmng1_val;
        start_fw_case_test(case_id, payload, 8);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        /* restore */
        iowrite32(0, &gp_yd_ndev->reg->ntmng1_ntid[ntmng1_index].value);
        iowrite32(1 << (ntmng1_index / 8), &gp_yd_ndev->reg->ntmng1_ntid_udt.value);

        return ret;
}

static int run_nt_cv_test_case_128(void *para) {
        int ret;
        uint32_t payload[7];
        uint32_t case_id = 128;
        uint32_t ntmng3_index = NT_WIN_CNT - 1;
        uint32_t ntmng3_val[6] = {0x1ffff000, 0xff00, 0x10000000, 0xff00, 0x12345000, 0xabc};


        /* write ntmng3 */
        iowrite32(ntmng3_val[0], &gp_yd_ndev->reg->ntmng3a_ntat[ntmng3_index].value);
        iowrite32(ntmng3_val[1], &gp_yd_ndev->reg->ntmng3b_ntat[ntmng3_index].value);
        iowrite32(ntmng3_val[2], &gp_yd_ndev->reg->ntmng3c_ntat[ntmng3_index].value);
        iowrite32(ntmng3_val[3], &gp_yd_ndev->reg->ntmng3d_ntat[ntmng3_index].value);
        iowrite32(ntmng3_val[4], &gp_yd_ndev->reg->ntmng3e_ntat[ntmng3_index].value);
        iowrite32(ntmng3_val[5], &gp_yd_ndev->reg->ntmng3f_ntat[ntmng3_index].value);
        iowrite32(1 << (ntmng3_index / 8), &gp_yd_ndev->reg->ntmng3set_ntat_utdbase_l_udt.value);
        iowrite32(1 << (ntmng3_index / 8), &gp_yd_ndev->reg->ntmng3set_ntat_utdbase_h_udt.value);
        iowrite32(1 << (ntmng3_index / 8), &gp_yd_ndev->reg->ntmng3set_ntat_utdlimit_l_udt.value);
        iowrite32(1 << (ntmng3_index / 8), &gp_yd_ndev->reg->ntmng3set_ntat_utdlimit_h_udt.value);
        iowrite32(1 << (ntmng3_index / 8), &gp_yd_ndev->reg->ntmng3set_ntat_tdbase_l_udt.value);
        iowrite32(1 << (ntmng3_index / 8), &gp_yd_ndev->reg->ntmng3set_ntat_tdbase_h_udt.value);

        payload[0] = 0 | (ntmng3_index << 16);
        memcpy(&payload[1], ntmng3_val, 24);
        start_fw_case_test(case_id, payload, 28);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        /* restore */
        iowrite32(0, &gp_yd_ndev->reg->ntmng3a_ntat[ntmng3_index].value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng3b_ntat[ntmng3_index].value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng3c_ntat[ntmng3_index].value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng3d_ntat[ntmng3_index].value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng3e_ntat[ntmng3_index].value);
        iowrite32(0, &gp_yd_ndev->reg->ntmng3f_ntat[ntmng3_index].value);
        iowrite32(1 << (ntmng3_index / 8), &gp_yd_ndev->reg->ntmng3set_ntat_utdbase_l_udt.value);
        iowrite32(1 << (ntmng3_index / 8), &gp_yd_ndev->reg->ntmng3set_ntat_utdbase_h_udt.value);
        iowrite32(1 << (ntmng3_index / 8), &gp_yd_ndev->reg->ntmng3set_ntat_utdlimit_l_udt.value);
        iowrite32(1 << (ntmng3_index / 8), &gp_yd_ndev->reg->ntmng3set_ntat_utdlimit_h_udt.value);
        iowrite32(1 << (ntmng3_index / 8), &gp_yd_ndev->reg->ntmng3set_ntat_tdbase_l_udt.value);
        iowrite32(1 << (ntmng3_index / 8), &gp_yd_ndev->reg->ntmng3set_ntat_tdbase_h_udt.value);

        return ret;
}


static int run_nt_cv_test_case_129(void *para) {
        int ret = CV_TO_BE_CONFIRMED;
        uint64_t addr = gp_yd_ndev->bar2_base + g_nt_config_sw[0].ntmsg_base[6];

        /* case 129(ntmsg outbound) and 133(ntmng inbound) */
        /* send ntmsg to host2 */
        printk("access bar2: 0x%llx", addr);
        write_ep_bar(2, addr - gp_yd_ndev->bar2_base, 0x12345678);

        return ret;
}

static int run_nt_cv_test_case_131(void *para) {
        int ret = CV_TO_BE_CONFIRMED;
        uint64_t addr = gp_yd_ndev->bar2_base + g_nt_config_sw[0].db_base[6];

        /* case 131(doorbell outbound) and 134(doorbell inbound) */
        /* send doorbell to host2 */
        printk("access bar2: 0x%llx", addr);
        write_ep_bar(2, addr - gp_yd_ndev->bar2_base, 0xa5a5a5a5);

        return ret;
}


//atu EP3 EP4 host1 host2 EP5 EP6
static int run_nt_cv_test_case_136(void *para) {
        
        int ret=CV_PASS;
        uint32_t win_index = 2;
        uint64_t utd_base = gp_yd_ndev->bar2_base;
        uint64_t read_addr;
        uint32_t rd_val;
        uint32_t wr_val=0x55555555;
        uint64_t val;


        val = ioread32(&gp_yd_ndev->reg->ntmng3a_ntat[win_index].value);
        read_addr = val;
        val = ioread32(&gp_yd_ndev->reg->ntmng3b_ntat[win_index].value);
        read_addr |= val << 32;

        write_ep_bar(2,read_addr-utd_base,wr_val);

        rd_val=read_ep_bar(2, read_addr-utd_base);

        if(rd_val != wr_val)
        {
                ret = CV_FAIL;
        }
        return ret;
}       

static int set_idmap_disable_1(void *para) {

        int ret=CV_PASS;
        uint32_t case_id=200;
        uint32_t station_id = 0;
        start_fw_case_test(case_id, &station_id, 1);
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);
        return ret;
}


static int set_idmap_disable_0(void *para) {

        int ret=CV_PASS;
        uint32_t case_id=201;
        uint32_t station_id = 0;
        start_fw_case_test(case_id, &station_id, 1);
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);
        return ret;
}


static int run_nt_cv_test_case_138(void *para) {
        
        int ret=CV_PASS;
        uint32_t win_index = 3;
        uint64_t utd_base = gp_yd_ndev->bar2_base;
        uint64_t read_addr;
        uint32_t rd_val=0;
        uint32_t val_bak=0;
        uint32_t wr_val=0x55555555;

        uint64_t val;


        val = ioread32(&gp_yd_ndev->reg->ntmng3a_ntat[win_index].value);
        read_addr = val;
        val = ioread32(&gp_yd_ndev->reg->ntmng3b_ntat[win_index].value);
        read_addr |= val << 32;

        val_bak=read_ep_bar(2, read_addr-utd_base);
        write_ep_bar(2,read_addr-utd_base,wr_val);

        rd_val=read_ep_bar(2, read_addr-utd_base);

        printk("rd val = 0x%x\n",rd_val);
        if(rd_val != wr_val)
        {
                ret = CV_FAIL;
        }
        write_ep_bar(2,read_addr-utd_base,val_bak);

        return ret;
} 


static int run_nt_cv_test_case_139(void *para) {
        
        int ret=CV_PASS;
        uint32_t win_index = 3;
        uint64_t utd_base = gp_yd_ndev->bar2_base;
        uint64_t read_addr;
        uint32_t rd_val=0;
        uint32_t val_bak=0;
        uint32_t wr_val=0x55555555;
        uint64_t val;


        val = ioread32(&gp_yd_ndev->reg->ntmng3a_ntat[win_index].value);
        read_addr = val;
        val = ioread32(&gp_yd_ndev->reg->ntmng3b_ntat[win_index].value);
        read_addr |= val << 32;

        val_bak=read_ep_bar(2, read_addr-utd_base);
        write_ep_bar(2,read_addr-utd_base,wr_val);

        rd_val=read_ep_bar(2, read_addr-utd_base);

        if(rd_val != wr_val)
        {
                ret = CV_FAIL;
        }
        write_ep_bar(2,read_addr-utd_base,val_bak);
        return ret;
}


static int run_nt_cv_test_case_144(void *para)
{
        int ret=CV_PASS;
        uint32_t case_id=144;
        uint32_t station_id = 0;
        uint64_t utd_base = gp_yd_ndev->bar2_base;
        uint64_t td_base = 0xe0000000;
        uint32_t rd_val;
        uint32_t wr_val=0x55555555;

        uint64_t utd_base_bak[256] = {0};
        uint64_t utd_limit_bak[256] = {0};
        uint64_t td_base_bak[256] = {0};
        uint64_t val;

        /*save nt lut data */
        for (uint32_t i = 0; i < 256; i++) {
                val = ioread32(&gp_yd_ndev->reg->ntmng3a_ntat[i].value);
                utd_base_bak[i] = val;
                val = ioread32(&gp_yd_ndev->reg->ntmng3b_ntat[i].value);
                utd_base_bak[i] |= val << 32;

                val = ioread32(&gp_yd_ndev->reg->ntmng3c_ntat[i].value);
                utd_limit_bak[i] = val;
                val = ioread32(&gp_yd_ndev->reg->ntmng3d_ntat[i].value);
                utd_limit_bak[i] |= val << 32;

                val = ioread32(&gp_yd_ndev->reg->ntmng3e_ntat[i].value);
                td_base_bak[i] = val;
                val = ioread32(&gp_yd_ndev->reg->ntmng3f_ntat[i].value);
                td_base_bak[i] |= val << 32;
        }

        for (uint32_t i = 0; i < 256; i++) {

                val=utd_base+i*0x100000;
                iowrite32(val & 0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3a_ntat[i].value);
                iowrite32((val >>32) & 0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3b_ntat[i].value);

                val=val+((i+1)*0x100000)-1;
                iowrite32(val & 0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3c_ntat[i].value);
                iowrite32((val >>32) & 0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3d_ntat[i].value);

                val=td_base;
                iowrite32(val & 0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3e_ntat[i].value);
                iowrite32((val >>32) & 0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3f_ntat[i].value);
        }
        
        iowrite32(0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3set_ntat_utdbase_l_udt.value);
        iowrite32(0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3set_ntat_utdbase_h_udt.value);
        iowrite32(0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3set_ntat_utdlimit_l_udt.value);
        iowrite32(0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3set_ntat_utdlimit_h_udt.value);
        iowrite32(0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3set_ntat_tdbase_l_udt.value);
        iowrite32(0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3set_ntat_tdbase_h_udt.value);


        start_fw_case_test(case_id, &station_id, 1);
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        for (uint32_t i = 0; i < 256; i++)
        {
                write_ep_bar(2,i*0x100000,wr_val);
                rd_val=read_ep_bar(2, i*0x100000);
                if(rd_val != wr_val)
                {
                        ret = CV_FAIL;
                        printk("i=%d addr=0x%llx rd_val=0x%x\n",i,utd_base+i*0x100000,rd_val);
                }
        }

         /*recover nt lut data */
        for (uint32_t i = 0; i < 256; i++) {
                val=utd_base_bak[i];
                iowrite32(val & 0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3a_ntat[i].value);
                iowrite32((val >>32) & 0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3b_ntat[i].value);

                val=utd_limit_bak[i];
                iowrite32(val & 0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3c_ntat[i].value);
                iowrite32((val >>32) & 0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3d_ntat[i].value);

                val=td_base_bak[i];
                iowrite32(val & 0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3e_ntat[i].value);
                iowrite32((val >>32) & 0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3f_ntat[i].value);
        }
        iowrite32(0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3set_ntat_utdbase_l_udt.value);
        iowrite32(0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3set_ntat_utdbase_h_udt.value);
        iowrite32(0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3set_ntat_utdlimit_l_udt.value);
        iowrite32(0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3set_ntat_utdlimit_h_udt.value);
        iowrite32(0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3set_ntat_tdbase_l_udt.value);
        iowrite32(0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3set_ntat_tdbase_h_udt.value);

        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);
        return ret;

}


static int run_nt_cv_test_case_145(void *para)
{
        int ret=CV_PASS;
        uint32_t case_id=145;
        uint32_t station_id = 0;
        uint32_t win_index = 2;
        uint64_t utd_base = gp_yd_ndev->bar2_base;
        uint64_t read_addr;
        uint32_t rd_val;
        uint32_t wr_val=0x55555555;
        ntmng1_ntid_t ntid_bak[256];
        uint64_t val;

        val = ioread32(&gp_yd_ndev->reg->ntmng3a_ntat[win_index].value);
        read_addr = val;
        val = ioread32(&gp_yd_ndev->reg->ntmng3b_ntat[win_index].value);
        read_addr |= val << 32;

        start_fw_case_test(case_id, &station_id, 1);
         wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);
        
        for (uint32_t i = 0; i < 256; i++)
        {
                ntmng1_ntid_t tmp_val;
                tmp_val.value=ioread32(&gp_yd_ndev->reg->ntmng1_ntid[i].value);
                ntid_bak[i].value=tmp_val.value;
                tmp_val.value=0x0;
                iowrite32(tmp_val.value, &gp_yd_ndev->reg->ntmng1_ntid[i].value);
  
        }
        iowrite32(0xFFFFFFFF, &gp_yd_ndev->reg->ntmng1_ntid_udt.value);

        for (uint32_t i = 0; i < 256; i++)
        {
                ntmng1_ntid_t tmp_val;
                tmp_val.value=0x0;
                tmp_val.srcid=0x0000;
                tmp_val.vld=0x1;

                iowrite32(tmp_val.value, &gp_yd_ndev->reg->ntmng1_ntid[i].value);
                iowrite32(1 << (i / 8), &gp_yd_ndev->reg->ntmng1_ntid_udt.value);

                write_ep_bar(2,read_addr-utd_base,wr_val);
                rd_val=read_ep_bar(2, read_addr-utd_base);

                if(rd_val != wr_val)
                {
                        ret = CV_FAIL;
                        printk("i=%d rd_val=0x%x\n",i,rd_val);
                }

                tmp_val.value=0x0;
                iowrite32(tmp_val.value, &gp_yd_ndev->reg->ntmng1_ntid[i].value);
                iowrite32(1 << (i / 8), &gp_yd_ndev->reg->ntmng1_ntid_udt.value);
        }


        // for (uint32_t i = 0; i < 256; i++)
        // {
        //         iowrite32(ntid_bak[i].value, &gp_yd_ndev->reg->ntmng1_ntid[i].value);
        // }
        //  iowrite32(0xFFFFFFFF, &gp_yd_ndev->reg->ntmng1_ntid_udt.value);

        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);
        return ret;
}

void *p_bar4 = NULL;
static int run_nt_cv_test_case_152(void *para) {
        int ret = CV_TO_BE_CONFIRMED;
        uint32_t case_id = 152;
        uint64_t payload[4];
        uint64_t utd_base, utd_limit, td_base;
        uint64_t bar4_base;

        bar4_base = pci_resource_start(gp_iep_dev, 4);
        if (!p_bar4)
                p_bar4 = (void *)ioremap(bar4_base, pci_resource_len(gp_iep_dev, 4));

        utd_base = bar4_base;
        utd_limit = utd_base + 0x100000;
        td_base = 0x10c0000000;

        payload[0] = 0 | (12 << 8);
        payload[1] = utd_base;
        payload[2] = utd_limit;
        payload[3] = td_base;
        start_fw_case_test(case_id, (uint32_t *)payload, sizeof(payload));

        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        printk("access bar4: 0x%llx", utd_base - bar4_base);
        iowrite32(0x123, p_bar4 + utd_base - bar4_base);

        return ret;
}

static int run_nt_cv_test_case_153(void *para) {
        int ret = CV_TO_BE_CONFIRMED;
        uint32_t case_id = 152;
        uint64_t payload[4];
        uint64_t utd_base, utd_limit, td_base;
        uint64_t bar4_base;

        bar4_base = pci_resource_start(gp_iep_dev, 4);
        if (!p_bar4)
                p_bar4 = (void *)ioremap(bar4_base, pci_resource_len(gp_iep_dev, 4));

        utd_base = bar4_base + 0x100000;
        utd_limit = utd_base + 0x100000;
        td_base = g_nt_config_sw[0].td_base[3];

        payload[0] = 0 | (12 << 8);
        payload[1] = utd_base;
        payload[2] = utd_limit;
        payload[3] = td_base;
        start_fw_case_test(case_id, (uint32_t *)payload, sizeof(payload));

        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        printk("access bar4: 0x%llx", utd_base - bar4_base);
        iowrite32(0x123, p_bar4 + utd_base - bar4_base);

        return ret;
}

static int run_nt_cv_test_case_155(void *para) {
        int ret = CV_TO_BE_CONFIRMED;
        uint64_t utd_base, td_base;

        /* host0 -> EP3 */
        utd_base = gp_yd_ndev->bar2_base + g_nt_config_sw[0].utd_base[3];
        td_base = 0x10c0000000;
        for (uint32_t i = 0; i < 256; i++) {
                uint64_t val, ntmng3_utd_base;
                val = ioread32(&gp_yd_ndev->reg->ntmng3a_ntat[i].value);
                ntmng3_utd_base = val;
                val = ioread32(&gp_yd_ndev->reg->ntmng3b_ntat[i].value);
                ntmng3_utd_base |= val << 32;
                if (ntmng3_utd_base == utd_base) {
                        printk("modify win%d td base to: 0x%llx", i, td_base);
                        iowrite32(td_base & 0xFFFFFFFF, &gp_yd_ndev->reg->ntmng3e_ntat[i].value);
                        iowrite32(td_base >> 32, &gp_yd_ndev->reg->ntmng3f_ntat[i].value);
                        iowrite32(1 << (i / 8), &gp_yd_ndev->reg->ntmng3set_ntat_tdbase_l_udt.value);
                        iowrite32(1 << (i / 8), &gp_yd_ndev->reg->ntmng3set_ntat_tdbase_h_udt.value);
                        break;
                }
        }

        printk("access bar2: 0x%llx", utd_base - gp_yd_ndev->bar2_base);
        write_ep_bar(2, utd_base - gp_yd_ndev->bar2_base, 0x123);

        return ret;
}

static int run_nt_cv_test_case_158(void *para) {
        int ret = CV_TO_BE_CONFIRMED;

        test_nt_cv_fw_case(158, NT_CV_TIMEOUT);

        return ret;
}

static int run_nt_cv_test_case_159(void *para) {
        int ret;
        uint32_t case_id = 159;
        uint32_t payload = 0;   /* station 0, ntf 0 */
        uint32_t cfg_space_cmd;
        uint64_t addr = gp_yd_ndev->bar2_base + g_nt_config_sw[0].utd_base[3];

        start_fw_case_test(case_id, &payload, 2);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* set iep msen to 0 */
        read_ep_config_space(0x4, &cfg_space_cmd, 1);
        cfg_space_cmd &= ~(1 << 1);
        write_ep_config_space(0x4, cfg_space_cmd, 1);
        printk("[case %d] set iep msen to 0", case_id);

        /* access memory */
        printk("access bar2: 0x%llx", addr);
        read_ep_bar(2, addr - gp_yd_ndev->bar2_base);

        /* set iep msen to 1 */
        cfg_space_cmd |= 1 << 1;
        write_ep_config_space(0x4, cfg_space_cmd, 1);
        printk("[case %d] set iep msen to 1", case_id);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case_160(void *para) {
        int ret;
        uint32_t case_id = 160;
        uint32_t payload = 0 | (10 << 8);       /* station 0, ntf 10 */
        uint64_t addr = gp_yd_ndev->bar2_base + g_nt_config_sw[0].db_base[5];

        start_fw_case_test(case_id, &payload, 2);

        /* waiting for firmware to be ready */
        wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_WAIT);

        /* access memory */
        printk("access bar2: 0x%llx", addr);
        write_ep_bar(2, addr - gp_yd_ndev->bar2_base, 0x123);

        ret = wait_fw_case_state(case_id, NT_CV_TIMEOUT, CV_NT_CASE_STA_END);

        return ret;
}

static int run_nt_cv_test_case(uint32_t case_id, void *para) {
        int ret = -1;

        if (case_id >= sizeof(g_nt_cv_test_case) / sizeof(g_nt_cv_test_case[0])) {
                printk("Invalid case id: %d", case_id);
                return ret;
        }

        if (g_nt_cv_test_case[case_id]) {
                printk("Running NT CV case %d", case_id);
                ret = g_nt_cv_test_case[case_id](NULL);
                g_nt_cv_report[case_id].run_times++;
                g_nt_cv_report[case_id].success_times += ret == 0;
                g_nt_cv_report[case_id].ret = ret;
                printk("NT CV case %d ret: %d", case_id, ret);
        } else {
                printk("Case %d is not implemented.", case_id);
        }

        return ret;
}

static void show_nt_cv_report(void) {
        uint32_t run_case_num = 0;
        uint32_t run_manual_case_num = 0;
        uint32_t success_case_num = 0;
        uint32_t total_run_case_num = 0;
        uint32_t total_success_case_num = 0;

        printk("======================= NT CV Test Report ========================");
        printk("  Case ID  |  run times  |  success rate  |  the latest ret code ");
        for (uint32_t i = 0; i < sizeof(g_nt_cv_report) / sizeof(g_nt_cv_report[0]); i++) {
                if (g_nt_cv_report[i].run_times != 0) {
                        run_case_num++;
                        total_run_case_num += g_nt_cv_report[i].run_times;
                        total_success_case_num += g_nt_cv_report[i].success_times;
                        run_manual_case_num += g_nt_cv_report[i].ret == 0xfffe;
                        success_case_num += g_nt_cv_report[i].ret == 0;
                        printk("    %3d         %3d             %3d%%               0x%04x", i, g_nt_cv_report[i].run_times,
                                g_nt_cv_report[i].success_times * 100 / g_nt_cv_report[i].run_times, g_nt_cv_report[i].ret);
                }
        }
        printk("Current run case: %d, success case: %d, success rate: %d%%, auto success rate: %d%%",
                run_case_num, success_case_num, success_case_num * 100 / run_case_num, success_case_num * 100 / (run_case_num - run_manual_case_num));
        printk("Total run case: %d, success case: %d, success rate: %d%%", total_run_case_num, total_success_case_num, total_success_case_num * 100 / total_run_case_num);
        printk("==================================================================");
}

static void run_test_cases(void) {
        /* test cases */
        for (uint32_t n = 0; n < test_times; n++) {
                printk("---------------------- test round %d -------------------------", n);
                if (case_count != 0) {
                        for (uint32_t i = 0; i < case_count; i++)
                                run_nt_cv_test_case(case_list[i], NULL);
                } else {
                        if (case_id == -1) {
                                for (uint32_t i = 0; i < sizeof(g_nt_cv_test_case) / sizeof(g_nt_cv_test_case[0]); i++)
                                        run_nt_cv_test_case(i, NULL);
                        }
                        else {
                                run_nt_cv_test_case(case_id, NULL);
                        }
                }
                printk("--------------------------------------------------------");
        }

        /* show test report */
        if (show_report)
                show_nt_cv_report();
}

static void nt_cv_work_handler(struct work_struct *work)
{
        /* test case */
        run_test_cases();
}

static int run_test_set(const char *val, const struct kernel_param *kp) {
        int ret;

        ret = param_set_bool(val, kp);
        if (ret) {
                return ret;
        } else if (run_test) {
#if USE_WORKQUEUE
                if (!schedule_work(&g_nt_cv_work)) {
                        printk("NT CV work already pending!\n");
                }
#else
                /* test case */
                run_test_cases();
#endif
                run_test = false;
        }

        printk("\n");

        return 0;
}

static int run_test_get(char *val, const struct kernel_param *kp)
{
	return param_get_bool(val, kp);
}

static int run_nt_config_set(const char *val, const struct kernel_param *kp) {
        int ret;

        ret = param_set_bool(val, kp);
        if (ret) {
                printk("ret: %d", ret);
                return ret;
        } else if (run_nt_config) {
                printk("ok\n");
                nt_cross_partition_config();
                run_nt_config = false;
        }
        printk("run_nt_config: %d", run_nt_config);

        return 0;
}

static int run_nt_config_get(char *val, const struct kernel_param *kp)
{
	return param_get_bool(val, kp);
}



static int idmap_disable_set(const char *val, const struct kernel_param *kp) {
        int ret;

        ret = param_set_bool(val, kp);
        if (ret) {
                printk("ret: %d", ret);
                return ret;
        } else if (idmap_disable) {
                printk("idmap_disable set 1\n");
                set_idmap_disable_1(NULL);
        }
        else if (!idmap_disable){
                set_idmap_disable_0(NULL);
                printk("idmap_disable set 0 \n");
        }
        printk("run_nt_config: %d", run_nt_config);

        return 0;
}

static int idmap_disable_get(char *val, const struct kernel_param *kp)
{
	return param_get_bool(val, kp);
}

static int __init run_test_init(void) {
        unsigned long bar0_start;

        gp_iep_dev = pci_get_device(NTB_EP_VENDOR_ID, NTB_EP_DEVICE_ID, NULL);
        if (!gp_iep_dev) {
                printk("Error: failed to get ntb iep device of type pci_dev!\n");
                return 1;
        } else {
                gp_yd_ndev = pci_get_drvdata(gp_iep_dev);
                if (!gp_yd_ndev) {
                        printk("Error: failed to get yd_ntb_dev_t from pci_dev!\n");
                        return 1;
                }
                printk("NTB iep: %x:%x.%x", gp_iep_dev->bus->number, (gp_iep_dev->devfn >> 3) & 0x1F, gp_iep_dev->devfn & 0x7);

                gp_idsp_dev = pci_upstream_bridge(gp_iep_dev);
                if (!gp_idsp_dev) {
                        printk("Error: failed to get ntb idsp device of type pci_dev!\n");
                        return 1;
                }
                printk("NTB idsp: %x:%x.%x", gp_idsp_dev->bus->number, (gp_idsp_dev->devfn >> 3) & 0x1F, gp_idsp_dev->devfn & 0x7);
        }

        /* init NT CV workqueue */
        INIT_WORK(&g_nt_cv_work, nt_cv_work_handler);

        /* set rsvint */
        bar0_start = pci_resource_start(gp_iep_dev, 0);
        iowrite32((bar0_start + NT_CV_RSVINT_ADDR_OFF) | 0x1, &gp_yd_ndev->reg->ntmng8_rsvint_base_l_set[NT_NTMNG8_RSVINT_SIZE - 1]);
        iowrite32(bar0_start >> 32, &gp_yd_ndev->reg->ntmng8_rsvint_base_h_set[NT_NTMNG8_RSVINT_SIZE - 1]);

        printk("NT CV Test module loaded successfully.\n");

        return 0;
}

static void __exit run_test_exit(void) {
        flush_work(&g_nt_cv_work);

        printk("NT CV Test module unloaded.\n");
}

module_init(run_test_init);
module_exit(run_test_exit);
