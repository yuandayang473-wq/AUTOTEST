#ifndef __YD_NTB_COMMON_H_
#define __YD_NTB_COMMON_H_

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


#define DEBUG   1

#define NTB_NTID_CNT                                256 /* ntmng1 */
#define NT_WIN_CNT                                  256 /* ntmng3 */
#define NT_MSG_CNT                                  16  /* ntmng4 & ntmng5 */
#define NT_DB_CNT                                   16  /* ntmng6 & ntmng7 */

#define NT_MSG_SIZE                                 8

#define NT_NTMNG8_RSVINT_SIZE                       8
#define NT_NTMNG9_DW_SIZE                           8
#define NT_NTMNG10_DW_SIZE                          56
#define NT_NTMNG18_LOG_DW_SIZE                      144
#define NT_NTMNG19_LOG_DW_SIZE                      252
#define NT_NTMNG20_LOG_DW_SIZE                      126

#define NT_MNGAER_HEADER_LOG_DW_SIZE                4
#define NT_MNGAER_OHC_LOG_DW_SIZE                   3
#define NT_MNGAER_OHCE_LOG_DW_SIZE                  4
#define NT_MNGAER_PREFIX_LOG_DW_SIZE                4

#define NT_CFG_IN_SIZE                              2

#define NTB_RSVINT_OFFSET                           0x8000

#define NTB_NTF_PORT_NUM                            16


enum yd_mem_type {
    YD_ADDR_TYPE_32 = 0,
    YD_ADDR_TYPE_64,
};

