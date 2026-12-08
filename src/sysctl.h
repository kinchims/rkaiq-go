#ifndef SYSCTL_H
#define SYSCTL_H

#include <stdint.h>

typedef struct aiq_context_s aiq_context;
typedef enum {
    AIQ_WORKING_MODE_NORMAL   = 0,    // Standard linear mode (0x00)
    AIQ_WORKING_MODE_ISP_HDR2 = 0x10, // 2-frame HDR (16)
    AIQ_WORKING_MODE_ISP_HDR3 = 0x20, // 3-frame HDR (32)
} aiq_working_mode_t;

aiq_context* sysctl_init(const char* path, const char* iq_file_dir);
int sysctl_prepare(aiq_context* ctx, uint32_t width, uint32_t height, aiq_working_mode_t mode);
int sysctl_start(aiq_context* handle);
int sysctl_stop(aiq_context* handle);
void sysctl_deinit(aiq_context* handle);

#endif