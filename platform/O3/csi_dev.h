/*
 *
 *                Copyright (C) 2023 Xiaomi Inc.
 *
 *
 */

#ifndef __CSI_DEV_H__
#define __CSI_DEV_H__

#define LOG_CONFIG(config)                                          \
        do {                                                        \
                csi_logd("cam_id:       %d\n",   config->cam_id);       \
                csi_logd("csi_ch:       %d\n",   config->channel);      \
                csi_logd("phy_mode:     %d\n",   config->phy.phy_mode); \
                csi_logd("phy_rate:     %d\n",   config->phy.data_rate_mps); \
                csi_logd("phy_lanes:    %d\n",   config->phy.lane_num); \
                csi_logd("width:        %d\n",   config->phy.width);    \
                csi_logd("log_level:    0x%x\n", config->log_level);    \
                csi_logd("output:       %d\n",   config->output);       \
        } while (0)

#define CSI_LOG_REG_RW_SKIP    (1<<0)
#define CSI_LOG_REG_R_BIT      (1<<1)
#define CSI_LOG_REG_W_BIT      (1<<2)
#define CSI_LOG_IRQ_INFO       (1<<3)
#define OS_BIT(n)              (1 << (n))
#define CSI_CNT_NUM            (4)

#define BURST_BITS             (128/8)
#define BURST_LEN_04_BYTES     (BURST_BITS*4)
#define BURST_LEN_08_BYTES     (BURST_BITS*8)
#define BURST_LEN_16_BYTES     (BURST_BITS*16)

#define CSI_HST_CRC_ERR_BIT    (1<<3)

#define CSI_GET_BURST_BYTES(len)    ((len == BURST_LEN_04)? \
    BURST_LEN_04_BYTES : (len == BURST_LEN_08)? BURST_LEN_08_BYTES : BURST_LEN_16_BYTES)

enum csi_csi_ch {
    CSI_CH0 = 0,
    CSI_CH1,
    CSI_CH2,
    CSI_CH3,
    CSI_CH4,
    CSI_CH5,
    CSI_CH_MAX,
};

enum csi_phy_mode {
    CSI_DPHY = 0,
    CSI_CPHY,
    CSI_PHY_MAX
};

enum csi_lane_num {
    CSI_LANE_NUM_1 = 1,
    CSI_LANE_NUM_2,
    CSI_LANE_NUM_3,
    CSI_LANE_NUM_4,
    CSI_LANE_NUM_MAX
};

enum csi_descramble_status {
    CSI_DESCRAMBLE_DISABLE = 0,
    CSI_DESCRAMBLE_DEFAULT_SEED,
    CSS_DESCRAMBLE_USER_SEED,
    CSI_DESCRAMBLE_STATUS_MAX
};

enum csi_sdi_enc_mode {
    ENCODE_MODE_BYPASS = 0,
    ENCODE_MODE_STORABGE,
};

enum csi_ppi_data_width {
    RX_DATA_WIDTH_8,
    RX_DATA_WIDTH_16,
    RX_DATA_WIDTH_32,
    RX_DATA_WIDTH_MAX
};

enum csi_output {
    SDI_OUT_ISP,
    SDI_OUT_CSI_WDMA,
    SDI_OUT_MINIISP0,
    SDI_OUT_MINIISP1,
};

enum csi_irq_evt_id {
    CSI_IRQ_SYS_FS,
    CSI_IRQ_SYS_FE,
    CSI_IRQ_SYS_PL_WR_ERR,
    CSI_IRQ_SYS_HD_WR_ERR,
    CSI_IRQ_SYS_WC_ERR,
    CSI_IRQ_DMA_WR_DONE = 5,
    CSI_IRQ_DMA_DATA_FIFO_ERR,
    CSI_IRQ_DMA_CMD_FIFO_ERR,
    CSI_IRQ_DMA_AXI_ERR,
    CSI_IRQ_DMA_AFIFO_WR_ERR,
    CSI_IRQ_CSI_RX = 10,
    CSI_IRQ_CSI_DESKEW,
    CSI_IRQ_CSI_TO,
    CSI_IRQ_CSI_PHY01,
    CSI_IRQ_CSI_PHY23,
    CSI_IRQ_CSI_SDI = 15,
    CSI_IRQ_CSI_CSI2,
    CSI_IRQ_CSI_FRAME,
    CSI_IRQ_CSI_LINE,
    CSI_IRQ_ID_MAX,
};

enum csi_dma_en_mode {
    DMA_DISABLE = 0,
    DMA_ENABLE,
    DMA_EN_MODE,
};

enum csi_dma_mode {
    DMA_MODE = 0,
    DMA_MODE_MAX
};