typedef enum {
    NTF_RSV_CODE_CS_SET = 1,
    NTF_RSV_CODE_DM_SET,        /*DM: doorbell and msg*/
    NTF_RSV_CODE_SN_SET,        /*SN: src ntf index*/
    NTF_RSV_CODE_WIN_SET,
    NTF_RSV_CODE_LB_SET,        /*设置本switch 本partition的 ntf bus range*/
    NTF_RSV_CODE_LB_GET,
    NTF_RSV_CODE_RB_SET,
    NTF_RSV_CODE_RID_SET,       /*org id*/
    NTF_RSV_CODE_WIN_SET_EXT,
}ntf_rsv_code_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t NTB_en                             : 9;
        uint32_t NTB_dev_num                        : 5;
        uint32_t ntb_dspep_bus_master_func_en       : 1;
        uint32_t dbg0_en                            : 1;
        uint32_t dbg1_en                            : 1;
        uint32_t                                    : 15;
    };
}ntmng0_0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t OHC                                : 5;
        uint32_t                                    : 27;
    };
}ntmng0_1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t pv                                 : 1;
        uint32_t pasid                              : 20;
        uint32_t                                    : 11;
    };
}ntmng0_OHCA1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t Av                                 : 1;
        uint32_t ama                                : 3;
        uint32_t hv                                 : 2;
        uint32_t ph                                 : 2;
        uint32_t st_l                               : 8;
        uint32_t st_h                               : 8;
        uint32_t                                    : 8;
    };
}ntmng0_OHCB_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t t                                  : 1;
        uint32_t k                                  : 1;
        uint32_t rsv                                : 1;
        uint32_t Sub_stream                         : 3;
        uint32_t Stream_ID                          : 8;
        uint32_t PR_Sent_Counter                    : 8;
        uint32_t Requester_Segment                  : 8;
        uint32_t                                    : 2;
    };
}ntmng0_OHCC_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_hotrst                         : 1;
        uint32_t                                    : 7;
        uint32_t core_clear_en                      : 1;
        uint32_t                                    : 23;
    };
}ntmng0_hotrst_ctl_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t vector                             : 5;
        uint32_t                                    : 27;
    };
}ntmng0_ntbmsi_allocate_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t sel                                : 1;
        uint32_t                                    : 31;
    };
}ntmng0_ntfmsi_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t vector                             : 5;
        uint32_t                                    : 27;
    };
}ntmng0_ntfmsi_allocate_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t trigger                            : 1;
        uint32_t                                    : 31;
    };
}ntmng0_ntbmsi_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t nt_2nd_rst_udt_sts0                : 1;
        uint32_t                                    : 7;
        uint32_t nt_2nd_rst_udt_sts1                : 1;
        uint32_t                                    : 7;
        uint32_t ntb_flushend                       : 1;
        uint32_t                                    : 15;
    };
}ntmng0_hotrst_sts_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t                                    : 24;
        uint32_t NT_DSP_UDT_sts                     : 1;
        uint32_t                                    : 7;
    };
}ntmng0_dsp_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t nt_dsp_bme_udt_sts                 : 1;
        uint32_t                                    : 7;
        uint32_t nt_ep_bme_udt_sts                  : 1;
        uint32_t                                    : 23;
    };
}ntmng0_bmen_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t idb                                : 1;
        uint32_t                                    : 7;
        uint32_t imsg                               : 1;
        uint32_t                                    : 23;
    };
}ntmng0_source_is_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t idb0                               : 1;
        uint32_t                                    : 7;
        uint32_t idb1                               : 1;
        uint32_t                                    : 7;
        uint32_t idb2                               : 1;
        uint32_t                                    : 7;
        uint32_t idb3                               : 1;
        uint32_t                                    : 7;
    };
}ntmng0_idb_is_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t imsg0                              : 1;
        uint32_t                                    : 7;
        uint32_t imsg1                              : 1;
        uint32_t                                    : 7;
        uint32_t imsg2                              : 1;
        uint32_t                                    : 7;
        uint32_t imsg3                              : 1;
        uint32_t                                    : 7;
    };
}ntmng0_imsg_is_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t smlh_link_up                       : 1;
        uint32_t                                    : 31;
    };
}ntmng0_idsp_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t smlh_link_up                       : 1;
        uint32_t                                    : 31;
    };
}ntmng0_iep_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t inta                               : 1;
        uint32_t                                    : 7;
        uint32_t intb                               : 1;
        uint32_t                                    : 7;
        uint32_t intc                               : 1;
        uint32_t                                    : 7;
        uint32_t intd                               : 1;
        uint32_t                                    : 7;
    };
}ntmng0_intx_reg_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t inta                               : 1;
        uint32_t                                    : 7;
        uint32_t intb                               : 1;
        uint32_t                                    : 7;
        uint32_t intc                               : 1;
        uint32_t                                    : 7;
        uint32_t intd                               : 1;
        uint32_t                                    : 7;
    };
}ntmng0_intx_regset_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t SnP0_ntbint_err_msk                : 1;    /*0*/
        uint32_t NT_DSP_UDT_msk                     : 1;    /*1*/
        uint32_t nt_2nd_rst_udt_sts0_msk            : 1;    /*2*/
        uint32_t nt_2nd_rst_udt_sts1_msk            : 1;    /*3*/
        uint32_t nt_dsp_bme_udt_sts_msk             : 1;    /*4*/
        uint32_t nt_ep_bme_udt_sts_msk              : 1;    /*5*/
        uint32_t rsvint_msk                         : 1;    /*6*/
        uint32_t is_idb_msk                         : 1;    /*7*/
        uint32_t is_imsg_msk                        : 1;    /*8*/
        uint32_t is_idb0_msk                        : 1;    /*9*/
        uint32_t is_idb1_msk                        : 1;    /*10*/
        uint32_t is_idb2_msk                        : 1;    /*11*/
        uint32_t is_idb3_msk                        : 1;    /*12*/
        uint32_t is_imsg0_msk                       : 1;    /*13*/
        uint32_t is_imsg1_msk                       : 1;    /*14*/
        uint32_t is_imsg2_msk                       : 1;    /*15*/
        uint32_t is_imsg3_msk                       : 1;    /*16*/
        uint32_t ntb_flushend_msk                   : 1;    /*17*/
        uint32_t                                    : 14;
    };
}ntmng0_mask0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_func_dsp_udt                   : 1;    /*0*/
        uint32_t ntb_func_dsp_bme_udt               : 1;    /*1*/
        uint32_t ntb_func_ep_bme_udt                : 1;    /*2*/
        uint32_t ntb_func_2nd_rst_udt               : 1;    /*3*/
        uint32_t ntb_func_flushend                  : 1;    /*4*/
        uint32_t ntb_func_poison                    : 1;    /*5*/
        uint32_t ntb_func_ecrc                      : 1;    /*6*/
        uint32_t ntb_func_ur                        : 1;    /*7*/
        uint32_t ntb_func_malf                      : 1;    /*8*/
        uint32_t ntb_func_excepation                : 1;    /*9*/
        uint32_t ntb_func_ntmng16_rsv               : 1;    /*10*/
        uint32_t ntb_err_dsp_sts                    : 1;    /*11*/
        uint32_t ntb_hostclr_sts                    : 1;    /*12*/
        uint32_t ntb_rsvint                         : 1;    /*13*/
        uint32_t ntb_ntmng11_more_done              : 1;    /*14*/
        uint32_t ntb_ntmng11_asynfifofull_new_done  : 1;    /*15*/
        uint32_t ntb_ntmng11_msi_full_sw_err        : 1;    /*16*/
        uint32_t                                    : 15;
    };
}ntmng0_first_int_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t en                                 : 2;
        uint32_t                                    : 30;
    };
}ntmng0_ntb_dbg_ctrl_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t tx_buf_full_enable                 : 1;
        uint32_t lut_fifo_full_enable               : 1;
        uint32_t ntf_buf_full_enable                : 1;
        uint32_t cpl_buf_full_enable                : 1;
        uint32_t msi_buf_full_enable                : 1;
        uint32_t rx_buf_full_enable                 : 1;
        uint32_t                                    : 26;
    };
}ntmng0_ntb_pfmon_en_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t tx_buf_full_vector                 : 1;
        uint32_t lut_fifo_full_vector               : 1;
        uint32_t ntf_buf_full_vector                : 1;
        uint32_t cpl_buf_full_vector                : 1;
        uint32_t msi_buf_full_vector                : 1;
        uint32_t rx_buf_full_vector                 : 1;
        uint32_t                                    : 26;
    };
}ntmng0_ntb_pfmon_sts_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t srcid          : 16;
        uint32_t tgtdf          : 8;
        uint32_t vld            : 1;
        uint32_t                : 7;
    };
}ntmng1_ntid_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done;
    };
}ntmng1_ntid_udt_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t mem_space_en       : 1;
        uint32_t bus_master_en      : 1;
        uint32_t mps                : 3;
        uint32_t                    : 11;
        uint32_t id                 : 16;
    };
}ntmng2_fabric_ntb_dsp_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ecrc_chk_en        : 1;
        uint32_t mem_space_en       : 1;
        uint32_t bus_master_en      : 1;
        uint32_t mps                : 3;
        uint32_t                    : 10;
        uint32_t id                 : 16;
    };
}ntmng2_fabric_ntb_ep_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t segment            : 9;
        uint32_t sts                : 1;
        uint32_t                    : 22;
    };
}ntmng2_fabric_fm_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t hot_reset          : 1;
        uint32_t                    : 1;
    };
}ntmng2_fabric_func_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t s0_p0_group        : 4;
        uint32_t s0_p1_group        : 4;
        uint32_t s0_p2_group        : 4;
        uint32_t s0_p3_group        : 4;
        uint32_t s1_p0_group        : 4;
        uint32_t s1_p1_group        : 4;
        uint32_t s1_p2_group        : 4;
        uint32_t s1_p3_group        : 4;
    };
}ntmng2_fabric_top_0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t s2_p0_group        : 4;
        uint32_t s2_p1_group        : 4;
        uint32_t s2_p2_group        : 4;
        uint32_t s2_p3_group        : 4;
        uint32_t s3_p0_group        : 4;
        uint32_t s3_p1_group        : 4;
        uint32_t s3_p2_group        : 4;
        uint32_t s3_p3_group        : 4;
    };
}ntmng2_fabric_top_1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t s4_p0_group        : 4;
        uint32_t s4_p1_group        : 4;
        uint32_t s4_p2_group        : 4;
        uint32_t s4_p3_group        : 4;
        uint32_t s5_p0_group        : 4;
        uint32_t s5_p1_group        : 4;
        uint32_t s5_p2_group        : 4;
        uint32_t s5_p3_group        : 4;
    };
}ntmng2_fabric_top_2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t s6_p0_group        : 4;
        uint32_t s6_p1_group        : 4;
        uint32_t s6_p2_group        : 4;
        uint32_t s6_p3_group        : 4;
        uint32_t s7_p0_group        : 4;
        uint32_t s7_p1_group        : 4;
        uint32_t s7_p2_group        : 4;
        uint32_t s7_p3_group        : 4;
    };
}ntmng2_fabric_top_3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t s8_p0_group        : 4;
        uint32_t s8_p1_group        : 4;
        uint32_t s8_p2_group        : 4;
        uint32_t s8_p3_group        : 4;
        uint32_t s10_p0_group       : 4;
        uint32_t s11_p0_group       : 4;
        uint32_t                    : 8;
    };
}ntmng2_fabric_top_4_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t ntmng2_fabric_cfg  : 3;
        uint32_t                    : 29;
    };
}ntmng2_fabric_cfg_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_ecrc_gen_en    : 1;
        uint32_t                    : 31;
    };
}ntmng2_fabric_pub_g0_info0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_ecrc_gen_en    : 1;
        uint32_t                    : 31;
    };
}ntmng2_fabric_pub_g1_info0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_ecrc_gen_en    : 1;
        uint32_t                    : 31;
    };
}ntmng2_fabric_pub_g2_info0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_ecrc_gen_en    : 1;
        uint32_t                    : 31;
    };
}ntmng2_fabric_pub_g3_info0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_ecrc_gen_en    : 1;
        uint32_t                    : 31;
    };
}ntmng2_fabric_pub_g4_info0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_ecrc_gen_en    : 1;
        uint32_t                    : 31;
    };
}ntmng2_fabric_pub_g5_info0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_ecrc_gen_en    : 1;
        uint32_t                    : 31;
    };
}ntmng2_fabric_pub_g6_info0_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_ecrc_gen_en    : 1;
        uint32_t                    : 31;
    };
}ntmng2_fabric_pub_g7_info0_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t done               : 8;
    };
}ntmng2_fabric_pub_cfg_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t utd_base_l         : 32;
    };
}ntmng3a_ntat_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t utd_base_h         : 32;
    };
}ntmng3b_ntat_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t utd_limit_l        : 32;
    };
}ntmng3c_ntat_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t utd_limit_h        : 32;
    };
}ntmng3d_ntat_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t td_base_l          : 32;
    };
}ntmng3e_ntat_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t td_base_h          : 32;
    };
}ntmng3f_ntat_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done               : 32;
    };
}ntmng3set_ntat_utdbase_l_udt_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done               : 32;
    };
}ntmng3set_ntat_utdbase_h_udt_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done               : 32;
    };
}ntmng3set_ntat_utdlimit_l_udt_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done               : 32;
    };
}ntmng3set_ntat_utdlimit_h_udt_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done               : 32;
    };
}ntmng3set_ntat_tdbase_l_udt_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done               : 32;
    };
}ntmng3set_ntat_tdbase_h_udt_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 32;
    };
}ntmng4_obmsg_utd_base_l_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 32;
    };
}ntmng4_obmsg_utd_base_h_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 32;
    };
}ntmng4_obmsg_utd_limit_l_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 32;
    };
}ntmng4_obmsg_utd_limit_h_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 32;
    };
}ntmng4_obmsg_td_base_l_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 32;
    };
}ntmng4_obmsg_td_base_h_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done               : 12;
        uint32_t                    : 20;
    };
}ntmng4_obmsg_cfg_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 32;
    };
}ntmng5_ibmsg_data_dw_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t vld                : 16;
        uint32_t                    : 16;
    };
}ntmng5_ibmsg_set_0_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t vld                : 16;
        uint32_t                    : 16;
    };
}ntmng5_ibmsg_set_1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t vld                : 16;
        uint32_t                    : 16;
    };
}ntmng5_ibmsg_set_2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t vld                : 16;
        uint32_t                    : 16;
    };
}ntmng5_ibmsg_set_3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 16;
        uint32_t                    : 16;
    };
}ntmng5_ibmsg_base_addr_l_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 16;
        uint32_t                    : 16;
    };
}ntmng5_ibmsg_base_addr_h_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 16;
        uint32_t                    : 16;
    };
}ntmng5_ibmsg_limit_addr_l_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 16;
        uint32_t                    : 16;
    };
}ntmng5_ibmsg_limit_addr_h_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done               : 8;
        uint32_t                    : 24;
    };
}ntmng5_ibmsg_cfg_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 32;
    };
}ntmng6_odb_utd_base_l_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 32;
    };
}ntmng6_odb_utd_base_h_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 32;
    };
}ntmng6_odb_td_base_l_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 32;
    };
}ntmng6_odb_td_base_h_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done               : 8;
        uint32_t                    : 24;
    };
}ntmng6_odb_cfg_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 32;
    };
}ntmng7_idb_data_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t vld0               : 1;
        uint32_t vld1               : 1;
        uint32_t vld2               : 1;
        uint32_t vld3               : 1;
        uint32_t vld4               : 1;
        uint32_t vld5               : 1;
        uint32_t vld6               : 1;
        uint32_t vld7               : 1;
        uint32_t vld8               : 1;
        uint32_t vld9               : 1;
        uint32_t vld10              : 1;
        uint32_t vld11              : 1;
        uint32_t vld12              : 1;
        uint32_t vld13              : 1;
        uint32_t vld14              : 1;
        uint32_t vld15              : 1;
        uint32_t                    : 16;
    };
}ntmng7_idb_set_0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t vld0               : 1;
        uint32_t vld1               : 1;
        uint32_t vld2               : 1;
        uint32_t vld3               : 1;
        uint32_t vld4               : 1;
        uint32_t vld5               : 1;
        uint32_t vld6               : 1;
        uint32_t vld7               : 1;
        uint32_t vld8               : 1;
        uint32_t vld9               : 1;
        uint32_t vld10              : 1;
        uint32_t vld11              : 1;
        uint32_t vld12              : 1;
        uint32_t vld13              : 1;
        uint32_t vld14              : 1;
        uint32_t vld15              : 1;
        uint32_t                    : 16;
    };
}ntmng7_idb_set_1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t vld0               : 1;
        uint32_t vld1               : 1;
        uint32_t vld2               : 1;
        uint32_t vld3               : 1;
        uint32_t vld4               : 1;
        uint32_t vld5               : 1;
        uint32_t vld6               : 1;
        uint32_t vld7               : 1;
        uint32_t vld8               : 1;
        uint32_t vld9               : 1;
        uint32_t vld10              : 1;
        uint32_t vld11              : 1;
        uint32_t vld12              : 1;
        uint32_t vld13              : 1;
        uint32_t vld14              : 1;
        uint32_t vld15              : 1;
        uint32_t                    : 16;
    };
}ntmng7_idb_set_2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t vld0               : 1;
        uint32_t vld1               : 1;
        uint32_t vld2               : 1;
        uint32_t vld3               : 1;
        uint32_t vld4               : 1;
        uint32_t vld5               : 1;
        uint32_t vld6               : 1;
        uint32_t vld7               : 1;
        uint32_t vld8               : 1;
        uint32_t vld9               : 1;
        uint32_t vld10              : 1;
        uint32_t vld11              : 1;
        uint32_t vld12              : 1;
        uint32_t vld13              : 1;
        uint32_t vld14              : 1;
        uint32_t vld15              : 1;
        uint32_t                    : 16;
    };
}ntmng7_idb_set_3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 32;
    };
}ntmng7_idb_base_addr_l_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 32;
    };
}ntmng7_idb_base_addr_h_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done               : 4;
        uint32_t                    : 28;
    };
}ntmng7_idb_cfg_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t addr               : 32;
    };
}ntmng8_rsvint_base_l_set_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t addr               : 32;
    };
}ntmng8_rsvint_base_h_set_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 8;
        uint32_t                    : 24;
    };
}ntmng8_rsvint_sts_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 32;
    };
}ntmng9_hwrsv_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t reg                : 32;
    };
}ntmng10_swrsv_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_cfg0wr_poison_err              : 1;        /*0*/
        uint32_t ntb_cfg1wr_poison_err              : 1;        /*1*/
        uint32_t ntb_memwr_poison_err               : 1;        /*2*/
        uint32_t ntb_tx_poison_err_hit              : 1;        /*3*/
        uint32_t ntf_mwr_poison_err                 : 1;        /*4*/
        uint32_t                                    : 27;
    };
}ntmng11_posion_sts_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_cfg0wr_poison_cnt              : 2;
        uint32_t                                    : 6;
        uint32_t ntb_cfg1wr_poison_cnt              : 2;
        uint32_t                                    : 22;
    };
}ntmng11_posion_cnt0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_memwr_poison_cnt               : 2;
        uint32_t                                    : 30;
    };
}ntmng11_posion_cnt1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_tx_poison_err_hit_cnt          : 2;
        uint32_t                                    : 6;
        uint32_t ntf_mwr_poison_cnt                 : 2;
        uint32_t                                    : 22;
    };
}ntmng11_posion_cnt_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_cfg0wr_poison_mask             : 1;        /*0*/
        uint32_t ntb_cfg1wr_poison_mask             : 1;        /*1*/
        uint32_t ntb_memwr_poison_mask              : 1;        /*2*/
        uint32_t ntb_tx_poison_err_hit_mask         : 1;        /*3*/
        uint32_t ntf_mwr_poison_mask                : 1;        /*4*/
        uint32_t                                    : 27;
    };
}ntmng11_posion_mask_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_cfg0wr_poison_severity         : 1;        /*0*/
        uint32_t ntb_cfg1wr_poison_severity         : 1;        /*2*/
        uint32_t ntb_memwr_poison_severity          : 1;        /*4*/
        uint32_t ntb_tx_poison_err_hit_severity     : 1;        /*7*/
        uint32_t ntf_mwr_poison_severity            : 1;        /*8*/
        uint32_t                                    : 27;
    };
}ntmng11_posion_severity_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntb_posion_HEAD0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntb_posion_HEAD1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntb_posion_HEAD2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntb_posion_HEAD3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntb_posion_OHCA_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntb_posion_OHCB_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntb_posion_OHCC_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntb_posion_OHCE0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntb_posion_OHCE1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntb_posion_OHCE2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntb_posion_OHCE3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntf_posion_HEAD0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntf_posion_HEAD1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntf_posion_HEAD2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntf_posion_HEAD3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntf_posion_OHCA_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntf_posion_OHCB_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntf_posion_OHCC_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntf_posion_OHCE0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntf_posion_OHCE1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntf_posion_OHCE2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng11_ntf_posion_OHCE3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done;
    };
}ntmng11_ntmng1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done1                  : 3;
        uint32_t done2                  : 8;
        uint32_t                        : 21;

    };
}ntmng11_ntmng2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done;
    };
}ntmng11_ntmng3a_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done;
    };
}ntmng11_ntmng3b_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done;
    };
}ntmng11_ntmng3c_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done;
    };
}ntmng11_ntmng3d_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done;
    };
}ntmng11_ntmng3e_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done;
    };
}ntmng11_ntmng3f_t;
typedef union {
    uint32_t value;
    struct {
        uint32_t done;
    };
}ntmng11_ntmng4_t;
typedef union {
    uint32_t value;
    struct {
        uint32_t done;
    };
}ntmng11_ntmng5_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done;
    };
}ntmng11_ntmng6_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done;
    };
}ntmng11_ntmng7_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done;
    };
}ntmng11_more_done_sts_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t done;
    };
}ntmng11_more_done_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t err                            : 1;
        uint32_t                                : 31;
    };
}ntmng11_more_done_err_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t severity                       : 1;
        uint32_t                                : 31;
    };
}ntmng11_more_done_err_severity_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t err                            : 1;
        uint32_t                                : 31;
    };
}ntmng11_asyncfifofull_newdone_err_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t cnt                            : 2;
        uint32_t                                : 30;
    };
}ntmng11_asyncfifofull_newdone_cnt_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t mask                           : 1;
        uint32_t                                : 31;
    };
}ntmng11_asyncfifofull_newdone_msk_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t severity                       : 1;
        uint32_t                                : 31;
    };
}ntmng11_asyncfifofull_newdone_severity_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t err                            : 1;
        uint32_t                                : 31;
    };
}ntmng11_msibuf_full_newtrigger_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t cnt                            : 2;
        uint32_t                                : 30;
    };
}ntmng11_msibuf_full_newtrigger_cnt_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t mask                           : 1;
        uint32_t                                : 31;
    };
}ntmng11_msibuf_full_newtrigger_mask_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t severity                       : 1;
        uint32_t                                : 31;
    };
}ntmng11_msibuf_full_newtrigger_severity_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_cfg1wr_ecrc_err                : 1;    /*0*/
        uint32_t ntb_cfg1rd_ecrc_err                : 1;    /*1*/
        uint32_t ntb_dsphit_memwr_ecrc_err          : 1;    /*2*/
        uint32_t ntb_dsphit_memrd_ecrc_err          : 1;    /*3*/
        uint32_t ntb_tx_ecrc_err_hit                : 1;    /*4*/
        uint32_t ntf_mwr_ecrc_err_hit               : 1;    /*5*/
        uint32_t                                    : 26;
    };
}ntmng12_ecrc_err_sts_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_cfg1wr_ecrc_cnt                : 2;
        uint32_t                                    : 6;
        uint32_t ntb_cfg1rd_ecrc_cnt                : 2;
        uint32_t                                    : 6;
        uint32_t ntb_dsphit_memwr_ecrc_cnt          : 2;
        uint32_t                                    : 14;
    };
}ntmng12_ecrc_err_cnt0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_dsphit_memrd_ecrc_cnt          : 2;
        uint32_t                                    : 30;
    };
}ntmng12_ecrc_err_cnt1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_tx_ecrc_err_cnt                : 2;
        uint32_t                                    : 6;
        uint32_t ntf_mwr_ecrc_err_cnt               : 2;
        uint32_t                                    : 22;
    };
}ntmng12_ecrc_err_cnt_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_cfg1wr_ecrc_mask               : 1;    /*0*/
        uint32_t ntb_cfg1rd_ecrc_mask               : 1;    /*1*/
        uint32_t ntb_dsphit_memwr_ecrc_mask         : 1;    /*2*/
        uint32_t ntb_dsphit_memrd_ecrc_mask         : 1;    /*3*/
        uint32_t ntb_tx_ecrc_err_mask               : 1;    /*4*/
        uint32_t ntf_mwr_ecrc_err_mask              : 1;    /*5*/
        uint32_t                                    : 26;
    };
}ntmng12_ecrc_err_mask_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_cfg1wr_ecrc_severity           : 1;    /*0*/
        uint32_t ntb_cfg1rd_ecrc_severity           : 1;    /*1*/
        uint32_t ntb_dsphit_memwr_ecrc_severity     : 1;    /*2*/
        uint32_t ntb_dsphit_memrd_ecrc_severity     : 1;    /*3*/
        uint32_t ntb_tx_ecrc_err_severity           : 1;    /*4*/
        uint32_t ntf_mwr_ecrc_err_severity          : 1;    /*5*/
        uint32_t                                    : 26;
    };
}ntmng12_ecrc_err_severity_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntb_ecrc_err_HEAD0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntb_ecrc_err_HEAD1_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntb_ecrc_err_HEAD2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntb_ecrc_err_HEAD3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntb_ecrc_err_OHCA_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntb_ecrc_err_OHCB_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntb_ecrc_err_OHCC_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntb_ecrc_err_OHCE0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntb_ecrc_err_OHCE1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntb_ecrc_err_OHCE2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntb_ecrc_err_OHCE3_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntf_ecrc_err_HEAD0_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntf_ecrc_err_HEAD1_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntf_ecrc_err_HEAD2_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntf_ecrc_err_HEAD3_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntf_ecrc_err_OHCA_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntf_ecrc_err_OHCB_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntf_ecrc_err_OHCC_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntf_ecrc_err_OHCE0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntf_ecrc_err_OHCE1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntf_ecrc_err_OHCE2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng12_ntf_ecrc_err_OHCE3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_cfg0_bdfmiss_err                               : 1;  /* bit 0 */
        uint32_t ntb_cfg1_bdfmiss_err                               : 1;  /* bit 1 */
        uint32_t ntb_memwr_outdspwin_err                            : 1;  /* bit 2 */
        uint32_t ntb_memwr_outepwin_err                             : 1;  /* bit 3 */
        uint32_t ntb_memrd_outdspwin_err                            : 1;  /* bit 4 */
        uint32_t ntb_memrd_outepwin_err                             : 1;  /* bit 5 */
        uint32_t ntb_dsp_msenwr_err                                 : 1;  /* bit 6 */
        uint32_t ntb_ep_msenwr_err                                  : 1;  /* bit 7 */
        uint32_t ntb_dsp_msenrd_err                                 : 1;  /* bit 8 */
        uint32_t ntb_ep_msenrd_err                                  : 1;  /* bit 9 */
        uint32_t ntb_bar0wr_8000_err                                : 1;  /* bit 10 */
        uint32_t ntb_bar0rd_8000_err                                : 1;  /* bit 11 */
        uint32_t ntb_bar0wr_payload_err                             : 1;  /* bit 12 */
        uint32_t ntb_bar0rd_payload_err                             : 1;  /* bit 13 */
        uint32_t ntb_other_legal_type_err                           : 1;  /* bit 14 */
        uint32_t ntb_legal_type_prefix_err                          : 1;  /* bit 15 */
        uint32_t ntb_dsp_nfm_tlpfm_tag_err                          : 1;  /* bit 16 */
        uint32_t ntf_mwr_ibmsg_miss_err                             : 1;  /* bit 17 */
        uint32_t ntf_mwr_idb_miss_err                               : 1;  /* bit 18 */
        uint32_t ntf_mwr_payload_err                                : 1;  /* bit 19 */
        uint32_t ntf_mwr_ur_hit                                     : 1;  /* bit 20 */
        uint32_t ntb_msi_bmen_err                                   : 1;  /* bit 21 */
        uint32_t                                                    : 10;  /* reserved bits 31:22 */
    };
} ntmng13_ur_sts_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_dmwr_err                                       : 1;  /* bit 0 */
        uint32_t                                                    : 31;  /* reserved bits 31:1 */
    };
} ntmng13_ur_sts_0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_ur_hit                                         : 1;  /* bit 0 */
        uint32_t                                                    : 31;  /* reserved bits 31:1 */
    };
} ntmng13_ur_sts_1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_cfg0_bdfmiss_err_cnt                           : 2;  /* bits 1:0 */
        uint32_t                                                    : 6;  /* reserved bits 7:2 */
        uint32_t ntb_cfg1_bdfmiss_err_cnt                           : 2;  /* bits 9:8 */
        uint32_t                                                    : 6;  /* reserved bits 15:10 */
        uint32_t ntb_memwr_outdspwin_err_cnt                        : 2;  /* bits 17:16 */
        uint32_t                                                    : 6;  /* reserved bits 23:18 */
        uint32_t ntb_memwr_outepwin_err_cnt                         : 2;  /* bits 25:24 */
        uint32_t                                                    : 6;  /* reserved bits 31:26 */
    };
} ntmng13_ur_cnt0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_memrd_outdspwin_err_cnt                        : 2;  /* bits 1:0 */
        uint32_t                                                    : 6;  /* reserved bits 7:2 */
        uint32_t ntb_memrd_outepwin_err_cnt                         : 2;  /* bits 9:8 */
        uint32_t                                                    : 22;  /* reserved bits 31:10 */
    };
} ntmng13_ur_cnt1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_dsp_msenwr_err_cnt                             : 2;  /* bits 1:0 */
        uint32_t                                                    : 6;  /* reserved bits 7:2 */
        uint32_t ntb_ep_msenwr_err_cnt                              : 2;  /* bits 9:8 */
        uint32_t                                                    : 22;  /* reserved bits 31:10 */
    };
} ntmng13_ur_cnt2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_dsp_msenrd_err_cnt                             : 2;  /* bits 1:0 */
        uint32_t                                                    : 6;  /* reserved bits 7:2 */
        uint32_t ntb_ep_msenrd_err_cnt                              : 2;  /* bits 9:8 */
        uint32_t                                                    : 6;  /* reserved bits 15:10 */
        uint32_t ntb_bar0wr_8000_err_cnt                            : 2;  /* bits 17:16 */
        uint32_t                                                    : 14;  /* reserved bits 31:18 */
    };
} ntmng13_ur_cnt3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_bar0rd_8000_err_cnt                            : 2;  /* bits 1:0 */
        uint32_t                                                    : 30;  /* reserved bits 31:2 */
    };
} ntmng13_ur_cnt4_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_bar0wr_payload_err_cnt                         : 2;  /* bits 1:0 */
        uint32_t                                                    : 30;  /* reserved bits 31:2 */
    };
} ntmng13_ur_cnt5_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_bar0rd_payload_err_cnt                         : 2;  /* bits 1:0 */
        uint32_t                                                    : 6;  /* reserved bits 7:2 */
        uint32_t ntb_other_legal_type_err_cnt                       : 2;  /* bits 9:8 */
        uint32_t                                                    : 22;  /* reserved bits 31:10 */
    };
} ntmng13_ur_cnt6_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_legal_type_prefix_err_cnt                      : 2;  /* bits 1:0 */
        uint32_t                                                    : 30;  /* reserved bits 31:2 */
    };
} ntmng13_ur_cnt7_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_dsp_nfm_tlpfm_tag_err_cnt                      : 2;  /* bits 1:0 */
        uint32_t                                                    : 6;  /* reserved bits 7:2 */
        uint32_t ntb_msi_bmen_err_cnt                               : 2;  /* bits 9:8 */
        uint32_t                                                    : 22;  /* reserved bits 31:10 */
    };
} ntmng13_ur_cnt8_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntf_mwr_ibmsg_miss_err_cnt                         : 2;  /* bits 1:0 */
        uint32_t                                                    : 6;  /* reserved bits 7:2 */
        uint32_t ntf_mwr_idb_miss_err_cnt                           : 2;  /* bits 9:8 */
        uint32_t                                                    : 6;  /* reserved bits 15:10 */
        uint32_t ntf_mwr_payload_err_cnt                            : 2;  /* bits 17:16 */
        uint32_t                                                    : 6;  /* reserved bits 23:18 */
        uint32_t ntf_mwr_ur_err_cnt                                 : 2;  /* bits 25:24 */
        uint32_t                                                    : 6;  /* reserved bits 31:26 */
    };
} ntmng13_ur_cnt9_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_dmwr_err_cnt                                   : 2;  /* bits 1:0 */
        uint32_t                                                    : 30;  /* reserved bits 31:2 */
    };
} ntmng13_ur_cnt11_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_ur_hit_cnt                                     : 2;  /* bits 1:0 */
        uint32_t                                                    : 30;  /* reserved bits 31:2 */
    };
} ntmng13_ur_cnt10_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_cfg0_bdfmiss_mask                              : 1;  /* bit 0 */
        uint32_t ntb_cfg1_bdfmiss_mask                              : 1;  /* bit 1 */
        uint32_t ntb_memwr_outdspwin_mask                           : 1;  /* bit 2 */
        uint32_t ntb_memwr_outepwin_mask                            : 1;  /* bit 3 */
        uint32_t ntb_memrd_outdspwin_mask                           : 1;  /* bit 4 */
        uint32_t ntb_memrd_outepwin_mask                            : 1;  /* bit 5 */
        uint32_t ntb_dsp_msenwr_mask                                : 1;  /* bit 6 */
        uint32_t ntb_ep_msenwr_mask                                 : 1;  /* bit 7 */
        uint32_t ntb_dsp_msenrd_mask                                : 1;  /* bit 8 */
        uint32_t ntb_ep_msenrd_mask                                 : 1;  /* bit 9 */
        uint32_t ntb_bar0wr_8000_mask                               : 1;  /* bit 10 */
        uint32_t ntb_bar0rd_8000_mask                               : 1;  /* bit 11 */
        uint32_t ntb_bar0wr_payload_mask                            : 1;  /* bit 12 */
        uint32_t ntb_bar0rd_payload_mask                            : 1;  /* bit 13 */
        uint32_t ntb_other_legal_type_mask                          : 1;  /* bit 14 */
        uint32_t ntb_legal_type_prefix_mask                         : 1;  /* bit 15 */
        uint32_t ntb_dsp_nfm_tlpfm_tag_mask                         : 1;  /* bit 16 */
        uint32_t ntf_mwr_ibmsge_mask                                : 1;  /* bit 17 */
        uint32_t ntf_mwr_idb_mask                                   : 1;  /* bit 18 */
        uint32_t ntf_mwr_payload_mask                               : 1;  /* bit 19 */
        uint32_t ntf_mwr_ur_mask                                    : 1;  /* bit 20 */
        uint32_t ntb_msi_bmen_mask                                  : 1;  /* bit 21 */
        uint32_t                                                    : 10;  /* reserved bits 31:22 */
    };
} ntmng13_ur_mask_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_dmwr_err_mask                                  : 1;  /* bit 0 */
        uint32_t                                                    : 31;  /* reserved bits 31:1 */
    };
} ntmng13_ur_mask_0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_ur_hit_mask                                    : 1;  /* bit 0 */
        uint32_t                                                    : 31;  /* reserved bits 31:1 */
    };
} ntmng13_ur_mask_1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_cfg0_bdfmiss_severity                          : 1;  /* bit 0 */
        uint32_t ntb_cfg1_bdfmiss_severity                          : 1;  /* bit 1 */
        uint32_t ntb_memwr_outdspwin_severity                       : 1;  /* bit 2 */
        uint32_t ntb_memwr_outepwin_severity                        : 1;  /* bit 3 */
        uint32_t ntb_memrd_outdspwin_severity                       : 1;  /* bit 4 */
        uint32_t ntb_memrd_outepwin_severity                        : 1;  /* bit 5 */
        uint32_t ntb_dsp_msenwr_severity                            : 1;  /* bit 6 */
        uint32_t ntb_ep_msenwr_severity                             : 1;  /* bit 7 */
        uint32_t ntb_dsp_msenrd_severity                            : 1;  /* bit 8 */
        uint32_t ntb_ep_msenrd_severity                             : 1;  /* bit 9 */
        uint32_t ntb_bar0wr_8000_severity                           : 1;  /* bit 10 */
        uint32_t ntb_bar0rd_8000_severity                           : 1;  /* bit 11 */
        uint32_t ntb_bar0wr_payload_severity                        : 1;  /* bit 12 */
        uint32_t ntb_bar0rd_payload_severity                        : 1;  /* bit 13 */
        uint32_t ntb_other_legal_type_severity                      : 1;  /* bit 14 */
        uint32_t ntb_legal_type_prefix_severity                     : 1;  /* bit 15 */
        uint32_t ntb_dsp_nfm_tlpfm_tag_severity                     : 1;  /* bit 16 */
        uint32_t ntf_mwr_ibmsge_severity                            : 1;  /* bit 17 */
        uint32_t ntf_mwr_idb_severity                               : 1;  /* bit 18 */
        uint32_t ntf_mwr_payload_severity                           : 1;  /* bit 19 */
        uint32_t ntf_mwr_ur_severity                                : 1;  /* bit 20 */
        uint32_t ntb_msi_bmen_severity                              : 1;  /* bit 21 */
        uint32_t                                                    : 10;  /* reserved bits 31:22 */
    };
} ntmng13_ur_severity_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_dmwr_severity                                  : 1;  /* bit 0 */
        uint32_t                                                    : 31;  /* reserved bits 31:1 */
    };
} ntmng13_ur_severity_0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_ur_hit_severity                                : 1;  /* bit 0 */
        uint32_t                                                    : 31;  /* reserved bits 31:1 */
    };
} ntmng13_ur_severity_1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntb_ur_HEAD0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntb_ur_HEAD1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntb_ur_HEAD2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntb_ur_HEAD3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntb_ur_OHCA_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntb_ur_OHCB_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntb_ur_OHCC_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntb_ur_OHCE0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntb_ur_OHCE1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntb_ur_OHCE2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntb_ur_OHCE3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntf_ur_HEAD0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntf_ur_HEAD1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntf_ur_HEAD2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntf_ur_HEAD3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntf_ur_OHCA_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntf_ur_OHCB_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntf_ur_OHCC_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntf_ur_OHCE0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntf_ur_OHCE1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntf_ur_OHCE2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                                 : 8;  /* bits 7:0 */
        uint32_t B1                                                 : 8;  /* bits 15:8 */
        uint32_t B2                                                 : 8;  /* bits 23:16 */
        uint32_t B3                                                 : 8;  /* bits 31:24 */
    };
} ntmng13_ntf_ur_OHCE3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_cfg0wr_malf_err                : 1;    /*0*/
        uint32_t ntb_cfg0rd_malf_err                : 1;    /*1*/
        uint32_t ntb_cfg1wr_malf_err                : 1;    /*2*/
        uint32_t ntb_cfg1rd_malf_err                : 1;    /*3*/
        uint32_t ntb_bar0wr_malf_err                : 1;    /*4*/
        uint32_t ntb_bar0rd_malf_err                : 1;    /*5*/
        uint32_t ntb_other_illegal_type_err         : 1;    /*6*/
        uint32_t ntb_tx_ide_prefix_err              : 1;    /*7*/
        uint32_t ntb_tx_malf_err_hit                : 1;    /*8*/
        uint32_t ntf_mwr_ide_prefix_err             : 1;    /*9*/
        uint32_t ntf_mwr_malf_err_hit               : 1;    /*10*/
        uint32_t                                    : 21;
    };
}ntmng14_malf_sts_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_cfg0wr_malf_cnt                : 2;
        uint32_t                                    : 6;
        uint32_t ntb_cfg0rd_malf_cnt                : 2;
        uint32_t                                    : 6;
        uint32_t ntb_cfg1wr_malf_cnt                : 2;
        uint32_t                                    : 6;
        uint32_t ntb_cfg1rd_malf_cnt                : 2;
        uint32_t                                    : 6;
    };
}ntmng14_malf_cnt0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_bar0wr_malf_cnt                : 2;
        uint32_t                                    : 6;
        uint32_t ntb_bar0rd_malf_cnt                : 2;
        uint32_t                                    : 6;
        uint32_t ntb_other_illegal_type_cnt         : 2;
        uint32_t                                    : 14;
    };
}ntmng14_malf_cnt1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_tx_ide_prefix_err_cnt          : 2;
        uint32_t                                    : 6;
        uint32_t ntf_mwr_ide_prefix_err_cnt         : 2;
        uint32_t                                    : 22;
    };
}ntmng14_ide_prefix_cnt_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_tx_malf_err_hit_cnt            : 2;
        uint32_t                                    : 6;
        uint32_t ntf_mwr_malf_err_hit_cnt           : 2;
        uint32_t                                    : 22;
    };
}ntmng14_malf_cnt_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_cfg0wr_malf_mask               : 1;    /*0*/
        uint32_t ntb_cfg0rd_malf_mask               : 1;    /*1*/
        uint32_t ntb_cfg1wr_malf_mask               : 1;    /*2*/
        uint32_t ntb_cfg1rd_malf_mask               : 1;    /*3*/
        uint32_t ntb_bar0wr_malf_mask               : 1;    /*4*/
        uint32_t ntb_bar0rd_malf_mask               : 1;    /*5*/
        uint32_t ntb_other_illegal_type_mask        : 1;    /*6*/
        uint32_t ntb_tx_ide_prefix_err_mask         : 1;    /*7*/
        uint32_t ntb_tx_malf_err_hit_mask           : 1;    /*8*/
        uint32_t ntf_mwr_ide_prefix_err_mask        : 1;    /*9*/
        uint32_t ntf_mwr_malf_err_hit_mask          : 1;    /*10*/
        uint32_t                                    : 21;
    };
}ntmng14_malf_mask_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_cfg0wr_malf_severity           : 1;    /*0*/
        uint32_t ntb_cfg0rd_malf_severity           : 1;    /*1*/
        uint32_t ntb_cfg1wr_malf_severity           : 1;    /*2*/
        uint32_t ntb_cfg1rd_malf_severity           : 1;    /*3*/
        uint32_t ntb_bar0wr_malf_severity           : 1;    /*4*/
        uint32_t ntb_bar0rd_malf_severity           : 1;    /*5*/
        uint32_t ntb_other_illegal_type_severity    : 1;    /*6*/
        uint32_t ntb_tx_ide_prefix_severity         : 1;    /*7*/
        uint32_t ntb_tx_malf_err_hit_severity       : 1;    /*8*/
        uint32_t ntf_mwr_ide_prefix_severity        : 1;    /*9*/
        uint32_t ntf_mwr_malf_err_hit_severity      : 1;    /*10*/
        uint32_t                                    : 21;
    };
}ntmng14_malf_severity_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntb_malf_HEAD0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntb_malf_HEAD1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntb_malf_HEAD2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntb_malf_HEAD3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntb_malf_OHCA_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntb_malf_OHCB_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntb_malf_OHCC_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntb_malf_OHCE0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntb_malf_OHCE1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntb_malf_OHCE2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntb_malf_OHCE3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntf_malf_HEAD0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntf_malf_HEAD1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntf_malf_HEAD2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntf_malf_HEAD3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntf_malf_OHCA_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntf_malf_OHCB_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntf_malf_OHCC_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntf_malf_OHCE0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntf_malf_OHCE1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntf_malf_OHCE2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng14_ntf_malf_OHCE3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_tx_redsop_err                  : 1;
        uint32_t ntb_tx_redeop_err                  : 1;
        uint32_t ntb_tx_invphase_err                : 1;
        uint32_t ntb_tx_tlpexception_err_hit        : 1;
        uint32_t                                    : 28;
    };
}ntmng15_tlpexcept_sts_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_tx_redsop_err_cnt              : 2;
        uint32_t                                    : 6;
        uint32_t ntb_tx_redeop_err_cnt              : 2;
        uint32_t                                    : 6;
        uint32_t ntb_tx_invphase_err_cnt            : 2;
        uint32_t                                    : 14;
    };
}ntmng15_tlpexcept_cnt0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_tx_tlpexception_err_hit_cnt    : 2;
        uint32_t                                    : 30;
    };
}ntmng15_tlpexcept_cnt_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_tx_redsop_mask                 : 1;
        uint32_t ntb_tx_redeop_mask                 : 1;
        uint32_t ntb_tx_invphase_mask               : 1;
        uint32_t ntb_tx_tlpexception_err_mask       : 1;
        uint32_t                                    : 28;
    };
}ntmng15_tlpexcept_mask_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntb_tx_redsop_severity             : 1;
        uint32_t ntb_tx_redeop_severity             : 1;
        uint32_t ntb_tx_invphase_severity           : 1;
        uint32_t ntb_tx_tlpexception_err_severity   : 1;
        uint32_t                                    : 28;
    };
}ntmng15_tlpexcept_severity_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng15_tlpexception_HEAD0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng15_tlpexception_HEAD1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng15_tlpexception_HEAD2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng15_tlpexception_HEAD3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng15_tlpexception_OHCA_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng15_tlpexception_OHCB_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng15_tlpexception_OHCC_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng15_tlpexception_OHCE0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng15_tlpexception_OHCE1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng15_tlpexception_OHCE2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng15_tlpexception_OHCE3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t rsv                                : 1;
        uint32_t                                    : 31;
    };
}ntmng16_func_sts_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t rsv                                : 8;
        uint32_t                                    : 24;
    };
}ntmng16_func_cnt0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t rsv                                : 8;
        uint32_t                                    : 24;
    };
}ntmng16_func_cnt_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t rsv                                : 1;
        uint32_t                                    : 31;
    };
}ntmng16_func_mask_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t rsv                                : 1;
        uint32_t                                    : 31;
    };
}ntmng16_func_severity_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng16_func_HEAD0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng16_func_HEAD1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng16_func_HEAD2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng16_func_HEAD3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng16_func_OHCA_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng16_func_OHCB_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng16_func_OHCC_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng16_func_OHCE0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng16_func_OHCE1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng16_func_OHCE2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t B0                                 : 8;
        uint32_t B1                                 : 8;
        uint32_t B2                                 : 8;
        uint32_t B3                                 : 8;
    };
}ntmng16_func_OHCE3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t cplid_rcv2ntb                          : 1;
        uint32_t ordtag_bypass                          : 1;
        uint32_t idmap_disable                          : 1;
        uint32_t temp_vdm_ur_rpt                        : 1;
        uint32_t                                        : 28;
    };
}ntmng17_ntf_func_0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t local_hotrst_dir_set                   : 1;
        uint32_t                                        : 31;
    };
}ntmng17_ntf_func_1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t en                                     : 2;
        uint32_t                                        : 30;
    };
}ntmng17_ntf_dbg_ctrl_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t txur_ras_correct                       : 1;
        uint32_t rxur_ras_correct                       : 1;
        uint32_t rxmsgdb_ras_correct                    : 1;
        uint32_t tx_nont_correct                        : 1;
        uint32_t rx_nont_correct                        : 1;
        uint32_t                                        : 27;
    };
}ntmng17_ntf_ecc_ctrl_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t s2n_txinbuf_full_vector                : 1;
        uint32_t txdec_txbuf_full_vector                : 1;
        uint32_t ntf_ordtag_txbuf_full_vector           : 1;
        uint32_t ntf_txbuf_full_vector                  : 1;
        uint32_t s2n_non_nt_txbuf_full_vector           : 1;
        uint32_t txur_cpl_full_vector                   : 1;
        uint32_t txur_cpl_out_full_vector               : 1;
        uint32_t n2c_txbuf_full_vector                  : 1;
        uint32_t c2n_rxinbuf_full_vector                : 1;
        uint32_t rxdec_rxbuf_full_vector                : 1;
        uint32_t ntf_ib_rxbuf_full_vector               : 1;
        uint32_t ntf_rxbuf_full_vector                  : 1;
        uint32_t n2s_nont_rxbuf_full_vector             : 1;
        uint32_t rxur_cpl_full_vector                   : 1;
        uint32_t rxur_cpl_out_full_vector               : 1;
        uint32_t msgdb_rxbuf_full_vector                : 1;
        uint32_t n2s_rxbuf_full_vector                  : 1;
        uint32_t                                        : 15;
    };
}ntmng17_ntf_pfmon_sts_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t s2n_txinbuf_full_enable                : 1;
        uint32_t txdec_txbuf_full_enable                : 1;
        uint32_t ntf_ordtag_txbuf_full_enable           : 1;
        uint32_t ntf_txbuf_full_enable                  : 1;
        uint32_t s2n_non_nt_txbuf_full_enable           : 1;
        uint32_t txur_cpl_full_enable                   : 1;
        uint32_t txur_cpl_out_full_enable               : 1;
        uint32_t n2c_txbuf_full_enable                  : 1;
        uint32_t c2n_rxinbuf_full_enable                : 1;
        uint32_t rxdec_rxbuf_full_enable                : 1;
        uint32_t ntf_ib_rxbuf_full_enable               : 1;
        uint32_t ntf_rxbuf_full_enable                  : 1;
        uint32_t n2s_nont_rxbuf_full_enable             : 1;
        uint32_t rxur_cpl_full_enable                   : 1;
        uint32_t rxur_cpl_out_full_enable               : 1;
        uint32_t msgdb_rxbuf_full_enable                : 1;
        uint32_t n2s_rxbuf_full_enable                  : 1;
        uint32_t                                        : 15;
    };
}ntmng17_ntf_pfmon_en_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t rst_trigger                            : 1;
        uint32_t                                        : 31;
    };
}ntmng17_ntf_hot_reset_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t txur_th                                : 9;
        uint32_t rxur_x16_th                            : 9;
        uint32_t rxur_x8_th                             : 9;
        uint32_t                                        : 5;
    };
}ntmng17_ntf_halt_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t tx_at_miss_cnt                         : 2;
        uint32_t                                        : 14;
        uint32_t tx_req_reqid_miss_cnt                  : 2;
        uint32_t                                        : 6;
        uint32_t rx_cpl_reqid_miss_cnt                  : 2;
        uint32_t                                        : 6;
    };
}ntmng18_ntf_ras_sts0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t tx_ur_hit_cnt                          : 2;
        uint32_t                                        : 6;
        uint32_t tx_illegal_type_cnt                    : 2;
        uint32_t                                        : 22;
    };
}ntmng18_ntf_ras_sts1_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t ecc_corr_err_cnt                       : 2;
        uint32_t                                        : 6;
        uint32_t ecc_uncorr_err_cnt                     : 2;
        uint32_t                                        : 22;
    };
}ntmng18_ntf_ras_sts2_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t tx_poisoned_p_cnt                      : 2;
        uint32_t                                        : 6;
        uint32_t tx_poisoned_np_cnt                     : 2;
        uint32_t                                        : 6;
        uint32_t tx_poisoned_cpl_cnt                    : 2;
        uint32_t                                        : 6;
        uint32_t rx_poisoned_tlp_cnt                    : 2;
        uint32_t                                        : 6;
    };
}ntmng18_ntf_ras_sts3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t tx_redsop_cnt                          : 2;
        uint32_t                                        : 6;
        uint32_t tx_redeop_cnt                          : 2;
        uint32_t                                        : 6;
        uint32_t tx_invphase_cnt                        : 2;
        uint32_t                                        : 6;
        uint32_t rx_redsop_cnt                          : 2;
        uint32_t                                        : 6;
    };
}ntmng18_ntf_ras_sts4_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t rx_redeop_cnt                          : 2;
        uint32_t                                        : 6;
        uint32_t rx_invphase_cnt                        : 2;
        uint32_t                                        : 22;
    };
}ntmng18_ntf_ras_sts5_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t tx_msg_fail_cnt                        : 2;
        uint32_t                                        : 6;
        uint32_t tx_db_fail_cnt                         : 2;
        uint32_t                                        : 22;
    };
}ntmng18_ntf_ras_sts6_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t tx_dsp_msen_hit_cnt                    : 2;
        uint32_t                                        : 6;
        uint32_t rx_dsp_bmen_hit_cnt                    : 2;
        uint32_t                                        : 6;
        uint32_t tx_dsp_mpsn_hit_cnt                    : 2;
        uint32_t                                        : 6;
        uint32_t tx_ep_mpsn_hit_cnt                     : 2;
        uint32_t                                        : 6;
    };
}ntmng18_ntf_ras_sts7_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t rx_dsp_mpsn_hit_cnt                    : 2;
        uint32_t                                        : 6;
        uint32_t rx_ep_mpsn_hit_cnt                     : 2;
        uint32_t                                        : 6;
        uint32_t rx_ur_hit_cnt                          : 2;
        uint32_t                                        : 6;
        uint32_t rx_illegal_type_cnt                    : 2;
        uint32_t                                        : 6;
    };
}ntmng18_ntf_ras_sts8_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t tx_rsvint_fail_cnt                     : 2;
        uint32_t                                        : 6;
        uint32_t tx_ecrc_err_cnt                        : 2;
        uint32_t                                        : 6;
        uint32_t rx_ntcpl_miss_cnt                      : 2;
        uint32_t                                        : 6;
        uint32_t rx_ecrc_err_cnt                        : 2;
        uint32_t                                        : 6;
    };
}ntmng18_ntf_ras_sts9_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t hot_reset_flushend                     : 1;
        uint32_t                                        : 7;
        uint32_t tx_nonmc_ordtag_cnt                    : 2;
        uint32_t                                        : 6;
        uint32_t tx_ord_hang                            : 1;
        uint32_t                                        : 15;
    };
}ntmng18_ntf_ras_sts10_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t tx_ep_msen_hit_cnt                     : 2;
        uint32_t                                        : 6;
        uint32_t rx_ep_bmen_hit_cnt                     : 2;
        uint32_t                                        : 6;
        uint32_t tx_fm2nfm_tag_fail_cnt                 : 2;
        uint32_t                                        : 6;
        uint32_t rx_fm2nfm_tag_fail_cnt                 : 2;
        uint32_t                                        : 6;
    };
}ntmng18_ntf_ras_sts11_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t tx_ide_hit_cnt                     : 8;
        uint32_t rx_ide_hit_cnt                     : 8;
        uint32_t                                    : 16;
    };
}ntmng18_ntf_ras_sts12_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t sts                                    : 13;
        uint32_t                                        : 18;
        uint32_t rsvint                                 : 1;
    };
}ntmng18_ntfint_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t total                                  : 1;
        uint32_t                                        : 31;
    };
}ntfmng18_ntfint_mask_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t tx_redsop                              : 1; /*0*/
        uint32_t tx_redeop                              : 1; /*1*/
        uint32_t tx_invphase                            : 1; /*2*/
        uint32_t rx_redsop                              : 1; /*3*/
        uint32_t rx_redeop                              : 1; /*4*/
        uint32_t rx_invphase                            : 1; /*5*/
        uint32_t tx_msg_fail                            : 1; /*6*/
        uint32_t tx_db_fail                             : 1; /*7*/
        uint32_t tx_rsvint_fail                         : 1; /*8*/
        uint32_t ecc_corr_err                           : 1; /*9*/
        uint32_t ecc_uncorr_err                         : 1; /*10*/
        uint32_t tx_ord_hang                            : 1; /*11*/
        uint32_t                                        : 20;
    };
}ntfmng18_ntf_ras_mask_0_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t tx_at_miss                             : 1; /*0*/
        uint32_t tx_req_reqid_miss                      : 1; /*1*/
        uint32_t tx_cpl_reqid_miss                      : 1; /*2*/
        uint32_t tx_ur_hit                              : 1; /*3*/
        uint32_t tx_illegal_type                        : 1; /*4*/
        uint32_t tx_poisoned_p                          : 1; /*5*/
        uint32_t tx_poisoned_np                         : 1; /*6*/
        uint32_t tx_poisoned_cpl                        : 1; /*7*/
        uint32_t tx_poisoned_tlp                        : 1; /*8*/
        uint32_t tx_dsp_msen_hit                        : 1; /*9*/
        uint32_t rx_dsp_bmen_hit                        : 1; /*10*/
        uint32_t tx_dsp_mpsn_hit                        : 1; /*11*/
        uint32_t tx_ep_mpsn_hit                         : 1; /*12*/
        uint32_t rx_dsp_mpsn_hit                        : 1; /*13*/
        uint32_t rx_ep_mpsn_hit                         : 1; /*14*/
        uint32_t rx_ur_hit                              : 1; /*15*/
        uint32_t rx_illegal_type                        : 1; /*16*/
        uint32_t tx_ecrc_err                            : 1; /*17*/
        uint32_t rx_ntcpl_miss                          : 1; /*18*/
        uint32_t rx_ecrc_err                            : 1; /*19*/
        uint32_t tx_nonmc_ordtag                        : 1; /*20*/
        uint32_t tx_ep_msen_hit                         : 1; /*21*/
        uint32_t rx_ep_bmen_hit                         : 1; /*22*/
        uint32_t tx_fm2nfm_tag_fail                     : 1; /*23*/
        uint32_t rx_fm2nfm_tag_fail                     : 1; /*24*/
        uint32_t tx_ide_hit                             : 1; /*25*/
        uint32_t rx_ide_hit                             : 1; /*26*/
        uint32_t                                        : 5;
    };
}ntfmng18_ntf_ras_mask_1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t log                                    : 32;
    };
}ntmng18_ntf_ras0_log_dw_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t log                                    : 32;
    };
}ntmng19_ntf_ras1_log_dw_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t log                                    : 32;
    };
}ntmng20_ntf_ras1_log_dw_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t sec_bus_num                            : 8;
        uint32_t nt_crosslink_en                        : 1;
        uint32_t                                        : 23;
    };
}ntfmng_cfg_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t nt_cken                                : 1; /*0*/
        uint32_t ntlut_cken                             : 1; /*1*/
        uint32_t ntmng8_cken                            : 1; /*2*/
        uint32_t ntmng9_cken                            : 1; /*3*/
        uint32_t ntmng10_cken                           : 1; /*4*/
        uint32_t ntmng17_cken                           : 1; /*5*/
        uint32_t ntmng18_cken                           : 1; /*6*/
        uint32_t ntmng19_cken                           : 1; /*7*/
        uint32_t ntmng20_cken                           : 1; /*8*/
        uint32_t                                        : 23;
    };
}ntfmng_ckctrl_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t                                        : 8;
        uint32_t ntmng8_rst_n                           : 1; /*8*/
        uint32_t ntmng9_rst_n                           : 1; /*9*/
        uint32_t ntmng10_rst_n                          : 1; /*10*/
        uint32_t                                        : 6;
        uint32_t ntmng17_rst_n                          : 1; /*17*/
        uint32_t ntmng18_rst_n                          : 1; /*18*/
        uint32_t ntmng19_rst_n                          : 1; /*19*/
        uint32_t ntmng20_rst_n                          : 1; /*20*/
        uint32_t                                        : 11;
    };
}ntfmng_rstctrl_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t dsp_cfg_wr_en                          : 1;    /*0*/
        uint32_t iep_cfg_wr_en                          : 1;    /*1*/
        uint32_t idsp_non_sticky_rst_n                  : 1;    /*2*/
        uint32_t iep_non_sticky_rst_n                   : 1;    /*3*/
        uint32_t idsp_sticky_rst_n                      : 1;    /*4*/
        uint32_t iep_sticky_rst_n                       : 1;    /*5*/
        uint32_t idsp_bar_mask_wr_en                    : 1;    /*6*/
        uint32_t iep_bar_mask_wr_en                     : 1;    /*7*/
        uint32_t RECRC_EN                               : 1;    /*8*/
        uint32_t RECRC_CHK                              : 1;    /*9*/
        uint32_t                                        : 22;
    };
}cfg_space_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t rdlh_link_up           : 1;
        uint32_t rdlh_dlcntrl_state     : 2;
        uint32_t                        : 29;
    };
}cfg_in0_0_t; /*0x8004*/

