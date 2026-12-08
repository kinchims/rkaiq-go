#ifndef SYSCTL_H
#define SYSCTL_H

#include <stdint.h>

typedef struct aiq_context_s aiq_context;
typedef enum {
    AIQ_WORKING_MODE_NORMAL   = 0,    // Standard linear mode (0x00)
    AIQ_WORKING_MODE_ISP_HDR2 = 0x10, // 2-frame HDR (16)
    AIQ_WORKING_MODE_ISP_HDR3 = 0x20, // 3-frame HDR (32)
} aiq_working_mode_t;
int sysctl_preInit(const char* path, aiq_working_mode_t mode, const char* force_iq_file);
int sysctl_preInit_scene(const char* path, const char* main_scene, const char* sub_scene);
int sysctl_switch_scene(aiq_context* ctx, const char* main_scene, const char* sub_scene);

aiq_context* sysctl_init(const char* path, const char* iq_file_dir);
int sysctl_prepare(aiq_context* ctx, uint32_t width, uint32_t height, aiq_working_mode_t mode);
int sysctl_start(aiq_context* handle);
int sysctl_stop(aiq_context* handle);
void sysctl_deinit(aiq_context* handle);

int sysctl_set_iqfile(aiq_context* ctx, char* iq_file);

#endif