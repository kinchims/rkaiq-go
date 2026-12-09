#ifndef RKAIQ_H
#define RKAIQ_H


typedef struct aiq_context_s aiq_context;
typedef enum {
    AIQ_WORKING_MODE_NORMAL   = 0,    // Standard linear mode (0x00)
    AIQ_WORKING_MODE_ISP_HDR2 = 0x10, // 2-frame HDR (16)
    AIQ_WORKING_MODE_ISP_HDR3 = 0x20, // 3-frame HDR (32)
} aiq_working_mode_t;

#endif