typedef union {
    uint32_t value;
    struct {
        uint32_t rdlh_link_up           : 1;
        uint32_t rdlh_dlcntrl_state     : 2;
        uint32_t                        : 29;
    };
}cfg_in0_1_t; /*0x8008*/


typedef union {
    uint32_t value;
    struct {
        uint32_t                                    : 1;
        uint32_t smlh_autoneg_link_width            : 6;    /*0*/
        uint32_t smlh_autoneg_link_sp               : 4;    /*7*/
        uint32_t smlh_bw_mgt_status                 : 1;    /*11*/
        uint32_t smlh_link_auto_bw_status           : 1;    /*12*/
        uint32_t smlh_link_training_in_prog         : 1;    /*13*/
        uint32_t smlh_clr_enter_compliance          : 1;    /*14*/
        uint32_t smlh_tx_margin_rst                 : 1;    /*15*/
        uint32_t mac_phy_txdeemph                   : 1;    /*16*/
        uint32_t smlh_ls2_eq_req                    : 1;    /*17*/
        uint32_t smlh_ls2_eq_success                : 3;    /*21*/
        uint32_t smlh_ls2_eq_cmpl                   : 1;    /*22*/
        uint32_t smlh_ls2_eq_enter                  : 1;    /*23*/
        uint32_t smlh_ltssm_in_detectquiet          : 1;    /*24*/
        uint32_t smlh_two_retimers_pre_detected     : 1;    /*25*/
        uint32_t smlh_crosslink_resolution          : 2;    /*26*/
        uint32_t smlh_retimer_pre_detected          : 1;    /*27*/
        uint32_t aux_pwr_det                        : 1;    /*28*/
        uint32_t radm_cpl_pending                   : 1;    /*29*/
        uint32_t                                    : 1;
    };
}cfg_in1_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t cfg_cor_err_det        : 1;
        uint32_t cfg_nf_err_det         : 1;
        uint32_t cfg_f_err_det          : 1;
        uint32_t cfg_unsupt_req_det     : 1;
        uint32_t                        : 28;
    };
}cfg_in2_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t master_data_perr_det       : 1;
        uint32_t signaled_target_abort_det  : 1;
        uint32_t rcvd_target_abort_det      : 1;
        uint32_t rcvd_master_abort_det      : 1;
        uint32_t signaled_sys_err_det       : 1;
        uint32_t perr_det                   : 1;
        uint32_t                            : 26;
    };
}cfg_in3_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t master_data_perr_det2      : 1;
        uint32_t signaled_target_abort_det2 : 1;
        uint32_t rcvd_target_abort_det2     : 1;
        uint32_t rcvd_master_abort_det2     : 1;
        uint32_t signaled_sys_err_det2      : 1;
        uint32_t perr_det2                  : 1;
        uint32_t                            : 26;
    };
}cfg_in4_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t radm_snoop_upd         : 1;
        uint32_t radm_snoop_bus_num     : 1;
        uint32_t                        : 7;
        uint32_t radm_snoop_dev_num     : 1;
        uint32_t                        : 22;
    };
}cfg_in5_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t pm_status          : 1;
        uint32_t pm_pme_en          : 1;
        uint32_t aux_pm_en          : 1;
        uint32_t app_clk_pm_en      : 1;
        uint32_t                    : 28;
    };
}cfg_in6_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t exp_rom_validation_status_strobe   : 1;
        uint32_t exp_rom_validation_status          : 1;
        uint32_t exp_rom_validation_details_strobe  : 1;
        uint32_t exp_rom_validation_details         : 1;
        uint32_t                                    : 28;
    };
}cfg_in7_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t dev3_reg_linkup_link_mode          : 6;
        uint32_t dev3_reg_segment_captured          : 1;
        uint32_t dev3_reg_smlh_l0p_capable          : 1;
        uint32_t reg_flit_mode_enable               : 1;
        uint32_t                                    : 23;
    };
}cfg_in8_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t xdlh_replay_num_rlover_err     : 1;
        uint32_t xdlh_replay_timeout_err        : 1;
        uint32_t rdlh_prot_err                  : 1;
        uint32_t rdlh_bad_dllp_err              : 1;
        uint32_t rdlh_bad_tlp_err               : 1;
        uint32_t rmlh_rcvd_err                  : 1;
        uint32_t                                : 26;
    };
}dsp_error0_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t corr_internal_err                  : 1;
        uint32_t internal_err                       : 1;
        uint32_t rtlh_overfl_err                    : 1;
        uint32_t rtlh_fc_prot_err                   : 1;
        uint32_t radm_mlf_tlp_err                   : 1;
        uint32_t radm_ecrc_err                      : 1;
        uint32_t radm_unexp_cpl_err                 : 1;
        uint32_t radm_cpl_timeout_err               : 1;
        uint32_t radm_rcvd_req_ca                   : 1;
        uint32_t radm_rcvd_req_ur                   : 1;
        uint32_t radm_rcvd_cpl_poisoned             : 1;
        uint32_t radm_rcvd_wreq_poisoned            : 1;
    };
}dsp_error1_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t xtlh_xmt_cpl_ur                        : 1;
        uint32_t xtlh_xmt_cpl_ca                        : 1;
        uint32_t xtlh_xmt_cpl_poisoned                  : 1;
        uint32_t xtlh_xmt_wreq_poisoned                 : 1;
        uint32_t radm_rcvd_cpl_ca                       : 1;
        uint32_t radm_rcvd_cpl_ur                       : 1;
        uint32_t xal_pci_addr_perr                      : 1;
        uint32_t xal_set_mstr_abort_primary             : 1;
        uint32_t xal_set_trgt_abort_primary             : 1;
        uint32_t xal_serr                               : 1;
        uint32_t xal_perr                               : 1;
        uint32_t xal_rcvd_cpl_ur                        : 1;
        uint32_t xal_rcvd_cpl_ca                        : 1;
        uint32_t xal_xmt_cpl_ca                         : 1;
        uint32_t lbc_xmt_cpl_ca                         : 1;
    };
}dsp_error2_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t radm_hdr_log_valid         : 1;
        uint32_t                            : 15;
        uint32_t radm_msg_req_id            : 16;
    };
}dsp_error3_t;



