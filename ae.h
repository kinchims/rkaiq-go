#ifndef AE_H
#define AE_H

#include <stdint.h>
#include <stdbool.h>
#include "rkaiq.h"

typedef struct aiq_expQueryInfo_s
{
    bool IsConverged;
    bool EnvChange;
    bool IsExpMax;
    float LinePeriodsPerField;
    float PixelPeriodsPerLine;
    float PixelClockFreqMHZ;
    float GlobalEnvLv;
    float OverExpROIPdf;
    float HighLightROIPdf;
    float LowLightROIPdf;
    float Fps;
    float LumaDeviation;
    float MeanLuma;
    float IntegrationTime;
    float AnalogGain;
    float DigitalGain;
    float IspDGain;
    float MaxExposureTime;
    float MinExposureTime;
    float MinGain;
    float MaxGain;
    float MinIspGain;
    float MaxIspGain;
    int ISO;
    int DcgMode;
    int LongfrmMode;
} aiq_expQueryInfo;

int ae_queryExpResInfo(const aiq_context *ctx, aiq_expQueryInfo *queryInfo);

#endif