enum csi_dev_state {
    CSI_STATE_IDLE,
    CSI_STATE_INIT,
    CSI_STATE_STARTUP,
};

enum csi_dma_burst_len {
    BURST_LEN_16 = 0,
    BURST_LEN_08 = 1,
    BURST_LEN_04 = 2,
};

struct csi_dma_addr {
    uint64_t  header;
    uint64_t  padload;
};

struct csi_fcnt_vc {
    uint8_t f_cnt_num;
    uint8_t vc[CSI_CNT_NUM];
};

enum csi_cmd {
    SET_CNT_VC         =  0,
    GET_FCNT_VAL            ,
    CLR_FCNT_VAL            ,
    GET_LCNT_VAL            ,
    CLR_LCNT_VAL            ,
    GET_FS_PKT_INFO         ,
    GET_FE_PKT_INFO         ,
    GET_TS                  ,
    IRQ_ENABLE_EVENT    = 10,
    IRQ_DISABLE_EVENT       ,
    IRQ_TRIGER_EVENT        ,
    IRQ_RESET_SDIBUF        ,
    DMA_UPDATA_ADDR     = 20,
    DMA_CHECK_ADDR          ,
    DMA_GET_FCNT            ,
    DMA_GET_LINE_CNT        ,
    DMA_CLR_FCNT            ,
    DMA_CLR_LINE_CNT        ,
    STATUS_DUMP         = 30,
    SET_LOG_LEVEL           ,
    PHY_GET_LANESTOP        ,
    PHY_GET_LANEULPS        ,
    PHY_PM_ENABLE           ,
    PHY_PM_DISABLE          ,
    PHY_ERRCNT_LOCK         ,
    PHY_ERRCNT_UNLOCK       ,
    PHY_GET_RXVALIDHS       ,
    PHY_GET_ERRCNT          ,
    CSI_CMD_MAX             ,
};

struct csi_phy_config {
    enum csi_phy_mode phy_mode;
    enum csi_lane_num lane_num;
    enum csi_ppi_data_width width;
    uint32_t data_rate_mps;
    int8_t phy_eq;
    int8_t phy_cdr;
    int8_t phy_vp2;
    int8_t phy_gmode;
    int8_t pm_mode;
};

struct csi_host_config {
    enum csi_sdi_enc_mode        enc_mode;
    uint8_t                      filter_dt;
    uint8_t                      filter_vc;
    uint16_t                     lane_swap;
    enum csi_descramble_status   descramble;
    uint16_t                     descramble_seed[4][4];
};

struct csi_dma_config {
    uint8_t                 dol;
    uint8_t                 first_vc;
    uint8_t                 end_vc;
    enum csi_dma_burst_len  burst_len;
    uint32_t                line_stride;
    uint64_t                header;
    uint64_t                padload;
};

union csi_pkt {
    uint32_t val;
    struct {
        uint32_t frm_id             :  16;
        uint32_t dt                 :  6;
        uint32_t vc                 :  5;
        uint32_t reserved_0         :  5;
    } u;
};

union csi_irq_des {
    struct {
        union csi_pkt pkt;
    } fs;
    struct {
        union csi_pkt pkt;
        uint32_t      lc;
        uint64_t      fc;
    } fe;
    struct {
        uint32_t      lc;
        uint32_t      fc;
    } dma;
    uint32_t      sub_evt;
};

struct csi_irq_info {
    enum csi_irq_evt_id evt;
    uint64_t ts;
    union csi_irq_des  des;
    uint8_t cam_id;
};

typedef void (*csi_dev_cbk)(struct csi_irq_info irq_info, void *priv);

struct csi_config {
    char name[64];
    uint8_t cam_id;
    uint8_t pipe_id;
    struct csi_fcnt_vc fcnt_vc;
    uint16_t flow_ctrl;
    enum csi_output output;
    enum csi_dev_state state;
    enum csi_csi_ch channel;
    struct csi_host_config host;
    struct csi_phy_config phy;
    struct csi_dma_config dma;
    uint32_t log_level;
};

struct csi_ops {

    void *(*create)(struct csi_config *config);

    struct csi_config *(*get_config)(void *csi_hdl);

    void (*destroy)(void *csi_hdl);

    void (*register_cbk)(void *csi_hdl, csi_dev_cbk cbk, void *cbk_priv);

    int32_t (*initial)(void *csi_hdl);

    int32_t (*startup)(void *csi_hdl);

    int32_t (*shutdown)(void *csi_hdl);

    int64_t (*ioctl)(void *csi_hdl, uint32_t cmd, void *param);
};

extern struct csi_ops *get_csi_dev_ops(void);
extern void get_csi_err_type(char *str, uint16_t size, uint8_t event, uint32_t type);

#endif