typedef union {
    uint32_t value;
    struct {
        uint32_t xdlh_replay_num_rlover_err     : 1;
        uint32_t xdlh_replay_timeout_err        : 1;
        uint32_t rdlh_prot_err                  : 1;
        uint32_t rdlh_bad_dllp_err              : 1;
        uint32_t rdlh_bad_tlp_err               : 1;
        uint32_t rmlh_rcvd_err                  : 1;
        uint32_t                                : 26;
    };
}ep_error0_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t corr_internal_err                  : 1;
        uint32_t internal_err                       : 1;
        uint32_t rtlh_overfl_err                    : 1;
        uint32_t rtlh_fc_prot_err                   : 1;
        uint32_t radm_mlf_tlp_err                   : 1;
        uint32_t radm_ecrc_err                      : 1;
        uint32_t radm_unexp_cpl_err                 : 1;
        uint32_t radm_cpl_timeout_err               : 1;
        uint32_t radm_rcvd_req_ca                   : 1;
        uint32_t radm_rcvd_req_ur                   : 1;
        uint32_t radm_rcvd_cpl_poisoned             : 1;
        uint32_t radm_rcvd_wreq_poisoned            : 1;
    };
}ep_error1_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t xtlh_xmt_cpl_ur                        : 1;
        uint32_t xtlh_xmt_cpl_ca                        : 1;
        uint32_t xtlh_xmt_cpl_poisoned                  : 1;
        uint32_t xtlh_xmt_wreq_poisoned                 : 1;
        uint32_t radm_rcvd_cpl_ca                       : 1;
        uint32_t radm_rcvd_cpl_ur                       : 1;
        uint32_t xal_pci_addr_perr                      : 1;
        uint32_t xal_set_mstr_abort_primary             : 1;
        uint32_t xal_set_trgt_abort_primary             : 1;
        uint32_t xal_serr                               : 1;
        uint32_t xal_perr                               : 1;
        uint32_t xal_rcvd_cpl_ur                        : 1;
        uint32_t xal_rcvd_cpl_ca                        : 1;
        uint32_t xal_xmt_cpl_ca                         : 1;
        uint32_t lbc_xmt_cpl_ca                         : 1;
    };
}ep_error2_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t radm_hdr_log_valid         : 1;
        uint32_t                            : 15;
        uint32_t radm_msg_req_id            : 16;
    };
}ep_error3_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t aer_uce_b4_dl_prot_err_sts         : 1;        /*0*/
        uint32_t aer_uce_b12_rx_tlp_poisoned_sts    : 1;        /*1*/
        uint32_t aer_uce_b13_rx_fc_prot_err_sts     : 1;        /*2*/
        uint32_t aer_uce_b14_cpl_timeout_sts        : 1;        /*3*/
        uint32_t aer_uce_b15_cpl_tx_abort_sts       : 1;        /*4*/
        uint32_t aer_uce_b16_unexp_tx_cpl_sts       : 1;        /*5*/
        uint32_t aer_uce_b17_rx_overfl_sts          : 1;        /*6*/
        uint32_t aer_uce_b18_rx_mlf_tlp_sts         : 1;        /*7*/
        uint32_t aer_uce_b19_rx_ecrc_err_sts        : 1;        /*8*/
        uint32_t aer_uce_b20_tx_unsupt_req_err_sts  : 1;        /*9*/
        uint32_t aer_uce_b22_internal_err_sts       : 1;        /*10*/
        uint32_t aer_uce_b25_pfx_blk_err_sts        : 1;
        uint32_t aer_ce_b0_rx_err_sts               : 1;        /*12*/
        uint32_t aer_ce_b6_bad_tlp_sts              : 1;        /*13*/
        uint32_t aer_ce_b7_bad_dllp_sts             : 1;        /*14*/
        uint32_t aer_ce_b8_replay_num_rlover_sts    : 1;        /*15*/
        uint32_t aer_ce_b12_replay_timeout_sts      : 1;        /*16*/
        uint32_t aer_ce_b13_advisory_nf_sts         : 1;        /*17*/
        uint32_t aer_ce_b14_corr_internal_err_sts   : 1;        /*18*/
        uint32_t aer_ce_b15_header_log_ovfl_sts     : 1;        /*19*/
        uint32_t aer_ctrl_b11_pfx_log_present       : 1;        /*20*/
        uint32_t dsr_b0_corr_err_det                : 1;        /*21*/
        uint32_t dsr_b1_nf_err_det                  : 1;        /*22*/
        uint32_t dsr_b2_f_err_det                   : 1;        /*23*/
        uint32_t dsr_b3_unsupt_req_det              : 1;        /*24*/
        uint32_t sts_b8_mst_data_perr               : 1;        /*25*/
        uint32_t sts_b11_signaled_tgt_abort         : 1;        /*26*/
        uint32_t sts_b12_rcv_tgt_abort              : 1;        /*27*/
        uint32_t sts_b13_rcv_mst_abort              : 1;        /*28*/
        uint32_t sts_b14_signaled_serr              : 1;        /*29*/
        uint32_t sts_b15_det_perr                   : 1;        /*30*/
        uint32_t                                    : 1;
    };
}dsp_mng_error_1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t secsts_b8_mst_data_perr            : 1;        /*0*/
        uint32_t secsts_b11_signaled_tgt_abort      : 1;        /*1*/
        uint32_t secsts_b12_rcv_tgt_abort           : 1;        /*2*/
        uint32_t secsts_b13_rcv_mst_abort           : 1;        /*3*/
        uint32_t secsts_b14_signaled_serr           : 1;        /*4*/
        uint32_t secsts_b15_det_perr                : 1;        /*5*/
        uint32_t                                    : 26;
    };
}dsp_mng_error_2_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t radm_hdr_log;
    };
}dsp_mngaer_hdrlog_t;


