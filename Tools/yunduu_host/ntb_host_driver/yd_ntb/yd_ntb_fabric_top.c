#include "yd_ntb_fabric_top.h"

#define NT_MAX_GROUP_NUM    GENMASK(2, 0)
#define NT_FABRIC_TOP_SET(bit_pos, enable, port, group)   (((enable << 3) | group) << (bit_pos * 16))



#define NT_PORT_INDEX_TO_STATION(index) (index / PORT_NUM_PER_STATION)
#define NT_PORT_INDEX_TO_PORT(index)   (index % PORT_NUM_PER_STATION)
void yd_ntb_fabric_top_init(yd_ntb_dev_t *yd_ndev)
{
    // uint32_t val;
    // ntb_reg_t *reg = yd_ndev->reg;
    // val = 0xffff0017;
    // iowrite32(val, &reg->ntmng2_fabric_ntb_dsp.value);
    // val = 0xffff002e;
    // iowrite32(val, &reg->ntmng2_fabric_ntb_ep.value);
}

void yd_ntb_fabric_top_update(yd_ntb_dev_t *yd_ndev)
{
    ntb_reg_t *reg = yd_ndev->reg;

    iowrite32(BIT(0), &reg->ntmng2_fabric_cfg.value);
    ioread32(&reg->ntmng2_fabric_cfg.value);
    iowrite32(BIT(1), &reg->ntmng2_fabric_cfg.value);
    ioread32(&reg->ntmng2_fabric_cfg.value);
    iowrite32(BIT(2), &reg->ntmng2_fabric_cfg.value);
    ioread32(&reg->ntmng2_fabric_cfg.value);
}

void yd_ntb_fabric_top_cs_set(yd_ntb_dev_t *yd_ndev, uint32_t cs_index)
{
    ntb_reg_t *reg = yd_ndev->reg;
    uint32_t value = 0, reg_offset;
    uint32_t *reg_base;

    reg_offset = NT_PORT_INDEX_TO_STATION(cs_index) % 2;
    value = NT_FABRIC_TOP_SET(reg_offset, 1, NT_PORT_INDEX_TO_PORT(cs_index), NT_MAX_GROUP_NUM);
    reg_base = &reg->ntmng2_fabric_top_0.value + NT_PORT_INDEX_TO_STATION(cs_index) / 2;

    iowrite32((ioread32((void *)reg_base) | value), (void *)reg_base);

}



