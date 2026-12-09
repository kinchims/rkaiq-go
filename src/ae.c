#include "rkaiq.h"
#include "ae.h"
#include <stdbool.h>
#include <rk_aiq_user_api2_sysctl.h>
#include <rk_aiq_user_api2_ae.h>

int ae_queryExpResInfo(const aiq_context *ctx, aiq_expQueryInfo *info)
{
    if (!ctx || !info)
        return -1;

    Uapi_ExpQueryInfo_t raw;
    memset(&raw, 0, sizeof(raw));

    XCamReturn ret = rk_aiq_user_api2_ae_queryExpResInfo((rk_aiq_sys_ctx_t *)ctx, &raw);
    if (ret != XCAM_RETURN_NO_ERROR)
    {
        return (int)ret;
    }

    // Uapi_ExpQueryInfo_t
    info->IsConverged = raw.IsConverged;
    info->EnvChange = raw.EnvChange;
    info->IsExpMax = raw.IsExpMax;
    info->GlobalEnvLv = raw.GlobalEnvLv;
    info->Fps = raw.Fps;
    info->LinePeriodsPerField = raw.LinePeriodsPerField;
    info->PixelPeriodsPerLine = raw.PixelPeriodsPerLine;
    info->PixelClockFreqMHZ = raw.PixelClockFreqMHZ;
    info->OverExpROIPdf = raw.OverExpROIPdf;
    info->HighLightROIPdf = raw.HighLightROIPdf;
    info->LowLightROIPdf = raw.LowLightROIPdf;

    // Uapi_LinAeInfo_t
    info->MeanLuma = raw.LinAeInfo.MeanLuma;
    info->LumaDeviation = raw.LinAeInfo.LumaDeviation;
    info->MinExposureTime = raw.LinAeInfo.LinAeRange.stExpTimeRange.Min;
    info->MaxExposureTime = raw.LinAeInfo.LinAeRange.stExpTimeRange.Max;

    info->MinGain = raw.LinAeInfo.LinAeRange.stGainRange.Min;
    info->MaxGain = raw.LinAeInfo.LinAeRange.stGainRange.Max;

    info->MinIspGain = raw.LinAeInfo.LinAeRange.stIspDGainRange.Min;
    info->MaxIspGain = raw.LinAeInfo.LinAeRange.stIspDGainRange.Max;

    // RkAiqExpRealParam_s
    info->IntegrationTime = raw.LinAeInfo.LinearExp.integration_time;
    info->AnalogGain = raw.LinAeInfo.LinearExp.analog_gain;
    info->DigitalGain = raw.LinAeInfo.LinearExp.digital_gain;
    info->IspDGain = raw.LinAeInfo.LinearExp.isp_dgain;
    info->ISO = raw.LinAeInfo.LinearExp.iso;
    info->DcgMode = raw.LinAeInfo.LinearExp.dcg_mode;
    info->LongfrmMode = raw.LinAeInfo.LinearExp.longfrm_mode;
    

    return 0;
}