typedef union {
    uint32_t value;
    struct {
        uint32_t fe_pointer         : 5;
        uint32_t                    : 27;
    };
}dsp_hdrlog_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t radm_hdr_log;
    };
}dsp_mngaer_ohclog_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t radm_hdr_log;
    };
}dsp_mngaer_ohcelog_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t en                 : 1;
        uint32_t                    : 31;
    };
}dsp_hdrlog_valid_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t dw;
    };
}dsp_mngaer_pfxlog_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t log_size           : 5;
        uint32_t                    : 27;
    };
}dsp_mngaer_hdrsize_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t flitmode           : 1;
        uint32_t                    : 31;
    };
}dsp_mngaer_hdrlog_flitmode_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t aer_uce_b4_dl_prot_err_sts         : 1;        /*0*/
        uint32_t aer_uce_b12_rx_tlp_poisoned_sts    : 1;        /*1*/
        uint32_t aer_uce_b13_rx_fc_prot_err_sts     : 1;        /*2*/
        uint32_t aer_uce_b14_cpl_timeout_sts        : 1;        /*3*/
        uint32_t aer_uce_b15_cpl_tx_abort_sts       : 1;        /*4*/
        uint32_t aer_uce_b16_unexp_tx_cpl_sts       : 1;        /*5*/
        uint32_t aer_uce_b17_rx_overfl_sts          : 1;        /*6*/
        uint32_t aer_uce_b18_rx_mlf_tlp_sts         : 1;        /*7*/
        uint32_t aer_uce_b19_rx_ecrc_err_sts        : 1;        /*8*/
        uint32_t aer_uce_b20_tx_unsupt_req_err_sts  : 1;        /*9*/
        uint32_t aer_uce_b22_internal_err_sts       : 1;        /*10*/
        uint32_t aer_uce_b25_pfx_blk_err_sts        : 1;
        uint32_t aer_ce_b0_rx_err_sts               : 1;        /*12*/
        uint32_t aer_ce_b6_bad_tlp_sts              : 1;        /*13*/
        uint32_t aer_ce_b7_bad_dllp_sts             : 1;        /*14*/
        uint32_t aer_ce_b8_replay_num_rlover_sts    : 1;        /*15*/
        uint32_t aer_ce_b12_replay_timeout_sts      : 1;        /*16*/
        uint32_t aer_ce_b13_advisory_nf_sts         : 1;        /*17*/
        uint32_t aer_ce_b14_corr_internal_err_sts   : 1;        /*18*/
        uint32_t aer_ce_b15_header_log_ovfl_sts     : 1;        /*19*/
        uint32_t aer_ctrl_b11_pfx_log_present       : 1;        /*20*/
        uint32_t dsr_b0_corr_err_det                : 1;        /*21*/
        uint32_t dsr_b1_nf_err_det                  : 1;        /*22*/
        uint32_t dsr_b2_f_err_det                   : 1;        /*23*/
        uint32_t dsr_b3_unsupt_req_det              : 1;        /*24*/
        uint32_t sts_b8_mst_data_perr               : 1;        /*25*/
        uint32_t sts_b11_signaled_tgt_abort         : 1;        /*26*/
        uint32_t sts_b12_rcv_tgt_abort              : 1;        /*27*/
        uint32_t sts_b13_rcv_mst_abort              : 1;        /*28*/
        uint32_t sts_b14_signaled_serr              : 1;        /*29*/
        uint32_t sts_b15_det_perr                   : 1;        /*30*/
        uint32_t                                    : 1;
    };
}ep_mng_error_1_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t secsts_b8_mst_data_perr            : 1;        /*0*/
        uint32_t secsts_b11_signaled_tgt_abort      : 1;        /*1*/
        uint32_t secsts_b12_rcv_tgt_abort           : 1;        /*2*/
        uint32_t secsts_b13_rcv_mst_abort           : 1;        /*3*/
        uint32_t secsts_b14_signaled_serr           : 1;        /*4*/
        uint32_t secsts_b15_det_perr                : 1;        /*5*/
        uint32_t                                    : 26;
    };
}ep_mng_error_2_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t radm_hdr_log;
    };
}ep_mngaer_hdrlog_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t radm_hdr_log;
    };
}ep_mngaer_ohclog_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t radm_hdr_log;
    };
}ep_mngaer_ohcelog_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t fe_pointer         : 5;
        uint32_t                    : 27;
    };
}ep_hdrlog_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t en                 : 1;
        uint32_t                    : 31;
    };
}ep_hdrlog_valid_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t dw;
    };
}ep_mngaer_pfxlog_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t log_size           : 5;
        uint32_t                    : 27;
    };
}ep_mngaer_hdrsize_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t flitmode           : 1;
        uint32_t                    : 31;
    };
}ep_mngaer_hdrlog_flitmode_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t iep_sts_b8_mst_data_perr           : 1;        /*0*/
        uint32_t iep_sts_b11_signaled_tgt_abort     : 1;        /*1*/
        uint32_t iep_sts_b12_rcv_tgt_abort          : 1;        /*2*/
        uint32_t iep_sts_b13_rcv_mst_abort          : 1;        /*3*/
        uint32_t iep_sts_b14_signaled_serr          : 1;        /*4*/
        uint32_t iep_sts_b15_det_perr               : 1;        /*5*/
        uint32_t iep_dsr_b0_corr_err_det            : 1;        /*6*/
        uint32_t iep_dsr_b1_nf_err_det              : 1;        /*7*/
        uint32_t iep_dsr_b2_f_err_det               : 1;        /*8*/
        uint32_t iep_dsr_b3_unsupt_req_det          : 1;        /*9*/
        uint32_t iep_aer_ce_status                  : 1;        /*10*/
        uint32_t iep_aer_uce_status                 : 1;        /*11*/
        uint32_t idsp_sts_b8_mst_data_perr          : 1;        /*12*/
        uint32_t idsp_sts_b11_signaled_tgt_abort    : 1;        /*13*/
        uint32_t idsp_sts_b12_rcv_tgt_abort         : 1;        /*14*/
        uint32_t idsp_sts_b13_rcv_mst_abort         : 1;        /*15*/
        uint32_t idsp_sts_b14_signaled_serr         : 1;        /*16*/
        uint32_t idsp_sts_b15_det_perr              : 1;        /*17*/
        uint32_t idsp_dsr_b0_corr_err_det           : 1;        /*18*/
        uint32_t idsp_dsr_b1_nf_err_det             : 1;        /*19*/
        uint32_t idsp_dsr_b2_f_err_det              : 1;        /*20*/
        uint32_t idsp_dsr_b3_unsupt_req_det         : 1;        /*21*/
        uint32_t idsp_secsts_b8_mst_data_perr       : 1;        /*22*/
        uint32_t idsp_secsts_b11_signaled_tgt_abort : 1;        /*23*/
        uint32_t idsp_secsts_b12_rcv_tgt_abort      : 1;        /*24*/
        uint32_t idsp_secsts_b13_rcv_mst_abort      : 1;        /*25*/
        uint32_t idsp_secsts_b14_signaled_serr      : 1;        /*26*/
        uint32_t idsp_secsts_b15_det_perr           : 1;        /*27*/
        uint32_t idsp_aer_ce_status                 : 1;        /*28*/
        uint32_t idsp_aer_uce_status                : 1;        /*29*/
        uint32_t                                    : 2;
    };
}intr_sts_hostclrsts_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t iep_sts_b8_mst_data_perr           : 1;        /*0*/
        uint32_t iep_sts_b11_signaled_tgt_abort     : 1;        /*1*/
        uint32_t iep_sts_b12_rcv_tgt_abort          : 1;        /*2*/
        uint32_t iep_sts_b13_rcv_mst_abort          : 1;        /*3*/
        uint32_t iep_sts_b14_signaled_serr          : 1;        /*4*/
        uint32_t iep_sts_b15_det_perr               : 1;        /*5*/
        uint32_t iep_dsr_b0_corr_err_det            : 1;        /*6*/
        uint32_t iep_dsr_b1_nf_err_det              : 1;        /*7*/
        uint32_t iep_dsr_b2_f_err_det               : 1;        /*8*/
        uint32_t iep_dsr_b3_unsupt_req_det          : 1;        /*9*/
        uint32_t iep_aer_ce_status                  : 1;        /*10*/
        uint32_t iep_aer_uce_status                 : 1;        /*11*/
        uint32_t idsp_sts_b8_mst_data_perr          : 1;        /*12*/
        uint32_t idsp_sts_b11_signaled_tgt_abort    : 1;        /*13*/
        uint32_t idsp_sts_b12_rcv_tgt_abort         : 1;        /*14*/
        uint32_t idsp_sts_b13_rcv_mst_abort         : 1;        /*15*/
        uint32_t idsp_sts_b14_signaled_serr         : 1;        /*16*/
        uint32_t idsp_sts_b15_det_perr              : 1;        /*17*/
        uint32_t idsp_dsr_b0_corr_err_det           : 1;        /*18*/
        uint32_t idsp_dsr_b1_nf_err_det             : 1;        /*19*/
        uint32_t idsp_dsr_b2_f_err_det              : 1;        /*20*/
        uint32_t idsp_dsr_b3_unsupt_req_det         : 1;        /*21*/
        uint32_t idsp_secsts_b8_mst_data_perr       : 1;        /*22*/
        uint32_t idsp_secsts_b11_signaled_tgt_abort : 1;        /*23*/
        uint32_t idsp_secsts_b12_rcv_tgt_abort      : 1;        /*24*/
        uint32_t idsp_secsts_b13_rcv_mst_abort      : 1;        /*25*/
        uint32_t idsp_secsts_b14_signaled_serr      : 1;        /*26*/
        uint32_t idsp_secsts_b15_det_perr           : 1;        /*27*/
        uint32_t idsp_aer_ce_status                 : 1;        /*28*/
        uint32_t idsp_aer_uce_status                : 1;        /*29*/
        uint32_t                                    : 2;
    };
}hostclrsts_int_mask_t;



typedef union {
    uint32_t value;
    struct {
        uint32_t ntmng0_cken                        : 1;
        uint32_t ntmng1_cken                        : 1;
        uint32_t ntmng2_cken                        : 1;
        uint32_t ntmng3a_cken                       : 1;
        uint32_t ntmng3b_cken                       : 1;
        uint32_t ntmng3c_cken                       : 1;
        uint32_t ntmng3d_cken                       : 1;
        uint32_t ntmng3e_cken                       : 1;
        uint32_t ntmng3f_cken                       : 1;
        uint32_t ntmng3set_cken                     : 1;
        uint32_t ntmng4_cken                        : 1;
        uint32_t ntmng5_cken                        : 1;
        uint32_t ntmng6_cken                        : 1;
        uint32_t ntmng7_cken                        : 1;
        uint32_t ntmng8_cken                        : 1;
        uint32_t ntmng9_cken                        : 1;
        uint32_t ntmng10_cken                       : 1;
        uint32_t ntmng11_cken                       : 1;
        uint32_t ntmng12_cken                       : 1;
        uint32_t ntmng13_cken                       : 1;
        uint32_t ntmng14_cken                       : 1;
        uint32_t ntmng15_cken                       : 1;
        uint32_t ntmng16_cken                       : 1;
        uint32_t ntb_cken                           : 1;
        uint32_t                                    : 8;


    };
}ntbmng_ckctrl_t;

typedef union {
    uint32_t value;
    struct {
        uint32_t ntmng0_rst_n                        : 1;
        uint32_t ntmng1_rst_n                        : 1;
        uint32_t ntmng2_rst_n                        : 1;
        uint32_t ntmng3a_rst_n                       : 1;
        uint32_t ntmng3b_rst_n                       : 1;
        uint32_t ntmng3c_rst_n                       : 1;
        uint32_t ntmng3d_rst_n                       : 1;
        uint32_t ntmng3e_rst_n                       : 1;
        uint32_t ntmng3f_rst_n                       : 1;
        uint32_t ntmng3set_rst_n                     : 1;
        uint32_t ntmng4_rst_n                        : 1;
        uint32_t ntmng5_rst_n                        : 1;
        uint32_t ntmng6_rst_n                        : 1;
        uint32_t ntmng7_rst_n                        : 1;
        uint32_t ntmng8_rst_n                        : 1;
        uint32_t ntmng9_rst_n                        : 1;
        uint32_t ntmng10_rst_n                       : 1;
        uint32_t ntmng11_rst_n                       : 1;
        uint32_t ntmng12_rst_n                       : 1;
        uint32_t ntmng13_rst_n                       : 1;
        uint32_t ntmng14_rst_n                       : 1;
        uint32_t ntmng15_rst_n                       : 1;
        uint32_t ntmng16_rst_n                       : 1;
        uint32_t                                     : 9;
    };
}ntbmng_rstctrl_t;

typedef struct {
    ntmng0_0_t                                      ntmng0_0;
    ntmng0_1_t                                      ntmng0_1;
    ntmng0_OHCA1_t                                  ntmng0_OHCA1;
    ntmng0_OHCB_t                                   ntmng0_OHCB;
    ntmng0_OHCC_t                                   ntmng0_OHCC;
    ntmng0_hotrst_ctl_t                             ntmng0_hotrst_ctl;
    ntmng0_ntbmsi_allocate_t                        ntmng0_ntbmsi_allocate;
    ntmng0_ntfmsi_t                                 ntmng0_ntfmsi;
    ntmng0_ntfmsi_allocate_t                        ntmng0_ntfmsi_allocate;
    uint32_t resv0_0[15];
    ntmng0_ntbmsi_t                                 ntmng0_ntbmsi;
    uint32_t resv0_1[3];
    ntmng0_hotrst_sts_t                             ntmng0_hotrst_sts;
    ntmng0_dsp_t                                    ntmng0_dsp;
    ntmng0_bmen_t                                   ntmng0_bmen;
    ntmng0_source_is_t                              ntmng0_source_is;
    ntmng0_idb_is_t                                 ntmng0_idb_is;
    ntmng0_imsg_is_t                                ntmng0_imsg_is;
    uint32_t resv0_2[2];
    ntmng0_idsp_t                                   ntmng0_idsp;
    ntmng0_iep_t                                    ntmng0_iep;
    ntmng0_intx_reg_t                               ntmng0_intx_reg;
    ntmng0_intx_regset_t                            ntmng0_intx_regset;
    ntmng0_mask0_t                                  ntmng0_mask0;
    uint32_t resv0_3[3];
    ntmng0_first_int_t                              ntmng0_first_int;
    uint32_t resv0_4[3];
    ntmng0_ntb_dbg_ctrl_t                           ntmng0_ntb_dbg_ctrl;
    uint32_t resv0_5[3];
    ntmng0_ntb_pfmon_en_t                           ntmng0_ntb_pfmon_en;
    ntmng0_ntb_pfmon_sts_t                          ntmng0_ntb_pfmon_sts;
    uint32_t resv0_6[10];

	ntmng1_ntid_t			                        ntmng1_ntid[NTB_NTID_CNT];
    uint32_t resv1_0[16];
	ntmng1_ntid_udt_t		                        ntmng1_ntid_udt;
    uint32_t resv1_1[47];

	ntmng2_fabric_ntb_dsp_t 	                    ntmng2_fabric_ntb_dsp;
    ntmng2_fabric_ntb_ep_t 	                        ntmng2_fabric_ntb_ep;
	ntmng2_fabric_fm_t		                        ntmng2_fabric_fm;
    uint32_t resv2_0[5];
	ntmng2_fabric_func_t	                        ntmng2_fabric_func;
    uint32_t resv2_1[7];
    ntmng2_fabric_top_0_t                           ntmng2_fabric_top_0;
    ntmng2_fabric_top_1_t                           ntmng2_fabric_top_1;
    ntmng2_fabric_top_2_t                           ntmng2_fabric_top_2;
    ntmng2_fabric_top_3_t                           ntmng2_fabric_top_3;
    ntmng2_fabric_top_4_t                           ntmng2_fabric_top_4;
    uint32_t resv2_2[3];
	ntmng2_fabric_cfg_t 	                        ntmng2_fabric_cfg;
    uint32_t resv2_3[7];
	ntmng2_fabric_pub_g0_info0_t		            ntmng2_fabric_pub_g0_info0;
    uint32_t resv2_4[7];
	ntmng2_fabric_pub_g1_info0_t		            ntmng2_fabric_pub_g1_info0;
    uint32_t resv2_5[7];
	ntmng2_fabric_pub_g2_info0_t		            ntmng2_fabric_pub_g2_info0;
    uint32_t resv2_6[7];
	ntmng2_fabric_pub_g3_info0_t		            ntmng2_fabric_pub_g3_info0;
    uint32_t resv2_7[7];
	ntmng2_fabric_pub_g4_info0_t		            ntmng2_fabric_pub_g4_info0;
    uint32_t resv2_8[7];
	ntmng2_fabric_pub_g5_info0_t		            ntmng2_fabric_pub_g5_info0;
    uint32_t resv2_9[7];
	ntmng2_fabric_pub_g6_info0_t		            ntmng2_fabric_pub_g6_info0;
    uint32_t resv2_10[7];
	ntmng2_fabric_pub_g7_info0_t		            ntmng2_fabric_pub_g7_info0;
    uint32_t resv2_11[103];
	ntmng2_fabric_pub_cfg_t				            ntmng2_fabric_pub_cfg;
    uint32_t resv2_12[895];

	ntmng3a_ntat_t						            ntmng3a_ntat[NT_WIN_CNT];
	ntmng3b_ntat_t						            ntmng3b_ntat[NT_WIN_CNT];
	ntmng3c_ntat_t						            ntmng3c_ntat[NT_WIN_CNT];
	ntmng3d_ntat_t						            ntmng3d_ntat[NT_WIN_CNT];
	ntmng3e_ntat_t						            ntmng3e_ntat[NT_WIN_CNT];
	ntmng3f_ntat_t						            ntmng3f_ntat[NT_WIN_CNT];
	ntmng3set_ntat_utdbase_l_udt_t		            ntmng3set_ntat_utdbase_l_udt;
	ntmng3set_ntat_utdbase_h_udt_t		            ntmng3set_ntat_utdbase_h_udt;
	ntmng3set_ntat_utdlimit_l_udt_t		            ntmng3set_ntat_utdlimit_l_udt;
	ntmng3set_ntat_utdlimit_h_udt_t		            ntmng3set_ntat_utdlimit_h_udt;
	ntmng3set_ntat_tdbase_l_udt_t		            ntmng3set_ntat_tdbase_l_udt;
	ntmng3set_ntat_tdbase_h_udt_t		            ntmng3set_ntat_tdbase_h_udt;
    uint32_t resv3_0[58];

	ntmng4_obmsg_utd_base_l_t			            ntmng4_obmsg_utd_base_l[NT_MSG_CNT];
	ntmng4_obmsg_utd_base_h_t			            ntmng4_obmsg_utd_base_h[NT_MSG_CNT];
	ntmng4_obmsg_utd_limit_l_t			            ntmng4_obmsg_utd_limit_l[NT_MSG_CNT];
	ntmng4_obmsg_utd_limit_h_t			            ntmng4_obmsg_utd_limit_h[NT_MSG_CNT];
	ntmng4_obmsg_td_base_l_t			            ntmng4_obmsg_td_base_l[NT_MSG_CNT];
	ntmng4_obmsg_td_base_h_t			            ntmng4_obmsg_td_base_h[NT_MSG_CNT];
	ntmng4_obmsg_cfg_t					            ntmng4_obmsg_cfg;
    uint32_t resv4_0[287];

	ntmng5_ibmsg_data_dw_t				            ntmng5_ibmsg_data_dw[NT_MSG_CNT][NT_MSG_SIZE];
    uint32_t resv5_0[64];
	ntmng5_ibmsg_set_0_t				            ntmng5_ibmsg_set_0;
    ntmng5_ibmsg_set_1_t				            ntmng5_ibmsg_set_1;
    ntmng5_ibmsg_set_2_t				            ntmng5_ibmsg_set_2;
    ntmng5_ibmsg_set_3_t				            ntmng5_ibmsg_set_3;
    uint32_t resv5_1[12];
	ntmng5_ibmsg_base_addr_l_t			            ntmng5_ibmsg_base_addr_l[NT_MSG_CNT];
	ntmng5_ibmsg_base_addr_h_t			            ntmng5_ibmsg_base_addr_h[NT_MSG_CNT];
	ntmng5_ibmsg_limit_addr_l_t			            ntmng5_ibmsg_limit_addr_l[NT_MSG_CNT];
	ntmng5_ibmsg_limit_addr_h_t			            ntmng5_ibmsg_limit_addr_h[NT_MSG_CNT];
	ntmng5_ibmsg_cfg_t					            ntmng5_ibmsg_cfg;
    uint32_t resv5_2[111];

	ntmng6_odb_utd_base_l_t				            ntmng6_odb_utd_base_l[NT_DB_CNT];
	ntmng6_odb_utd_base_h_t				            ntmng6_odb_utd_base_h[NT_DB_CNT];
	ntmng6_odb_td_base_l_t				            ntmng6_odb_td_base_l[NT_DB_CNT];
	ntmng6_odb_td_base_h_t				            ntmng6_odb_td_base_h[NT_DB_CNT];
    uint32_t resv6_0[48];
	ntmng6_odb_cfg_t					            ntmng6_odb_cfg;
    uint32_t resv6_1[15];

	ntmng7_idb_data_t					            ntmng7_idb_data[NT_DB_CNT];
    uint32_t resv7_0[16];
	ntmng7_idb_set_0_t					            ntmng7_idb_set_0;
    ntmng7_idb_set_1_t					            ntmng7_idb_set_1;
    ntmng7_idb_set_2_t					            ntmng7_idb_set_2;
    ntmng7_idb_set_3_t					            ntmng7_idb_set_3;
    uint32_t resv7_1[28];
	ntmng7_idb_base_addr_l_t			            ntmng7_idb_base_addr_l[NT_DB_CNT];
	ntmng7_idb_base_addr_h_t			            ntmng7_idb_base_addr_h[NT_DB_CNT];
    uint32_t resv7_2[16];
	ntmng7_idb_cfg_t					            ntmng7_idb_cfg;
    uint32_t resv7_3[15];

	ntmng8_rsvint_base_l_set_t			            ntmng8_rsvint_base_l_set[NT_NTMNG8_RSVINT_SIZE];
	ntmng8_rsvint_base_h_set_t			            ntmng8_rsvint_base_h_set[NT_NTMNG8_RSVINT_SIZE];
	ntmng8_rsvint_sts_t					            ntmng8_rsvint_sts;
    uint32_t resv8_0[47];

	ntmng9_hwrsv_t						            ntmng9_hwrsv[NT_NTMNG9_DW_SIZE];

	ntmng10_swrsv_t						            ntmng10_swrsv[NT_NTMNG10_DW_SIZE];

    ntmng11_posion_sts_t                            ntmng11_posion_sts;
    uint32_t resv11_0[3];
    ntmng11_posion_cnt0_t                           ntmng11_posion_cnt0;
    ntmng11_posion_cnt1_t                           ntmng11_posion_cnt1;
    uint32_t resv11_1[1];
    ntmng11_posion_cnt_t                            ntmng11_posion_cnt;
    ntmng11_posion_mask_t                           ntmng11_posion_mask;
    uint32_t resv11_2[3];
    ntmng11_posion_severity_t                       ntmng11_posion_severity;
    uint32_t resv11_3[51];
    ntmng11_ntb_posion_HEAD0_t                      ntmng11_ntb_posion_HEAD0;
    ntmng11_ntb_posion_HEAD1_t                      ntmng11_ntb_posion_HEAD1;
    ntmng11_ntb_posion_HEAD2_t                      ntmng11_ntb_posion_HEAD2;
    ntmng11_ntb_posion_HEAD3_t                      ntmng11_ntb_posion_HEAD3;
    ntmng11_ntb_posion_OHCA_t                       ntmng11_ntb_posion_OHCA;
    ntmng11_ntb_posion_OHCB_t                       ntmng11_ntb_posion_OHCB;
    ntmng11_ntb_posion_OHCC_t                       ntmng11_ntb_posion_OHCC;
    ntmng11_ntb_posion_OHCE0_t                      ntmng11_ntb_posion_OHCE0;
    ntmng11_ntb_posion_OHCE1_t                      ntmng11_ntb_posion_OHCE1;
    ntmng11_ntb_posion_OHCE2_t                      ntmng11_ntb_posion_OHCE2;
    ntmng11_ntb_posion_OHCE3_t                      ntmng11_ntb_posion_OHCE3;
    uint32_t resv11_4[53];
    ntmng11_ntf_posion_HEAD0_t                      ntmng11_ntf_posion_HEAD0;
    ntmng11_ntf_posion_HEAD1_t                      ntmng11_ntf_posion_HEAD1;
    ntmng11_ntf_posion_HEAD2_t                      ntmng11_ntf_posion_HEAD2;
    ntmng11_ntf_posion_HEAD3_t                      ntmng11_ntf_posion_HEAD3;
    ntmng11_ntf_posion_OHCA_t                       ntmng11_ntf_posion_OHCA;
    ntmng11_ntf_posion_OHCB_t                       ntmng11_ntf_posion_OHCB;
    ntmng11_ntf_posion_OHCC_t                       ntmng11_ntf_posion_OHCC;
    ntmng11_ntf_posion_OHCE0_t                      ntmng11_ntf_posion_OHCE0;
    ntmng11_ntf_posion_OHCE1_t                      ntmng11_ntf_posion_OHCE1;
    ntmng11_ntf_posion_OHCE2_t                      ntmng11_ntf_posion_OHCE2;
    ntmng11_ntf_posion_OHCE3_t                      ntmng11_ntf_posion_OHCE3;
    uint32_t resv11_5[53];
    ntmng11_ntmng1_t                                ntmng11_ntmng1;
    ntmng11_ntmng2_t                                ntmng11_ntmng2;
    ntmng11_ntmng3a_t                               ntmng11_ntmng3a;
    ntmng11_ntmng3b_t                               ntmng11_ntmng3b;
    ntmng11_ntmng3c_t                               ntmng11_ntmng3c;
    ntmng11_ntmng3d_t                               ntmng11_ntmng3d;
    ntmng11_ntmng3e_t                               ntmng11_ntmng3e;
    ntmng11_ntmng3f_t                               ntmng11_ntmng3f;
    ntmng11_ntmng4_t                                ntmng11_ntmng4;
    ntmng11_ntmng5_t                                ntmng11_ntmng5;
    ntmng11_ntmng6_t                                ntmng11_ntmng6;
    ntmng11_ntmng7_t                                ntmng11_ntmng7;
    ntmng11_more_done_sts_t                         ntmng11_more_done_sts;
    ntmng11_more_done_t                             ntmng11_more_done;
    ntmng11_more_done_err_t                         ntmng11_more_done_err;
    ntmng11_more_done_err_severity_t                ntmng11_more_done_err_severity;
    ntmng11_asyncfifofull_newdone_err_t             ntmng11_asyncfifofull_newdone_err;
    ntmng11_asyncfifofull_newdone_cnt_t             ntmng11_asyncfifofull_newdone_cnt;
    ntmng11_asyncfifofull_newdone_msk_t             ntmng11_asyncfifofull_newdone_msk;
    ntmng11_asyncfifofull_newdone_severity_t        ntmng11_asyncfifofull_newdone_severity;
    ntmng11_msibuf_full_newtrigger_t                ntmng11_msibuf_full_newtrigger;
    ntmng11_msibuf_full_newtrigger_cnt_t            ntmng11_msibuf_full_newtrigger_cnt;
    ntmng11_msibuf_full_newtrigger_mask_t           ntmng11_msibuf_full_newtrigger_mask;
    ntmng11_msibuf_full_newtrigger_severity_t       ntmng11_msibuf_full_newtrigger_severity;
    uint32_t resv11_6[40];

    ntmng12_ecrc_err_sts_t                          ntmng12_ecrc_err_sts;
    uint32_t resv12_0[3];
    ntmng12_ecrc_err_cnt0_t                         ntmng12_ecrc_err_cnt0;
    ntmng12_ecrc_err_cnt1_t                         ntmng12_ecrc_err_cnt1;
    uint32_t resv12_1[1];
    ntmng12_ecrc_err_cnt_t                          ntmng12_ecrc_err_cnt;
    uint32_t resv12_2[4];
    ntmng12_ecrc_err_mask_t                         ntmng12_ecrc_err_mask;
    uint32_t resv12_3[3];
    ntmng12_ecrc_err_severity_t                     ntmng12_ecrc_err_severity;
    uint32_t resv12_4[47];
    ntmng12_ntb_ecrc_err_HEAD0_t                    ntmng12_ntb_ecrc_err_HEAD0;
    ntmng12_ntb_ecrc_err_HEAD1_t                    ntmng12_ntb_ecrc_err_HEAD1;
    ntmng12_ntb_ecrc_err_HEAD2_t                    ntmng12_ntb_ecrc_err_HEAD2;
    ntmng12_ntb_ecrc_err_HEAD3_t                    ntmng12_ntb_ecrc_err_HEAD3;
    ntmng12_ntb_ecrc_err_OHCA_t                     ntmng12_ntb_ecrc_err_OHCA;
    ntmng12_ntb_ecrc_err_OHCB_t                     ntmng12_ntb_ecrc_err_OHCB;
    ntmng12_ntb_ecrc_err_OHCC_t                     ntmng12_ntb_ecrc_err_OHCC;
    ntmng12_ntb_ecrc_err_OHCE0_t                    ntmng12_ntb_ecrc_err_OHCE0;
    ntmng12_ntb_ecrc_err_OHCE1_t                    ntmng12_ntb_ecrc_err_OHCE1;
    ntmng12_ntb_ecrc_err_OHCE2_t                    ntmng12_ntb_ecrc_err_OHCE2;
    ntmng12_ntb_ecrc_err_OHCE3_t                    ntmng12_ntb_ecrc_err_OHCE3;
    uint32_t resv12_5[53];
    ntmng12_ntf_ecrc_err_HEAD0_t                    ntmng12_ntf_ecrc_err_HEAD0;
    ntmng12_ntf_ecrc_err_HEAD1_t                    ntmng12_ntf_ecrc_err_HEAD1;
    ntmng12_ntf_ecrc_err_HEAD2_t                    ntmng12_ntf_ecrc_err_HEAD2;
    ntmng12_ntf_ecrc_err_HEAD3_t                    ntmng12_ntf_ecrc_err_HEAD3;
    ntmng12_ntf_ecrc_err_OHCA_t                     ntmng12_ntf_ecrc_err_OHCA;
    ntmng12_ntf_ecrc_err_OHCB_t                     ntmng12_ntf_ecrc_err_OHCB;
    ntmng12_ntf_ecrc_err_OHCC_t                     ntmng12_ntf_ecrc_err_OHCC;
    ntmng12_ntf_ecrc_err_OHCE0_t                    ntmng12_ntf_ecrc_err_OHCE0;
    ntmng12_ntf_ecrc_err_OHCE1_t                    ntmng12_ntf_ecrc_err_OHCE1;
    ntmng12_ntf_ecrc_err_OHCE2_t                    ntmng12_ntf_ecrc_err_OHCE2;
    ntmng12_ntf_ecrc_err_OHCE3_t                    ntmng12_ntf_ecrc_err_OHCE3;
    uint32_t resv12_6[501];

    ntmng13_ur_sts_t                                ntmng13_ur_sts;
    ntmng13_ur_sts_0_t                              ntmng13_ur_sts_0;
    ntmng13_ur_sts_1_t                              ntmng13_ur_sts_1;
    uint32_t resv13_0;
    ntmng13_ur_cnt0_t                               ntmng13_ur_cnt0;
    ntmng13_ur_cnt1_t                               ntmng13_ur_cnt1;
    ntmng13_ur_cnt2_t                               ntmng13_ur_cnt2;
    ntmng13_ur_cnt3_t                               ntmng13_ur_cnt3;
    ntmng13_ur_cnt4_t                               ntmng13_ur_cnt4;
    ntmng13_ur_cnt5_t                               ntmng13_ur_cnt5;
    ntmng13_ur_cnt6_t                               ntmng13_ur_cnt6;
    ntmng13_ur_cnt7_t                               ntmng13_ur_cnt7;
    ntmng13_ur_cnt8_t                               ntmng13_ur_cnt8;
    ntmng13_ur_cnt9_t                               ntmng13_ur_cnt9;
    ntmng13_ur_cnt11_t                              ntmng13_ur_cnt11;
    ntmng13_ur_cnt10_t                              ntmng13_ur_cnt10;
    ntmng13_ur_mask_t                               ntmng13_ur_mask;
    ntmng13_ur_mask_0_t                             ntmng13_ur_mask_0;
    ntmng13_ur_mask_1_t                             ntmng13_ur_mask_1;
    uint32_t  resv13_1;
    ntmng13_ur_severity_t                           ntmng13_ur_severity;
    ntmng13_ur_severity_0_t                         ntmng13_ur_severity_0;
    ntmng13_ur_severity_1_t                         ntmng13_ur_severity_1;
    uint32_t   resv13_2[105];
    ntmng13_ntb_ur_HEAD0_t                          ntmng13_ntb_ur_HEAD0;
    ntmng13_ntb_ur_HEAD1_t                          ntmng13_ntb_ur_HEAD1;
    ntmng13_ntb_ur_HEAD2_t                          ntmng13_ntb_ur_HEAD2;
    ntmng13_ntb_ur_HEAD3_t                          ntmng13_ntb_ur_HEAD3;
    ntmng13_ntb_ur_OHCA_t                           ntmng13_ntb_ur_OHCA;
    ntmng13_ntb_ur_OHCB_t                           ntmng13_ntb_ur_OHCB;
    ntmng13_ntb_ur_OHCC_t                           ntmng13_ntb_ur_OHCC;
    ntmng13_ntb_ur_OHCE0_t                          ntmng13_ntb_ur_OHCE0;
    ntmng13_ntb_ur_OHCE1_t                          ntmng13_ntb_ur_OHCE1;
    ntmng13_ntb_ur_OHCE2_t                          ntmng13_ntb_ur_OHCE2;
    ntmng13_ntb_ur_OHCE3_t                          ntmng13_ntb_ur_OHCE3;
    uint32_t  resv13_3[53];
    ntmng13_ntf_ur_HEAD0_t                          ntmng13_ntf_ur_HEAD0;
    ntmng13_ntf_ur_HEAD1_t                          ntmng13_ntf_ur_HEAD1;
    ntmng13_ntf_ur_HEAD2_t                          ntmng13_ntf_ur_HEAD2;
    ntmng13_ntf_ur_HEAD3_t                          ntmng13_ntf_ur_HEAD3;
    ntmng13_ntf_ur_OHCA_t                           ntmng13_ntf_ur_OHCA;
    ntmng13_ntf_ur_OHCB_t                           ntmng13_ntf_ur_OHCB;
    ntmng13_ntf_ur_OHCC_t                           ntmng13_ntf_ur_OHCC;
    ntmng13_ntf_ur_OHCE0_t                          ntmng13_ntf_ur_OHCE0;
    ntmng13_ntf_ur_OHCE1_t                          ntmng13_ntf_ur_OHCE1;
    ntmng13_ntf_ur_OHCE2_t                          ntmng13_ntf_ur_OHCE2;
    ntmng13_ntf_ur_OHCE3_t                          ntmng13_ntf_ur_OHCE3;
    uint32_t resv13_4[309];

    ntmng14_malf_sts_t                              ntmng14_malf_sts;
    uint32_t resv14_0[3];
    ntmng14_malf_cnt0_t                             ntmng14_malf_cnt0;
    ntmng14_malf_cnt1_t                             ntmng14_malf_cnt1;
    ntmng14_ide_prefix_cnt_t                        ntmng14_ide_prefix_cnt;
    uint32_t resv14_1[4];
    ntmng14_malf_cnt_t                              ntmng14_malf_cnt;
    ntmng14_malf_mask_t                             ntmng14_malf_mask;
    uint32_t resv14_2[3];
    ntmng14_malf_severity_t                         ntmng14_malf_severity;
    uint32_t resv14_3[495];
    ntmng14_ntb_malf_HEAD0_t                        ntmng14_ntb_malf_HEAD0;
    ntmng14_ntb_malf_HEAD1_t                        ntmng14_ntb_malf_HEAD1;
    ntmng14_ntb_malf_HEAD2_t                        ntmng14_ntb_malf_HEAD2;
    ntmng14_ntb_malf_HEAD3_t                        ntmng14_ntb_malf_HEAD3;
    ntmng14_ntb_malf_OHCA_t                         ntmng14_ntb_malf_OHCA;
    ntmng14_ntb_malf_OHCB_t                         ntmng14_ntb_malf_OHCB;
    ntmng14_ntb_malf_OHCC_t                         ntmng14_ntb_malf_OHCC;
    ntmng14_ntb_malf_OHCE0_t                        ntmng14_ntb_malf_OHCE0;
    ntmng14_ntb_malf_OHCE1_t                        ntmng14_ntb_malf_OHCE1;
    ntmng14_ntb_malf_OHCE2_t                        ntmng14_ntb_malf_OHCE2;
    ntmng14_ntb_malf_OHCE3_t                        ntmng14_ntb_malf_OHCE3;
    uint32_t resv14_4[53];
    ntmng14_ntf_malf_HEAD0_t                        ntmng14_ntf_malf_HEAD0;
    ntmng14_ntf_malf_HEAD1_t                        ntmng14_ntf_malf_HEAD1;
    ntmng14_ntf_malf_HEAD2_t                        ntmng14_ntf_malf_HEAD2;
    ntmng14_ntf_malf_HEAD3_t                        ntmng14_ntf_malf_HEAD3;
    ntmng14_ntf_malf_OHCA_t                         ntmng14_ntf_malf_OHCA;
    ntmng14_ntf_malf_OHCB_t                         ntmng14_ntf_malf_OHCB;
    ntmng14_ntf_malf_OHCC_t                         ntmng14_ntf_malf_OHCC;
    ntmng14_ntf_malf_OHCE0_t                        ntmng14_ntf_malf_OHCE0;
    ntmng14_ntf_malf_OHCE1_t                        ntmng14_ntf_malf_OHCE1;
    ntmng14_ntf_malf_OHCE2_t                        ntmng14_ntf_malf_OHCE2;
    ntmng14_ntf_malf_OHCE3_t                        ntmng14_ntf_malf_OHCE3;
    uint32_t resv14_5[245];

    ntmng15_tlpexcept_sts_t                         ntmng15_tlpexcept_sts;
    uint32_t resv15_0[3];
    ntmng15_tlpexcept_cnt0_t                        ntmng15_tlpexcept_cnt0;
    uint32_t resv15_1[2];
    ntmng15_tlpexcept_cnt_t                         ntmng15_tlpexcept_cnt;
    ntmng15_tlpexcept_mask_t                        ntmng15_tlpexcept_mask;
    uint32_t resv15_2[3];
    ntmng15_tlpexcept_severity_t                    ntmng15_tlpexcept_severity;
    uint32_t resv15_3[3];
    ntmng15_tlpexception_HEAD0_t                    ntmng15_tlpexception_HEAD0;
    uint32_t resv15_4[3];
    ntmng15_tlpexception_HEAD1_t                    ntmng15_tlpexception_HEAD1;
    uint32_t resv15_5[3];
    ntmng15_tlpexception_HEAD2_t                    ntmng15_tlpexception_HEAD2;
    uint32_t resv15_6[3];
    ntmng15_tlpexception_HEAD3_t                    ntmng15_tlpexception_HEAD3;
    uint32_t resv15_7[35];
    ntmng15_tlpexception_OHCA_t                     ntmng15_tlpexception_OHCA;
    uint32_t resv15_8[3];
    ntmng15_tlpexception_OHCB_t                     ntmng15_tlpexception_OHCB;
    uint32_t resv15_9[3];
    ntmng15_tlpexception_OHCC_t                     ntmng15_tlpexception_OHCC;
    uint32_t resv15_10[55];
    ntmng15_tlpexception_OHCE0_t                    ntmng15_tlpexception_OHCE0;
    uint32_t resv15_11[3];
    ntmng15_tlpexception_OHCE1_t                    ntmng15_tlpexception_OHCE1;
    uint32_t resv15_12[3];
    ntmng15_tlpexception_OHCE2_t                    ntmng15_tlpexception_OHCE2;
    uint32_t resv15_13[3];
    ntmng15_tlpexception_OHCE3_t                    ntmng15_tlpexception_OHCE3;
    uint32_t resv15_14[51];

    ntmng16_func_sts_t                              ntmng16_func_sts;
    uint32_t resv16_0[3];
    ntmng16_func_cnt0_t                             ntmng16_func_cnt0;
    uint32_t resv16_1[2];
    ntmng16_func_cnt_t                              ntmng16_func_cnt;
    ntmng16_func_mask_t                             ntmng16_func_mask;
    uint32_t resv16_2[3];
    ntmng16_func_severity_t                         ntmng16_func_severity;
    uint32_t resv16_3[3];
    ntmng16_func_HEAD0_t                            ntmng16_func_HEAD0;
    uint32_t resv16_4[3];
    ntmng16_func_HEAD1_t                            ntmng16_func_HEAD1;
    uint32_t resv16_5[3];
    ntmng16_func_HEAD2_t                            ntmng16_func_HEAD2;
    uint32_t resv16_6[3];
    ntmng16_func_HEAD3_t                            ntmng16_func_HEAD3;
    uint32_t resv16_7[3];
    ntmng16_func_OHCA_t                             ntmng16_func_OHCA;
    uint32_t resv16_8[3];
    ntmng16_func_OHCB_t                             ntmng16_func_OHCB;
    uint32_t resv16_9[3];
    ntmng16_func_OHCC_t                             ntmng16_func_OHCC;
    uint32_t resv16_10[3];
    ntmng16_func_OHCE0_t                            ntmng16_func_OHCE0;
    uint32_t resv16_11[3];
    ntmng16_func_OHCE1_t                            ntmng16_func_OHCE1;
    uint32_t resv16_12[3];
    ntmng16_func_OHCE2_t                            ntmng16_func_OHCE2;
    uint32_t resv16_13[3];
    ntmng16_func_OHCE3_t                            ntmng16_func_OHCE3;
    uint32_t resv16_14[455];

	ntmng17_ntf_func_0_t					        ntmng17_ntf_func_0;
    uint32_t resv17_0;
    ntmng17_ntf_func_1_t					        ntmng17_ntf_func_1;
    uint32_t resv17_1;
	ntmng17_ntf_dbg_ctrl_t				            ntmng17_ntf_dbg_ctrl;
    uint32_t resv17_2[2];
	ntmng17_ntf_ecc_ctrl_t				            ntmng17_ntf_ecc_ctrl;
	ntmng17_ntf_pfmon_sts_t				            ntmng17_ntf_pfmon_sts;
	ntmng17_ntf_pfmon_en_t				            ntmng17_ntf_pfmon_en;
	ntmng17_ntf_hot_reset_t				            ntmng17_ntf_hot_reset;
    ntmng17_ntf_halt_t                              ntmng17_ntf_halt;
    uint32_t resv17_3[116];

	ntmng18_ntf_ras_sts0_t				            ntmng18_ntf_ras_sts0;
	ntmng18_ntf_ras_sts1_t				            ntmng18_ntf_ras_sts1;
	ntmng18_ntf_ras_sts2_t				            ntmng18_ntf_ras_sts2;
	ntmng18_ntf_ras_sts3_t				            ntmng18_ntf_ras_sts3;
	ntmng18_ntf_ras_sts4_t				            ntmng18_ntf_ras_sts4;
	ntmng18_ntf_ras_sts5_t				            ntmng18_ntf_ras_sts5;
	ntmng18_ntf_ras_sts6_t				            ntmng18_ntf_ras_sts6;
	ntmng18_ntf_ras_sts7_t				            ntmng18_ntf_ras_sts7;
	ntmng18_ntf_ras_sts8_t				            ntmng18_ntf_ras_sts8;
	ntmng18_ntf_ras_sts9_t				            ntmng18_ntf_ras_sts9;
	ntmng18_ntf_ras_sts10_t				            ntmng18_ntf_ras_sts10;
    ntmng18_ntf_ras_sts11_t                         ntmng18_ntf_ras_sts11;
    ntmng18_ntf_ras_sts12_t                         ntmng18_ntf_ras_sts12;
    uint32_t resv18_0[3];
	ntmng18_ntfint_t					            ntmng18_ntfint;
    uint32_t resv18_1[1];
	ntfmng18_ntfint_mask_t				            ntfmng18_ntfint_mask;
    uint32_t resv18_2[1];
	ntfmng18_ntf_ras_mask_0_t			            ntfmng18_ntf_ras_mask_0;
	ntfmng18_ntf_ras_mask_1_t			            ntfmng18_ntf_ras_mask_1;
    uint32_t resv18_3[10];
	ntmng18_ntf_ras0_log_dw_t			            ntmng18_ntf_ras0_log_dw[NT_NTMNG18_LOG_DW_SIZE];
    uint32_t resv18_4[16];

	ntmng19_ntf_ras1_log_dw_t			            ntmng19_ntf_ras1_log_dw[NT_NTMNG19_LOG_DW_SIZE];
    uint32_t resv19_0[4];

	ntmng20_ntf_ras1_log_dw_t			            ntmng20_ntf_ras1_log_dw[NT_NTMNG20_LOG_DW_SIZE];
	uint32_t resv20_0[322];

    cfg_space_t                                     cfg_space;
    cfg_in0_0_t                                     cfg_in0_0;
    cfg_in0_1_t                                     cfg_in0_1;
    cfg_in1_t                                       cfg_in1[NT_CFG_IN_SIZE];
    cfg_in2_t                                       cfg_in2[NT_CFG_IN_SIZE];
    cfg_in3_t                                       cfg_in3[NT_CFG_IN_SIZE];
    cfg_in4_t                                       cfg_in4[NT_CFG_IN_SIZE];
    cfg_in5_t                                       cfg_in5[NT_CFG_IN_SIZE];
    cfg_in6_t                                       cfg_in6[NT_CFG_IN_SIZE];
    cfg_in7_t                                       cfg_in7[NT_CFG_IN_SIZE];
    cfg_in8_t                                       cfg_in8[NT_CFG_IN_SIZE];
    uint32_t resv21_0[13];
    dsp_error0_t                                    dsp_error0;
    dsp_error1_t                                    dsp_error1;
    dsp_error2_t                                    dsp_error2;
    dsp_error3_t                                    dsp_error3;
    uint32_t resv21_1[12];
    ep_error0_t                                     ep_error0;
    ep_error1_t                                     ep_error1;
    ep_error2_t                                     ep_error2;
    ep_error3_t                                     ep_error3;
    uint32_t resv21_2[76];
    dsp_mng_error_1_t                               dsp_mng_error_1;
    dsp_mng_error_2_t                               dsp_mng_error_2;
    uint32_t resv21_3[2];
    dsp_mngaer_hdrlog_t                             dsp_mngaer_hdrlog[NT_MNGAER_HEADER_LOG_DW_SIZE];
    dsp_mngaer_ohclog_t                             dsp_mngaer_ohclog[NT_MNGAER_OHC_LOG_DW_SIZE];
    uint32_t resv21_4;
    dsp_mngaer_ohcelog_t                            dsp_mngaer_ohcelog[NT_MNGAER_OHCE_LOG_DW_SIZE];
    dsp_hdrlog_t                                    dsp_hdrlog;
    dsp_hdrlog_valid_t                              dsp_hdrlog_valid;
    uint32_t resv21_5[2];
    dsp_mngaer_pfxlog_t                             dsp_mngaer_pfxlog[NT_MNGAER_PREFIX_LOG_DW_SIZE];
    dsp_mngaer_hdrsize_t                            dsp_mngaer_hdrsize;
    dsp_mngaer_hdrlog_flitmode_t                    dsp_mngaer_hdrlog_flitmode;
    uint32_t resv21_6[38];
    ep_mng_error_1_t                                ep_mng_error_1;
    ep_mng_error_2_t                                ep_mng_error_2;
    uint32_t resv21_7[18];
    ep_mngaer_hdrlog_t                              ep_mngaer_hdrlog[NT_MNGAER_HEADER_LOG_DW_SIZE];
    ep_mngaer_ohclog_t                              ep_mngaer_ohclog[NT_MNGAER_OHC_LOG_DW_SIZE];
    uint32_t resv21_8;
    ep_mngaer_ohcelog_t                             ep_mngaer_ohcelog[NT_MNGAER_OHCE_LOG_DW_SIZE];
    ep_hdrlog_t                                     ep_hdrlog;
    ep_hdrlog_valid_t                               ep_hdrlog_valid;
    uint32_t resv21_9[2];
    ep_mngaer_pfxlog_t                              ep_mngaer_pfxlog[NT_MNGAER_PREFIX_LOG_DW_SIZE];
    ep_mngaer_hdrsize_t                             ep_mngaer_hdrsize;
    ep_mngaer_hdrlog_flitmode_t                     ep_mngaer_hdrlog_flitmode;
    uint32_t resv21_10[278];
    intr_sts_hostclrsts_t                           intr_sts_hostclrsts;
    uint32_t resv21_11[3];
    hostclrsts_int_mask_t                           hostclrsts_int_mask;
    uint32_t resv21_12[3];
	ntbmng_ckctrl_t						            ntbmng_ckctrl;
	ntbmng_rstctrl_t					            ntbmng_rstctrl;
    uint32_t resv21_13[246];
    ntfmng_cfg_t						            ntfmng_cfg;
    ntfmng_ckctrl_t                                 ntfmng_ckctrl;
    ntfmng_rstctrl_t                                ntfmng_rstctrl;
} ntb_reg_t;


typedef void (*yd_msg_func_t)(struct pci_dev *pdev, uint8_t *data, uint8_t msg_index, void *cb_arg);
typedef void (*yd_db_func_t)(struct pci_dev *pdev, uint8_t *data, uint8_t db_index, void *cb_arg);
typedef void (*yd_ntf_func_t)(struct pci_dev *pdev, uint8_t *data, size_t size, void *cb_arg);
struct yd_cb_callback_info{
    void *cb_arg;
    yd_msg_func_t cb_func;
};

struct yd_db_callback_info{
    void *cb_arg;
    yd_db_func_t cb_func;
};

struct yd_ntf_callback_info{
    void *cb_arg;
    yd_ntf_func_t cb_func;
    uint8_t flag;
};

/*put in yd_ntb_dev*/
struct yd_msg_callack{
    struct yd_cb_callback_info callback_info;
};

struct yd_db_callack{
    struct yd_db_callback_info callback_info;
};

struct yd_ntf_callback{
    struct yd_ntf_callback_info callback_info;
};

typedef struct{
    struct pci_dev *pdev;
	enum yd_mem_type mem_type;
    uint8_t station_id;
    dma_addr_t bar0_base;
    dma_addr_t bar2_base;
    dma_addr_t bar4_base;
    ssize_t bar0_size;
    ssize_t bar2_size;
    ssize_t bar4_size;
    ntb_reg_t *reg;
    void __iomem *rsvint;
    int irq;
    struct yd_msg_callack msg_callback;
    struct yd_db_callack db_callback;
    struct yd_ntf_callback ntf_callback;
    struct mutex db_msg_lock;
    struct mutex lut_lock;
    struct mutex dir_lock;
    struct mutex req_id_lock;
    struct mutex rsvint_lock;
    uint32_t rsvint_ret;
    uint32_t rsvint_data;
    struct completion rsvint_comp;

    uint32_t ntf_bus_range;

    uint8_t ntb_cnt;
    uint16_t ntf_port_bus[NTB_NTF_PORT_NUM];
    uint8_t partition_id;
    uint8_t nobase;
}yd_ntb_dev_t;



#ifndef ioread64
#define ioread64 _ioread64
static inline uint64_t _ioread64(void __iomem *mmio)
{
    uint64_t low, high;

    low = ioread32(mmio);
    high = ioread32(mmio + sizeof(u32));
    return low | (high << 32);
}
#endif

#ifndef iowrite64
#define iowrite64 _iowrite64
static inline void _iowrite64(uint64_t val, void __iomem *mmio)
{
    iowrite32(val, mmio);
    iowrite32(val >> 32, mmio + sizeof(uint32_t));
}
#endif

void yd_ntb_set_partition_id(yd_ntb_dev_t *yd_ndev);
int yd_ntb_get_partition_id(struct pci_dev *pdev);

#define PORT_NUM_PER_STATION 4


#endif